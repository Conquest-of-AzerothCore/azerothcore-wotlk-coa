/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "Creature.h"
#include "CreatureAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <array>
#include <vector>

namespace
{
enum FalconstrikeSpells : uint32
{
    SPELL_FALCONSTRIKE_TALENT = 573060,
    SPELL_FALCONSTRIKE_COUNTER = 573248,
    SPELL_FALCONSTRIKE_READY = 573338,
    SPELL_FALCONSTRIKE_SUMMON = 520588,
    SPELL_WAR_FALCON_SCALING_APPLIER = 800247,
    NPC_FALCONS_CALL_FALCON = 50264,
    NPC_WAR_FALCON = 50393,
    NPC_DRAGONHAWK = 52393
};

constexpr std::array<uint32, 7> QuickShots = {500074, 572727, 572728, 572729, 572730, 572731, 572732};
constexpr std::array<uint32, 8> Falconstrikes = {806345, 806437, 806438, 806439, 806440, 806441, 806442, 806443};

bool FalconstrikeReady(Player* player)
{
    return player && player->getClass() == CLASS_RANGER && player->IsAlive() && player->IsInWorld() &&
        player->HasAura(SPELL_FALCONSTRIKE_TALENT) &&
        player->HasAura(SPELL_FALCONSTRIKE_READY, player->GetGUID());
}

void SyncFalconstrike(Player* player)
{
    if (player->getClass() != CLASS_RANGER)
        return;
    if (!player->HasAura(SPELL_FALCONSTRIKE_TALENT))
    {
        for (uint32 rank : Falconstrikes)
            if (player->GetSpellMap().find(rank) != player->GetSpellMap().end())
                player->removeSpell(rank, SPEC_MASK_ALL, true);
        player->RemoveAurasDueToSpell(SPELL_FALCONSTRIKE_COUNTER, player->GetGUID());
        player->RemoveAurasDueToSpell(SPELL_FALCONSTRIKE_READY, player->GetGUID());
        for (uint32 quick : QuickShots)
            player->SetTemporarySpellReplacement(quick, 0);
        return;
    }
    uint32 replacement = Falconstrikes.front();
    for (uint32 rank : Falconstrikes)
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(rank); info && info->SpellLevel <= player->GetLevel())
            replacement = rank;
    bool ready = FalconstrikeReady(player);
    if (ready && player->GetSpellMap().find(replacement) == player->GetSpellMap().end())
        player->learnSpell(replacement, true);
    for (uint32 rank : Falconstrikes)
        if (rank != replacement && player->GetSpellMap().find(rank) != player->GetSpellMap().end())
            player->removeSpell(rank, SPEC_MASK_ALL, true);
    for (uint32 quick : QuickShots)
    {
        if (ready && player->HasActiveSpell(quick) && player->HasActiveSpell(replacement))
            player->SetTemporarySpellReplacement(quick, replacement);
        else
            player->SetTemporarySpellReplacement(quick, 0);
    }
}

class ranger_falconstrike_casts : public AllSpellScript
{
public:
    ranger_falconstrike_casts() : AllSpellScript("ranger_falconstrike_casts", {ALLSPELLHOOK_ON_CAST}) { }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_RANGER || info->SpellFamilyName != 27 || spell->IsTriggered() ||
            !player->IsAlive() || !player->IsInWorld() || !player->HasAura(SPELL_FALCONSTRIKE_TALENT))
            return;
        if (info->SpellFamilyFlags[1] & 4194304)
        {
            player->RemoveAurasDueToSpell(SPELL_FALCONSTRIKE_READY, player->GetGUID());
            player->RemoveAurasDueToSpell(SPELL_FALCONSTRIKE_COUNTER, player->GetGUID());
        }
        else if (info->SpellFamilyFlags[2] & 1)
        {
            player->CastSpell(player, SPELL_FALCONSTRIKE_READY, true);
            player->RemoveAurasDueToSpell(SPELL_FALCONSTRIKE_COUNTER, player->GetGUID());
        }
        else if ((info->SpellFamilyFlags[1] & 1) && !FalconstrikeReady(player))
        {
            player->CastSpell(player, SPELL_FALCONSTRIKE_COUNTER, true);
            Aura const* counter = player->GetAura(SPELL_FALCONSTRIKE_COUNTER, player->GetGUID());
            if (counter && uint32(counter->GetStackAmount()) >= counter->GetSpellInfo()->CalcMaxAuraStacks(player))
            {
                int32 remaining = counter->GetDuration();
                player->CastSpell(player, SPELL_FALCONSTRIKE_READY, true);
                if (Aura* aura = player->GetAura(SPELL_FALCONSTRIKE_READY, player->GetGUID()))
                    aura->SetDuration(remaining);
                player->RemoveAurasDueToSpell(SPELL_FALCONSTRIKE_COUNTER, player->GetGUID());
            }
        }
        SyncFalconstrike(player);
    }
};

