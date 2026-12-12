/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionBattlegroundCombat.h"
#include "CellImpl.h"
#include "DBCStores.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace
{
enum TimeSpells : uint32
{
    Epoch = 801270,
    CorrectTheMistake = 572352,
    Overcorrection = 707657,
    OvercorrectionHeal = 561231,
    Recovery = 800857,
    IdealTimeBuff = 807210,
    RenewalAeon = 806290,
    ResilienceAeon = 806291,
    ProtectionAeon = 806292,
    OblivionAeon = 806293,
    Renewal = 560355,
    Protection = 560374,
    Oblivion = 583921,
    ResilienceSpread = 560373,
    Sands = 804488,
    EndlessSandsTalent = 806338,
    EndlessSands = 806728,
    KeepAccelerating = 520042,
    KeepAcceleratingSpread = 520118,
    CadenceTalent = 560397,
    Cadence = 560398,
    OrderlyTalent = 806162,
    Orderly = 704482,
    TimelineTether = 804505,
    TetherCooldown = 804506,
    Fortify = 804491,
    Chronicler = 706134,
    EpicRecovery = 706098,
    EpicRecoveryTargets = 542725,
    Accelerate = 572633,
    Decelerate = 572632,
    TimeOut = 802229,
    TimeOutRankTwo = 803896,
    TimeOutRankThree = 803897,
    TimeOutStasis = 802228,
    TitansGaze = 804462,
    ExpeditingTime = 706055,
    BorrowedTime = 680373,
    BorrowedTimeHeal = 680374,
    RapidAcceleration = 570149,
    RapidAccelerationHeal = 804500,
    SingularityCoreTrigger = 804437,
    SingularityCore = 804438,
    PulseDriver = 706121,
    CheatingTimeExtension = 524944,
    FabricOfTimeBuff = 706774,
    ReverseWound = 801303,
    ReverseWoundExtension = 804679,
    Saviour = 706109,
    ClassTuning = 887010,
    OrderlyReset = 712444,
    SpellRangeThirtyYards = 4
};

constexpr int32 PrivatePeriodicSpellPowerCoefficientPct = 40;

Player* Chronomancer(Unit* caster)
{
    Player* player = caster ? caster->ToPlayer() : nullptr;
    return player && player->getClass() == CLASS_CHRONOMANCER ? player : nullptr;
}

bool IsRank(uint32 spell, uint32 root)
{
    return sSpellMgr->GetFirstSpellInChain(spell) == root;
}

int32 Amount(uint32 spell, uint8 index = EFFECT_0)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
    return info ? info->Effects[index].CalcValue() : 0;
}

std::list<Unit*> Nearby(Player* player, Unit* center, uint32 helper, bool friendly)
{
    std::list<Unit*> targets;
    SpellInfo const* info = sSpellMgr->GetSpellInfo(helper);
    if (!info || !center || !center->IsInWorld())
        return targets;
    float radius = helper == Oblivion ? 15.0f : info->Effects[EFFECT_0].CalcRadius(player);
    Acore::AnyUnitInObjectRangeCheck check(center, radius);
    Acore::UnitListSearcher<Acore::AnyUnitInObjectRangeCheck> search(center, targets, check);
    Cell::VisitObjects(center, search, radius);
    bool playersOnly = info->HasAttribute(SPELL_ATTR3_ONLY_ON_PLAYER);
    targets.remove_if([player, center, friendly, playersOnly](Unit* target)
    {
        return target == center || (playersOnly && !target->IsPlayer()) || !target->IsAlive() ||
            !target->InSamePhase(player) || !center->IsWithinLOSInMap(target) || !player->IsWithinLOSInMap(target) ||
            !(friendly ? player->IsValidAssistTarget(target) : player->IsValidAttackTarget(target));
    });
    targets.sort([center](Unit* first, Unit* second)
    {
        float left = center->GetDistance(first), right = center->GetDistance(second);
        return left == right ? first->GetGUID() < second->GetGUID() : left < right;
    });
    return targets;
}

void SpreadRecovery(Player* player, Unit* source, uint32 helper)
{
    Aura* original = source->GetAuraOfRankedSpell(Recovery, player->GetGUID());
    if (!original)
        return;
    uint32 spell = original->GetId();
    int32 remaining = original->GetDuration();
    for (Unit* target : Nearby(player, source, helper, true))
    {
        if (target->GetAuraOfRankedSpell(Recovery, player->GetGUID()))
            continue;
        if (player->CastSpell(target, spell, true) != SPELL_CAST_OK)
            continue;
        if (Aura* copy = target->GetAura(spell, player->GetGUID()))
            copy->SetDuration(std::min(copy->GetDuration(), remaining));
        break;
    }
}

