/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionStormbringer.h"
#include "AscensionClientSpellPatches.h"
#include "DBCStores.h"
#include "SpellDefines.h"

namespace
{
enum StormbringerContractSpells : uint32
{
    SPELL_CLOUDSURFER = 806414,
    SPELL_FLOW_OF_WRATH = 801855,
    SPELL_AETHERMANCY_RANK_2 = 705691,
    SPELL_TOME_OF_LIGHTNING = 300606,
    SPELL_ELECTRIFIED_WATERS_TRIGGER = 573437,
    SPELL_DROWN_TARGET_AURA_STUB = 807136,
    SPELL_BAROMETRIC_PRESSURE = 803563,
    SPELL_BAROMETRIC_PRESSURE_RANK_2 = 803566,
    SPELL_CRUSHING_PRESSURE = 803564,
    SPELL_CRUSHING_PRESSURE_RANK_2 = 803567,
    SPELL_CRUSHING_PRESSURE_RANK_3 = 803569,
    SPELL_WINDRIDE = 804724,
    SPELL_THUNDERALE = 804762,
    SPELL_AEROBLAST = 801839,
    SPELL_ADD_5_STATIC = 804044,
    SPELL_EYE_OF_THE_STORM_ROOT = 807712,
    SPELL_AVIANAS_BLESSING = 705720,
    SPELL_ELECTRIC_ENERGY = 804278,
    SPELL_SHOCKING = 705683,
    SPELL_HIGH_VOLTAGE = 570192,
    SPELL_INVOKING_STORMS = 705667,
    SPELL_INVOKING_STORMS_RANK_2 = 707793,
    SPELL_MASTER_ELEMENTALIST = 705662,
    SPELL_TITANIC_THUNDERBOLT = 705653,
    SPELL_TITANIC_THUNDERBOLT_RANK_2 = 707794,
    SPELL_LIGHTNING_CAGE = 560030,
    SPELL_SHOCKING_AEGIS = 680316
};

constexpr uint32 THUNDERALE_DURATION_INDEX = 63;
constexpr int32 THUNDERALE_PERCENT_BASE_POINTS = 5;
constexpr uint32 THUNDERALE_TICK_MS = 1000;
constexpr uint32 SHOCK_FAMILY_MASK = 2048;
constexpr uint32 BRINE_FAMILY_MASK = 128;
constexpr uint32 DROWN_FAMILY_MASK = 0x08000000;

bool IsShockModifierSharedWithBrine(uint32 id)
{
    switch (id)
    {
        case SPELL_ELECTRIC_ENERGY:
        case SPELL_SHOCKING:
        case SPELL_HIGH_VOLTAGE:
        case SPELL_INVOKING_STORMS:
        case SPELL_INVOKING_STORMS_RANK_2:
        case SPELL_MASTER_ELEMENTALIST:
        case SPELL_TITANIC_THUNDERBOLT:
        case SPELL_TITANIC_THUNDERBOLT_RANK_2:
        case SPELL_LIGHTNING_CAGE:
            return true;
        default:
            return false;
    }
}

void ShareShockModifiersWithBrine(SpellInfo* info)
{
    for (SpellEffectInfo& effect : info->Effects)
        if ((effect.ApplyAuraName == SPELL_AURA_ADD_FLAT_MODIFIER ||
             effect.ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER) && (effect.SpellClassMask[0] & SHOCK_FAMILY_MASK))
            effect.SpellClassMask[1] |= BRINE_FAMILY_MASK;
}

bool IsCancellablePressureSpell(uint32 id)
{
    switch (id)
    {
        case SPELL_BAROMETRIC_PRESSURE:
        case SPELL_BAROMETRIC_PRESSURE_RANK_2:
        case SPELL_CRUSHING_PRESSURE:
        case SPELL_CRUSHING_PRESSURE_RANK_2:
        case SPELL_CRUSHING_PRESSURE_RANK_3:
        case AscensionStormbringer::SPELL_ATMOSPHERIC_PRESSURE:
            return true;
        default:
            return false;
    }
}
}

