/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CombatManager.h"
#include "MotionMaster.h"
#include "Pet.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellScript.h"

#include <algorithm>
#include <array>

namespace
{
enum RylaksBiteSpells : uint32
{
    RylaksBiteCharge = 707293,
    RylaksBiteRankWithLevelScaling = 706494,
    SpiritBeastMaster = 92148
};

constexpr std::array<uint32, 7> RylaksBiteRanks = {706342, 707910, 706490, 706491, 706492, 706493, 706494};

constexpr char const* PrimalRushCombatKey = "coa_primal_rush_combat";
constexpr uint32 PrimalRushCombatMs = PvPCombatReference::PVP_COMBAT_TIMEOUT;
constexpr uint32 EngineCombatTimerSlackMs = 1000;

struct PrimalRushCombat final : DataMap::Base
{
    uint32 Arming = 0;
};

void EndPrimalRushCombat(Player* player, uint32 arming)
{
    PrimalRushCombat* hold = player->CustomData.Get<PrimalRushCombat>(PrimalRushCombatKey);
    if (!hold || hold->Arming != arming)
        return;

    player->CustomData.Erase(PrimalRushCombatKey);
    if (!player->IsInCombat() || player->GetCombatManager().HasCombat())
        return;

    player->ClearInCombat();
    player->AtExitCombat();
    sScriptMgr->OnPlayerLeaveCombat(player);
}

void HoldPrimalRushCombat(Player* player)
{
    if (player->GetCombatManager().HasCombat())
        return;

    bool const entersCombat = !player->IsInCombat();
    uint32 const arming = ++player->CustomData.GetDefault<PrimalRushCombat>(PrimalRushCombatKey)->Arming;
    player->SetUnitFlag(UNIT_FLAG_IN_COMBAT);
    player->SetCombatTimer(PrimalRushCombatMs + EngineCombatTimerSlackMs);
    player->m_Events.AddEventAtOffset([player, arming]() { EndPrimalRushCombat(player, arming); },
        Milliseconds(PrimalRushCombatMs));
    if (!entersCombat)
        return;

    player->AtEnterCombat();
    player->AtEngage(nullptr);
    sScriptMgr->OnPlayerEnterCombat(player, nullptr);
}

class spell_ascension_rylaks_bite : public SpellScript
{
    PrepareSpellScript(spell_ascension_rylaks_bite);

    void Rush()
    {
        Unit* caster = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target)
            return;

        caster->CastSpell(target, RylaksBiteCharge, true);
        if (Player* player = caster->ToPlayer())
            if (Pet* pet = player->GetPet())
                if (pet->IsAlive())
                    pet->CastSpell(target, RylaksBiteCharge, true);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_ascension_rylaks_bite::Rush);
    }
};

class spell_ascension_primal_rush_pet : public SpellScript
{
    PrepareSpellScript(spell_ascension_primal_rush_pet);

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_WILDWALKER;
    }

    SpellCastResult CheckRoot()
    {
        if (GetCaster()->HasUnitState(UNIT_STATE_ROOT))
            return SPELL_FAILED_ROOTED;
        return SPELL_CAST_OK;
    }

    void RushPet(SpellEffIndex)
    {
        Player* player = GetCaster()->ToPlayer();
        WorldLocation const* destination = GetHitDest();
        Pet* pet = player->GetPet();
        if (!destination || !pet || !pet->IsAlive() || !pet->IsInWorld() || !player->HasSpell(SpiritBeastMaster) ||
            pet->HasUnitState(UNIT_STATE_ROOT) || pet->HasUnitState(UNIT_STATE_STUNNED))
            return;

        Position position = destination->GetPosition();
        if (!pet->IsWithinLOS(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ()))
            position = pet->GetFirstCollisionPosition(pet->GetDistance(position), pet->GetRelativeAngle(&position));
        pet->GetMotionMaster()->MoveCharge(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ());
    }

    void NoteEnemiesInLine(std::list<WorldObject*>& targets)
    {
        _enemiesInLine = !targets.empty();
    }

    // A rush with no enemy in its line keeps the flat Rage; otherwise each enemy hit grants it.
    void SkipFlatRage(SpellEffIndex effIndex)
    {
        if (_enemiesInLine)
            PreventHitDefaultEffect(effIndex);
    }

    void GrantRagePerEnemyHit(SpellEffIndex)
    {
        Unit* caster = GetCaster();
        Powers const power = Powers(GetSpellInfo()->Effects[EFFECT_0].MiscValue);
        if (int32 const rage = GetSpell()->CalculateSpellDamage(EFFECT_0, caster); rage > 0)
            caster->EnergizeBySpell(caster, GetSpellInfo()->Id, uint32(rage), power);
    }

    void EnterCombatOnCast()
    {
        HoldPrimalRushCombat(GetCaster()->ToPlayer());
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_primal_rush_pet::CheckRoot);
        AfterCast += SpellCastFn(spell_ascension_primal_rush_pet::EnterCombatOnCast);
        OnEffectLaunch += SpellEffectFn(spell_ascension_primal_rush_pet::RushPet, EFFECT_1,
            SPELL_EFFECT_CHARGE_DEST);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ascension_primal_rush_pet::NoteEnemiesInLine,
            EFFECT_2, TARGET_UNIT_CONE_ENEMY_24);
        OnEffectHitTarget += SpellEffectFn(spell_ascension_primal_rush_pet::SkipFlatRage, EFFECT_0,
            SPELL_EFFECT_ENERGIZE);
        OnEffectHitTarget += SpellEffectFn(spell_ascension_primal_rush_pet::GrantRagePerEnemyHit, EFFECT_2,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    bool _enemiesInLine = false;
};

class primalist_rylaks_bite_metadata : public GlobalScript
{
public:
    primalist_rylaks_bite_metadata() : GlobalScript("primalist_rylaks_bite_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->SpellFamilyName != 37 ||
            std::find(RylaksBiteRanks.begin(), RylaksBiteRanks.end(), info->Id) == RylaksBiteRanks.end() ||
            info->Effects[EFFECT_0].Effect != SPELL_EFFECT_NORMALIZED_WEAPON_DMG ||
            info->Effects[EFFECT_1].Effect != SPELL_EFFECT_WEAPON_PERCENT_DAMAGE)
            return;

        info->AscensionFlatAfterWeaponPercent = true;
        if (info->Id == RylaksBiteRankWithLevelScaling)
            info->Effects[EFFECT_0].RealPointsPerLevel = 0.0f;
    }
};
}

void AddSC_AscensionPrimalistRylaksBite()
{
    new primalist_rylaks_bite_metadata();
    RegisterSpellScript(spell_ascension_rylaks_bite);
    RegisterSpellScript(spell_ascension_primal_rush_pet);
}