void ExtendRecovery(Player* player, Unit* target)
{
    Aura* recovery = target->GetAuraOfRankedSpell(Recovery, player->GetGUID());
    if (!recovery)
        return;
    int32 extension = Amount(Fortify, EFFECT_1);
    int32 limit = Amount(Fortify, EFFECT_2);
    if (player->HasAura(Chronicler))
    {
        extension += Amount(Chronicler, EFFECT_0);
        limit += Amount(Chronicler, EFFECT_1);
    }
    int32 used = int32(std::min<uint64>(recovery->GetScriptValue(Fortify), INT32_MAX));
    extension = std::clamp(extension, 0, std::max(0, limit - used));
    if (extension)
    {
        recovery->SetScriptValue(Fortify, used + extension);
        recovery->SetMaxDuration(recovery->GetMaxDuration() + extension);
        recovery->SetDuration(recovery->GetDuration() + extension);
    }
}

void ExtendContinuum(Unit* caster, Unit* target, uint32 continuum, int32 extension)
{
    if (!caster || !target || !continuum)
        return;
    Aura* aura = target->GetAuraOfRankedSpell(continuum, caster->GetGUID());
    if (!aura)
        aura = target->GetAuraOfRankedSpell(continuum);
    if (!aura)
        return;
    int64 duration = int64(aura->GetDuration()) + extension;
    if (duration <= 0)
    {
        aura->Remove();
        return;
    }
    if (aura->GetMaxDuration() > 0)
        duration = std::min<int64>(duration, aura->GetMaxDuration());
    aura->SetDuration(int32(std::min<int64>(duration, std::numeric_limits<int32>::max())));
}

double ClassHealingFactor(Player* player)
{
    AuraEffect const* tuning = player->GetAuraEffect(ClassTuning, EFFECT_2);
    if (!tuning || tuning->GetAuraType() != SPELL_AURA_MOD_HEALING_DONE_PERCENT)
        return 1.0;
    return std::max(0.0, 1.0 + tuning->GetAmount() / 100.0);
}

void ApplyRapidAcceleration(Player* player, Unit* target, Aura* recovery)
{
    AuraEffect const* periodic = recovery->GetEffect(EFFECT_0);
    int32 const amplitude = recovery->GetSpellInfo()->Effects[EFFECT_0].Amplitude;
    if (!periodic || amplitude <= 0 || !player->HasAura(RapidAcceleration))
        return;
    uint64 const ticks = uint64(std::max(0, recovery->GetSpellInfo()->GetDuration())) / uint64(amplitude);
    int32 const tick = int32(float(std::max(0, periodic->GetAmount())) *
        player->GetTotalAuraMultiplier(SPELL_AURA_MOD_HEALING_DONE_PERCENT));
    double const total = double(std::max(0, tick)) * double(ticks) * ClassHealingFactor(player);
    uint64 const heal = uint64(std::llround(total * std::clamp(Amount(RapidAcceleration, EFFECT_1), 0, 100) / 100.0));
    if (heal)
        player->CastCustomSpell(RapidAccelerationHeal, SPELLVALUE_BASE_POINT0,
            int32(std::min<uint64>(heal, uint64(std::numeric_limits<int32>::max()))), target, true);
}

void RollOrderlyReset(Player* player, SpellInfo const* info)
{
    SpellInfo const* orderly = sSpellMgr->GetSpellInfo(Orderly);
    if (!orderly || !player->HasAura(OrderlyTalent) || info->SpellFamilyName != orderly->SpellFamilyName ||
        !(info->SpellFamilyFlags & orderly->Effects[EFFECT_0].SpellClassMask))
        return;
    Aura const* stacks = player->GetAura(Orderly);
    AuraEffect const* perStack = stacks ? stacks->GetEffect(EFFECT_1) : nullptr;
    float chance = perStack ? float(std::max(0, perStack->GetAmount())) : 0.0f;
    player->ApplySpellMod(OrderlyTalent, SPELLMOD_CHANCE_OF_SUCCESS, chance);
    if (roll_chance_f(chance))
        player->CastSpell(player, OrderlyReset, true);
}