namespace AscensionStormbringer
{
void ApplyContracts(SpellInfo* info)
{
    if (info && info->Id == SPELL_THUNDERALE &&
        info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_MOD_REGEN &&
        info->Effects[EFFECT_1].ApplyAuraName == SPELL_AURA_MOD_POWER_REGEN)
    {
        info->DurationEntry = sSpellDurationStore.LookupEntry(THUNDERALE_DURATION_INDEX);
        info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_OBS_MOD_HEALTH;
        info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_OBS_MOD_POWER;
        info->Effects[EFFECT_1].MiscValue = POWER_MANA;
        for (uint8 i = EFFECT_0; i <= EFFECT_1; ++i)
        {
            info->Effects[i].BasePoints = THUNDERALE_PERCENT_BASE_POINTS;
            info->Effects[i].Amplitude = THUNDERALE_TICK_MS;
        }
    }
    if (!info || info->SpellFamilyName != 22)
        return;
    if (info->Id == SPELL_TOME_OF_LIGHTNING &&
        info->Effects[EFFECT_2].ApplyAuraName == SPELL_AURA_MECHANIC_DURATION_MOD &&
        info->Effects[EFFECT_2].MiscValue == MECHANIC_INTERRUPT)
        info->Effects[EFFECT_2].BasePoints = info->Effects[EFFECT_0].BasePoints;
    if (info->Id == SPELL_CLOUDSURFER && info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER &&
        info->Effects[EFFECT_0].MiscValue == SPELLMOD_DAMAGE &&
        info->Effects[EFFECT_0].SpellClassMask == flag96(0, BRINE_FAMILY_MASK, 0))
        info->Effects[EFFECT_0].SpellClassMask = flag96(SHOCK_FAMILY_MASK, BRINE_FAMILY_MASK, 0);
    if (info->Id == SPELL_FLOW_OF_WRATH && info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_ADD_FLAT_MODIFIER &&
        info->Effects[EFFECT_0].MiscValue == SPELLMOD_EFFECT2 &&
        info->Effects[EFFECT_0].SpellClassMask == flag96(0, 0, DROWN_FAMILY_MASK))
        info->Effects[EFFECT_0].SpellClassMask = flag96(0, DROWN_FAMILY_MASK, 0);
    if (info->Id == SPELL_AETHERMANCY_RANK_2 && info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER &&
        info->Effects[EFFECT_0].MiscValue == SPELLMOD_CRITICAL_CHANCE)
        info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_ADD_FLAT_MODIFIER;
    if (info->Id == SPELL_ELECTRIFIED_WATERS_TRIGGER && info->TargetAuraSpell == SPELL_DROWN_TARGET_AURA_STUB)
        info->TargetAuraSpell = 0;
    if (info->Id == SPELL_AEROBLAST)
        info->IgnoreSpellLevelPenalty = true;
    if (info->Id == SPELL_ADD_5_STATIC && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_DUMMY &&
        info->Effects[EFFECT_0].TargetA.GetTarget() == TARGET_UNIT_TARGET_ANY)
    {
        info->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
        info->_InitializeExplicitTargetMask();
    }
    if (info->Id == SPELL_WINDRIDE)
        info->AttributesEx2 |= SPELL_ATTR2_IGNORE_LINE_OF_SIGHT;
    if (info->Id == SPELL_EYE_OF_THE_STORM_ROOT)
        info->AttributesEx2 &= ~SPELL_ATTR2_ALLOW_DEAD_TARGET;
    if (info->Id == SPELL_AVIANAS_BLESSING &&
        info->Effects[EFFECT_1].ApplyAuraName == SPELL_AURA_MOD_TOTAL_THREAT)
    {
        info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_MOD_THREAT;
        info->Effects[EFFECT_1].MiscValue = SPELL_SCHOOL_MASK_ALL;
    }
    if (info->Id == SPELL_ATMOSPHERIC_PRESSURE && info->HasAttribute(SPELL_ATTR5_NO_CASTER_AURA_ICON))
    {
        info->Attributes &= ~SPELL_ATTR0_AURA_IS_DEBUFF;
        info->AttributesEx5 &= ~SPELL_ATTR5_NO_CASTER_AURA_ICON;
        info->AttributesEx5 |= SPELL_ATTR5_NO_TARGET_AURA_ICON;
        Ascension::ClientSpellPatches::Instance().Register(info->Id);
    }
    if (info->Id == SPELL_CONDUCTIVE && !info->HasAttribute(SPELL_ATTR1_NO_AURA_ICON))
    {
        info->Attributes |= SPELL_ATTR0_DO_NOT_LOG;
        info->AttributesEx |= SPELL_ATTR1_NO_AURA_ICON;
        Ascension::ClientSpellPatches::Instance().Register(info->Id);
    }
    if (info->Id == SPELL_CONDUCTIVE_DAMAGE && info->HasAttribute(SPELL_ATTR1_NO_AURA_ICON))
    {
        info->Attributes &= ~SPELL_ATTR0_DO_NOT_LOG;
        info->AttributesEx &= ~SPELL_ATTR1_NO_AURA_ICON;
        Ascension::ClientSpellPatches::Instance().Register(info->Id);
    }
    if (info->Id == SPELL_SHOCKING_AEGIS)
    {
        SpellEffectInfo& critTaken = info->Effects[EFFECT_1];
        if (critTaken.ApplyAuraName == SPELL_AURA_MOD_ATTACKER_SPELL_AND_WEAPON_CRIT_CHANCE &&
            critTaken.BasePoints >= 0)
            critTaken.BasePoints = -(critTaken.BasePoints + critTaken.DieSides) - 1;
    }
    if (IsShockModifierSharedWithBrine(info->Id))
        ShareShockModifiersWithBrine(info);
    if (IsCancellablePressureSpell(info->Id))
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (info->Effects[i].IsEffect() && !info->Effects[i].IsEffect(SPELL_EFFECT_APPLY_AREA_AURA_ENEMY))
                info->AttributesCu |= (SPELL_ATTR0_CU_POSITIVE_EFF0 << i);
}
}
