/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionBattlegroundCombat.h"
#include "GameTime.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "WorldPacket.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace
{
enum ChronomancerCorrectTheMistakeSpells : uint32
{
    SPELL_CORRECT_THE_MISTAKE = 572352,
    SPELL_BRONZE_TIMEWAYS = 807309,
    SPELL_ENDLESS_SANDS = 806728,
    SPELL_CONVERGE_THE_INFINITE_BUFF = 520840,
    SPELL_CONVERGE_THE_INFINITE_CUT = 520931
};

enum ChronomancerSecondarySpells : uint32
{
    SPELL_MELT_REALITY = 806335,
    SPELL_MELT_COPY_VALUE = 504727,
    SPELL_MELT_COPY = 807570,
    SPELL_DESYNCHRONIZATION = 561310,
    SPELL_RESYNCHRONIZATION = 561388,
    SPELL_AHEAD_OF_THE_GAME = 560948,
    SPELL_AHEAD_COUNTER = 592009,
    SPELL_AHEAD_POWER = 592010,
    SPELL_RIPPLE = 806296,
    SPELL_RIPPLE_CHARGE = 806297,
    SPELL_RIPPLE_HEAL = 806298,
    SPELL_ECHO_FRAGMENT = 804455,
    SPELL_ARC_COLLISION = 524853,
    SPELL_ECHO_DURATION = 807711,
    SPELL_ECHO_FRAGMENT_1_STACK = 807572,
    SPELL_ECHO_FRAGMENT_2_STACK = 807573,
    SPELL_ECHO_FRAGMENT_3_STACK = 807574,
    SPELL_ECHO_FRAGMENT_4_STACK = 807575,
    SPELL_ECHO_FRAGMENT_5_STACK = 807576,
    SPELL_UNMAKE = 804418,
    SPELL_ANOMALY_SPIKE = 503826,
    SPELL_FATEBREAKER = 503835,
    SPELL_FATEBREAKER_DAMAGE = 504725,
    SPELL_CHROMATIC_SHARD = 801292,
    SPELL_CHROMATIC_SHARD_CAST_TIME = 503829,
    SPELL_DECOMPOSITION = 800856,
    SPELL_INCARNATION_OF_CHAOS = 570067,
    SPELL_INFINITE_KEEPER = 806312,
    SPELL_INFINITE_KEEPER_TRIGGER = 806314,
    SPELL_SHIFTING_CHAOS = 706059,
    SPELL_SHIFTING_CHAOS_BLAST = 801269,
    SPELL_GRAVITY_BOMB_EXPLOSION = 801282,
    SPELL_TEMPORAL_ANOMALY = 806315,
    SPELL_TEMPORAL_ANOMALY_HEAL = 807799,
    SPELL_INFINITE_SHIELD_HEAL = 520458,
    SPELL_CHRONOMANCER_CLASS_TUNING = 887010,
    SPELL_WAR_DRUMS_HEALING = 570759,
    SPELL_AEON_REND = 583248,
    SPELL_PURE_CHAOS = 807569,
    SPELL_TIME_LOOP = 807571,
    SPELL_TIME_LOOP_SHARD = 807989,
    SPELL_CAVERNS_OF_TIME = 520166,
    SPELL_CHRONOLOGICAL_BUFF = 542728,
    SPELL_TIMEREND = 801291
};

enum ChronomancerHastedPeriodKeys : uint32
{
    HASTED_PERIOD_KEY = 1,
    HASTED_FIRST_PERIOD_KEY = 2,
    HASTED_PERIOD_STEP_KEY = 3
};

constexpr uint32 ChronomancerSpellFamily = 28;
constexpr uint32 TimerendFamilyFlag1 = 0x01000000;
constexpr uint32 ChromaticShardFamilyFlag1 = 0x00001000;
constexpr uint32 ChromaticShardFamilyFlag2 = 0x02000000;
constexpr uint32 AnomalySpikeFamilyFlag0 = 0x08000000;
constexpr uint32 DiscordanceFamilyFlag0 = 0x02000000;
constexpr std::array<uint32, 5> EchoFragmentStackVisuals = {SPELL_ECHO_FRAGMENT_1_STACK, SPELL_ECHO_FRAGMENT_2_STACK,
    SPELL_ECHO_FRAGMENT_3_STACK, SPELL_ECHO_FRAGMENT_4_STACK, SPELL_ECHO_FRAGMENT_5_STACK};

Player* SecondaryChronomancer(Unit* unit)
{
    Player* player = unit ? unit->ToPlayer() : nullptr;
    return player && player->getClass() == CLASS_CHRONOMANCER && player->IsAlive() && player->IsInWorld()
        ? player : nullptr;
}

bool HasOwnTimerend(Unit const* target, ObjectGuid caster)
{
    for (AuraEffect const* effect : target->GetAuraEffectsByType(SPELL_AURA_PERIODIC_DAMAGE))
    {
        SpellInfo const* info = effect->GetSpellInfo();
        if (effect->GetCasterGUID() == caster && info->SpellFamilyName == ChronomancerSpellFamily &&
            (info->SpellFamilyFlags[1] & TimerendFamilyFlag1))
            return true;
    }
    return false;
}

bool IsChromaticShardOrAnomalySpike(SpellInfo const* info)
{
    if (info->SpellFamilyName != ChronomancerSpellFamily)
        return false;
    flag96 const& flags = info->SpellFamilyFlags;
    return ((flags[1] & ChromaticShardFamilyFlag1) && (flags[2] & ChromaticShardFamilyFlag2)) ||
        (flags[0] & AnomalySpikeFamilyFlag0);
}

bool IsDecomposition(uint32 id)
{
    return id == SPELL_DECOMPOSITION || (id >= 801028 && id <= 801033) || id == 802597;
}

bool IsChromaticShardRank(uint32 id)
{
    return id == SPELL_CHROMATIC_SHARD || (id >= 501836 && id <= 501840) || id == 574346 ||
        id == 567543 || id == 567544;
}

uint32 OwnedChromaticShardRank(Player const* player)
{
    uint32 owned = SPELL_CHROMATIC_SHARD;
    for (uint32 rank = SPELL_CHROMATIC_SHARD; rank; rank = sSpellMgr->GetNextSpellInChain(rank))
        if (player->HasSpell(rank))
            owned = rank;
    return owned;
}

void ResetChromaticShard(Player* player)
{
    for (auto const& [known, value] : player->GetSpellMap())
        if (value->State != PLAYERSPELL_REMOVED && IsChromaticShardRank(known))
        {
            player->RemoveSpellCooldown(known, true);
            if (SpellInfo const* shard = sSpellMgr->GetSpellInfo(known))
                if (uint32 category = shard->GetCategory())
                    player->RemoveCategoryCooldown(category);
        }
}

void SyncChromaticShardClientCooldown(Player* player, uint32 shardRank)
{
    player->SendClearCooldown(shardRank, player);
    if (uint32 const remaining = player->GetSpellCooldownDelay(shardRank))
    {
        WorldPacket data;
        player->BuildCooldownPacket(data, SPELL_COOLDOWN_FLAG_NONE, shardRank, remaining);
        player->SendDirectMessage(&data);
    }
}

void EruptInfiniteKeeper(Player* player, Unit* target)
{
    AuraEffect const* keeper = player->GetAuraEffect(SPELL_INFINITE_KEEPER, EFFECT_0);
    if (keeper && player->IsValidAttackTarget(target) && HasOwnTimerend(target, player->GetGUID()))
        player->CastSpell(target, SPELL_INFINITE_KEEPER_TRIGGER, true, nullptr, keeper);
}

void BreakFate(Player* player, Unit* target, uint32 damage)
{
    AuraEffect const* fatebreaker = player->GetAuraEffect(SPELL_FATEBREAKER, EFFECT_0);
    if (!fatebreaker || fatebreaker->GetAmount() <= 0)
        return;
    uint64 amount = uint64(damage) * uint64(fatebreaker->GetAmount()) / 100;
    if (amount)
        player->CastCustomSpell(SPELL_FATEBREAKER_DAMAGE, SPELLVALUE_BASE_POINT0,
            int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())), target, true, nullptr, fatebreaker);
}

