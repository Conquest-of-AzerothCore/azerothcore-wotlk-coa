/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionBattlegroundCombat.h"
#include "AscensionTemplar.h"
#include "AscensionTemplarData.h"
#include "DBCStores.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace
{
constexpr uint32 SPELL_RECENTLY_PARRIED_OR_DODGED = 681170;

constexpr std::array<uint32, 15> TEMPLAR_TOOLTIP_UNSCALED_BY_LEVEL_SPELLS = {
    801446, 501589, 501590, 501591, 501592, 501593, 573324,
    805421, 748505, 748506, 748507, 572739, 572740, 572741, 804150};

constexpr std::array<std::pair<uint32, uint8>, 2> TEMPLAR_TOOLTIP_UNSCALED_BY_LEVEL_EFFECTS = {{
    {803844, 0}, {807035, 1}}};

float StockEffectRealPointsPerLevelAmount(Unit const* caster, SpellInfo const* info, uint8 index)
{
    float perLevel = info->Effects[index].RealPointsPerLevel;
    if (perLevel == 0.0f)
        return 0.0f;
    int32 level = int32(caster->GetLevel());
    if (int32(info->MaxLevel) > 0 && level > int32(info->MaxLevel))
        level = int32(info->MaxLevel);
    else if (level < int32(info->BaseLevel))
        level = int32(info->BaseLevel);
    level -= int32(std::max(info->BaseLevel, info->SpellLevel));
    return float(level) * perLevel;
}

void CancelStockEffectRealPointsPerLevel(Unit const* caster, SpellInfo const* info, uint8 index, float& value)
{
    if (!caster || !info || !AscensionTemplar::CancelsStockPointsPerLevel(info->Id, index))
        return;
    value -= float(int32(StockEffectRealPointsPerLevelAmount(caster, info, index)));
}
}