void ApplyEpochAeon(Player* player, Unit* target, uint32 healing, uint32 healingIncludingOverheal)
{
    if (player->HasAura(ResilienceAeon))
        SpreadRecovery(player, target, ResilienceSpread);
    healing = healingIncludingOverheal;
    if (!healing)
        return;
    if (player->HasAura(RenewalAeon))
    {
        uint64 tick = uint64(healing) * uint64(std::max(0, Amount(RenewalAeon))) / 100;
        if (tick)
            player->CastCustomSpell(Renewal, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(tick, INT32_MAX)), target, true);
    }
    else if (player->HasAura(ProtectionAeon))
    {
        uint64 absorb = uint64(healing) * std::max(0, Amount(ProtectionAeon)) / 100;
        player->CastCustomSpell(Protection, SPELLVALUE_BASE_POINT0,
            int32(std::min<uint64>(absorb, INT32_MAX)), target, true);
    }
    else if (player->HasAura(OblivionAeon))
    {
        auto enemies = Nearby(player, target, Oblivion, false);
        if (!enemies.empty())
            player->CastCustomSpell(Oblivion, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint32>(healing, INT32_MAX)), enemies.front(), true);
    }
}

void ApplyOvercorrection(Player* player, Unit* target, uint32 healing, uint32 healingIncludingOverheal)
{
    if (!player->HasAura(Overcorrection) || healingIncludingOverheal <= healing)
        return;
    SpellInfo const* info = sSpellMgr->GetSpellInfo(OvercorrectionHeal);
    if (!info)
        return;
    int32 duration = player->CalcSpellDuration(info);
    player->ApplySpellMod(OvercorrectionHeal, SPELLMOD_DURATION, duration);
    uint32 ticks = std::max(1, duration / int32(std::max(1u, info->Effects[EFFECT_0].Amplitude)));
    uint64 overhealing = healingIncludingOverheal - healing;
    int32 tick = int32(std::min<uint64>(overhealing * 30 / 100 / ticks, INT32_MAX));
    if (tick)
        player->CastCustomSpell(OvercorrectionHeal, SPELLVALUE_BASE_POINT0, tick, target, true);
}

void CastEpicRecovery(Player* player, Unit* primary)
{
    if (!player->HasAura(EpicRecovery))
        return;
    SpellInfo const* highest = nullptr;
    for (auto const& [id, state] : player->GetSpellMap())
        if (player->HasSpell(id) && IsRank(id, Epoch))
            if (SpellInfo const* info = sSpellMgr->GetSpellInfo(id))
                if (!highest || info->GetRank() > highest->GetRank())
                    highest = info;
    SpellInfo const* helper = sSpellMgr->GetSpellInfo(EpicRecoveryTargets);
    if (!highest || !helper)
        return;
    uint32 count = 0;
    for (Unit* target : Nearby(player, primary, EpicRecoveryTargets, true))
    {
        if (!target->GetAuraOfRankedSpell(Recovery, player->GetGUID()))
            continue;
        SpellCastTargets targets;
        targets.SetUnitTarget(target);
        Spell* echo = new Spell(player, highest, TRIGGERED_FULL_MASK);
        echo->SetScriptValue(EpicRecovery, Amount(EpicRecovery));
        if (echo->prepare(&targets) == SPELL_CAST_OK && ++count >= helper->MaxAffectedTargets)
            break;
    }
}

class chronomancer_time_casts : public AllSpellScript
{
public:
    chronomancer_time_casts() : AllSpellScript("chronomancer_time_casts",
        {ALLSPELLHOOK_ON_CAST, ALLSPELLHOOK_ON_HIT_RESULT, ALLSPELLHOOK_ON_CALCULATED_TARGET}) { }