void ReplicateShiftingChaos(Player* player, Unit* target, uint32 damage)
{
    AuraEffect* chaos = player->GetAuraEffect(SPELL_SHIFTING_CHAOS, EFFECT_0);
    if (!chaos || chaos->GetAmount() <= 0)
        return;
    uint64 amount = uint64(damage) * uint64(chaos->GetAmount()) / 100;
    if (!amount)
        return;
    TimePoint const now = GameTime::SteadyNow();
    if (chaos->GetBase()->IsProcOnCooldown(now))
        return;
    chaos->GetBase()->AddProcCooldown(now + Milliseconds(1000));
    player->CastCustomSpell(SPELL_SHIFTING_CHAOS_BLAST, SPELLVALUE_BASE_POINT0,
        int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())), target, true, nullptr, chaos);
}

void ReplicateMeltReality(Player* player, Unit* target, uint32 damage)
{
    SpellInfo const* value = sSpellMgr->GetSpellInfo(SPELL_MELT_COPY_VALUE);
    if (!value || !player || player->GetMap() != target->GetMap() || !player->InSamePhase(target) ||
        !player->IsValidAttackTarget(target))
        return;
    uint64 amount = uint64(damage) * std::max(0, value->Effects[EFFECT_0].CalcValue(player)) / 100;
    if (amount)
        player->CastCustomSpell(SPELL_MELT_COPY, SPELLVALUE_BASE_POINT0,
            int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())), target, true);
}

class aura_ascension_melt_reality_replication : public AuraScript
{
    PrepareAuraScript(aura_ascension_melt_reality_replication);

    bool CheckProc(ProcEventInfo& event)
    {
        Unit* caster = GetCaster();
        DamageInfo const* damage = event.GetDamageInfo();
        return caster && event.GetActor() == caster && !event.GetProcSpell() && damage && damage->GetDamage() &&
            GetTarget()->IsInWorld();
    }

    void Replicate(ProcEventInfo& event)
    {
        PreventDefaultAction();
        ReplicateMeltReality(SecondaryChronomancer(GetCaster()), GetTarget(), event.GetDamageInfo()->GetDamage());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_melt_reality_replication::CheckProc);
        OnProc += AuraProcFn(aura_ascension_melt_reality_replication::Replicate);
    }
};

class spell_ascension_melt_copy : public SpellScript
{
    PrepareSpellScript(spell_ascension_melt_copy);

    void Select(std::list<WorldObject*>& targets)
    {
        Unit* original = GetExplTargetUnit();
        targets.remove_if([original](WorldObject* object)
        {
            Unit* target = object ? object->ToUnit() : nullptr;
            return !target || target == original || !target->IsAlive();
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ascension_melt_copy::Select,
            EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

class aura_ascension_desynchronization : public AuraScript
{
    PrepareAuraScript(aura_ascension_desynchronization);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_RESYNCHRONIZATION}); }

    void End(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = SecondaryChronomancer(GetCaster());
        Unit* target = GetTarget();
        if (player && target->IsAlive() && target->IsInWorld() && player->GetMap() == target->GetMap() &&
            player->InSamePhase(target) && player->IsValidAttackTarget(target) &&
            GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEATH)
            player->CastSpell(target, SPELL_RESYNCHRONIZATION, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_desynchronization::End,
            EFFECT_0, SPELL_AURA_MOD_DISARM, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_infinite_shield : public AuraScript
{
    PrepareAuraScript(aura_ascension_infinite_shield);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_INFINITE_SHIELD_HEAL}); }

    void Heal(AuraEffect const* effect, ProcEventInfo&)
    {
        PreventDefaultAction();
        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget(), SPELL_INFINITE_SHIELD_HEAL, true, nullptr, effect);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(aura_ascension_infinite_shield::Heal,
            EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class aura_ascension_ahead_of_the_game : public AuraScript
{
    PrepareAuraScript(aura_ascension_ahead_of_the_game);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_AHEAD_COUNTER, SPELL_AHEAD_POWER}); }

