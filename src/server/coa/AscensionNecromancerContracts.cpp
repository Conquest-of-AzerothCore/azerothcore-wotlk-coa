/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattlegroundCombat.h"
#include "AscensionNecromancer.h"
#include "AscensionNecromancerData.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "DBCStores.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include <algorithm>
#include <array>

namespace AscensionNecromancer
{
namespace
{
enum RangeIndex : uint32
{
    SPELL_RANGE_THIRTY_YARDS = 4,
    SPELL_RANGE_VISION = 6
};
constexpr uint32 STANCE_GLOBAL_COOLDOWN_MS = 1500;
constexpr std::array<uint32, 8> FLESH_TO_WORMS_RANKS = {500338, 501855, 501856, 501857,
                                                       501858, 501859, 501860, 501861};
void GrantFleshToWormsPeriodicCrit(Unit* target, Aura* aura)
{
    if (std::find(FLESH_TO_WORMS_RANKS.begin(), FLESH_TO_WORMS_RANKS.end(), aura->GetId()) ==
        FLESH_TO_WORMS_RANKS.end())
        return;
    Unit* caster = aura->GetCaster();
    AuraEffect* effect = aura->GetEffect(EFFECT_0);
    if (!caster || !effect || effect->GetAuraType() != SPELL_AURA_PERIODIC_DAMAGE)
        return;
    SpellInfo const* info = aura->GetSpellInfo();
    float chance = caster->SpellDoneCritChance(nullptr, info, info->GetSchoolMask(), BASE_ATTACK, true);
    if (chance > 0.0f)
        chance = target->SpellTakenCritChance(caster, info, info->GetSchoolMask(), chance, BASE_ATTACK, true);
    effect->SetCritChance(std::max(0.0f, chance));
}
}

void ApplyContracts(SpellInfo* info)
{
    if (!info)
        return;
    for (auto const& coefficient : NecromancerCoefficients)
        if (coefficient.id == info->Id)
            info->Effects[coefficient.effect].BonusMultiplier = 0.0f;
    if (info->Id == 504845)
        info->ProcFlags |= PROC_FLAG_TAKEN_SPELL_MAGIC_DMG_CLASS_NEG;
    if (info->Id == 570042)
    {
        info->Effects[EFFECT_2].Effect = SPELL_EFFECT_WEAPON_PERCENT_DAMAGE;
        info->Effects[EFFECT_2].BasePoints = 199;
    }
    if (info->Id == 570216)
        info->AttributesCu |= SPELL_ATTR0_CU_SINGLE_AURA_STACK;
    if (info->Id == 803767)
    {
        info->Effects[0].Effect = SPELL_EFFECT_DUMMY;
        for (uint8 i = 1; i < MAX_SPELL_EFFECTS; ++i)
            info->Effects[i].Effect = 0;
    }
    if (info->SpellFamilyName != 29)
        return;
    uint32 id = info->Id;
    if (id == 801739 && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_INTERRUPT_CAST)
    {
        info->Attributes &= ~SPELL_ATTR0_NO_IMMUNITIES;
        if (info->Mechanic == MECHANIC_NONE)
            info->Mechanic = MECHANIC_INTERRUPT;
        if (info->Effects[EFFECT_0].Mechanic == MECHANIC_NONE)
            info->Effects[EFFECT_0].Mechanic = MECHANIC_INTERRUPT;
    }
    auto dummy = [info](uint8 index)
    {
        info->Effects[index].ApplyAuraName = SPELL_AURA_DUMMY;
        info->Effects[index].TriggerSpell = 0;
    };
    auto periodic = [info](uint8 index, uint32 interval)
    {
        info->Effects[index].Effect = SPELL_EFFECT_APPLY_AURA;
        info->Effects[index].ApplyAuraName = SPELL_AURA_PERIODIC_DUMMY;
        info->Effects[index].Amplitude = interval;
        info->Effects[index].TriggerSpell = 0;
    };
    auto nativeSummonProc = [id](SpellEffectInfo const& effect)
    {
        return effect.Effect == SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS &&
               ((id == 503740 && effect.TriggerSpell == 707014) ||
                (id == 531128 && effect.TriggerSpell == 531131));
    };
    for (SpellEffectInfo& effect : info->Effects)
        if ((effect.ApplyAuraName == 42 || effect.ApplyAuraName == 354) && !nativeSummonProc(effect))
        {
            effect.ApplyAuraName = SPELL_AURA_DUMMY;
            effect.TriggerSpell = 0;
        }
    for (auto const& row : NecromancerSummons)
        if (row.spell == id)
            info->Effects[row.effect].MiscValueB = 64;
    if (OccupancyCreature(id))
        for (auto& effect : info->Effects)
        {
            if (effect.Effect == SPELL_EFFECT_APPLY_AREA_AURA_OWNER)
            {
                effect.ApplyAuraName = SPELL_AURA_DUMMY;
                effect.SpellClassMask = flag96();
            }
            else
                effect.Effect = 0;
        }
    if (id == 805011 || id == 525004 || id == 805015)
    {
        info->DurationEntry = sSpellDurationStore.LookupEntry(21);
        for (auto& effect : info->Effects)
            effect.Effect = 0;
        info->Effects[0].Effect = SPELL_EFFECT_APPLY_AURA;
        info->Effects[0].ApplyAuraName = SPELL_AURA_DUMMY;
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
        info->Effects[0].TargetB = SpellImplicitTargetInfo();
        info->Effects[0].BasePoints = 0;
        info->Effects[0].Amplitude = 0;
        info->StackAmount = id == 805015 ? 0 : 2;
        info->ProcFlags =
            id == 525004 ? 0
                         : PROC_FLAG_DONE_MELEE_AUTO_ATTACK | PROC_FLAG_TAKEN_MELEE_AUTO_ATTACK |
                               PROC_FLAG_DONE_SPELL_MELEE_DMG_CLASS | PROC_FLAG_TAKEN_SPELL_MELEE_DMG_CLASS |
                               PROC_FLAG_DONE_RANGED_AUTO_ATTACK | PROC_FLAG_TAKEN_RANGED_AUTO_ATTACK |
                               PROC_FLAG_DONE_SPELL_RANGED_DMG_CLASS | PROC_FLAG_TAKEN_SPELL_RANGED_DMG_CLASS |
                               PROC_FLAG_DONE_SPELL_MAGIC_DMG_CLASS_NEG | PROC_FLAG_TAKEN_SPELL_MAGIC_DMG_CLASS_NEG |
                               PROC_FLAG_DONE_PERIODIC | PROC_FLAG_TAKEN_PERIODIC;
        if (id == 805015)
        {
            info->Effects[1].Effect = SPELL_EFFECT_APPLY_AURA;
            info->Effects[1].ApplyAuraName = SPELL_AURA_MOD_DAMAGE_DONE;
            info->Effects[1].MiscValue = SPELL_SCHOOL_MASK_MAGIC;
            info->Effects[1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
            info->Effects[1].TargetB = SpellImplicitTargetInfo();
            info->Effects[1].BasePoints = 0;
        }
    }
    for (uint32 legacy : {805013, 805014, 805018, 805268, 805269, 805270, 805271, 805602, 805608, 500494, 500524})
        if (id == legacy)
            for (auto& effect : info->Effects)
                effect.Effect = 0;
    if (id == 804360)
        dummy(0);
    for (uint32 harvestPlague : {500968, 501890, 501891, 501892, 583255, 583256})
        if (id == harvestPlague)
        {
            info->Effects[0].ApplyAuraName = SPELL_AURA_PERIODIC_DAMAGE;
            if (!info->Effects[0].TargetA.GetTarget())
                info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
        }
    if (id == 573223)
    {
        dummy(0);
        info->Effects[0].BasePoints = 19;
    }
    if (id == 706949)
        dummy(0);
    if (id == 704706)
        info->Effects[0].ApplyAuraName = SPELL_AURA_MOD_ATTACK_POWER;
    if (id == 561318)
        info->Effects[0].ValueMultiplier = 1.0f;
    if (id == 807098)
    {
        info->Effects[0].Effect = SPELL_EFFECT_DUMMY;
        info->Effects[1].Effect = info->Effects[2].Effect = 0;
    }
    if (id == 570132)
        for (auto& effect : info->Effects)
            effect.Effect = 0;
    if (id == 570132)
    {
        info->Effects[0].Effect = SPELL_EFFECT_DUMMY;
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
    }
    if (id == 560595)
        for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
            dummy(index);
    if (id == 302888 || id == 302920)
        dummy(1);
    if (id == 300945)
        info->Effects[0].Effect = SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS;
    if (id == 300748 || id == 301326)
        info->Effects[1].BasePoints = info->Effects[0].BasePoints;
    if (id == 504439)
        info->Effects[1].Effect = info->Effects[2].Effect = 0;
    if (id == 300960)
        info->Effects[1].Effect = 0;
    if (id == 503738 || id == 570136)
        dummy(1);
    if (id == 531130)
        info->SpellFamilyFlags[0] |= 8;
    if (id == 300236)
        info->Effects[0].SpellClassMask[1] = 268435456;
    if (id == 302923 || id == 300234 || id == 301325 || id == 704163)
        dummy(0);
    if (id == 707627)
    {
        info->Effects[0].MiscValue = ASCENSION_STATE_MASKED_CRIT_DAMAGE;
        info->Effects[0].SpellClassMask = flag96(0, 0, 134217728);
        dummy(1);
    }
    if (id == 300958 || id == 300960 || id == 560852 || id == 704669)
    {
        uint8 index = id == 300958 ? 1 : 0;
        info->Effects[index].MiscValue = id == 560852   ? ASCENSION_STATE_MASKED_GUARANTEED_CRIT
                                         : id == 704669 ? ASCENSION_STATE_GLOBAL_CRIT_DAMAGE
                                                        : ASCENSION_STATE_MASKED_CRIT;
        if (id == 300958)
            info->Effects[index].SpellClassMask = flag96(0, 64, 64);
    }
    if (id == 806149 || id == 807925)
        dummy(0);
    if (id == 500982 || id == 500983 || id == 500985)
        info->DurationEntry = sSpellDurationStore.LookupEntry(21);
    if (id == 500982 || id == 500983 || id == 500985 || id == 504692 || id == 504902)
        info->StartRecoveryTime = STANCE_GLOBAL_COOLDOWN_MS;
    if (id == 500983)
    {
        dummy(0);
        info->Effects[0].Effect = SPELL_EFFECT_APPLY_AURA;
    }
    if (id == 500982)
        info->Effects[2].MiscValue = ASCENSION_CREATURE_GLOBAL_CRIT;
    if (id == 500985)
    {
        info->Effects[1].ApplyAuraName = SPELL_AURA_MOD_THREAT;
        info->Effects[1].MiscValue = SPELL_SCHOOL_MASK_ALL;
    }
    if (id == 500991)
        info->RangeEntry = sSpellRangeStore.LookupEntry(SPELL_RANGE_THIRTY_YARDS);
    if (id == 803779)
        info->RangeEntry = sSpellRangeStore.LookupEntry(SPELL_RANGE_VISION);
    if (id == 504868 || id == 504907)
        info->AttributesEx3 |= SPELL_ATTR3_ALWAYS_HIT;
    if (id == 300580)
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (info->Effects[i].IsEffect())
                dummy(i);
    if (id == 572638 || id == 706472)
    {
        info->Effects[0].ApplyAuraName = SPELL_AURA_MOD_DAMAGE_DONE;
        info->Effects[0].MiscValue = SPELL_SCHOOL_MASK_MAGIC;
    }
    if (id == 681529)
        info->Effects[2].Effect = SPELL_EFFECT_APPLY_AURA;
    if (id == 500981)
        info->Effects[2].Effect = 0;
    if (id == 804371)
    {
        info->Effects[0].MiscValue = 444914;
        info->Effects[1].ApplyAuraName = SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE;
        info->Attributes |= SPELL_ATTR0_NO_IMMUNITIES;
    }
    if (id == 505224)
    {
        info->Effects[0].ApplyAuraName = SPELL_AURA_SCHOOL_ABSORB;
        info->Effects[0].MiscValue = SPELL_SCHOOL_MASK_MAGIC;
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ALLY);
        info->Effects[0].TargetB = SpellImplicitTargetInfo(0);
        info->DurationEntry = sSpellDurationStore.LookupEntry(9);
    }
    if (id == 705746)
        info->Effects[0].ApplyAuraName = SPELL_AURA_SCHOOL_HEAL_ABSORB;
    if (id == 707194)
        info->AscensionInheritsResolvedAmount = true;
    if (id == 808017)
    {
        info->Effects[2].ApplyAuraName = SPELL_AURA_SPELL_MAGNET;
        info->ProcFlags = info->ProcCharges = 0;
    }
    if (id == 803773)
        info->CategoryRecoveryTime = 60000;
    if (id == 805027 || (id >= 807938 && id <= 807941))
    {
        info->CategoryEntry = nullptr;
        info->CategoryRecoveryTime = 0;
    }
    if (id == 807796)
        periodic(1, 5000);
    if (id == 808016)
        info->SchoolMask = SPELL_SCHOOL_MASK_FROST | SPELL_SCHOOL_MASK_SHADOW;
    if (id == 680928)
    {
        info->Effects[1].Effect = SPELL_EFFECT_APPLY_AURA;
        info->Effects[1].ApplyAuraName = SPELL_AURA_MOD_STUN;
    }
    if (id == 801728)
        dummy(1);
    if (id == 800979)
        info->Effects[1].SpellClassMask = flag96(0, 64, 0);
    if (id == 572777)
    {
        info->Effects[0].Effect = 0;
        info->Effects[1].SpellClassMask = flag96(0, 0, 16777216);
        info->Effects[2].Effect = 0;
    }
    if (id == 801747)
        dummy(0);
    if (id == 704355 || (id >= 707399 && id <= 707402))
        info->TargetAuraState = 0;
    for (uint32 charge : {800979, 572777, 707176, 807856, 801747})
        if (id == charge)
            info->ProcCharges = info->ProcFlags = 0;
    if (id == 706504)
    {
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
        info->Effects[0].TargetB = SpellImplicitTargetInfo();
    }
    if (id == 561138)
        periodic(0, 3000);
    if (id == 704676)
        periodic(0, 5000);
    if (id == 301207)
    {
        info->Effects[0].ApplyAuraName = SPELL_AURA_MOD_RESISTANCE_PCT;
        info->Effects[0].MiscValue = SPELL_SCHOOL_MASK_ALL;
        periodic(1, 5000);
    }
    if (id == 525600 || id == 525389)
        for (uint8 index = 0; index < MAX_SPELL_EFFECTS; ++index)
            if (info->Effects[index].ApplyAuraName)
                dummy(index);
    if (id == 803773)
    {
        info->Effects[0].Effect = SPELL_EFFECT_DUMMY;
        for (uint8 i = 1; i < MAX_SPELL_EFFECTS; ++i)
            info->Effects[i].Effect = 0;
    }
    if (id == 704860)
    {
        info->Effects[0].Effect = SPELL_EFFECT_APPLY_AURA;
        info->Effects[0].ApplyAuraName = SPELL_AURA_MOD_ROOT;
        info->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_TAKE_DAMAGE;
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
        info->Effects[0].TargetB = SpellImplicitTargetInfo();
    }
    if (id == 800043)
        info->Effects[1].Effect = info->Effects[2].Effect = 0;
    if (id == 500933)
        info->Effects[1].Effect = 0;
    if (id == 500729)
        info->Effects[0].Effect = 0;
    if (id == 803782)
        info->DurationEntry = sSpellDurationStore.LookupEntry(1);
    if (id == 801938)
        info->Effects[1].Effect = 0;
    if (id == 707133)
    {
        dummy(0);
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
        info->Effects[1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);
        info->DurationEntry = sSpellDurationStore.LookupEntry(18);
    }
    if (Family(info, 0, 16) && id >= 562210 && id <= 562213)
    {
        dummy(0);
        periodic(1, 1000);
        info->Effects[1].Effect = SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS;
        for (SpellEffIndex index : {EFFECT_0, EFFECT_1})
        {
            info->Effects[index].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
            info->Effects[index].TargetB = SpellImplicitTargetInfo();
        }
    }
    if (id == 500267)
    {
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
        info->Effects[0].TargetB = SpellImplicitTargetInfo();
    }
    if (id == 500267)
        info->Effects[1].Effect = 0;
    if (id == 707002)
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_TARGET_ENEMY);
    if (id == 500307)
        info->Effects[0].Effect = 0;
    if (id == 500365)
    {
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
        info->AttributesEx5 |= SPELL_ATTR5_ALWAYS_AOE_LINE_OF_SIGHT;
    }
    if (id == 500443)
    {
        info->TargetAuraSpell = 0;
        info->Effects[2].Effect = 0;
    }
    if ((id >= 533236 && id <= 533239) || Family(info, 2, 67108864) || id == 802121)
    {
        info->Effects[0].Effect = SPELL_EFFECT_DUMMY;
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
        info->Effects[0].TargetB = SpellImplicitTargetInfo();
        info->Effects[1].Effect = info->Effects[2].Effect = 0;
    }
    if (id == 805031)
    {
        info->Effects[0].Effect = 0;
        info->Effects[1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ALLY);
        info->Effects[1].TargetB = SpellImplicitTargetInfo();
        info->TargetAuraSpell = 0;
    }
    if (id == 801530)
    {
        info->AttributesEx &= ~SPELL_ATTR1_EXCLUDE_CASTER;
        info->AttributesCu &= ~(SPELL_ATTR0_CU_NEGATIVE_EFF0 | SPELL_ATTR0_CU_NEGATIVE_EFF1);
        info->Effects[0].ApplyAuraName = SPELL_AURA_DUMMY;
        info->Effects[1].Effect = SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS;
        for (auto& effect : info->Effects)
        {
            effect.TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
            effect.TargetB = SpellImplicitTargetInfo();
        }
    }
    if (id == 801545)
        info->TargetAuraSpell = 0;
    if (id == 803530)
        info->DurationEntry = sSpellDurationStore.LookupEntry(27);
    if (id == 531132)
        info->AttributesEx4 |= SPELL_ATTR4_NO_CAST_LOG;
    if (id == 801514)
    {
        info->Effects[2].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_MASTER);
        info->Effects[2].TargetB = SpellImplicitTargetInfo();
    }
    if (id == 707010)
        info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
    if (id == 707575)
        for (auto& effect : info->Effects)
            effect.BonusMultiplier = 0.0f;
    if (id == 570050)
        info->Effects[0].RealPointsPerLevel = 0.0f;
    if (id == 712434)
        info->Effects[1].Effect = 0;
    if (id == 300240)
        info->Effects[2].Effect = 0;
    for (uint32 child : {573242, 801241, 561318, 561095, 570050, 505225, 681463})
        if (id == child)
        {
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            for (auto& effect : info->Effects)
                effect.BonusMultiplier = 0.0f;
            info->Effects[0].TargetA = SpellImplicitTargetInfo(
                info->Effects[0].Effect == SPELL_EFFECT_HEAL ? TARGET_UNIT_TARGET_ALLY : TARGET_UNIT_TARGET_ENEMY);
            info->Effects[0].TargetB = SpellImplicitTargetInfo();
        }
}
}