    void OnSpellCalculatedTarget(Spell* spell, Unit*, TargetInfo& target) override
    {
        if (uint64 percent = spell->GetScriptValue(EpicRecovery); percent &&
            Chronomancer(spell->GetCaster()) && IsRank(spell->GetSpellInfo()->Id, Epoch))
        {
            target.damage = int32(int64(target.damage) * int64(std::min<uint64>(percent, 100)) / 100);
            target.damageBeforeTakenMods =
                int32(int64(target.damageBeforeTakenMods) * int64(std::min<uint64>(percent, 100)) / 100);
        }
    }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        Player* player = Chronomancer(caster);
        if (!player)
            return;
        if (!spell->IsTriggered())
            RollOrderlyReset(player, info);
        if (info->Id == CheatingTimeExtension)
            ExtendContinuum(player, player, info->Effects[EFFECT_0].MiscValue,
                spell->CalculateSpellDamage(EFFECT_0, nullptr));
        for (uint32 aeon : {RenewalAeon, ResilienceAeon, ProtectionAeon, OblivionAeon})
            if (info->Id == aeon)
                for (uint32 other : {RenewalAeon, ResilienceAeon, ProtectionAeon, OblivionAeon})
                    if (other != aeon)
                        player->RemoveAurasDueToSpell(other);
        if (spell->IsTriggered() || !IsRank(info->Id, Epoch))
            return;
        Aura* sands = player->GetAura(Sands);
        if (sands && sands->GetStackAmount() >= 5)
            sands->Remove();
        else
            player->CastSpell(player, Sands, true);
        if (player->HasAura(EndlessSandsTalent))
            player->CastSpell(player, EndlessSands, true);
        if (Unit* target = spell->m_targets.GetUnitTarget())
            CastEpicRecovery(player, target);
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32, uint32 healing, bool critical) override
    {
        Player* player = Chronomancer(spell->GetCaster());
        if (!player || !target || miss != SPELL_MISS_NONE)
            return;
        uint32 id = spell->GetSpellInfo()->Id;
        if (IsRank(id, Recovery))
        {
            if (Aura* aura = target->GetAuraOfRankedSpell(Recovery, player->GetGUID()))
            {
                aura->SetScriptValue(Fortify, 0);
                ApplyRapidAcceleration(player, target, aura);
                AuraEffect const* periodic = aura->GetEffect(EFFECT_0);
                if (!spell->IsTriggered() && periodic && periodic->GetCritChance() >= 100.0f)
                    if (Aura* ideal = player->GetAura(IdealTimeBuff))
                        ideal->DropCharge();
            }
            if (!spell->IsTriggered() && player->HasAura(KeepAccelerating))
                SpreadRecovery(player, target, KeepAcceleratingSpread);
        }
        else if (IsRank(id, CorrectTheMistake))
            ApplyOvercorrection(player, target, healing, spell->GetScriptHealingIncludingOverheal());
        else if (IsRank(id, Fortify))
            ExtendRecovery(player, target);
        else if (IsRank(id, ReverseWound))
        {
            if (player->HasAura(Saviour))
                player->CastSpell(target, ReverseWoundExtension, true);
        }
        else if (IsRank(id, Epoch))
        {
            ApplyEpochAeon(player, target, healing, spell->GetScriptHealingIncludingOverheal());
            if (critical && player->HasAura(CadenceTalent))
                player->CastSpell(player, Cadence, true);
            if (healing && player->HasAura(OrderlyTalent))
                player->CastSpell(player, Orderly, true);
        }
        else if (IsRank(id, Accelerate) || IsRank(id, Decelerate))
        {
            uint32 opposite = IsRank(id, Accelerate) ? Decelerate : Accelerate;
            while (Aura* aura = target->GetAuraOfRankedSpell(opposite))
                aura->Remove();
        }
    }
};

class aura_ascension_timeline_tether : public AuraScript
{
    PrepareAuraScript(aura_ascension_timeline_tether);

    bool CheckProc(ProcEventInfo& event)
    {
        return Chronomancer(GetTarget()) && event.GetActor() == GetTarget() &&
            (event.GetTypeMask() & PROC_FLAG_DONE_PERIODIC) &&
            ((event.GetHealInfo() && event.GetHealInfo()->GetHeal()) ||
             (event.GetDamageInfo() && event.GetDamageInfo()->GetDamage()));
    }

    void ReduceCooldown(AuraEffect const*, ProcEventInfo&)
    {
        PreventDefaultAction();
        Player* player = GetTarget()->ToPlayer();
        for (auto const& [id, state] : player->GetSpellMap())
            if (player->HasSpell(id) && IsRank(id, Fortify))
                player->ModifySpellCooldown(id, Amount(TetherCooldown));
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_timeline_tether::CheckProc);
        OnEffectProc += AuraEffectProcFn(aura_ascension_timeline_tether::ReduceCooldown,
            EFFECT_0, SPELL_AURA_DUMMY);
    }
};

class aura_ascension_time_out_break : public AuraScript
{
    PrepareAuraScript(aura_ascension_time_out_break);