    bool Check(ProcEventInfo& event)
    {
        Unit* owner = GetTarget();
        if (!SecondaryChronomancer(owner) || event.GetActor() != owner)
            return false;
        if (event.GetDamageInfo() && event.GetDamageInfo()->GetDamage())
        {
            Unit* victim = event.GetActionTarget();
            return victim && victim != owner && !owner->IsFriendlyTo(victim);
        }
        return event.GetHealInfo() && event.GetHealInfo()->GetEffectiveHeal();
    }

    void Count(AuraEffect const*, ProcEventInfo&)
    {
        PreventDefaultAction();
        Unit* player = GetTarget();
        player->CastSpell(player, SPELL_AHEAD_COUNTER, true);
        if (Aura const* counter = player->GetAura(SPELL_AHEAD_COUNTER, player->GetGUID());
            counter && counter->GetStackAmount() >= 10)
        {
            player->RemoveAurasDueToSpell(SPELL_AHEAD_COUNTER, player->GetGUID());
            player->CastSpell(player, SPELL_AHEAD_POWER, true);
        }
    }

    void Clear(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_AHEAD_COUNTER, GetTarget()->GetGUID());
        GetTarget()->RemoveAurasDueToSpell(SPELL_AHEAD_POWER, GetTarget()->GetGUID());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_ahead_of_the_game::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_ahead_of_the_game::Count,
            EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_ahead_of_the_game::Clear,
            EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_ripple_release : public AuraScript
{
    PrepareAuraScript(aura_ascension_ripple_release);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_RIPPLE_CHARGE, SPELL_RIPPLE_HEAL}); }

    void Start(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_RIPPLE_CHARGE, GetTarget()->GetGUID());
    }

    void End(AuraEffect const*, AuraEffectHandleModes)
    {
        Unit* player = GetTarget();
        AuraEffect const* timer = GetEffect(EFFECT_1);
        if (SecondaryChronomancer(player) && player == GetCaster() && timer && timer->GetTickNumber() >= 6 &&
            GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEATH)
            player->CastSpell(player, SPELL_RIPPLE_HEAL, true);
        player->RemoveAurasDueToSpell(SPELL_RIPPLE_CHARGE, player->GetGUID());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_ripple_release::Start,
            EFFECT_0, SPELL_AURA_MECHANIC_IMMUNITY_MASK, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_ripple_release::End,
            EFFECT_0, SPELL_AURA_MECHANIC_IMMUNITY_MASK, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_echo_duration : public AuraScript
{
    PrepareAuraScript(aura_ascension_echo_duration);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_ECHO_DURATION, SPELL_ECHO_FRAGMENT_1_STACK, SPELL_ECHO_FRAGMENT_2_STACK,
            SPELL_ECHO_FRAGMENT_3_STACK, SPELL_ECHO_FRAGMENT_4_STACK, SPELL_ECHO_FRAGMENT_5_STACK});
    }

    bool Load() override
    {
        return GetCaster() == GetUnitOwner() && GetCaster() && GetCaster()->IsPlayer() &&
            GetCaster()->getClass() == CLASS_CHRONOMANCER;
    }

    void Sync(AuraEffect const*, AuraEffectHandleModes)
    {
        Unit* player = GetTarget();
        Aura* companion = player->GetAura(SPELL_ECHO_DURATION, player->GetGUID());
        if (!companion)
            companion = player->AddAura(SPELL_ECHO_DURATION, player);
        if (companion && companion->GetStackAmount() != GetStackAmount())
            companion->SetStackAmount(GetStackAmount());
        ShowStackVisual(player);
    }

    void ShowStackVisual(Unit* player)
    {
        std::size_t const shown = std::clamp<std::size_t>(GetStackAmount(), 1, EchoFragmentStackVisuals.size());
        uint32 const visual = EchoFragmentStackVisuals[shown - 1];
        for (uint32 other : EchoFragmentStackVisuals)
            if (other != visual)
                player->RemoveAurasDueToSpell(other, player->GetGUID());
        Aura* aura = player->GetAura(visual, player->GetGUID());
        if (!aura)
            aura = player->AddAura(visual, player);
        if (!aura)
            return;
        aura->SetMaxDuration(GetAura()->GetMaxDuration());
        aura->SetDuration(GetAura()->GetDuration());
    }

    void Clear(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ECHO_DURATION, GetTarget()->GetGUID());
        for (uint32 visual : EchoFragmentStackVisuals)
            GetTarget()->RemoveAurasDueToSpell(visual, GetTarget()->GetGUID());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_echo_duration::Sync,
            EFFECT_0, SPELL_AURA_ADD_FLAT_MODIFIER, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_echo_duration::Clear,
            EFFECT_0, SPELL_AURA_ADD_FLAT_MODIFIER, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_temporal_anomaly : public AuraScript
{
    PrepareAuraScript(aura_ascension_temporal_anomaly);
    uint64 _absorbed = 0;

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SPELL_TEMPORAL_ANOMALY && info->SpellFamilyName == ChronomancerSpellFamily &&
            info->Effects[EFFECT_0].IsAura(SPELL_AURA_SCHOOL_ABSORB) &&
            ValidateSpellInfo({SPELL_TEMPORAL_ANOMALY_HEAL});
    }

    bool Load() override
    {
        return GetCaster() == GetUnitOwner() && SecondaryChronomancer(GetCaster());
    }

    void Amount(AuraEffect const*, int32& amount, bool& recalculate)
    {
        amount = -1;
        recalculate = false;
    }

    void Absorb(AuraEffect*, DamageInfo& damage, uint32& amount)
    {
        uint32 const percent = uint32(std::clamp(GetSpellInfo()->Effects[EFFECT_0].MiscValueB, 0, 100));
        amount = uint32(uint64(damage.GetDamage()) * percent / 100);
    }

    void Store(AuraEffect*, DamageInfo&, uint32& amount)
    {
        _absorbed = std::min<uint64>(_absorbed + amount, std::numeric_limits<int32>::max());
    }

    void Release(AuraEffect const* effect, AuraEffectHandleModes)
    {
        Unit* owner = GetTarget();
        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE && owner->IsAlive() && _absorbed)
            owner->CastCustomSpell(SPELL_TEMPORAL_ANOMALY_HEAL, SPELLVALUE_BASE_POINT0,
                int32(_absorbed), owner, TRIGGERED_FULL_MASK, nullptr, effect);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_ascension_temporal_anomaly::Amount,
            EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(aura_ascension_temporal_anomaly::Absorb, EFFECT_0);
        AfterEffectAbsorb += AuraEffectAbsorbFn(aura_ascension_temporal_anomaly::Store, EFFECT_0);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_temporal_anomaly::Release,
            EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_aeon_rend : public AuraScript
{
    PrepareAuraScript(aura_ascension_aeon_rend);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_CHROMATIC_SHARD}); }

    bool CheckProc(ProcEventInfo& event)
    {
        SpellInfo const* shard = event.GetSpellInfo();
        return shard && IsChromaticShardRank(shard->Id);
    }

    void Restrike(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        Unit* target = event.GetActionTarget();
        SpellInfo const* shard = event.GetSpellInfo();
        if (!target || !shard || !IsChromaticShardRank(shard->Id))
            return;
        uint32 const shardRank = shard->Id;
        Unit* owner = GetTarget();
        owner->CastSpell(target, shardRank, true, nullptr, effect);
        if (Player* player = owner->ToPlayer(); player && !player->GetSpellCooldownDelay(shardRank))
            player->SendClearCooldown(shardRank, player);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_aeon_rend::CheckProc);
        OnEffectProc += AuraEffectProcFn(aura_ascension_aeon_rend::Restrike, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class spell_ascension_time_loop_shard : public SpellScript
{
    PrepareSpellScript(spell_ascension_time_loop_shard);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_CHROMATIC_SHARD}); }

    void Fire(SpellEffIndex effIndex)
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;
        PreventHitDefaultEffect(effIndex);
        if (Unit* target = GetExplTargetUnit())
        {
            uint32 const shardRank = OwnedChromaticShardRank(player);
            player->CastSpell(target, shardRank,
                TriggerCastFlags(TRIGGERED_FULL_MASK &
                    ~(TRIGGERED_NO_PERIODIC_RESET | TRIGGERED_DISALLOW_PROC_EVENTS)));
            SyncChromaticShardClientCooldown(player, shardRank);
        }
    }

    void Suppress(SpellEffIndex effIndex)
    {
        if (GetCaster()->IsPlayer())
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_ascension_time_loop_shard::Fire, EFFECT_0, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_time_loop_shard::Suppress, EFFECT_0,
            SPELL_EFFECT_TRIGGER_SPELL);
    }
};

