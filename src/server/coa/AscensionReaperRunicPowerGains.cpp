/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>
#include <array>
#include <utility>

namespace
{
constexpr uint32 SPELL_ENERGIZE_RUNIC_POWER_20 = 359504;
constexpr uint32 SPELL_BACKSWING = 706790;
constexpr uint8 REAPER_RUNIC_POWER_GAIN_EVENT = 24;
constexpr uint32 SOUL_INFUSION_SPENDER_RUNIC_POWER_MINIMUM = 200;
constexpr uint32 SOUL_INFUSION_SPENDER_RUNIC_POWER_MAXIMUM = 300;

using SpellIdRange = std::pair<uint32, uint32>;

constexpr std::array<SpellIdRange, 5> ReapRanks =
{{
    {500357, 500357}, {504056, 504058}, {504557, 504557}, {505151, 505151}, {573302, 573303}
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

uint32 ReapRunicPower(Player const* player, SpellInfo const* energize)
{
    int32 amount = energize->Effects[EFFECT_0].CalcValue();
    if (AuraEffect const* backswing = player->GetAuraEffect(SPELL_BACKSWING, EFFECT_0))
        amount += backswing->GetAmount();
    return uint32(std::max(0, amount));
}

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
        if (!reap && !IsInRanges(SoulInfusionSpenderRanks, spellId))
            return;

        SpellInfo const* energize = sSpellMgr->GetSpellInfo(SPELL_ENERGIZE_RUNIC_POWER_20);
        if (!IsRunicPowerEnergize(energize) || !spell->TryMarkScriptEventHandled(REAPER_RUNIC_POWER_GAIN_EVENT))
            return;

        uint32 const amount = reap ? ReapRunicPower(player, energize) :
            urand(SOUL_INFUSION_SPENDER_RUNIC_POWER_MINIMUM, SOUL_INFUSION_SPENDER_RUNIC_POWER_MAXIMUM);
        player->EnergizeBySpell(player, SPELL_ENERGIZE_RUNIC_POWER_20, amount, POWER_RUNIC_POWER);
    }
};
}

void AddSC_AscensionReaperRunicPowerGains()
{
    new reaper_runic_power_gains();
}
