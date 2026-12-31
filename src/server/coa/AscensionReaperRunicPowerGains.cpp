/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Item.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <array>
#include <limits>
#include <utility>

namespace
{
constexpr uint32 SPELL_ENERGIZE_RUNIC_POWER_20 = 359504;
constexpr uint32 SPELL_ENERGIZE_RUNIC_POWER = 355461;
constexpr uint32 SPELL_BACKSWING = 706790;
constexpr uint8 REAPER_RUNIC_POWER_GAIN_EVENT = 24;
constexpr uint32 SOUL_INFUSION_SPENDER_RUNIC_POWER_MINIMUM = 200;
constexpr uint32 SOUL_INFUSION_SPENDER_RUNIC_POWER_MAXIMUM = 300;
constexpr int32 RunicPowerPerOneHandedHit = 10;
constexpr int32 RunicPowerPerTwoHandedHit = 30;
constexpr uint32 EmpoweredReapRunicPowerLimit = 250;
constexpr int64 EmpoweredReapDamagePercent = 120;

using SpellIdRange = std::pair<uint32, uint32>;

constexpr std::array<SpellIdRange, 5> ReapRanks =
{{
    {500357, 500357}, {504056, 504058}, {504557, 504557}, {505151, 505151}, {573302, 573303}
}};

constexpr std::array<SpellIdRange, 2> DirgeRanks =
{{
    {801328, 801328}, {803834, 803839}
}};

constexpr std::array<SpellIdRange, 9> SoulInfusionSpenderRanks =
{{
    {573316, 573319}, {573321, 573322}, {572341, 572342}, {800172, 800172}, {502668, 502671},
    {567531, 567532}, {805717, 805717}, {806840, 806845}, {573071, 573071}
}};

template <std::size_t Count>
bool IsInRanges(std::array<SpellIdRange, Count> const& ranges, uint32 spellId)
{
    return std::any_of(ranges.begin(), ranges.end(), [spellId](SpellIdRange const& range)
        {
            return spellId >= range.first && spellId <= range.second;
        });
}

bool IsRunicPowerEnergize(SpellInfo const* energize)
{
    return energize && energize->Effects[EFFECT_0].Effect == SPELL_EFFECT_ENERGIZE &&
        energize->Effects[EFFECT_0].MiscValue == POWER_RUNIC_POWER;
}

uint32 RunicPowerWithBackswing(Player const* player, SpellInfo const* energize)
{
    int32 amount = energize->Effects[EFFECT_0].CalcValue();
    if (AuraEffect const* backswing = player->GetAuraEffect(SPELL_BACKSWING, EFFECT_0))
        amount += backswing->GetAmount();
    return uint32(std::max(0, amount));
}

class reaper_backswing_reach : public GlobalScript
{
public:
    reaper_backswing_reach() : GlobalScript("reaper_backswing_reach", {GLOBALHOOK_ON_SPELL_MOD_FAMILY_MASK}) { }

    void OnSpellModFamilyMask(SpellInfo const* affect, SpellInfo const* check, SpellModifier const*,
        bool& affected) override
    {
        if (affect->Id == SPELL_BACKSWING && check->Id == SPELL_ENERGIZE_RUNIC_POWER)
            affected = false;
    }
};

class reaper_runic_power_gains : public AllSpellScript
{
public:
    reaper_runic_power_gains() : AllSpellScript("reaper_runic_power_gains", {ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 missInfo, uint32, uint32, bool) override
    {
        if (!spell || spell->IsTriggered() || !target || missInfo != SPELL_MISS_NONE)
            return;

        Player* player = spell->GetCaster()->ToPlayer();
        if (!player || player->getClass() != CLASS_REAPER || target == player || player->IsFriendlyTo(target))
            return;

        uint32 const spellId = spell->GetSpellInfo()->Id;
        bool const reap = IsInRanges(ReapRanks, spellId);
        bool const dirge = IsInRanges(DirgeRanks, spellId);
        if (!reap && !dirge && !IsInRanges(SoulInfusionSpenderRanks, spellId))
            return;

        uint32 const energizeId = reap || dirge ? SPELL_ENERGIZE_RUNIC_POWER : SPELL_ENERGIZE_RUNIC_POWER_20;
        SpellInfo const* energize = sSpellMgr->GetSpellInfo(energizeId);
        if (!IsRunicPowerEnergize(energize) || !spell->TryMarkScriptEventHandled(REAPER_RUNIC_POWER_GAIN_EVENT))
            return;

        uint32 const amount = reap || dirge ? RunicPowerWithBackswing(player, energize) :
            urand(SOUL_INFUSION_SPENDER_RUNIC_POWER_MINIMUM, SOUL_INFUSION_SPENDER_RUNIC_POWER_MAXIMUM);
        player->EnergizeBySpell(player, energizeId, amount, POWER_RUNIC_POWER);
    }
};

int32 RunicPowerForHit(Player const* player, WeaponAttackType attackType)
{
    Item const* weapon = attackType == RANGED_ATTACK ? nullptr : player->GetWeaponForAttack(attackType, true);
    if (!weapon)
        return 0;
    return weapon->GetTemplate()->InventoryType == INVTYPE_2HWEAPON ? RunicPowerPerTwoHandedHit :
        RunicPowerPerOneHandedHit;
}

class aura_ascension_reaper_backswing : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_backswing);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SPELL_BACKSWING;
    }

    bool Check(ProcEventInfo& event)
    {
        Player* player = GetTarget()->ToPlayer();
        return player && player->getClass() == CLASS_REAPER && player->IsAlive() && event.GetActor() == player &&
            !event.GetSpellInfo() && event.GetDamageInfo() &&
            (event.GetTypeMask() & PROC_FLAG_DONE_MELEE_AUTO_ATTACK);
    }

    void GainRunicPower(ProcEventInfo& event)
    {
        PreventDefaultAction();
        Player* player = GetTarget()->ToPlayer();
        if (int32 const amount = RunicPowerForHit(player, event.GetDamageInfo()->GetAttackType()))
            player->ModifyPower(POWER_RUNIC_POWER, amount);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_reaper_backswing::Check);
        OnProc += AuraProcFn(aura_ascension_reaper_backswing::GainRunicPower);
    }
};

class spell_ascension_reaper_backswing_reap : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_backswing_reap);

    bool Validate(SpellInfo const* info) override
    {
        return IsInRanges(ReapRanks, info->Id) && ValidateSpellInfo({SPELL_BACKSWING});
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_REAPER;
    }

    void ReadRunicPower()
    {
        _empowered = GetCaster()->HasAura(SPELL_BACKSWING) &&
            GetCaster()->GetPower(POWER_RUNIC_POWER) < EmpoweredReapRunicPowerLimit;
    }

    void EmpowerHit()
    {
        if (_empowered)
            SetHitDamage(int32(std::min<int64>(int64(GetHitDamage()) * EmpoweredReapDamagePercent / 100,
                std::numeric_limits<int32>::max())));
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_ascension_reaper_backswing_reap::ReadRunicPower);
        OnHit += SpellHitFn(spell_ascension_reaper_backswing_reap::EmpowerHit);
    }

    bool _empowered = false;
};
}

void AddSC_AscensionReaperRunicPowerGains()
{
    new reaper_runic_power_gains();
    new reaper_backswing_reach();
    RegisterSpellScript(aura_ascension_reaper_backswing);
    RegisterSpellScript(spell_ascension_reaper_backswing_reap);
}