class spell_ascension_arc_collision_extra_targets : public SpellScript
{
    PrepareSpellScript(spell_ascension_arc_collision_extra_targets);

    void ExcludePrimary(std::list<WorldObject*>& targets)
    {
        if (Unit* primary = GetExplTargetUnit())
            targets.remove(primary);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ascension_arc_collision_extra_targets::ExcludePrimary, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

class aura_ascension_infinite_keeper_vortex : public AuraScript
{
    PrepareAuraScript(aura_ascension_infinite_keeper_vortex);

    bool CheckTarget(Unit* target)
    {
        return GetAura()->GetApplicationOfTarget(target->GetGUID()) ||
            GetAura()->GetApplicationMap().size() < GetSpellInfo()->MaxAffectedTargets;
    }

    void Register() override
    {
        DoCheckAreaTarget += AuraCheckAreaTargetFn(aura_ascension_infinite_keeper_vortex::CheckTarget);
    }
};

class chronomancer_secondary_casts : public AllSpellScript
{
public:
    chronomancer_secondary_casts() : AllSpellScript("chronomancer_secondary_casts", {ALLSPELLHOOK_ON_CAST}) { }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        if (SecondaryChronomancer(caster) && !spell->IsTriggered() && info->Id == SPELL_ARC_COLLISION)
            caster->RemoveAurasDueToSpell(SPELL_ECHO_FRAGMENT, caster->GetGUID());
        if (Player* player = SecondaryChronomancer(caster); player && !spell->IsTriggered())
        {
            if (IsDecomposition(info->Id))
            {
                uint32 fragments = 0;
                if (Aura* echo = player->GetAura(SPELL_ECHO_FRAGMENT, player->GetGUID()))
                    fragments = echo->GetStackAmount();
                if (fragments)
                {
                    player->RemoveAurasDueToSpell(SPELL_ECHO_FRAGMENT, player->GetGUID());
                    spell->SetScriptValue(SPELL_ECHO_FRAGMENT, fragments);
                }
            }
            if (info->Id == SPELL_INCARNATION_OF_CHAOS)
                ResetChromaticShard(player);
            if (info->SpellFamilyName == ChronomancerSpellFamily &&
                (info->SpellFamilyFlags[0] & DiscordanceFamilyFlag0) && player->HasAura(SPELL_CAVERNS_OF_TIME))
                player->CastSpell(player, SPELL_ECHO_FRAGMENT, true);
            if (IsChromaticShardRank(info->Id))
            {
                player->RemoveAurasDueToSpell(SPELL_CHROMATIC_SHARD_CAST_TIME, player->GetGUID());
                if (Aura* incarnation = player->GetAura(SPELL_INCARNATION_OF_CHAOS, player->GetGUID());
                    incarnation && incarnation->GetScriptValue(SPELL_CHROMATIC_SHARD))
                {
                    incarnation->SetScriptValue(SPELL_CHROMATIC_SHARD, 0);
                    ResetChromaticShard(player);
                }
            }
        }
    }
};

class chronomancer_secondary_hits : public AllSpellScript
{
public:
    chronomancer_secondary_hits() : AllSpellScript("chronomancer_secondary_hits", {ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32 damage, uint32, bool) override
    {
        Player* player = SecondaryChronomancer(spell->GetCaster());
        if (!player || !target || !target->IsInWorld())
            return;
        SpellInfo const* info = spell->GetSpellInfo();
        if (info->Id == SPELL_INCARNATION_OF_CHAOS)
        {
            if (target == player && miss == SPELL_MISS_NONE)
                if (Aura* incarnation = player->GetAura(SPELL_INCARNATION_OF_CHAOS, player->GetGUID()))
                    incarnation->SetScriptValue(SPELL_CHROMATIC_SHARD, 1);
            return;
        }
        if (target == player || miss != SPELL_MISS_NONE)
            return;
        if (damage && info->Id == SPELL_ANOMALY_SPIKE && player->HasSpell(SPELL_CHROMATIC_SHARD))
            player->CastSpell(player, SPELL_CHROMATIC_SHARD_CAST_TIME, true);
        if (damage && info->Id == SPELL_ANOMALY_SPIKE)
            BreakFate(player, target, damage);
        if (sSpellMgr->GetFirstSpellInChain(info->Id) == SPELL_UNMAKE)
            EruptInfiniteKeeper(player, target);
        else if (damage && IsChromaticShardOrAnomalySpike(info))
            ReplicateShiftingChaos(player, target, damage);
        if (IsDecomposition(info->Id))
        {
            uint64 fragments = spell->GetScriptValue(SPELL_ECHO_FRAGMENT);
            SpellInfo const* echo = sSpellMgr->GetSpellInfo(SPELL_ECHO_FRAGMENT);
            if (fragments && echo)
                if (Aura* dot = target->GetAura(info->Id, player->GetGUID()))
                    if (AuraEffect* effect = dot->GetEffect(EFFECT_0))
                    {
                        int64 amount = int64(effect->GetAmount()) *
                            (100 + int64(echo->Effects[EFFECT_0].CalcValue(player)) * int64(fragments)) / 100;
                        effect->ChangeAmount(int32(std::clamp(amount, int64(INT32_MIN / 2), int64(INT32_MAX / 2))));
                    }
        }
    }
};

class chronomancer_secondary_metadata : public GlobalScript
{
public:
    chronomancer_secondary_metadata() : GlobalScript("chronomancer_secondary_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id == SPELL_CHRONOLOGICAL_BUFF && info->SpellFamilyName == ChronomancerSpellFamily &&
            info->Effects[EFFECT_0].IsAura(SPELL_AURA_ADD_PCT_MODIFIER))
            info->ProcCharges = 1;
        if (info->Id == SPELL_GRAVITY_BOMB_EXPLOSION && info->SpellFamilyName == ChronomancerSpellFamily &&
            info->DmgClass == SPELL_DAMAGE_CLASS_MAGIC && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE)
            info->UseRangedAttackPowerForDamage = true;
        if (info->Id == SPELL_TEMPORAL_ANOMALY_HEAL && info->SpellFamilyName == ChronomancerSpellFamily &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_HEAL)
        {
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AttributesEx6 |= SPELL_ATTR6_IGNORE_HEALTH_MODIFIERS;
            info->AscensionInheritsResolvedAmount = true;
            info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
        }
        if (info->Id == SPELL_MELT_COPY && info->SpellFamilyName == 28)
        {
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
            info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
        }
        if ((info->Id == SPELL_SHIFTING_CHAOS_BLAST || info->Id == SPELL_FATEBREAKER_DAMAGE) &&
            info->SpellFamilyName == ChronomancerSpellFamily)
        {
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AscensionInheritsResolvedAmount = true;
            if (info->Id == SPELL_SHIFTING_CHAOS_BLAST)
                info->AscensionInheritsPowerScaling = true;
            info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
        }
        if ((info->Id == SPELL_INFINITE_KEEPER || info->Id == SPELL_SHIFTING_CHAOS ||
            info->Id == SPELL_FATEBREAKER) && info->SpellFamilyName == ChronomancerSpellFamily)
        {
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
            info->Effects[EFFECT_0].TriggerSpell = 0;
        }
        if (info->Id == SPELL_CAVERNS_OF_TIME && info->Effects[EFFECT_1].IsAura(SPELL_AURA_PROC_TRIGGER_SPELL) &&
            info->Effects[EFFECT_1].TriggerSpell == SPELL_ECHO_FRAGMENT)
        {
            info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
            info->Effects[EFFECT_1].TriggerSpell = 0;
        }
        if (info->Id == SPELL_ANOMALY_SPIKE && info->SpellFamilyName == ChronomancerSpellFamily &&
            info->Effects[EFFECT_1].Effect == SPELL_EFFECT_TRIGGER_SPELL &&
            info->Effects[EFFECT_1].TriggerSpell == SPELL_FATEBREAKER_DAMAGE)
            info->Effects[EFFECT_1].Effect = 0;
        if (info->Id == SPELL_ECHO_DURATION || info->Id == SPELL_AHEAD_COUNTER || info->Id == SPELL_RIPPLE_CHARGE ||
            std::find(EchoFragmentStackVisuals.begin(), EchoFragmentStackVisuals.end(), info->Id) !=
                EchoFragmentStackVisuals.end())
        {
            info->AttributesCu &= ~SPELL_ATTR0_CU_FORCE_AURA_SAVING;
            info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
        }
        if (info->Id == SPELL_TIME_LOOP && info->SpellFamilyName == ChronomancerSpellFamily &&
            info->Effects[EFFECT_2].IsAura(SPELL_AURA_ALLOW_ONLY_ABILITY))
            info->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_DUMMY;
        if (info->Id == SPELL_TIME_LOOP && info->SpellFamilyName == ChronomancerSpellFamily && info->IsChanneled())
            info->AttributesEx5 |= SPELL_ATTR5_ALLOW_ACTION_DURING_CHANNEL;
        if (IsChromaticShardRank(info->Id))
            info->InterruptFlags |= SPELL_INTERRUPT_FLAG_MOVEMENT;
        if (info->SpellFamilyName == ChronomancerSpellFamily && info->HasAttribute(SPELL_ATTR5_NO_PARTIAL_RESISTS))
            info->AttributesEx4 |= SPELL_ATTR4_NO_CAST_LOG;
        if (info->Id == SPELL_BRONZE_TIMEWAYS && info->SpellFamilyName == ChronomancerSpellFamily)
            for (SpellEffectInfo& effect : info->Effects)
                if (effect.IsAura(SPELL_AURA_PROC_TRIGGER_SPELL) && effect.TriggerSpell == SPELL_ENDLESS_SANDS)
                {
                    effect.ApplyAuraName = SPELL_AURA_DUMMY;
                    effect.TriggerSpell = 0;
                }
        if (info->Id == SPELL_RIPPLE_HEAL && info->SpellFamilyName == ChronomancerSpellFamily &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_HEAL)
            info->Effects[EFFECT_0].BonusMultiplier = (1.5f / 3.5f) * 1.88f;
        if (info->Id == SPELL_INFINITE_SHIELD_HEAL && info->SpellFamilyName == ChronomancerSpellFamily)
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
    }
};

class chronomancer_infinite_shield_heal : public AllSpellScript
{
public:
    chronomancer_infinite_shield_heal() : AllSpellScript("chronomancer_infinite_shield_heal",
        {ALLSPELLHOOK_ON_CALCULATED_TARGET}) { }