    bool CheckProc(ProcEventInfo& event)
    {
        DamageInfo const* damage = event.GetDamageInfo();
        return !GetTarget()->HasAura(TitansGaze) && event.GetActor() && event.GetActor() != GetTarget() &&
            damage && damage->GetDamage() + damage->GetAbsorb() > 0;
    }

    void Break(ProcEventInfo&)
    {
        PreventDefaultAction();
        Remove();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_time_out_break::CheckProc);
        OnProc += AuraProcFn(aura_ascension_time_out_break::Break);
    }
};

class aura_ascension_borrowed_time : public AuraScript
{
    PrepareAuraScript(aura_ascension_borrowed_time);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({BorrowedTimeHeal}); }

    bool CheckProc(ProcEventInfo& event)
    {
        DamageInfo* damage = event.GetDamageInfo();
        return Chronomancer(GetTarget()) && damage && damage->GetVictim() == GetTarget() &&
            damage->GetDamage() && (damage->GetSchoolMask() & SPELL_SCHOOL_MASK_NORMAL);
    }

    void Restore(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        Unit* player = GetTarget();
        uint64 amount = uint64(event.GetDamageInfo()->GetDamage()) * uint64(std::max(0, effect->GetAmount())) / 100;
        if (amount)
            player->CastCustomSpell(BorrowedTimeHeal, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(amount, INT32_MAX)), player, true);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_borrowed_time::CheckProc);
        OnEffectProc += AuraEffectProcFn(aura_ascension_borrowed_time::Restore,
            EFFECT_0, SPELL_AURA_DUMMY);
    }
};

void ApplyTimeContracts(SpellInfo* info)
{
    if (!info)
        return;
    if (info->Id == Oblivion)
    {
        info->SchoolMask = SPELL_SCHOOL_MASK_MAGIC;
        info->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
        info->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(0);
        info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
        info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
        info->RangeEntry = sSpellRangeStore.LookupEntry(13);
        info->Effects[EFFECT_0].DieSides = 0;
        info->Effects[EFFECT_0].RealPointsPerLevel = 0.0f;
        info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
    }
    if (info->SpellFamilyName != 28)
        return;
    if (info->Id == SingularityCoreTrigger && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG)
    {
        info->RangeEntry = sSpellRangeStore.LookupEntry(SpellRangeThirtyYards);
        info->AscensionFlatAfterWeaponPercent = true;
    }
    if (IsRank(info->Id, Fortify))
        info->Effects[EFFECT_1].Effect = 0;
    if (IsRank(info->Id, ReverseWound) && info->Effects[EFFECT_1].Effect == SPELL_EFFECT_TRIGGER_SPELL &&
        info->Effects[EFFECT_1].TriggerSpell == ReverseWoundExtension)
        info->Effects[EFFECT_1].Effect = 0;
    if (info->Id == FabricOfTimeBuff)
        info->ProcCharges = 1;
    if (info->Id == CheatingTimeExtension && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_ASCENSION_REFRESH_AURA)
        info->Effects[EFFECT_0].Effect = SPELL_EFFECT_DUMMY;
    if (info->Id == Sands)
        info->StackAmount = 5;
    if (info->Id == TimeOut || info->Id == TimeOutRankTwo || info->Id == TimeOutRankThree)
        info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_OBS_MOD_POWER;
    if (info->Id == ExpeditingTime)
    {
        if (SpellInfo const* stasis = sSpellMgr->GetSpellInfo(TimeOutStasis))
        {
            info->Effects[EFFECT_0].SpellClassMask |= stasis->SpellFamilyFlags;
            info->Effects[EFFECT_1].SpellClassMask |= stasis->SpellFamilyFlags;
        }
    }
    for (uint32 id : {RenewalAeon, ResilienceAeon, ProtectionAeon, KeepAccelerating, CadenceTalent,
        OrderlyTalent, EndlessSandsTalent, EpicRecovery, TimelineTether, BorrowedTime, Overcorrection})
        if (info->Id == id)
        {
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
            info->Effects[EFFECT_0].TriggerSpell = 0;
        }
    if (info->Id == OblivionAeon)
    {
        info->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_DUMMY;
        info->Effects[EFFECT_2].TriggerSpell = 0;
    }
    if (info->Id == Renewal)
        info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
    if (info->Id == OvercorrectionHeal || info->Id == Renewal)
        info->AscensionInheritsResolvedAmount = true;
    if (info->Id == Protection)
        info->AscensionInheritsPowerScaling = true;
    if (info->Id == Renewal || info->Id == Protection || info->Id == OvercorrectionHeal)
    {
        info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
        info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
        info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
        info->AttributesEx6 |= SPELL_ATTR6_IGNORE_HEALTH_MODIFIERS;
        info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
    }
    if (info->Id == RapidAcceleration && info->Effects[EFFECT_0].IsAura(SPELL_AURA_ADD_PCT_MODIFIER) &&
        info->Effects[EFFECT_0].MiscValue == PrivatePeriodicSpellPowerCoefficientPct)
        info->Effects[EFFECT_0].MiscValue = SPELLMOD_BONUS_MULTIPLIER;
    if (info->Id == RapidAccelerationHeal)
    {
        info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
        info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
        info->Effects[EFFECT_0].RealPointsPerLevel = 0.0f;
        info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
    }
}

