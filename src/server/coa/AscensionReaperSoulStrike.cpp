/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionReaperSoulStrike.h"
#include "AscensionReaperSpectralScythe.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include <algorithm>
#include <limits>

namespace
{
constexpr uint32 REAPER_SPELL_FAMILY = 36;
constexpr uint32 SPELL_SOUL_STRIKE_LEECH_PERCENT = 573293;
constexpr uint32 SPELL_SOUL_STRIKE_MISSING_HEALTH_PERCENT = 500574;
constexpr uint32 SPELL_SOUL_STRIKE_HEAL = 500522;
constexpr uint8 SOUL_STRIKE_HEAL_EVENT = 18;
constexpr uint32 SPELL_ESSENCE_BINDER = 560919;
constexpr uint32 SOUL_STRIKE_HEAL_PERCENT = 100;
constexpr uint32 DECIMATE_HEAL_PERCENT_PER_TARGET = 10;

constexpr uint32 DECIMATE_TARGETS = 500523;
constexpr uint32 DECIMATE_MAIN_TARGET = SPELL_ESSENCE_BINDER;
constexpr uint32 DECIMATE_MAIN_DAMAGE = SPELL_SOUL_STRIKE_HEAL;

bool IsSoulStrike(SpellInfo const* info)
{
    return info && info->SpellFamilyName == REAPER_SPELL_FAMILY &&
        info->SpellFamilyFlags == flag96(0, 2048, 0) &&
        std::ranges::find(AscensionReaperSoulStrikeRanks, info->Id) != AscensionReaperSoulStrikeRanks.end() &&
        info->Effects[EFFECT_0].Effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE &&
        info->Effects[EFFECT_1].Effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG &&
        !info->Effects[EFFECT_2].Effect;
}

bool IsSoulStrikeHealingContract(SpellInfo const* leech, SpellInfo const* missing, SpellInfo const* heal)
{
    return leech && missing && heal &&
        leech->SpellFamilyName == REAPER_SPELL_FAMILY &&
        leech->SpellFamilyFlags == flag96(0, 0, 64) &&
        leech->Effects[EFFECT_0].IsAura(AuraType(354)) &&
        leech->Effects[EFFECT_0].BasePoints == 79 && leech->Effects[EFFECT_0].DieSides == 1 &&
        leech->Effects[EFFECT_0].TriggerSpell == SPELL_SOUL_STRIKE_HEAL &&
        missing->SpellFamilyName == REAPER_SPELL_FAMILY &&
        missing->SpellFamilyFlags == flag96(0, 0, 2097152) &&
        missing->Effects[EFFECT_0].Effect == SPELL_EFFECT_HEAL_PCT &&
        missing->Effects[EFFECT_0].BasePoints == 9 && missing->Effects[EFFECT_0].DieSides == 1 &&
        heal->SpellFamilyName == REAPER_SPELL_FAMILY &&
        !heal->SpellFamilyFlags && heal->DmgClass == SPELL_DAMAGE_CLASS_NONE &&
        heal->Effects[EFFECT_0].Effect == SPELL_EFFECT_HEAL &&
        heal->Effects[EFFECT_0].TargetA.GetTarget() == TARGET_UNIT_CASTER &&
        !heal->Effects[EFFECT_0].TargetB.GetTarget() &&
        !heal->Effects[EFFECT_0].BonusMultiplier && !sSpellMgr->GetSpellBonusData(heal->Id) &&
        !heal->Effects[EFFECT_1].Effect && !heal->Effects[EFFECT_2].Effect &&
        heal->HasAttribute(SPELL_ATTR2_CANT_CRIT) && heal->HasAttribute(SPELL_ATTR3_IGNORE_CASTER_MODIFIERS);
}

void HealFromSoulStrike(Player* player, uint32 damage, uint32 percentOfNormalHeal = SOUL_STRIKE_HEAL_PERCENT)
{
    SpellInfo const* leech = sSpellMgr->GetSpellInfo(SPELL_SOUL_STRIKE_LEECH_PERCENT);
    SpellInfo const* missing = sSpellMgr->GetSpellInfo(SPELL_SOUL_STRIKE_MISSING_HEALTH_PERCENT);
    SpellInfo const* heal = sSpellMgr->GetSpellInfo(SPELL_SOUL_STRIKE_HEAL);
    if (!IsSoulStrikeHealingContract(leech, missing, heal))
        return;

    uint32 leechPercent = uint32(std::max(0, leech->Effects[EFFECT_0].CalcValue(player)));
    uint32 missingPercent = uint32(std::max(0, missing->Effects[EFFECT_0].CalcValue(player)));
    uint32 const maxHealth = player->GetMaxHealthWithoutBonus();
    uint32 missingHealth = maxHealth - std::min(player->GetHealth(), maxHealth);
    uint64 amount = uint64(damage) * leechPercent / 100 + uint64(missingHealth) * missingPercent / 100;
    amount = std::min(amount * percentOfNormalHeal / 100, uint64(std::numeric_limits<int32>::max()));

    if (amount)
        player->CastCustomSpell(SPELL_SOUL_STRIKE_HEAL, SPELLVALUE_BASE_POINT0,
            int32(amount), player, TRIGGERED_FULL_MASK);
}

ObjectGuid DecimateMainTarget(Spell const* spell, Player const* player)
{
    if (Unit const* original = spell->GetOriginalTarget())
        return original->GetGUID();
    if (Unit const* selected = player->GetSelectedUnit())
        return selected->GetGUID();
    return player->GetVictim() ? player->GetVictim()->GetGUID() : ObjectGuid::Empty;
}

void ApplyEssenceBinder(Player* player, Unit* target)
{
    Aura const* talent = player->GetAura(SPELL_ESSENCE_BINDER);
    if (!talent)
        return;

    player->CastSpell(player, talent->GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
    if (target && target->IsAlive())
        player->CastSpell(target, talent->GetSpellInfo()->Effects[EFFECT_1].TriggerSpell, true);
}
}

void HandleAscensionReaperSoulStrikeHit(Spell* spell, Player* player,
    Unit* target, uint8 missInfo)
{
    if (!spell || !player || player != spell->GetCaster() || player->getClass() != CLASS_REAPER ||
        !player->IsAlive() || !target || target == player ||
        player->IsFriendlyTo(target) || missInfo != SPELL_MISS_NONE || !IsSoulStrike(spell->GetSpellInfo()))
        return;

    SendAscensionReaperScythesToSoulStrikeTarget(player, target);

    if (spell->TryMarkScriptEventHandled(SOUL_STRIKE_HEAL_EVENT))
        HealFromSoulStrike(player, spell->GetScriptHealthLeechDamage());
}

void HandleAscensionReaperDecimateHit(Spell* spell, Player* player, Unit* target, uint8 missInfo)
{
    if (spell->IsTriggered() || missInfo != SPELL_MISS_NONE || !target || target == player ||
        player->IsFriendlyTo(target))
        return;

    uint64 const targets = spell->GetScriptValue(DECIMATE_TARGETS);
    if (!targets || target->GetGUID() == DecimateMainTarget(spell, player))
    {
        spell->SetScriptValue(DECIMATE_MAIN_TARGET, target->GetGUID().GetRawValue());
        spell->SetScriptValue(DECIMATE_MAIN_DAMAGE, spell->GetScriptHealthLeechDamage());
    }
    spell->SetScriptValue(DECIMATE_TARGETS, targets + 1);
}

void FinishAscensionReaperDecimate(Spell const* spell, Player* player)
{
    uint32 const targets = uint32(spell->GetScriptValue(DECIMATE_TARGETS));
    if (!player->IsAlive() || !targets)
        return;

    HealFromSoulStrike(player, uint32(spell->GetScriptValue(DECIMATE_MAIN_DAMAGE)),
        SOUL_STRIKE_HEAL_PERCENT + DECIMATE_HEAL_PERCENT_PER_TARGET * targets);
    Unit* target = ObjectAccessor::GetUnit(*player, ObjectGuid(spell->GetScriptValue(DECIMATE_MAIN_TARGET)));
    SendAscensionReaperScythesToSoulStrikeTarget(player, target);
    ApplyEssenceBinder(player, target);
}