namespace
{
using namespace AscensionNecromancer;
float Factor(Player* player, Unit* target, SpellInfo const* info, bool periodic, bool own)
{
    if (!info || !target)
        return 1.0f;
    float factor = 1.0f;
    if ((info->SchoolMask & SPELL_SCHOOL_MASK_SHADOW) && target->HealthBelowPct(35))
        if (uint32 damnation = player->HasAura(807925) ? 807925 : player->HasAura(806149) ? 806149 : 0)
        {
            float const increase = Amount(damnation, 1) / 100.0f;
            factor *= (1.0f + 2.0f * increase) / (1.0f + increase);
        }
    if (player->HasAura(704163) && target->HealthBelowPct(20) &&
        (Disease(info) || info->Id == 800343 || info->Id == 500237 || info->Id == 500267))
        factor *= 2.25f;
    if (Lichfrost(info) && Diseases(player, target) && player->HasAura(707627))
        factor *= 1.3f;
    if (info->Id == 707598)
        factor *= 1.0f + Diseases(player, target) * 0.5f;
    if (info->Id == 802132)
        factor *= 1.0f + Diseases(player, target) * Amount(704291) / 100.0f;
    if (info->Id == 800343 && player->HasAura(570136))
        factor *= 1.0f + Diseases(player, target) * 0.04f;
    if (info->Id == 800343 && player->HasAura(704723))
        factor *= 1.0f + player->GetAuraCount(707133) * 0.1f;
    if (info->Id == 707592)
    {
        float const frostCrit = player->GetFloatValue(PLAYER_SPELL_CRIT_PERCENTAGE1 + SPELL_SCHOOL_FROST);
        factor *= 1.0f + std::max(0.0f, frostCrit) / 100.0f;
    }
    if (periodic && Named(info, 500968))
        factor *= 2.0f - target->GetHealthPct() / 100.0f;
    if (info->Id == 533240 && player->HasAura(503738))
        factor *= 1.25f;
    if (info->Id == 803779 && player->HasAura(561164))
        factor *= 1.0f + Count(player, {50065, 51065, 50078}) * 0.08f;
    if (own && (info->SchoolMask & (SPELL_SCHOOL_MASK_FROST | SPELL_SCHOOL_MASK_SHADOW)) &&
        (target->GetCreatureType() == CREATURE_TYPE_HUMANOID || target->GetCreatureType() == CREATURE_TYPE_UNDEAD))
        factor *= player->HasAura(301325) ? 1.08f : player->HasAura(300234) ? 1.04f : 1.0f;
    if (info->SchoolMask & SPELL_SCHOOL_MASK_FROST)
        if (Aura const* freeze = target->GetAura(801728, player->GetGUID()); freeze && player->HasAura(560848))
            factor *= 1.0f + 0.05f * std::min<uint32>(3, freeze->GetStackAmount());
    return factor;
}
class necromancer_scaling : public UnitScript
{
  public:
    necromancer_scaling()
        : UnitScript("necromancer_scaling", true,
                     {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN,
                      UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK, UNITHOOK_ON_BEFORE_ROLL_MELEE_OUTCOME_AGAINST,
                      UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_ON_AURA_APPLY})
    {
    }
    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (unit && aura)
            GrantFleshToWormsPeriodicCrit(unit, aura);
    }
    float Mark(Unit* target, Unit* attacker)
    {
        Player* player = Owner(attacker);
        if (!player || !IsMinion(player, attacker) || (attacker->GetEntry() != 50065 && attacker->GetEntry() != 51065))
            return 1.0f;
        if (Aura const* mark = target->GetAura(706949, player->GetGUID()))
            return 1.0f + mark->GetStackAmount() * Amount(706949) / 100.0f;
        return 1.0f;
    }
    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& damage) override
    {
        damage = uint32(damage * Mark(target, attacker));
    }
    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        Player* player = Owner(caster);
        if (!player)
            return;
        for (auto const& row : NecromancerCoefficients)
            if (info->Id == row.id && index == row.effect)
            {
                AscensionBattlegroundCombat::StatTermReader const terms(player, info, index);
                float sp = 0.0f;
                if (info->Id == 504022 && caster != player)
                    sp = float(caster->GetTotalAuraModifierByMiscMask(SPELL_AURA_MOD_DAMAGE_DONE,
                                                                      SpellSchoolMask(row.school)) +
                               caster->GetTotalAuraModifierByMiscMask(SPELL_AURA_ASCENSION_MOD_SPELL_POWER_FLAT,
                                                                      SpellSchoolMask(row.school)));
                else
                    sp = float(row.healing ? terms.HealingPower(SpellSchoolMask(row.school))
                                           : terms.SpellPower(SpellSchoolMask(row.school)));
                float coefficient = row.sp * 100.0f;
                player->ApplySpellMod(info->Id, SPELLMOD_BONUS_MULTIPLIER, coefficient);
                value += std::max(0.0f, sp) * coefficient / 100.0f + terms.Stat(STAT_INTELLECT) * row.intellect +
                         terms.AttackPower(BASE_ATTACK) * row.ap;
            }
        if (info->Id == 504022 && index == EFFECT_0)
            if (Creature const* minion = caster->ToCreature();
                minion && minion->GetEntry() == 50068 && minion->AI()->GetData(DataExpellingPlague))
                value += Amount(505223, EFFECT_1, player);
    }
    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& damage, SpellInfo const* info) override
    {
        if (Player* player = Owner(attacker))
            if (info && info->SpellFamilyName == 29 && !info->HasAttribute(SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS))
                damage = int32(damage * Factor(player, target, info, false, attacker == player) * Mark(target, attacker));
    }
    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32& damage, SpellInfo const* info) override
    {
        if (Player* player = Owner(attacker))
            if (info && info->SpellFamilyName == 29 && !info->HasAttribute(SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS))
                damage = uint32(damage * Factor(player, target, info, true, attacker == player));
    }
    void OnBeforeRollMeleeOutcomeAgainst(Unit const* attacker, Unit const*, WeaponAttackType,
                                         int32&, int32&, int32&,
                                         int32&, int32& crit, int32&, int32& dodge, int32& parry,
                                         int32&) override
    {
        Player* player = Owner(attacker);
        if (!player || !IsMinion(player, attacker))
            return;
        crit += int32(std::max(0.0f, player->GetFloatValue(PLAYER_CRIT_PERCENTAGE) - 5.0f) * 100);
        if (player->HasAura(561138))
            crit = 10000;
        int32 expertise = int32(std::max(0.0f, player->m_modMeleeHitChance) * 100);
        dodge = std::max(0, dodge - expertise);
        parry = std::max(0, parry - expertise);
    }
};
}
void AddAscensionNecromancerContractScripts()
{
    new necromancer_scaling();
}