class spell_ascension_time_is_a_circle : public SpellScript
{
    PrepareSpellScript(spell_ascension_time_is_a_circle);

    void ExtendContinuumSpells(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit() ? GetHitUnit() : caster;
        ExtendContinuum(caster, target, GetSpellInfo()->Effects[effIndex].MiscValue, GetEffectValue());
        if (effIndex == EFFECT_0 && Chronomancer(caster))
            ExtendContinuum(caster, caster, SingularityCore, GetEffectValue());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_time_is_a_circle::ExtendContinuumSpells,
            EFFECT_ALL, SPELL_EFFECT_ASCENSION_MODIFY_AURA_DURATION);
    }
};

class chronomancer_time_scaling : public UnitScript
{
public:
    chronomancer_time_scaling() : UnitScript("chronomancer_time_scaling", true,
        {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        Player* player = caster && caster->IsPlayer() ? caster->GetSpellModOwner() : nullptr;
        if (!player || player->getClass() != CLASS_CHRONOMANCER || !info ||
            info->Id != SingularityCoreTrigger || index != EFFECT_0 ||
            info->Effects[EFFECT_0].Effect != SPELL_EFFECT_NORMALIZED_WEAPON_DMG)
            return;
        AscensionBattlegroundCombat::StatTermReader const terms(player, info, index);
        float const sp = float(std::max(0, terms.SpellPower(info->GetSchoolMask())));
        float const rap = std::max(0.0f, terms.AttackPower(RANGED_ATTACK));
        value += sp * 0.25f + rap * 0.12f;
        value = std::clamp(value, 0.0f, float(std::numeric_limits<int32>::max() / 2));
    }
};

enum ThreadSpells : uint32
{
    WandOfTime = 520175,
    ThreadsOfEternity = 806209,
    ThreadOfEternity = 572127,
    FluxEmitter = 804435,
    ParadoxCannon = 806203,
    ThreadSingularityCoreFirst = 572170,
    ThreadSingularityCoreLast = 572172,
    ThreadFluxEmitter = 572167,
    ThreadFluxEmitterShare = 807628,
    ThreadFluxEmitterExplosion = 572168,
    ThreadParadoxCannon = 572165,
    ThreadParadoxCannonBuff = 572166
};

uint32 ThreadSingularityCoreInstances()
{
    uint32 instances = 0;
    for (uint32 id : {ThreadSingularityCoreFirst, ThreadSingularityCoreLast})
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(id))
            for (SpellEffectInfo const& effect : info->Effects)
                if (effect.Effect == SPELL_EFFECT_TRIGGER_SPELL && effect.TriggerSpell == SingularityCoreTrigger)
                    ++instances;
    return instances;
}

class chronomancer_threads_of_eternity : public AllSpellScript
{
public:
    chronomancer_threads_of_eternity() : AllSpellScript("chronomancer_threads_of_eternity",
        {ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32 damage, uint32, bool) override
    {
        Player* player = Chronomancer(spell->GetCaster());
        if (!player || !target || miss != SPELL_MISS_NONE || !IsRank(spell->GetSpellInfo()->Id, WandOfTime) ||
            !player->HasAura(ThreadsOfEternity) || !target->HasAura(ThreadOfEternity, player->GetGUID()))
            return;
        if (AuraEffect const* core = player->GetAuraEffect(SingularityCore, EFFECT_0, player->GetGUID()))
        {
            for (uint32 instance = ThreadSingularityCoreInstances(); instance; --instance)
                player->CastSpell(target, SingularityCoreTrigger, true, nullptr, core);
        }
        else if (player->HasAura(FluxEmitter, player->GetGUID()))
        {
            uint64 share = uint64(damage) * uint64(std::clamp(Amount(ThreadFluxEmitterShare), 0, 100)) / 100;
            player->CastCustomSpell(ThreadFluxEmitter, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(share, INT32_MAX)), target, true);
        }
        else if (player->HasAura(ParadoxCannon, player->GetGUID()))
            player->CastSpell(target, ThreadParadoxCannon, true);
        else
            return;
        target->RemoveAurasDueToSpell(ThreadOfEternity, player->GetGUID());
    }
};