namespace AscensionTemplar
{
bool CancelsStockPointsPerLevel(uint32 spellId, uint8 effIndex)
{
    return std::find(TEMPLAR_TOOLTIP_UNSCALED_BY_LEVEL_SPELLS.begin(), TEMPLAR_TOOLTIP_UNSCALED_BY_LEVEL_SPELLS.end(),
               spellId) != TEMPLAR_TOOLTIP_UNSCALED_BY_LEVEL_SPELLS.end() ||
           std::find(TEMPLAR_TOOLTIP_UNSCALED_BY_LEVEL_EFFECTS.begin(), TEMPLAR_TOOLTIP_UNSCALED_BY_LEVEL_EFFECTS.end(),
               std::make_pair(spellId, effIndex)) != TEMPLAR_TOOLTIP_UNSCALED_BY_LEVEL_EFFECTS.end();
}

void ApplyContracts(SpellInfo* info)
{
    if (!info || info->SpellFamilyName != 25)
        return;
    uint32 id = info->Id;
    auto dummy = [info](uint8 index) {
        info->Effects[index].ApplyAuraName = SPELL_AURA_DUMMY;
        info->Effects[index].TriggerSpell = 0;
    };
    auto routed = [info, dummy]() {
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (info->Effects[i].ApplyAuraName == 42 || info->Effects[i].ApplyAuraName == 354 ||
                info->Effects[i].ApplyAuraName == 231)
                dummy(i);
        info->ProcCharges = 0;
    };
    for (uint32 sid : TemplarEvents)
        if (id == sid)
            routed();
    for (uint32 sid : TemplarCastDrivers)
        if (id == sid)
        {
            routed();
            info->ProcFlags = 0;
        }
    for (uint32 sid : {704576, 706426, 804903, 804904, 804922, 804924, 805332})
        if (id == sid)
        {
            info->ProcFlags = 0;
            routed();
            if (id == 804924)
                info->Effects[1].Effect = 0;
        }
    if (id == 704576 || id == 706426)
        info->DurationEntry = sSpellDurationStore.LookupEntry(8);
    if (id == 804904)
    {
        info->Effects[0].SpellClassMask[2] &= ~128u;
        info->Effects[2].SpellClassMask[0] = 0;
    }
    if (id == 804904 || id == 804922 || id == 804924 || id == 805332)
        info->Effects[2].ApplyAuraName = SPELL_AURA_DUMMY;
    if (id == 807764)
        info->Effects[0].ApplyAuraName = SPELL_AURA_DUMMY;
    if (Family(info, 2, 128) && !(info->SpellFamilyFlags[1] & 128))
        info->SpellFamilyFlags[2] |= TEMPLAR_NON_UPHEAVAL_BREAKER_MASK_WORD2;
    if (Family(info, 0, 4194304) && info->Effects[1].ApplyAuraName == SPELL_AURA_MOD_DAMAGE_FROM_CASTER &&
        info->Effects[1].SpellClassMask == flag96(8, 75497472, 0))
        info->Effects[1].SpellClassMask[1] |= 2048;
    if (id == 707755)
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            dummy(i);
    if (id == 300513)
        info->Effects[2].ApplyAuraName = SPELL_AURA_PREVENTS_FLEEING;
    if (id == 705300)
        info->Effects[2].ApplyAuraName = SPELL_AURA_MOD_HEALING_DONE_PERCENT;
    if (id == 560834)
        info->Effects[0].MiscValue = SPELL_SCHOOL_MASK_ALL;
    if (id == 800424)
        info->MaxAffectedTargets = 0;
    if (id == 707111)
        info->Effects[0].Effect = info->Effects[1].Effect = 0;
    if (id == 803163)
        info->ProcFlags |= PROC_FLAG_DONE_SPELL_MELEE_DMG_CLASS;
    if (id == 92109 || id == 803149)
    {
        for (auto& effect : info->Effects)
            if (effect.ApplyAuraName != SPELL_AURA_PROC_TRIGGER_SPELL ||
                effect.TriggerSpell != SPELL_RECENTLY_PARRIED_OR_DODGED)
                effect.Effect = 0;
        auto& effect = info->Effects[0];
        effect.Effect = SPELL_EFFECT_APPLY_AURA;
        effect.ApplyAuraName = SPELL_AURA_SCHOOL_ABSORB;
        effect.MiscValue = SPELL_SCHOOL_MASK_ALL;
        effect.TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
        effect.TargetB = SpellImplicitTargetInfo();
        info->DurationEntry = sSpellDurationStore.LookupEntry(21);
        info->ProcFlags = 0;
    }
    if (id == 803237)
    {
        info->Effects[0].BasePoints = 0;
        info->Attributes |= SPELL_ATTR0_AURA_IS_DEBUFF;
    }
    if (id == 801482)
        dummy(1);
    if (id == 300524 && info->Effects[1].ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER &&
        info->Effects[1].TargetA.GetTarget() == TARGET_UNIT_NEARBY_ENEMY)
    {
        info->Effects[1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
        info->Effects[1].TargetB = SpellImplicitTargetInfo();
    }
    if ((id == 560650 || id == 561346) && info->Effects[0].ApplyAuraName == SPELL_AURA_MOD_CRIT_PCT &&
        info->Effects[0].MiscValue == SPELLMOD_CRITICAL_CHANCE)
    {
        info->Effects[0].ApplyAuraName = SPELL_AURA_MOD_SPELL_CRIT_CHANCE_SCHOOL;
        info->Effects[0].MiscValue = SPELL_SCHOOL_MASK_HOLY;
        info->Effects[0].SpellClassMask = flag96();
    }
    if (id == 520034 && info->Effects[0].ApplyAuraName == SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE &&
        info->Effects[0].MiscValue == AURA_STATE_HEALTH_ABOVE_75_PERCENT && !info->Effects[0].SpellClassMask)
    {
        info->Effects[0].SpellClassMask = flag96(0, 67108864, 0);
        info->Effects[0].MiscValueB = ASCENSION_CLASSMASK_AURASTATE_DAMAGE;
    }
    if (id == 705284 && info->Effects[0].ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER &&
        info->Effects[0].MiscValue == SPELLMOD_DAMAGE && !info->Effects[2].Effect)
    {
        info->Effects[0].SpellClassMask[0] |= 2;
        SpellEffectInfo& dot = info->Effects[2];
        dot.Effect = SPELL_EFFECT_APPLY_AURA;
        dot.ApplyAuraName = SPELL_AURA_ADD_PCT_MODIFIER;
        dot.BasePoints = info->Effects[0].BasePoints;
        dot.DieSides = info->Effects[0].DieSides;
        dot.MiscValue = SPELLMOD_DOT;
        dot.SpellClassMask = flag96(0, 2048, 0);
        dot.TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
        dot.TargetB = SpellImplicitTargetInfo();
    }
    if (id == 801481 && info->Effects[1].TriggerSpell == 801482)
    {
        info->ProcFlags = 0;
        info->ProcCharges = 0;
    }
    if (id == 712678 || id == 712437)
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (info->Effects[i].Effect)
                dummy(i);
    if (id == 712678)
        info->Effects[EFFECT_1].BasePoints = 4999;
    if (id == 520442)
        info->Effects[0].MiscValue = SPELLMOD_CRIT_DAMAGE_BONUS;
    if (id == 806522)
        info->Effects[1].SpellClassMask = flag96(0, 8388608, 0);
    if (id == 806523)
    {
        dummy(0);
        info->ProcFlags = 0;
        info->ProcCharges = 0;
    }
    if (Named(info, 804929))
    {
        info->AscensionFlatAfterWeaponPercent = true;
        for (auto& effect : info->Effects)
            if (effect.Effect == SPELL_EFFECT_TRIGGER_SPELL && effect.TriggerSpell == 801832)
                effect.Effect = 0;
    }
    if (id == 801832 || id == 807035 || Family(info, 0, 262144) || id == 807890)
        for (auto& effect : info->Effects)
            if (effect.Effect && effect.TargetA.GetTarget() == TARGET_UNIT_TARGET_ENEMY && !effect.ChainTarget)
                effect.ChainTarget = 1;
    if (id == 801202)
        dummy(0), dummy(1);
    if (id == 803843 || id == 807903 || id == 803219)
        dummy(0);
    if (id == 801461)
        dummy(1), dummy(2);
    if (id >= 803890 && id <= 803893)
        info->Effects[1].BasePoints = int32(id - 803890);
    if (id == 300515)
        info->Effects[1].BasePoints = 5;
    if (id == 520608)
        info->Effects[1].BasePoints = 49;
    if (id == 807004)
        dummy(0), dummy(1);
    if (id == 806353)
        info->Effects[1].Effect = 0;
    if (id == 805390)
        info->ProcFlags = 0;
    if (id == 563270)
        info->Effects[1].Effect = 0;
    if (id == 563269)
        info->Effects[1].Effect = 0;
    if (id == 500689)
        info->Effects[1].Effect = info->Effects[2].Effect = 0;
    if (id == 524617)
        dummy(0), dummy(2);
    if (id == 527269 || id == 520695 || id == 803160 || id == 573020)
    {
        info->Effects[0].TargetA =
            SpellImplicitTargetInfo(id == 803160 ? TARGET_UNIT_TARGET_ALLY : TARGET_UNIT_TARGET_ENEMY);
        info->Effects[0].TargetB = SpellImplicitTargetInfo();
    }
    if (id == 680398 || id == 524619)
    {
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ENEMY);
        info->Effects[0].TargetB = SpellImplicitTargetInfo();
    }
    if (id == 301340)
    {
        info->Effects[0].ApplyAuraName = SPELL_AURA_MOD_SPEED_ALWAYS;
        info->Effects[0].BasePoints = 19;
        info->Effects[0].MiscValue = 0;
        info->Effects[1].ApplyAuraName = SPELL_AURA_MECHANIC_IMMUNITY;
        info->Effects[1].MiscValue = MECHANIC_SNARE;
    }
    if (id == 527272)
    {
        dummy(0);
        info->AuraInterruptFlags &= ~AURA_INTERRUPT_FLAG_CAST;
    }
    if (id == 527270)
    {
        dummy(0);
        dummy(1);
        info->Effects[2].ApplyAuraName = SPELL_AURA_PERIODIC_DUMMY;
        info->Effects[2].Amplitude = 500;
        info->Effects[2].TriggerSpell = 0;
    }
    if (id == 527269)
        info->Effects[0].BasePoints = 64;
    if (id == 1397742)
        info->Effects[1].Effect = 0;
    if (id == 704409)
        info->Effects[0].Effect = 0;
    if (id == 524740 && info->Effects[1].TriggerSpell == 520842 &&
        info->Effects[0].TargetB.GetTarget() == TARGET_UNIT_DEST_AREA_ENEMY)
    {
        info->AscensionIgnoreAbsorbAndResistance = true;
        info->Effects[1].TargetA = info->Effects[0].TargetA;
        info->Effects[1].TargetB = info->Effects[0].TargetB;
        info->Effects[1].RadiusEntry = info->Effects[0].RadiusEntry;
        info->SpellFamilyFlags[1] |= 67108864;
    }
    if (id == 801450)
        info->AttributesEx3 |= SPELL_ATTR3_REQUIRES_OFF_HAND_WEAPON;
    for (uint32 sid : TemplarCopies)
        if (id == sid)
        {
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS | SPELL_ATTR4_SUPPRESS_WEAPON_PROCS;
            info->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
            info->AscensionInheritsPowerScaling = true;
            info->ProcFlags = 0;
        }
    if (id == 527269 || id == 520695 || id == 803160 || id == 573020 || id == 680398 || id == 524619 ||
        id == 92109 || id == 803149 || id == 524740 || id == 300524)
        info->_InitializeExplicitTargetMask();
}
}