    void OnSpellCalculatedTarget(Spell* spell, Unit* target, TargetInfo& hit) override
    {
        if (!target || hit.missCondition != SPELL_MISS_NONE || hit.damage > 0)
            return;
        SpellInfo const* info = spell->GetSpellInfo();
        if (!info || info->Id != SPELL_INFINITE_SHIELD_HEAL ||
            info->SpellFamilyName != ChronomancerSpellFamily)
            return;
        Unit* caster = spell->GetOriginalCaster() ? spell->GetOriginalCaster() : spell->GetCaster();
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_CHRONOMANCER)
            return;
        int32 const base = std::max(0, info->Effects[EFFECT_0].CalcValue(player));
        AscensionBattlegroundCombat::StatTermScope const scope(player, player, target, info, EFFECT_0);
        AscensionBattlegroundCombat::StatTermReader const terms(player, info, EFFECT_0);
        int32 const sp = std::max(0, terms.SpellPower(info->GetSchoolMask()));
        float const levelPenalty = player->CalculateLevelPenalty(info);
        int64 const bonus = int64(std::lround(double(sp) * 0.28 * double(levelPenalty)));
        float doneMod = player->GetTotalAuraMultiplier(SPELL_AURA_MOD_HEALING_DONE_PERCENT,
            [](AuraEffect const* aurEff) { return aurEff->GetId() != SPELL_CHRONOMANCER_CLASS_TUNING; });
        if (AuraEffect const* drums = player->GetAuraEffect(SPELL_WAR_DRUMS_HEALING, EFFECT_0))
            AddPct(doneMod, drums->GetAmount());
        doneMod *= player->GetTotalAuraMultiplier(
            SPELL_AURA_ASCENSION_MOD_HEALING_DONE_VERSUS_AURASTATE,
            [target](AuraEffect const* aurEff)
            {
                return target->HasAuraState(AuraStateType(aurEff->GetMiscValue()));
            });
        double const raw = double(std::max<int64>(0, int64(base) + bonus)) * double(std::max(0.0f, doneMod));
        uint32 const beforeTaken = uint32(std::clamp(int64(std::llround(raw)), int64(0),
            int64(std::numeric_limits<int32>::max())));
        uint32 const afterTaken = target->SpellHealingBonusTaken(player, info, beforeTaken, HEAL);
        hit.damageBeforeTakenMods = -int32(std::min<uint32>(beforeTaken,
            uint32(std::numeric_limits<int32>::max())));
        hit.damage = -int32(std::min<uint32>(afterTaken, uint32(std::numeric_limits<int32>::max())));
    }
};