class chronomancer_thread_contracts : public GlobalScript
{
public:
    chronomancer_thread_contracts() : GlobalScript("chronomancer_thread_contracts",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->SpellFamilyName != 28)
            return;
        if (info->Id == ThreadParadoxCannonBuff)
            info->ProcCharges = 1;
        if (info->Id == ThreadParadoxCannonBuff || info->Id == ThreadFluxEmitterExplosion)
            for (SpellEffectInfo& effect : info->Effects)
                if (effect.Effect == SPELL_EFFECT_REMOVE_AURA && effect.TriggerSpell == ThreadOfEternity)
                    effect.Effect = 0;
    }
};

enum WeaponTermSpells : uint32
{
    ShatterEcho = 804503,
    DiscoveryHit = 806201
};

class chronomancer_weapon_power_terms : public UnitScript
{
public:
    chronomancer_weapon_power_terms() : UnitScript("chronomancer_weapon_power_terms", true,
        {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        Player* player = caster && caster->IsPlayer() ? caster->GetSpellModOwner() : nullptr;
        if (!player || player->getClass() != CLASS_CHRONOMANCER || !info || index != EFFECT_0 ||
            info->Effects[EFFECT_0].Effect != SPELL_EFFECT_NORMALIZED_WEAPON_DMG)
            return;
        bool const shatterEcho = IsRank(info->Id, ShatterEcho);
        if (!shatterEcho && info->Id != DiscoveryHit)
            return;
        AscensionBattlegroundCombat::StatTermReader const terms(player, info, index);
        float const arcane = float(std::max(0, terms.SpellPower(SPELL_SCHOOL_MASK_ARCANE)));
        if (shatterEcho)
            value += std::max(arcane, float(std::max(0, terms.SpellPower(SPELL_SCHOOL_MASK_HOLY)))) * 0.3f;
        else
            value += arcane * 0.212f + std::max(0.0f, terms.Stat(STAT_SPIRIT)) * 0.25f +
                std::max(0.0f, terms.AttackPower(RANGED_ATTACK)) * 0.1f;
        value = std::clamp(value, 0.0f, float(std::numeric_limits<int32>::max() / 2));
    }
};

class chronomancer_weapon_term_contracts : public GlobalScript
{
public:
    chronomancer_weapon_term_contracts() : GlobalScript("chronomancer_weapon_term_contracts",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info && info->SpellFamilyName == 28 && IsRank(info->Id, ShatterEcho))
            info->AscensionFlatAfterWeaponPercent = true;
    }
};

class aura_ascension_singularity_core : public AuraScript
{
    PrepareAuraScript(aura_ascension_singularity_core);

    bool CheckProc(ProcEventInfo& event)
    {
        SpellInfo const* info = event.GetSpellInfo();
        return !info || !IsRank(info->Id, ShatterEcho) || GetTarget()->HasAura(PulseDriver);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_singularity_core::CheckProc);
    }
};

class chronomancer_time_contracts : public GlobalScript
{
public:
    chronomancer_time_contracts() : GlobalScript("chronomancer_time_contracts",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        ApplyTimeContracts(info);
    }
};
}

void AddSC_AscensionChronomancerTime()
{
    new chronomancer_time_casts();
    new chronomancer_time_scaling();
    new chronomancer_time_contracts();
    new chronomancer_threads_of_eternity();
    new chronomancer_thread_contracts();
    new chronomancer_weapon_power_terms();
    new chronomancer_weapon_term_contracts();
    RegisterSpellScript(aura_ascension_timeline_tether);
    RegisterSpellScript(aura_ascension_time_out_break);
    RegisterSpellScript(aura_ascension_borrowed_time);
    RegisterSpellScript(spell_ascension_time_is_a_circle);
    RegisterSpellScript(aura_ascension_singularity_core);
}
