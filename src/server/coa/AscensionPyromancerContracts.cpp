/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionBattlegroundCombat.h"
#include "AscensionPyromancer.h"
#include "AscensionPyromancerData.h"
#include "DBCStores.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include <algorithm>
namespace AscensionPyromancer
{
void ApplyContracts(SpellInfo* info)
{
    if (!info)
        return;
    if ((info->Id == 680369 || info->Id == 280586) && info->Effects[EFFECT_1].IsAura(SPELL_AURA_MOD_ROOT))
        info->AttributesCu &= ~SPELL_ATTR0_CU_NEGATIVE;
    if (info->Id == DeathFromAboveSoar)
        info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
    if (info->Id == 900755)
    {
        info->DurationEntry = sSpellDurationStore.LookupEntry(21);
        return;
    }
    if (info->SpellFamilyName != 30)
        return;
    uint32 id = info->Id;
    auto dummy = [info](uint8 slot)
    {
        info->Effects[slot].ApplyAuraName = SPELL_AURA_DUMMY;
        info->Effects[slot].TriggerSpell = 0;
    };
    auto mod = [info](uint8 slot, AuraType type, int32 value, uint32 operation, flag96 mask)
    {
        auto& e = info->Effects[slot];
        e.Effect = SPELL_EFFECT_APPLY_AURA;
        e.ApplyAuraName = type;
        e.BasePoints = value - 1;
        e.DieSides = 1;
        e.MiscValue = operation;
        e.SpellClassMask = mask;
        e.TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
        e.TargetB = SpellImplicitTargetInfo();
        e.TriggerSpell = 0;
    };
    for (auto const& list : {std::pair(PyromancerEvents, std::size(PyromancerEvents)),
                             std::pair(PyromancerDrivers, std::size(PyromancerDrivers))})
        for (size_t n = 0; n < list.second; ++n)
            if (list.first[n] == id)
            {
                for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                    if (info->Effects[i].ApplyAuraName == SPELL_AURA_PROC_TRIGGER_SPELL ||
                        info->Effects[i].ApplyAuraName == SPELL_AURA_PROC_TRIGGER_DAMAGE ||
                        info->Effects[i].ApplyAuraName == 347 || info->Effects[i].ApplyAuraName == 354)
                        dummy(i);
                info->ProcFlags = info->ProcCharges = 0;
            }
    for (uint32 copy : PyromancerCopies)
        if (id == copy)
        {
            if (id != 520826)
                info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
            info->AscensionInheritsResolvedAmount = id != 520826;
            bool helpful = id == 704274 || id == 707892 || id == 707595 || id == 807403;
            info->Effects[0].TargetA =
                SpellImplicitTargetInfo(helpful ? TARGET_UNIT_TARGET_ALLY : TARGET_UNIT_TARGET_ENEMY);
            info->Effects[0].TargetB = SpellImplicitTargetInfo();
        }
    if (id == 503864 || id == 504751)
        info->Effects[0].Effect = SPELL_EFFECT_SCHOOL_DAMAGE;
    if (id == 520868 || id == DeathFromAbove)
        info->Effects[0].Effect = SPELL_EFFECT_DUMMY;
    if (id == 572806)
        info->Effects[1].Effect = info->Effects[2].Effect = 0;
    if (Named(info, 802174))
        info->Effects[1].Effect = info->Effects[2].Effect = 0;
    if (Named(info, 805500))
        dummy(1), dummy(2);
    if (Any(info, {800791, 706874}))
        dummy(1);
    if (id == 520927)
        dummy(1);
    if (id == 524707)
        info->ProcCharges = 3;
    if (id == 802168)
        info->ProcCharges = 1;
    if (id == 706855 && info->Effects[EFFECT_0].ChainTarget > 1)
    {
        info->MaxAffectedTargets = info->Effects[EFFECT_0].ChainTarget;
        info->Effects[EFFECT_0].ChainTarget = 0;
    }
    if (id == 805378)
        info->Effects[EFFECT_0].SpellClassMask = flag96();
    if (id == 680962 || id == 807403 || id == 520826)
        for (uint8 slot = 1; slot < MAX_SPELL_EFFECTS; ++slot)
        {
            auto& effect = info->Effects[slot];
            effect.Effect = SPELL_EFFECT_APPLY_AURA;
            dummy(slot);
            effect.BasePoints = -1;
            effect.DieSides = 1;
            effect.Amplitude = 0;
            effect.SpellClassMask = flag96();
            effect.TargetA = info->Effects[0].TargetA;
            effect.TargetB = SpellImplicitTargetInfo();
        }
    if (id == 680367 || id == 681366)
    {
        info->Effects[id == 680367 ? 0 : 1].ApplyAuraName = SPELL_AURA_MOD_HEALING_DONE_PERCENT;
        if (id == 680367)
            info->Effects[1].Effect = 0;
    }
    if (id == 807402)
        info->Effects[1].Effect = 0;
    if ((id == 301212 || id == 801687) &&
        info->Effects[EFFECT_1].Effect == SPELL_EFFECT_ASCENSION_MODIFY_AURA_DURATION)
        info->Effects[EFFECT_1].Effect = 0;
    if (id == 680842)
        info->ExcludeTargetAuraSpell = 681265;
    if (id == 807768)
        info->Effects[0].Effect = SPELL_EFFECT_DUMMY;
    if (id == 802120 || id == 680369)
    {
        info->Effects[0].ApplyAuraName = SPELL_AURA_PERIODIC_DUMMY;
        info->Effects[0].TriggerSpell = 0;
    }
    if (id == 573220)
    {
        info->Effects[1].MiscValue = 21362;
    }
    if (id == 704853)
        info->Effects[0].ApplyAuraName = SPELL_AURA_ADD_FLAT_MODIFIER;
    if (id == 706650)
        dummy(0), info->Effects[0].BasePoints = 29;
    if (id == 706238)
        dummy(0), info->Effects[1].Effect = 0;
    if (id == 706877 || id == 706889 || id == 300751)
        dummy(0);
    if (id == 805474)
        dummy(0);
    if (id == 807542)
    {
        mod(0, SPELL_AURA_ADD_PCT_MODIFIER, 0, SPELLMOD_CASTING_TIME, flag96(2097152, 0, 0));
        info->StackAmount = 1;
    }
    if (id == 300755)
    {
        dummy(1);
        info->Effects[1].Amplitude = 0;
    }
    if (id == 806783)
        info->Effects[0].SpellClassMask = flag96(2, 0, 1048576);
    if (id == 802804)
        info->Effects[0].Effect = info->Effects[1].Effect = info->Effects[2].Effect = 0;
    if (id == 520823)
    {
        info->Effects[1].Effect = 0;
        mod(1, SPELL_AURA_ADD_PCT_MODIFIER, -100, SPELLMOD_COST, flag96(134217728, 0, 8192));
    }
    if (id == 680387)
        dummy(1);
    if (id == 560749)
        info->Effects[EFFECT_0].BasePoints = 1;
    if (std::find(std::begin(PyromancerRebornFromAshRanks), std::end(PyromancerRebornFromAshRanks), id) !=
            std::end(PyromancerRebornFromAshRanks) &&
        info->Effects[EFFECT_1].Effect == SPELL_EFFECT_SELF_RESURRECT && info->Effects[EFFECT_1].BasePoints >= 0)
    {
        auto& self = info->Effects[EFFECT_1];
        self.BasePoints = -(self.BasePoints + self.DieSides);
        self.DieSides = 0;
    }
    if (id == 807944)
        for (uint8 i = 0; i < 2; ++i)
        {
            info->Effects[i].ApplyAuraName = SPELL_AURA_PERIODIC_DUMMY;
            info->Effects[i].TriggerSpell = 0;
        }
    if (id == 807540)
        info->Effects[1].Effect = 0;
    if (id == 680372)
        info->Effects[2].Effect = 0;
    if (id == 803380)
        info->Effects[0].Effect = 0;
    if (id == 706893)
        mod(1, SPELL_AURA_ADD_FLAT_MODIFIER, -500, SPELLMOD_DURATION, flag96(0, 0, 8388608));
    if (id == 807224)
        info->StackAmount = 5;
    if (id == 803712)
        info->StackAmount = 3;
    if (id == 707480 || id == 704823 || id == 300956 || id == 301286 || id == 500166)
    {
        flag96 mask;
        for (uint32 root : {800792, 802174, 801915, 805500, 800818, 520019, 680369, 704278, 706854, 802791})
            if (SpellInfo const* spender = sSpellMgr->GetSpellInfo(root))
                mask |= spender->SpellFamilyFlags;
        if (id == 301286 || id == 500166)
            if (SpellInfo const* pyroclasm = sSpellMgr->GetSpellInfo(520826))
                mask |= pyroclasm->SpellFamilyFlags;
        info->Effects[0].SpellClassMask = mask;
        if (info->Effects[0].MiscValue == SPELLMOD_DAMAGE)
            mod(1, SPELL_AURA_ADD_PCT_MODIFIER, info->Effects[0].BasePoints + 1, SPELLMOD_DOT, mask);
    }
    if (id == 802173 || id == 520826 || id == 680370 || id == 680371 || id == 803547)
    {
        info->AscensionIgnoreAbsorbAndResistance = true;
    }
    if (Named(info, 802107) || id == 520019 || id == 803547)
        info->AttributesEx4 |= SPELL_ATTR4_NO_CAST_LOG;
    if (id == 680370 || id == 680371)
        info->Attributes |= SPELL_ATTR0_NO_IMMUNITIES;
    if (id == 803459)
        if (SpellInfo const* step = sSpellMgr->GetSpellInfo(801929))
        {
            auto& hit = info->Effects[EFFECT_0];
            hit.BasePoints = step->Effects[EFFECT_1].BasePoints;
            hit.DieSides = step->Effects[EFFECT_1].DieSides;
            hit.RealPointsPerLevel = step->Effects[EFFECT_1].RealPointsPerLevel;
        }
    if (id == PyromancerSupernovaGrip || id == PyromancerSupernovaPull ||
        std::find(std::begin(PyromancerSupernovaWards), std::end(PyromancerSupernovaWards), id) !=
            std::end(PyromancerSupernovaWards))
        info->AttributesEx &= ~SPELL_ATTR1_IS_SELF_CHANNELED;
    if (id == 706856)
        info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
    for (uint32 heal : {707110, 706856, 806742, 806743, 806749, 712482})
        if (id == heal)
        {
            info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ALLY);
            info->Effects[0].TargetB = SpellImplicitTargetInfo();
        }
    if (id == 803704 || id == 680366)
    {
        info->Effects[0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
        info->Effects[0].TargetB = SpellImplicitTargetInfo();
    }
    if (id == 704277)
        info->AscensionInheritsPowerScaling = true;
    if (id == 803704)
    {
        info->Effects[1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
        info->Effects[1].TargetB = SpellImplicitTargetInfo();
    }
    info->_InitializeExplicitTargetMask();
}
}
namespace
{
using namespace AscensionPyromancer;
class pyromancer_scaling : public UnitScript
{
  public:
    pyromancer_scaling()
        : UnitScript("pyromancer_scaling", true,
                     {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN,
                      UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK, UNITHOOK_MODIFY_HEAL_RECEIVED, UNITHOOK_ON_AURA_APPLY,
                      UNITHOOK_ON_AURA_REMOVE, UNITHOOK_ON_PERIODIC_DAMAGE_RESULT})
    {
    }
    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        Player* player = Owner(caster);
        if (info && info->Id == 680366 && index == EFFECT_0 && caster)
            if (Aura const* emberheart = caster->GetAura(680378))
                if (Player* source = Owner(emberheart->GetCaster()))
                    player = source;
        if (!player || !info)
            return;
        for (auto const& row : PyromancerCoefficients)
            if (row.spell == info->Id && row.effect == index)
            {
                float sp = row.sp;
                if (Any(info, {803950, 800790}))
                {
                    float percent = sp * 100;
                    player->ApplySpellMod(info->Id, SPELLMOD_BONUS_MULTIPLIER, percent);
                    sp = percent / 100;
                }
                AscensionBattlegroundCombat::StatTermReader const terms(player, info, index);
                value += sp * std::max(0, terms.SpellPower(SPELL_SCHOOL_MASK_FIRE)) +
                         row.spirit * terms.Stat(STAT_SPIRIT) +
                         row.healing * std::max(0, terms.HealingPower(SPELL_SCHOOL_MASK_FIRE));
            }
        if ((info->Id == 680370 || info->Id == 680371) && !index)
            value *= 1 + State(player).ignis * Amount(680382) / 100.0f;
        value = std::clamp(value, float(INT32_MIN / 2), float(INT32_MAX / 2));
    }
    static float Cataclysmic(Player* player, Unit* target)
    {
        uint32 rank = 0;
        for (uint32 id : {807912, 807882, 804617})
            if (!rank && player->HasAura(id))
                rank = id;
        if (!rank)
            return 1;
        uint32 count = 0;
        for (auto const& pair : target->GetAppliedAuras())
        {
            Aura const* aura = pair.second->GetBase();
            if (aura->GetCasterGUID() == player->GetGUID() &&
                Any(aura->GetSpellInfo(), {805500, 800791, 680962, 706874}))
                ++count;
        }
        return 1 + float(count) * Amount(rank, 0, player) / 100.0f;
    }
    float Factor(Unit* target, Unit* caster, SpellInfo const* info)
    {
        Player* player = Owner(caster);
        if (!player || !info || !target || Derived(info))
            return 1;
        float factor = 1;
        if (Any(info, {800792, 801915}) && player->HasAura(706889) && Burning(player, target))
            factor *= 1 + Amount(706889) / 100.0f;
        if (Named(info, 805500) && player->HasAura(706238) && target->GetHealthPct() < 35)
            factor *= 1 + Amount(706238) / 100.0f;
        if (Named(info, 800792) && player->HasAura(520884))
            factor *= 1 + Burning(player, target) * .15f;
        if (Named(info, 800790))
            factor *= Cataclysmic(player, target);
        return factor;
    }
    void ModifySpellDamageTaken(Unit* target, Unit* caster, int32& damage, SpellInfo const* info) override
    {
        damage = int32(damage * Factor(target, caster, info));
    }
    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* caster, uint32& damage, SpellInfo const* info) override
    {
        damage = uint32(damage * Factor(target, caster, info));
    }
    void ModifyHealReceivedFor(Unit* recipient, Unit* first, Unit* second, uint32& healing,
                               SpellInfo const* info) override
    {
        Player* player = Owner(recipient == first ? second : first);
        if (!player || !recipient || !info || info->SpellFamilyName != 30 || Derived(info))
            return;
        if (Aura* aura = recipient->GetAura(805474, player->GetGUID()))
            AddPct(healing, aura->GetStackAmount() * Amount(805474));
    }
    void OnAuraApply(Unit* target, Aura* aura) override
    {
        Player* player = Owner(target);
        if (player == target && player && aura->GetSpellInfo()->HasAura(SPELL_AURA_MOD_STUN) && player->HasAura(524818))
            Cast(player, player, 524819);
        LengthenUnderSupernova(target, aura);
    }
    static void LengthenUnderSupernova(Unit* target, Aura* aura)
    {
        SpellInfo const* info = aura->GetSpellInfo();
        if (!target || info->IsPositive() || aura->GetMaxDuration() <= 0 ||
            !(info->GetAllEffectsMechanicMask() & ((1ULL << MECHANIC_STUN) | (1ULL << MECHANIC_ROOT))))
            return;
        for (AuraEffect const* mark : target->GetAuraEffectsByType(SPELL_AURA_MECHANIC_DURATION_MOD))
            if (mark->GetId() == PyromancerSupernova && mark->GetEffIndex() == EFFECT_0 && mark->GetAmount() > 0 &&
                Owner(mark->GetCaster()))
            {
                aura->SetMaxDuration(int32(
                    std::min<int64>(INT32_MAX, int64(aura->GetMaxDuration()) * (100 + mark->GetAmount()) / 100)));
                aura->SetDuration(aura->GetMaxDuration());
                return;
            }
    }
    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode mode) override
    {
        if (unit && application && application->GetBase()->GetId() == PyromancerSupernova &&
            application->GetBase()->GetCasterGUID() == unit->GetGUID())
            for (uint32 ward : PyromancerSupernovaWards)
                unit->RemoveAurasDueToSpell(ward, unit->GetGUID());
        if (unit && application && mode == AURA_REMOVE_BY_EXPIRE &&
            application->GetBase()->GetId() == DeathFromAboveSoar &&
            application->GetBase()->GetCasterGUID() == unit->GetGUID())
            unit->RemoveDynObject(DeathFromAboveGround);
        if (unit && application && mode == AURA_REMOVE_BY_DEATH)
            RememberFallenEffect(Owner(application->GetBase()->GetCaster()), unit, application->GetBase());
    }
    void OnPeriodicDamageResult(Unit*, Unit* caster, uint32 damage, SpellInfo const* info) override
    {
        Player* player = Owner(caster);
        if (player && info && info->Id == 807540 && damage)
        {
            Resource(player, HeatAura, 1);
            Mana(player, (player->GetMaxPower(POWER_MANA) - player->GetPower(POWER_MANA)) * 2 / 100, 807402);
        }
    }
};
class pyromancer_summoned_ember_spenders : public GlobalScript
{
  public:
    pyromancer_summoned_ember_spenders()
        : GlobalScript("pyromancer_summoned_ember_spenders", {GLOBALHOOK_ON_IS_AFFECTED_BY_SPELL_MOD_CHECK})
    {
    }
    bool OnIsAffectedBySpellModCheck(SpellInfo const* affectSpell, SpellInfo const* checkSpell,
                                     SpellModifier const* mod) override
    {
        bool const spenderTalent = affectSpell->Id == 300956 || affectSpell->Id == 707480;
        bool const summonedSpender = checkSpell->Id == 803704 || checkSpell->Id == 704279;
        bool const amount = mod->op == SPELLMOD_DAMAGE || mod->op == SPELLMOD_DOT;
        bool const firedUpFirestorm =
            affectSpell->Id == 704823 && checkSpell->Id == 802791 && mod->op == SPELLMOD_CASTING_TIME;
        bool const arsonistFirestorm =
            affectSpell->Id == 301286 && checkSpell->Id == 803704 && mod->op == SPELLMOD_CRIT_DAMAGE_BONUS;
        bool const pyromaniacFirestorm =
            affectSpell->Id == 500166 && checkSpell->Id == 803704 && mod->op == SPELLMOD_CRITICAL_CHANCE;
        return !((spenderTalent && summonedSpender && amount) || firedUpFirestorm || arsonistFirestorm ||
                 pyromaniacFirestorm);
    }
};
}
void AddSC_AscensionPyromancerContracts()
{
    new pyromancer_scaling();
    new pyromancer_summoned_ember_spenders();
}