namespace
{
using namespace AscensionTemplar;
thread_local SpellInfo const* DivineTrampleFrame = nullptr;
float Mitigation(Player* player, Unit* attacker, uint32 school)
{
    float factor = 1.0f;
    if ((school & SPELL_SCHOOL_MASK_NORMAL) && player->HasAura(801461))
    {
        bool versusPlayer = attacker && attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
        int32 reduction = Amount(801461, versusPlayer ? EFFECT_2 : EFFECT_1, player);
        factor *= std::max(0.0f, 1.0f + float(reduction) / 100.0f);
    }
    if ((school & SPELL_SCHOOL_MASK_MAGIC) && player->HasAura(801202) &&
        (player->HealthAbovePct(80) || player->HealthBelowPct(20)))
        factor *= .8f;
    return factor;
}
constexpr uint32 SPELL_TRANQUIL_STATE = 850010;
constexpr int32 TRANQUIL_STATE_PLAYER_DURATION = 8000;
constexpr std::array<uint32, 9> BLADE_OF_FAITH_RANKS = {803872, 803873, 803874, 803875, 803876,
                                                         803877, 803878, 803879, 803880};
constexpr std::array<uint32, 2> BLADE_OF_FAITH_UNREACHED_OATHS = {804904, 804924};
void AddBladeOfFaithUnreachedOathBonus(AuraEffect const* effect, Unit* caster, int32& amount)
{
    if (effect->GetEffIndex() != EFFECT_0 || effect->GetBase()->GetType() != UNIT_AURA_TYPE ||
        std::find(BLADE_OF_FAITH_RANKS.begin(), BLADE_OF_FAITH_RANKS.end(), effect->GetId()) ==
            BLADE_OF_FAITH_RANKS.end())
        return;
    Player* player = Owner(caster);
    if (!player)
        return;
    int64 bonusPct = 0;
    for (uint32 oath : BLADE_OF_FAITH_UNREACHED_OATHS)
        if (AuraEffect const* breaker = player->GetAuraEffect(oath, EFFECT_2))
            bonusPct += std::max(0, breaker->GetAmount());
    amount = int32(int64(amount) * (100 + bonusPct) / 100);
}
class templar_scaling : public UnitScript
{
  public:
    templar_scaling()
        : UnitScript("templar_scaling", true,
                     {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN,
                      UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK,
                      UNITHOOK_ON_PERIODIC_DAMAGE_RESULT, UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE,
                      UNITHOOK_ON_AFTER_AURA_EFFECT_CALCULATE_AMOUNT})
    {
    }
    void OnPeriodicDamageResult(Unit* target, Unit* attacker, uint32 damage, SpellInfo const* info) override
    {
        Player* player = Owner(attacker);
        if (!player || !target || !damage || !info || info->SpellFamilyName != 25 || !Ability(info) ||
            !player->IsValidAttackTarget(target))
            return;
        if (AuraEffect const* oath = player->GetAuraEffect(805332, EFFECT_0))
            if (oath->GetAmount() > 0 && player->IsWithinMeleeRange(target) && roll_chance_i(oath->GetAmount()))
                Zealotry(player, target);
    }
    void OnAfterAuraEffectCalculateAmount(AuraEffect const* effect, Unit* caster, int32& amount) override
    {
        if (effect && caster)
            AddBladeOfFaithUnreachedOathBonus(effect, caster, amount);
        if (effect && IsBreakerDamageAura(effect->GetId()))
            if (Unit* owner = effect->GetBase()->GetUnitOwner())
                if (Player* player = owner->ToPlayer())
                    if (player->GetAura(effect->GetId()) == effect->GetBase())
                        SyncBreakerDamageMods(player, effect, amount * int32(effect->GetBase()->GetStackAmount()));
    }
    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (unit && aura)
            GrantBladeOfFaithPeriodicCrit(unit, aura);
        if (unit && unit->IsPlayer() && aura && aura->GetId() == SPELL_TRANQUIL_STATE &&
            aura->GetMaxDuration() > TRANQUIL_STATE_PLAYER_DURATION)
        {
            aura->SetMaxDuration(TRANQUIL_STATE_PLAYER_DURATION);
            aura->SetDuration(TRANQUIL_STATE_PLAYER_DURATION);
        }
        if (unit && aura && IsBreakerDamageAura(aura->GetId()))
            if (Player* player = unit->ToPlayer())
                SyncBreakerDamageMods(player);
    }
    void OnAuraRemove(Unit* unit, AuraApplication* aurApp, AuraRemoveMode) override
    {
        if (!unit || !aurApp)
            return;
        Aura const* aura = aurApp->GetBase();
        if (!aura || !IsBreakerDamageAura(aura->GetId()))
            return;
        if (Player* player = unit->ToPlayer())
            SyncBreakerDamageMods(player);
    }
    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        if (info && info->Id == 704409 && index == 1 && caster)
            if (Player* owner = Owner(caster->GetCharmerOrOwner()); owner && owner->HasAura(803219))
                value = -15.0f;
        Player* player = Owner(caster);
        if (!player || !info)
            return;
        CancelStockEffectRealPointsPerLevel(caster, info, index, value);
        if (info->Id == 527269 && index == 0)
        {
            DivineTrampleFrame = info;
            value = float(Amount(527270, 2, player));
            DivineTrampleFrame = nullptr;
        }
        if (info->Id == 803160 && index == 0)
            value = float(Amount(player->HasAura(803844) ? 803844 : 803159, 0, player));
        uint32 const mendingStacks = (info->Id == 806352 && index == 0) ? State(player).mendingWardStacks : 0;
        if (mendingStacks)
            value = float(Amount(806353, EFFECT_0, player));
        for (auto const& row : TemplarCoefficients)
            if (row.spell == info->Id && row.effect == index)
            {
                bool const trample = DivineTrampleFrame && info->Id == 527270 && index == EFFECT_2;
                AscensionBattlegroundCombat::StatTermReader const terms(player, trample ? DivineTrampleFrame : info,
                                                                        trample ? uint8(EFFECT_0) : index);
                float power = float(row.heal ? terms.HealingPower(SpellSchoolMask(row.school))
                                             : terms.SpellPower(SpellSchoolMask(row.school)));
                value += row.ap * terms.AttackPower(BASE_ATTACK) + row.sp * std::max(0.0f, power) +
                         row.stamina * terms.Stat(STAT_STAMINA) + row.agility * terms.Stat(STAT_AGILITY);
                value = std::clamp(value, 0.0f, float(INT32_MAX / 2));
            }
        if (info->Id == 806352 && index == 0)
        {
            value += .25f * player->GetUInt32Value(PLAYER_FIELD_COMBAT_RATING_1 + CR_PARRY);
            if (mendingStacks)
                value = std::clamp(value * float(mendingStacks), 0.0f, float(INT32_MAX / 2));
        }
    }
    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& damage, SpellInfo const* info) override
    {
        if (Player* player = Owner(target))
            if (info && !info->HasAttribute(SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS))
                damage = int32(damage * Mitigation(player, attacker, info->SchoolMask));
        if (Player* striker = Owner(attacker))
            if (info && Named(info, 806521) && info->HasEffect(SPELL_EFFECT_HEALTH_LEECH) &&
                striker->HasAura(300520) && target->HealthBelowPct(20))
                damage = int32(damage * (1.0f + float(Amount(300520, EFFECT_0, striker)) / 100.0f));
    }
    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& damage) override
    {
        if (Player* player = Owner(target))
            damage = uint32(damage * Mitigation(player, attacker, SPELL_SCHOOL_MASK_NORMAL));
    }
    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32& damage, SpellInfo const* info) override
    {
        Player* player = Owner(target);
        if (!player || !info || info->HasAttribute(SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS))
            return;
        damage = uint32(damage * Mitigation(player, attacker, info->SchoolMask));
        if (AuraEffect const* ward = player->GetAuraEffect(301283, EFFECT_1))
            if ((ward->GetMiscValue() & info->SchoolMask) &&
                (info->HasAura(SPELL_AURA_PERIODIC_DAMAGE) || info->HasAura(SPELL_AURA_PERIODIC_DAMAGE_PERCENT) ||
                 info->HasAura(SPELL_AURA_PERIODIC_LEECH)))
                damage = uint32(damage * std::max(0.0f, 1.0f + float(ward->GetAmount()) / 100.0f));
    }
};
}
namespace AscensionTemplar
{
void GrantBladeOfFaithPeriodicCrit(Unit* target, Aura* aura)
{
    if (std::find(BLADE_OF_FAITH_RANKS.begin(), BLADE_OF_FAITH_RANKS.end(), aura->GetId()) ==
        BLADE_OF_FAITH_RANKS.end())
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
void AddSC_AscensionTemplarContracts()
{
    new templar_scaling();
}