SpellInfo const* ActiveTimeLoop(Player const* player, Spell const* checked)
{
    if (AuraEffect const* loop = player->GetAuraEffect(SPELL_TIME_LOOP, EFFECT_2))
        return loop->GetSpellInfo();
    Spell const* channel = player->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    if (channel && channel != checked && channel->GetSpellInfo()->Id == SPELL_TIME_LOOP &&
        channel->getState() != SPELL_STATE_FINISHED)
        return channel->GetSpellInfo();
    return nullptr;
}

class chronomancer_time_loop_lock : public AllSpellScript
{
public:
    chronomancer_time_loop_lock() : AllSpellScript("chronomancer_time_loop_lock",
        {ALLSPELLHOOK_ON_SPELL_CHECK_CAST, ALLSPELLHOOK_ON_PREPARE}) { }

    void OnSpellCheckCast(Spell* spell, bool strict, SpellCastResult& result) override
    {
        if (result != SPELL_CAST_OK)
            return;
        Player* player = spell->GetCaster() ? spell->GetCaster()->ToPlayer() : nullptr;
        SpellInfo const* info = spell->GetSpellInfo();
        if (!info)
            return;
        if (strict && player && info->Id == SPELL_TIME_LOOP)
        {
            if (SpellInfo const* triggeredBy = spell->GetTriggeredByAuraSpellInfo();
                triggeredBy && triggeredBy->Id == SPELL_PURE_CHAOS)
            {
                Aura const* pureChaos = player->GetAura(SPELL_PURE_CHAOS);
                if (ActiveTimeLoop(player, spell) ||
                    (pureChaos && pureChaos->IsProcOnCooldown(GameTime::SteadyNow())))
                    result = SPELL_FAILED_DONT_REPORT;
                return;
            }
        }
        SpellInfo const* loop = player ? ActiveTimeLoop(player, spell) : nullptr;
        if (!loop)
            return;
        if (info->HasAttribute(SPELL_ATTR0_PASSIVE) ||
            spell->HasTriggeredCastFlag(TRIGGERED_IGNORE_CASTER_AURASTATE) || spell->IsNextMeleeSwingSpell() ||
            info->IsAffected(loop->SpellFamilyName, loop->Effects[EFFECT_2].SpellClassMask))
            return;
        result = SPELL_FAILED_SPELL_IN_PROGRESS;
    }