class spell_ascension_ranger_falconstrike : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_falconstrike);

    SpellCastResult CheckReady()
    {
        return FalconstrikeReady(GetCaster()->ToPlayer()) ? SPELL_CAST_OK : SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
    }

    void RedirectSummons()
    {
        Unit* caster = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!target || !target->IsAlive())
            return;
        std::vector<Unit*> controlled(caster->m_Controlled.begin(), caster->m_Controlled.end());
        for (Unit* unit : controlled)
        {
            Creature* creature = unit->ToCreature();
            if (!creature || !creature->IsAlive() || !creature->IsSummon() || creature->IsTotem() ||
                creature->isPossessed() || creature->HasReactState(REACT_PASSIVE) || !creature->AI() ||
                creature->GetVictim() == target)
                continue;
            creature->AI()->AttackStart(target);
        }
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_ranger_falconstrike::CheckReady);
        AfterCast += SpellCastFn(spell_ascension_ranger_falconstrike::RedirectSummons);
    }
};

class ranger_falconstrike_lifecycle : public PlayerScript
{
public:
    ranger_falconstrike_lifecycle() : PlayerScript("ranger_falconstrike_lifecycle",
        {PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_UPDATE}) { }

    void OnPlayerLogin(Player* player) override { SyncFalconstrike(player); }
    void OnPlayerUpdate(Player* player, uint32) override { SyncFalconstrike(player); }
};

class ranger_falconstrike_summon : public AllSpellScript
{
public:
    ranger_falconstrike_summon() : AllSpellScript("ranger_falconstrike_summon", {ALLSPELLHOOK_ON_GUARDIAN_SUMMONED}) { }

    void OnGuardianSummoned(Spell* spell, TempSummon* summon) override
    {
        if (!spell || !spell->GetSpellInfo() || !summon)
            return;
        Player* owner = summon->GetOwner() ? summon->GetOwner()->ToPlayer() : nullptr;
        if (!owner || owner->getClass() != CLASS_RANGER)
            return;
        uint32 const entry = summon->GetEntry();
        if (entry != NPC_FALCONS_CALL_FALCON && entry != NPC_WAR_FALCON && entry != NPC_DRAGONHAWK)
            return;
        summon->SetReactState(REACT_DEFENSIVE);
        Unit* target = spell->m_targets.GetUnitTarget();
        if (!target || target == owner || target == summon || !target->IsAlive() ||
            !summon->IsValidAttackTarget(target))
            target = spell->GetOriginalTarget();
        if (!target || target == owner || target == summon || !target->IsAlive() ||
            !summon->IsValidAttackTarget(target))
            target = owner->GetVictim();
        if (target && target != owner && target != summon && target->IsAlive() &&
            summon->IsValidAttackTarget(target) && summon->AI())
        {
            summon->SetFacingToObject(target);
            summon->AI()->AttackStart(target);
            if (entry == NPC_WAR_FALCON)
                summon->AddAura(SPELL_WAR_FALCON_SCALING_APPLIER, summon);
        }
        if (entry != NPC_WAR_FALCON)
            return;
        std::list<Creature*> falcons;
        owner->GetAllMinionsByEntry(falcons, summon->GetEntry());
        std::vector<TempSummon*> active;
        active.reserve(falcons.size());
        for (Creature* creature : falcons)
            if (creature && creature != summon && creature->IsInWorld() && creature->IsAlive())
                if (TempSummon* existing = creature->ToTempSummon())
                    if (existing->GetSummonType() != TEMPSUMMON_DESPAWNED)
                        active.push_back(existing);
        std::sort(active.begin(), active.end(), [](TempSummon const* a, TempSummon const* b)
        {
            return a->GetGUID().GetCounter() < b->GetGUID().GetCounter();
        });
        constexpr size_t MaxWarFalcons = 6;
        for (size_t i = 0; i + MaxWarFalcons <= active.size(); ++i)
            active[i]->UnSummon();
    }
};
}

void AddSC_AscensionRangerFalconstrike()
{
    new ranger_falconstrike_casts();
    new ranger_falconstrike_lifecycle();
    new ranger_falconstrike_summon();
    RegisterSpellScript(spell_ascension_ranger_falconstrike);
}