    void OnSpellPrepare(Spell* spell, Unit* caster, SpellInfo const* info) override
    {
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (!player || !info || info->Id != SPELL_TIME_LOOP)
            return;
        if (SpellInfo const* triggeredBy = spell->GetTriggeredByAuraSpellInfo();
            triggeredBy && triggeredBy->Id == SPELL_PURE_CHAOS)
        {
            if (Aura* pureChaos = player->GetAura(SPELL_PURE_CHAOS))
                pureChaos->AddProcCooldown(GameTime::SteadyNow() + Milliseconds(3000));
        }
    }
};

class chronomancer_time_loop_channel : public AllSpellScript
{
public:
    chronomancer_time_loop_channel() : AllSpellScript("chronomancer_time_loop_channel", {ALLSPELLHOOK_ON_CAST}) { }

    void OnSpellCast(Spell*, Unit* caster, SpellInfo const* info, bool) override
    {
        Player* player = caster && info->Id == SPELL_TIME_LOOP ? caster->ToPlayer() : nullptr;
        Spell const* generic = player ? player->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
        if (generic && !IsChromaticShardRank(generic->GetSpellInfo()->Id))
            player->InterruptSpell(CURRENT_GENERIC_SPELL, false);
    }
};

bool IsCorrectTheMistake(uint32 id)
{
    return sSpellMgr->GetFirstSpellInChain(id) == SPELL_CORRECT_THE_MISTAKE;
}

class chronomancer_bronze_timeways : public AllSpellScript
{
public:
    chronomancer_bronze_timeways() : AllSpellScript("chronomancer_bronze_timeways", {ALLSPELLHOOK_ON_CAST}) { }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        Player* player = SecondaryChronomancer(caster);
        if (!player || spell->IsTriggered() || !IsCorrectTheMistake(info->Id))
            return;
        Aura const* talent = player->GetAura(SPELL_BRONZE_TIMEWAYS, player->GetGUID());
        if (!talent)
            return;
        for (SpellEffectInfo const& effect : talent->GetSpellInfo()->GetEffects())
            if (effect.IsAura(SPELL_AURA_DUMMY))
                player->CastSpell(player, SPELL_ENDLESS_SANDS, true);
    }
};

void CutCooldownByFullCooldownPct(Player* player, uint32 spellId, int32 pct)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!info || pct <= 0)
        return;
    uint32 remaining = 0;
    for (uint32 rank = sSpellMgr->GetFirstSpellInChain(spellId); rank; rank = sSpellMgr->GetNextSpellInChain(rank))
        remaining = std::max(remaining, player->GetSpellCooldownDelay(rank));
    if (!remaining)
        return;
    if (int32 const cut = int32(CalculatePct(info->GetRecoveryTime(), std::min(pct, 100))))
        ModifyAscensionCooldown(player, spellId, -cut, false);
}

class chronomancer_converge_the_infinite : public AllSpellScript
{
public:
    chronomancer_converge_the_infinite() : AllSpellScript("chronomancer_converge_the_infinite",
        {ALLSPELLHOOK_ON_BEFORE_EFFECTS, ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellBeforeEffects(Spell* spell, Unit* caster, SpellInfo const* info) override
    {
        if (!SecondaryChronomancer(caster) || spell->IsTriggered() || !IsCorrectTheMistake(info->Id))
            return;
        if (Aura* aura = caster->GetAura(SPELL_CONVERGE_THE_INFINITE_BUFF);
            aura && spell->m_appliedMods.contains(aura))
            spell->SetScriptValue(SPELL_CONVERGE_THE_INFINITE_BUFF, 1);
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32, uint32, bool) override
    {
        Player* player = SecondaryChronomancer(spell->GetCaster());
        if (!player || !target || miss != SPELL_MISS_NONE ||
            !spell->GetScriptValue(SPELL_CONVERGE_THE_INFINITE_BUFF))
            return;
        SpellInfo const* cut = sSpellMgr->GetSpellInfo(SPELL_CONVERGE_THE_INFINITE_CUT);
        if (!cut || cut->Effects[EFFECT_0].MiscValue <= 0)
            return;
        CutCooldownByFullCooldownPct(player, uint32(cut->Effects[EFFECT_0].MiscValue),
            cut->Effects[EFFECT_0].CalcValue(player));
    }
};

bool IsTimerend(uint32 id)
{
    return sSpellMgr->GetFirstSpellInChain(id) == SPELL_TIMEREND;
}

bool HasHastedPeriod(uint32 id)
{
    return IsTimerend(id) || sSpellMgr->GetFirstSpellInChain(id) == SPELL_MELT_REALITY;
}

int32 HastedPeriod(Unit const* caster, AuraEffect const* effect)
{
    int32 const amplitude = effect->GetAmplitude();
    SpellInfo const* info = effect->GetSpellInfo();
    if (caster->HasAuraTypeWithAffectMask(SPELL_AURA_PERIODIC_HASTE, info) ||
        info->HasAttribute(SPELL_ATTR5_SPELL_HASTE_AFFECTS_PERIODIC))
        return amplitude;
    return std::max(1, int32(amplitude * caster->GetFloatValue(UNIT_MOD_CAST_SPEED)));
}

void StartDecompositionSchedule(Aura* aura, AuraEffect* effect, int32 firstPeriod)
{
    int32 const lifespan = std::max(1, aura->GetMaxDuration());
    int32 const steps = std::max(1, int32(std::lround(double(lifespan) / firstPeriod)));
    aura->SetScriptValue(HASTED_FIRST_PERIOD_KEY, uint64(firstPeriod));
    aura->SetScriptValue(HASTED_PERIOD_STEP_KEY, uint64(std::max(1, firstPeriod / steps)));
    aura->SetScriptValue(HASTED_PERIOD_KEY, uint64(firstPeriod));
    effect->ResetTicks();
    effect->SetPeriodicTimer(firstPeriod);
}

int32 NextDecompositionPeriod(Aura const* aura, int32 tickElapsed)
{
    int64 const lifespan = aura->GetMaxDuration();
    int32 const firstPeriod = int32(aura->GetScriptValue(HASTED_FIRST_PERIOD_KEY));
    int32 const current = int32(aura->GetScriptValue(HASTED_PERIOD_KEY));
    if (int64(tickElapsed) * 4 >= lifespan * 3)
        return std::max(1, firstPeriod / 3);
    if (int64(tickElapsed) * 2 >= lifespan)
        return current;
    return std::max(1, current - int32(aura->GetScriptValue(HASTED_PERIOD_STEP_KEY)));
}

class chronomancer_hasted_periods : public UnitScript
{
public:
    chronomancer_hasted_periods() : UnitScript("chronomancer_hasted_periods", true,
        {UNITHOOK_ON_AURA_APPLY, UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK}) { }

    void OnAuraApply(Unit*, Aura* aura) override
    {
        if (!aura)
            return;
        bool const decomposition = IsDecomposition(aura->GetId());
        if (!decomposition && !HasHastedPeriod(aura->GetId()))
            return;
        Unit* caster = aura->GetCaster();
        AuraEffect* effect = aura->GetEffect(EFFECT_0);
        if (!caster || !effect || effect->GetAuraType() != SPELL_AURA_PERIODIC_DAMAGE || effect->GetAmplitude() <= 0)
            return;
        int32 const period = HastedPeriod(caster, effect);
        if (decomposition)
        {
            StartDecompositionSchedule(aura, effect, period);
            return;
        }
        bool const refreshed = aura->GetScriptValue(HASTED_PERIOD_KEY) != 0;
        aura->SetScriptValue(HASTED_PERIOD_KEY, uint64(period));
        effect->ResetTicks();
        effect->SetPeriodicTimer(refreshed ? std::min(effect->GetPeriodicTimer(), period) : period);
    }

    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32&, SpellInfo const* info) override
    {
        if (!target || !attacker || !info)
            return;
        bool const decomposition = IsDecomposition(info->Id);
        if (!decomposition && !HasHastedPeriod(info->Id))
            return;
        Aura* aura = target->GetAura(info->Id, attacker->GetGUID());
        AuraEffect* effect = aura ? aura->GetEffect(EFFECT_0) : nullptr;
        if (!effect || !aura->GetScriptValue(HASTED_PERIOD_KEY))
            return;
        int32 const overdue = effect->GetPeriodicTimer() - effect->GetAmplitude();
        int32 next = int32(aura->GetScriptValue(HASTED_PERIOD_KEY));
        if (decomposition)
        {
            next = NextDecompositionPeriod(aura, aura->GetMaxDuration() - aura->GetDuration() + overdue);
            aura->SetScriptValue(HASTED_PERIOD_KEY, uint64(next));
        }
        if (overdue + next > aura->GetDuration())
        {
            effect->SetPeriodicTimer(aura->GetDuration() + effect->GetAmplitude());
            return;
        }
        effect->ResetTicks();
        effect->SetPeriodicTimer(overdue + next);
    }
};

class chronomancer_timerend_lifespan : public AllSpellScript
{
public:
    chronomancer_timerend_lifespan() : AllSpellScript("chronomancer_timerend_lifespan",
        {ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32, uint32, bool) override
    {
        Unit* caster = spell->GetOriginalCaster();
        SpellInfo const* info = spell->GetSpellInfo();
        if (!caster || !target || miss != SPELL_MISS_NONE || !IsTimerend(info->Id) ||
            !caster->HasDurationShorteningPeriodicHaste(info))
            return;
        if (Aura* aura = target->GetAura(info->Id, caster->GetGUID()))
            if (int32 const lifespan = aura->CalcMaxDuration(caster); lifespan > aura->GetMaxDuration())
            {
                aura->SetMaxDuration(lifespan);
                aura->SetDuration(lifespan);
            }
    }
};
}

void AddSC_AscensionChronomancerSecondary()
{
    new chronomancer_secondary_casts();
    new chronomancer_secondary_hits();
    new chronomancer_secondary_metadata();
    new chronomancer_infinite_shield_heal();
    new chronomancer_time_loop_lock();
    new chronomancer_time_loop_channel();
    new chronomancer_bronze_timeways();
    new chronomancer_converge_the_infinite();
    new chronomancer_hasted_periods();
    new chronomancer_timerend_lifespan();
    RegisterSpellScript(spell_ascension_melt_copy);
    RegisterSpellScript(aura_ascension_melt_reality_replication);
    RegisterSpellScript(aura_ascension_desynchronization);
    RegisterSpellScript(aura_ascension_infinite_shield);
    RegisterSpellScript(aura_ascension_ahead_of_the_game);
    RegisterSpellScript(aura_ascension_ripple_release);
    RegisterSpellScript(aura_ascension_echo_duration);
    RegisterSpellScript(aura_ascension_temporal_anomaly);
    RegisterSpellScript(aura_ascension_aeon_rend);
    RegisterSpellScript(spell_ascension_time_loop_shard);
    RegisterSpellScript(spell_ascension_arc_collision_extra_targets);
    RegisterSpellScript(aura_ascension_infinite_keeper_vortex);
}
