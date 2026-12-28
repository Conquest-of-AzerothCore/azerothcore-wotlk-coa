/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionReaperTalents.h"
#include "AllCreatureScript.h"
#include "CellImpl.h"
#include "GridNotifiersImpl.h"
#include "Item.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Random.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <array>
#include <limits>
#include <list>

namespace
{
enum ReaperTalentSpells : uint32
{
    SPELL_HARVESTER_AMOUNT = 500283,
    SPELL_BLOOD_HARVEST = 504565,
    SPELL_UNDERWALK = 800797,
    SPELL_REAPER_STEALTH_GHOST_VISUAL = 414054,
    SPELL_BEYOND_THE_VEIL = 804053,
    SPELL_BEYOND_THE_VEIL_BUFF = 560591,
    SPELL_FROM_THE_SHADOWS = 561099,
    SPELL_FROM_THE_SHADOWS_CRIT = 561128,
    SPELL_REAPED_SOUL = 500363,
    SPELL_SOUL_CAPTURED = 572887,
    SPELL_SPECTRAL_WARDEN = 805716,
    SPELL_WARDEN_OF_THE_LOST = 707116,
    SPELL_SOUL_SPLINTERS = 805719,
    SPELL_SOUL_SPLINTER = 805720,
    SPELL_PAINBRINGER = 680995,
    SPELL_PAINBRINGER_APPLY = 520533,
    SPELL_PAINBRINGER_EXTEND = 520877,
    SPELL_MASOCHISTIC_RAGE = 570097,
    SPELL_BLOOD_FRENZY_TALENT = 707899,
    SPELL_BLOOD_FRENZY = 803039,
    SPELL_HARVEST_TIME_LOW = 704188,
    SPELL_HARVEST_TIME = 803995,
    SPELL_SOUL_HARVEST_TALENT = 504012,
    SPELL_SOUL_HARVEST = 573050,
    SPELL_SPIRIT_CULLING = 301986,
    SPELL_SPECTRAL_SCYTHE = 500576,
    SPELL_SPECTRAL_SCYTHE_SUMMON = 500484,
    SPELL_FATESEALER = 705442,
    SPELL_FATESEALER_PROTECTION = 705443,
    SPELL_EATER_OF_SOULS = 805181,
    SPELL_EATER_OF_SOULS_PROTECTION = 805182,
    SPELL_DAMNED = 706786,
    SPELL_DAMNED_HASTE = 560420,
    SPELL_PURGATORY = 504046,
    SPELL_PURGATORY_DAMAGE = 504047,
    SPELL_ESSENCE_INVIGORATION = 805186,
    SPELL_ESSENCE_INVIGORATION_HEAL = 805187,
    SPELL_WEAKENED_SOULS = 92146,
    SPELL_TORMENTOR = 92147,
    SPELL_TORMENTOR_COOLDOWN = 504558,
    SPELL_TORMENTED_SOULS = 500483,
    SPELL_WEAKENED_SOUL = 803433,
    SPELL_LIFE_TAP = 706788,
    SPELL_SPECTRAL_SMASH = 500492,
    SPELL_DOMINION = 803999,
    SPELL_DOMINION_ARMOR = 804000,
    SPELL_DARK_SOUL_STAMINA = 707091,
    SPELL_CLONE_ME = 45204,
    SPELL_DIRGE = 801328,
    SPELL_MURDER = 500376,
    SPELL_SPECTRAL_DIRGE = 573029,
    SPELL_SPECTRAL_MURDER = 573030,
    SPELL_SOULROT_DEBUFF = 804660
};

enum ReaperGuardians : uint32
{
    NPC_SPECTRAL_WARDEN = 100481,
    NPC_SPECTRAL_SCYTHE = 250305,
    NPC_SPECTRAL_REAPER = 850000
};

constexpr std::array<uint32, 8> DeathchaserRanks = {
    805190, 560428, 560429, 561032, 561033, 561034, 573052, 573053
};
constexpr float SpectralGuardianDamageScale = 1.3f;
constexpr float SoulrotAttackPowerCoefficient = 0.20f;
constexpr float SpectralSmashAttackPowerCoefficient = 0.15f;
constexpr uint32 SpectralReaperCastInterval = 1250;
constexpr float SpectralReaperSearchRange = 30.0f;

Unit* HostileTargetInRange(Player* player, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    Unit* target = player->GetSelectedUnit();
    if (!target)
        target = player->GetVictim();
    if (!info || !target || target == player || !target->IsAlive() ||
        !player->IsValidAttackTarget(target) ||
        !player->IsWithinDistInMap(target, info->GetMaxRange(false)))
        return nullptr;
    return target;
}

bool RollTalent(Player* player, uint32 talentId)
{
    SpellInfo const* talent = sSpellMgr->GetSpellInfo(talentId);
    return talent && player->HasAura(talentId) && roll_chance_i(int32(talent->ProcChance));
}

int32 PainbringerMilliseconds(uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info ? info->Effects[EFFECT_0].CalcValue() : 0;
}

void ApplyPainbringer(Player* player)
{
    if (!RollTalent(player, SPELL_PAINBRINGER))
        return;

    if (Aura* rage = player->GetAura(SPELL_MASOCHISTIC_RAGE, player->GetGUID()))
    {
        int32 const extension = PainbringerMilliseconds(SPELL_PAINBRINGER_EXTEND);
        if (extension <= 0)
            return;

        rage->SetMaxDuration(rage->GetMaxDuration() + extension);
        rage->SetDuration(rage->GetDuration() + extension);
        return;
    }

    player->CastSpell(player, SPELL_MASOCHISTIC_RAGE, true);
    int32 const duration = PainbringerMilliseconds(SPELL_PAINBRINGER_APPLY);
    if (duration <= 0)
        return;

    if (Aura* rage = player->GetAura(SPELL_MASOCHISTIC_RAGE, player->GetGUID()))
    {
        rage->SetMaxDuration(duration);
        rage->SetDuration(duration);
    }
}

void ApplySoulHarvest(Player* player)
{
    if (!RollTalent(player, SPELL_SOUL_HARVEST_TALENT))
        return;

    if (Unit* target = HostileTargetInRange(player, SPELL_SOUL_HARVEST))
        player->CastSpell(target, SPELL_SOUL_HARVEST, true);
}

void ApplySpiritCulling(Player* player)
{
    if (!RollTalent(player, SPELL_SPIRIT_CULLING))
        return;

    player->CastSpell(player, SPELL_SPECTRAL_SCYTHE, true);
}

void ApplyFatesealer(Player* player, uint8 gainedSouls)
{
    if (!player->HasAura(SPELL_FATESEALER))
        return;

    for (uint8 soul = 0; soul < gainedSouls; ++soul)
        player->CastSpell(player, SPELL_FATESEALER_PROTECTION, true);
}

void ApplyEaterOfSouls(Player* player, uint8 soulStacks)
{
    if (soulStacks == 3 && player->HasAura(SPELL_EATER_OF_SOULS) &&
        !player->HasAura(SPELL_EATER_OF_SOULS_PROTECTION))
        player->CastSpell(player, SPELL_EATER_OF_SOULS_PROTECTION, true);
}

void ApplyHarvestedSoulTalents(Player* player, uint8 soulStacks, uint8 gainedSouls)
{
    ApplyPainbringer(player);
    ApplySoulHarvest(player);
    ApplySpiritCulling(player);
    ApplyFatesealer(player, gainedSouls);
    ApplyEaterOfSouls(player, soulStacks);
}

void CastTalentTrigger(Player* player, uint32 talentId, uint32 triggerId)
{
    if (RollTalent(player, talentId))
        player->CastSpell(player, triggerId, true);
}

class aura_ascension_reaper_dark_soul : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_dark_soul);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_DARK_SOUL_STAMINA}); }

    bool Load() override
    {
        Player* player = GetUnitOwner() ? GetUnitOwner()->ToPlayer() : nullptr;
        return player && player->getClass() == CLASS_REAPER && GetCasterGUID() == player->GetGUID();
    }

    void UpdateStamina()
    {
        Player* player = GetTarget()->ToPlayer();
        uint32 const rating = player->GetUInt32Value(uint32(PLAYER_FIELD_COMBAT_RATING_1) + CR_ARMOR_PENETRATION);
        if (!rating)
            player->RemoveAurasDueToSpell(SPELL_DARK_SOUL_STAMINA, player->GetGUID());
        else if (player->IsAlive() && player->IsInWorld())
            player->CastCustomSpell(SPELL_DARK_SOUL_STAMINA, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint32>(rating, std::numeric_limits<int32>::max())), player, TRIGGERED_FULL_MASK);
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        UpdateStamina();
    }

    void Tick(AuraEffect const*)
    {
        PreventDefaultAction();
        UpdateStamina();
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_DARK_SOUL_STAMINA, GetCasterGUID());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_reaper_dark_soul::Apply,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_reaper_dark_soul::Tick,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_reaper_dark_soul::Remove,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_ascension_reaper_essence_invigoration_heal : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_essence_invigoration_heal);

    void Heal(SpellEffIndex)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        uint64 missing = target->GetMaxHealth() - std::min(target->GetHealth(), target->GetMaxHealth());
        uint64 amount = missing * std::clamp(GetEffectValue(), 0, 100) / 100;
        SetEffectValue(int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_reaper_essence_invigoration_heal::Heal,
            EFFECT_0, SPELL_EFFECT_HEAL);
    }
};

class reaper_essence_invigoration_metadata : public GlobalScript
{
public:
    reaper_essence_invigoration_metadata() : GlobalScript("reaper_essence_invigoration_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id == SPELL_ESSENCE_INVIGORATION_HEAL && info->SpellFamilyName == 36 &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_HEAL_PCT && info->Effects[EFFECT_0].MiscValueB == 1)
            info->Effects[EFFECT_0].Effect = SPELL_EFFECT_HEAL;
    }
};

class spell_ascension_soul_capture : public SpellScript
{
    PrepareSpellScript(spell_ascension_soul_capture);
    ObjectGuid _corpse;

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_SOUL_CAPTURED, SPELL_REAPED_SOUL});
    }

    bool Eligible(Unit* unit)
    {
        Unit* caster = GetCaster();
        return unit && unit != caster && !unit->IsAlive() && !caster->IsFriendlyTo(unit) &&
            !unit->HasAura(SPELL_SOUL_CAPTURED) && caster->IsInMap(unit) && caster->InSamePhase(unit) &&
            caster->IsWithinDistInMap(unit, GetSpellInfo()->Effects[EFFECT_0].CalcRadius(caster)) &&
            caster->IsWithinLOSInMap(unit);
    }

    SpellCastResult CheckCorpse()
    {
        _corpse.Clear();
        Unit* caster = GetCaster();
        std::list<Unit*> corpses;
        Acore::AnyDeadUnitCheck check;
        Acore::UnitListSearcher<Acore::AnyDeadUnitCheck> searcher(caster, corpses, check);
        Cell::VisitObjects(caster, searcher, GetSpellInfo()->Effects[EFFECT_0].CalcRadius(caster));
        for (Unit* corpse : corpses)
            if (Eligible(corpse))
            {
                _corpse = corpse->GetGUID();
                return SPELL_CAST_OK;
            }
        return SPELL_FAILED_NO_EDIBLE_CORPSES;
    }

    void SuppressTrigger(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
    }

    void Capture(SpellEffIndex index)
    {
        Unit* caster = GetCaster();
        Unit* corpse = ObjectAccessor::GetUnit(*caster, _corpse);
        if (!Eligible(corpse) || !caster->AddAura(SPELL_SOUL_CAPTURED, corpse))
        {
            PreventHitDefaultEffect(index);
            return;
        }
        caster->CastSpell(caster, SPELL_REAPED_SOUL, true);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_soul_capture::CheckCorpse);
        OnEffectLaunch += SpellEffectFn(spell_ascension_soul_capture::SuppressTrigger,
            EFFECT_ALL, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_soul_capture::SuppressTrigger,
            EFFECT_ALL, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectHitTarget += SpellEffectFn(spell_ascension_soul_capture::Capture, EFFECT_2, SPELL_EFFECT_HEAL_PCT);
    }
};

class aura_ascension_harvester : public AuraScript
{
    PrepareAuraScript(aura_ascension_harvester);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_HARVESTER_AMOUNT, SPELL_BLOOD_HARVEST});
    }

    bool CheckProc(ProcEventInfo& event)
    {
        Unit* owner = GetTarget();
        Unit* victim = event.GetActionTarget();
        return owner->IsPlayer() && owner->getClass() == CLASS_REAPER && owner->IsAlive() &&
            event.GetActor() == owner && victim && victim != owner && !owner->IsFriendlyTo(victim) &&
            event.GetDamageInfo() && event.GetDamageInfo()->GetDamage();
    }

    void Heal(AuraEffect const*, ProcEventInfo& event)
    {
        PreventDefaultAction();
        Unit* owner = GetTarget();
        int32 percent = sSpellMgr->GetSpellInfo(SPELL_HARVESTER_AMOUNT)->Effects[EFFECT_0].CalcValue(owner);
        uint64 amount = uint64(event.GetDamageInfo()->GetDamage()) * std::clamp(percent, 0, 100) / 100;
        if (amount)
            owner->CastCustomSpell(SPELL_BLOOD_HARVEST, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())), owner, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_harvester::CheckProc);
        OnEffectProc += AuraEffectProcFn(aura_ascension_harvester::Heal, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

class aura_ascension_reaper_ghastly_form : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_ghastly_form);

    static constexpr float AttackPowerCoefficient = 0.2f;

    bool Load() override { return GetUnitOwner() && GetUnitOwner()->IsPlayer(); }

    void CalculateAmount(AuraEffect const*, int32& amount, bool& canBeRecalculated)
    {
        if (Unit* owner = GetUnitOwner())
            amount += int32(owner->GetTotalAttackPowerValue(BASE_ATTACK) * AttackPowerCoefficient);

        canBeRecalculated = false;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(
            aura_ascension_reaper_ghastly_form::CalculateAmount, EFFECT_0,
            SPELL_AURA_SCHOOL_ABSORB);
    }
};

class aura_ascension_jailers_call : public AuraScript
{
    PrepareAuraScript(aura_ascension_jailers_call);

    bool CheckProc(ProcEventInfo& event)
    {
        Unit* victim = event.GetActionTarget();
        return victim && victim != GetTarget() && victim->IsAlive() && victim->HealthBelowPct(20);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_jailers_call::CheckProc);
    }
};

class aura_ascension_reaper_blood_frenzy : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_blood_frenzy);

    Unit* FrenzyTarget() const
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player || !player->IsAlive())
            return nullptr;
        return HostileTargetInRange(player, SPELL_BLOOD_FRENZY);
    }

    bool CheckProc(ProcEventInfo& event)
    {
        SpellInfo const* spell = event.GetSpellInfo();
        return spell && (spell->Id == SPELL_HARVEST_TIME || spell->Id == SPELL_HARVEST_TIME_LOW) &&
            event.GetActor() == GetTarget() && FrenzyTarget() != nullptr;
    }

    void Proc(AuraEffect const* effect, ProcEventInfo&)
    {
        PreventDefaultAction();
        if (Unit* target = FrenzyTarget())
            GetTarget()->CastSpell(target, SPELL_BLOOD_FRENZY, true, nullptr, effect);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_reaper_blood_frenzy::CheckProc);
        OnEffectProc += AuraEffectProcFn(aura_ascension_reaper_blood_frenzy::Proc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class spell_ascension_reaper_weakened_souls : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_weakened_souls);

    bool Validate(SpellInfo const* info) override
    {
        return info && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
            ValidateSpellInfo({SPELL_WEAKENED_SOUL});
    }

    void ApplyWeakenedSoul(SpellEffIndex)
    {
        Unit* caster = GetCaster();
        if (Unit* target = GetHitUnit(); target && caster->HasAura(SPELL_WEAKENED_SOULS))
            caster->CastSpell(target, SPELL_WEAKENED_SOUL, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_reaper_weakened_souls::ApplyWeakenedSoul,
            EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

struct npc_ascension_reaper_spectral_warden : public ScriptedAI
{
    explicit npc_ascension_reaper_spectral_warden(Creature* creature) : ScriptedAI(creature) { }

    void UpdateAI(uint32) override
    {
        if (!UpdateVictim())
            return;

        if (!me->GetCurrentSpell(CURRENT_MELEE_SPELL) && !me->HasUnitState(UNIT_STATE_CASTING))
            me->CastSpell(me->GetVictim(), SPELL_SPECTRAL_SMASH, false);

        DoMeleeAttackIfReady();
    }

    void DamageDealt(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        if (!damage)
            return;

        Player* owner = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
        if (!owner || !owner->IsAlive() || owner->getClass() != CLASS_REAPER || !owner->HasAura(SPELL_LIFE_TAP))
            return;

        SpellInfo const* lifeTap = sSpellMgr->GetSpellInfo(SPELL_LIFE_TAP);
        if (!lifeTap)
            return;

        float const healPct = lifeTap->Effects[EFFECT_0].CalcValue() / 100.0f;
        if (healPct <= 0.0f)
            return;

        Unit::DealHeal(owner, owner, uint32(float(damage) * healPct));
    }
};

struct npc_ascension_reaper_spectral_reaper : public ScriptedAI
{
    explicit npc_ascension_reaper_spectral_reaper(Creature* creature) : ScriptedAI(creature) { }

    bool HasDaggerSnapshot() const { return _hasDagger; }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* owner = summoner ? summoner->ToPlayer() : nullptr;
        if (!owner || owner->getClass() != CLASS_REAPER)
            return;

        _owner = owner->GetGUID();
        _hasDagger = false;
        for (WeaponAttackType hand : {BASE_ATTACK, OFF_ATTACK})
            if (Item const* weapon = owner->GetWeaponForAttack(hand, true))
                if (weapon->GetTemplate()->SubClass == ITEM_SUBCLASS_WEAPON_DAGGER)
                    _hasDagger = true;
        owner->CastSpell(me, SPELL_CLONE_ME, true);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Unit* target = OwnerTarget(owner))
            AttackStart(target);
    }

    void UpdateAI(uint32 diff) override
    {
        Player* owner = ObjectAccessor::GetPlayer(*me, _owner);
        if (!owner)
            return;

        if (Unit* target = OwnerTarget(owner); target && me->GetVictim() != target)
            AttackStart(target);

        Unit* victim = me->GetVictim();
        if (!victim || me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (_castTimer <= diff)
        {
            me->CastSpell(victim, _murderNext ? HighestRank(owner, SPELL_MURDER, SPELL_SPECTRAL_MURDER) :
                HighestRank(owner, SPELL_DIRGE, SPELL_SPECTRAL_DIRGE), true);
            _murderNext = !_murderNext;
            _castTimer = SpectralReaperCastInterval;
        }
        else
            _castTimer -= diff;

        SyncOffhandDamage();
        DoMeleeAttackIfReady();
    }

private:
    Unit* OwnerTarget(Player* owner) const
    {
        Unit* target = owner->GetVictim();
        if (target && !owner->IsInCombatWith(target))
            target = nullptr;
        if (!target)
            if (Unit* selected = owner->GetSelectedUnit(); selected && owner->IsInCombatWith(selected))
                target = selected;
        if (!target || !me->IsValidAttackTarget(target))
        {
            Unit* nearest = me->SelectNearestTarget(SpectralReaperSearchRange);
            if (nearest && owner->IsInCombatWith(nearest))
                target = nearest;
        }
        return target && me->IsValidAttackTarget(target) ? target : nullptr;
    }

    static uint32 HighestRank(Player* owner, uint32 firstRank, uint32 fallback)
    {
        uint32 known = fallback;
        for (SpellInfo const* rank = sSpellMgr->GetSpellInfo(firstRank); rank; rank = rank->GetNextRankSpell())
            if (owner->HasSpell(rank->Id))
                known = rank->Id;
        return known;
    }

    void SyncOffhandDamage()
    {
        if (!me->CanDualWield())
            return;

        float const ohSpeed = float(me->GetAttackTime(OFF_ATTACK)) / 1000.0f;
        float const baseValue = me->GetFlatModifierValue(UNIT_MOD_DAMAGE_OFFHAND, BASE_VALUE) +
            me->GetTotalAttackPowerValue(OFF_ATTACK) / 14.0f * ohSpeed;
        float const basePct = me->GetPctModifierValue(UNIT_MOD_DAMAGE_OFFHAND, BASE_PCT);
        float const totalValue = me->GetFlatModifierValue(UNIT_MOD_DAMAGE_OFFHAND, TOTAL_VALUE);
        float const ohPct = me->GetPctModifierValue(UNIT_MOD_DAMAGE_OFFHAND, TOTAL_PCT);
        float const minDmg = std::max(0.0f,
            ((me->GetWeaponDamageRange(OFF_ATTACK, MINDAMAGE) + baseValue) * basePct + totalValue) * ohPct);
        float const maxDmg = std::max(minDmg,
            ((me->GetWeaponDamageRange(OFF_ATTACK, MAXDAMAGE) + baseValue) * basePct + totalValue) * ohPct);
        if (me->GetFloatValue(UNIT_FIELD_MINOFFHANDDAMAGE) != minDmg)
            me->SetStatFloatValue(UNIT_FIELD_MINOFFHANDDAMAGE, minDmg);
        if (me->GetFloatValue(UNIT_FIELD_MAXOFFHANDDAMAGE) != maxDmg)
            me->SetStatFloatValue(UNIT_FIELD_MAXOFFHANDDAMAGE, maxDmg);
    }

    ObjectGuid _owner;
    uint32 _castTimer = 0;
    bool _murderNext = false;
    bool _hasDagger = false;
};

class reaper_spectral_guardian_stats : public PlayerScript
{
public:
    reaper_spectral_guardian_stats() : PlayerScript("reaper_spectral_guardian_stats",
        {PLAYERHOOK_ON_AFTER_GUARDIAN_INIT_STATS_FOR_LEVEL}) { }

    void OnPlayerAfterGuardianInitStatsForLevel(Player* player, Guardian* guardian) override
    {
        if (!player || player->getClass() != CLASS_REAPER || !guardian ||
            (guardian->GetEntry() != NPC_SPECTRAL_WARDEN && guardian->GetEntry() != NPC_SPECTRAL_SCYTHE &&
                guardian->GetEntry() != NPC_SPECTRAL_REAPER))
            return;

        CreatureTemplate const* info = guardian->GetCreatureTemplate();
        CreatureBaseStats const* stats = sObjectMgr->GetCreatureBaseStats(guardian->GetLevel(), info->unit_class);
        float const damage = stats->GenerateBaseDamage(info) * SpectralGuardianDamageScale;
        if (guardian->GetEntry() == NPC_SPECTRAL_REAPER)
        {
            uint32 const mhTime = std::max<uint32>(500, player->GetAttackTime(BASE_ATTACK));
            bool const dualWield = player->haveOffhandWeapon();
            uint32 const ohTime = std::max<uint32>(500, dualWield ? player->GetAttackTime(OFF_ATTACK) : mhTime);
            float const ohSpeed = float(ohTime) / 1000.0f;
            float mhMin = player->GetWeaponDamageRange(BASE_ATTACK, MINDAMAGE);
            float mhMax = player->GetWeaponDamageRange(BASE_ATTACK, MAXDAMAGE);
            if (mhMin <= 0.0f || mhMax <= 0.0f)
            {
                mhMin = damage;
                mhMax = damage * 1.5f;
            }
            mhMax = std::max(mhMin, mhMax);
            float ohMin = dualWield ? player->GetWeaponDamageRange(OFF_ATTACK, MINDAMAGE) : mhMin;
            float ohMax = dualWield ? player->GetWeaponDamageRange(OFF_ATTACK, MAXDAMAGE) : mhMax;
            if (ohMin <= 0.0f || ohMax <= 0.0f)
            {
                ohMin = mhMin;
                ohMax = mhMax;
            }
            ohMax = std::max(ohMin, ohMax);
            guardian->SetCanDualWield(dualWield);
            guardian->SetAttackTime(BASE_ATTACK, mhTime);
            guardian->SetAttackTime(OFF_ATTACK, ohTime);
            guardian->SetBaseWeaponDamage(BASE_ATTACK, MINDAMAGE, mhMin);
            guardian->SetBaseWeaponDamage(BASE_ATTACK, MAXDAMAGE, mhMax);
            guardian->SetBaseWeaponDamage(OFF_ATTACK, MINDAMAGE, ohMin);
            guardian->SetBaseWeaponDamage(OFF_ATTACK, MAXDAMAGE, ohMax);
            guardian->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER_RANGED, BASE_VALUE, float(stats->RangedAttackPower));
            guardian->UpdateAllStats();
            float const targetAp = std::max(float(stats->AttackPower), player->GetTotalAttackPowerValue(BASE_ATTACK));
            float const baseAp = guardian->GetFlatModifierValue(UNIT_MOD_ATTACK_POWER, BASE_VALUE);
            guardian->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER, TOTAL_VALUE, std::max(0.0f, targetAp - baseAp));
            guardian->UpdateAttackPowerAndDamage(false);
            float const actualAp = guardian->GetTotalAttackPowerValue(BASE_ATTACK);
            float const ohPct = guardian->GetPctModifierValue(UNIT_MOD_DAMAGE_OFFHAND, TOTAL_PCT);
            guardian->SetStatFloatValue(UNIT_FIELD_MINOFFHANDDAMAGE, (ohMin + actualAp / 14.0f * ohSpeed) * ohPct);
            guardian->SetStatFloatValue(UNIT_FIELD_MAXOFFHANDDAMAGE, (ohMax + actualAp / 14.0f * ohSpeed) * ohPct);
            guardian->m_baseSpellCritChance = int32(std::max(0.0f,
                player->GetFloatValue(uint16(PLAYER_SPELL_CRIT_PERCENTAGE1) + SPELL_SCHOOL_SHADOW)));
        }
        else
        {
            for (WeaponAttackType attack : {BASE_ATTACK, OFF_ATTACK, RANGED_ATTACK})
            {
                guardian->SetBaseWeaponDamage(attack, MINDAMAGE, damage);
                guardian->SetBaseWeaponDamage(attack, MAXDAMAGE, damage * 1.5f);
            }
            guardian->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER, BASE_VALUE, float(stats->AttackPower));
            guardian->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER_RANGED, BASE_VALUE, float(stats->RangedAttackPower));
            guardian->UpdateAllStats();
        }
        guardian->m_modMeleeHitChance = player->m_modMeleeHitChance;
        guardian->m_modRangedHitChance = player->m_modRangedHitChance;
        guardian->m_modSpellHitChance = player->m_modSpellHitChance +
            float(player->GetTotalAuraModifierByMiscMask(SPELL_AURA_MOD_INCREASES_SPELL_PCT_TO_HIT,
                SPELL_SCHOOL_MASK_SHADOW));
    }
};

class reaper_spectral_threat_redirect : public PlayerScript
{
public:
    reaper_spectral_threat_redirect() : PlayerScript("reaper_spectral_threat_redirect",
        {PLAYERHOOK_ON_AFTER_GUARDIAN_INIT_STATS_FOR_LEVEL}) { }

    void OnPlayerAfterGuardianInitStatsForLevel(Player* player, Guardian* guardian) override
    {
        if (!player || player->getClass() != CLASS_REAPER || !guardian)
            return;
        if (guardian->GetEntry() == NPC_SPECTRAL_WARDEN)
            guardian->GetThreatMgr().RegisterRedirectThreat(SPELL_SPECTRAL_WARDEN, player->GetGUID(), 100);
        else if (guardian->GetEntry() == NPC_SPECTRAL_SCYTHE)
            guardian->GetThreatMgr().RegisterRedirectThreat(SPELL_SPECTRAL_SCYTHE_SUMMON, player->GetGUID(), 100);
    }
};

class reaper_spectral_summon_owner_auras : public AllCreatureScript
{
public:
    reaper_spectral_summon_owner_auras() : AllCreatureScript("reaper_spectral_summon_owner_auras") { }

    void OnCreatureAddWorld(Creature* creature) override
    {
        if (creature->GetEntry() != NPC_SPECTRAL_WARDEN && creature->GetEntry() != NPC_SPECTRAL_SCYTHE)
            return;

        Unit* owner = creature->GetOwner();
        Player* player = owner ? owner->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_REAPER)
            return;

        if (Aura* wardenOfTheLost = player->GetOwnedAura(SPELL_WARDEN_OF_THE_LOST, player->GetGUID()))
            wardenOfTheLost->UpdateTargetMap(player);
    }
};

class reaper_talent_events : public UnitScript
{
public:
    reaper_talent_events() : UnitScript("reaper_talent_events", true,
        {UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE, UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (unit && aura &&
            std::find(DeathchaserRanks.begin(), DeathchaserRanks.end(), aura->GetId()) != DeathchaserRanks.end())
        {
            Unit* caster = aura->GetCaster();
            AuraEffect* effect = aura->GetEffect(EFFECT_0);
            if (caster && caster->IsPlayer() && caster->getClass() == CLASS_REAPER && effect &&
                effect->GetAuraType() == SPELL_AURA_PERIODIC_DAMAGE)
            {
                SpellInfo const* info = aura->GetSpellInfo();
                float chance = caster->SpellDoneCritChance(nullptr, info, info->GetSchoolMask(), BASE_ATTACK, true);
                if (chance > 0.0f)
                    chance = unit->SpellTakenCritChance(caster, info, info->GetSchoolMask(), chance, BASE_ATTACK, true);
                effect->SetCritChance(std::max(0.0f, chance));
            }
            return;
        }

        Player* player = unit ? unit->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_REAPER || !aura ||
            aura->GetCasterGUID() != player->GetGUID() ||
            (aura->GetId() != SPELL_UNDERWALK && aura->GetId() != SPELL_BEYOND_THE_VEIL))
            return;

        if (aura->GetId() == SPELL_UNDERWALK)
            if (Aura* spiritWorld = player->AddAura(SPELL_REAPER_STEALTH_GHOST_VISUAL, player))
            {
                spiritWorld->SetMaxDuration(-1);
                spiritWorld->SetDuration(-1);
            }

        if (player->HasAura(SPELL_UNDERWALK, player->GetGUID()) &&
            player->HasAura(SPELL_BEYOND_THE_VEIL, player->GetGUID()) &&
            !player->HasAura(SPELL_BEYOND_THE_VEIL_BUFF, player->GetGUID()))
            player->CastSpell(player, SPELL_BEYOND_THE_VEIL_BUFF, true);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode mode) override
    {
        Player* player = unit ? unit->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_REAPER || !application)
            return;
        Aura* aura = application->GetBase();
        if (aura->GetCasterGUID() != player->GetGUID())
            return;

        if (aura->GetId() == SPELL_UNDERWALK || aura->GetId() == SPELL_BEYOND_THE_VEIL)
            player->RemoveAurasDueToSpell(SPELL_BEYOND_THE_VEIL_BUFF, player->GetGUID());
        if (aura->GetId() == SPELL_UNDERWALK)
            player->RemoveAurasDueToSpell(SPELL_REAPER_STEALTH_GHOST_VISUAL, player->GetGUID());

        if (!player->IsAlive() || !player->IsInWorld() || mode == AURA_REMOVE_BY_DEATH)
            return;
        if (aura->GetId() == SPELL_UNDERWALK &&
            player->HasAura(SPELL_FROM_THE_SHADOWS))
            player->CastSpell(player, SPELL_FROM_THE_SHADOWS_CRIT, true);
    }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        if (caster && caster->IsPlayer() && caster->getClass() == CLASS_REAPER && info->Id == SPELL_SPECTRAL_WARDEN &&
            info->SpellFamilyName == 36 && index == EFFECT_1 && info->Effects[index].IsAura(SPELL_AURA_SCHOOL_ABSORB))
            value += caster->GetStat(STAT_STAMINA) * 1.5f;

        if (caster && caster->IsPlayer() && caster->getClass() == CLASS_REAPER && info->Id == SPELL_SOUL_SPLINTER &&
            info->SpellFamilyName == 36 && index == EFFECT_0 && info->Effects[index].IsAura(SPELL_AURA_PERIODIC_DAMAGE))
            value += std::max(0.0f, caster->GetStat(STAT_STAMINA)) * 0.035f;

        if (caster && caster->IsPlayer() && caster->getClass() == CLASS_REAPER && info->Id == SPELL_SOULROT_DEBUFF &&
            info->SpellFamilyName == 36 && index == EFFECT_1 && info->Effects[index].IsAura(SPELL_AURA_PERIODIC_DAMAGE))
            value += std::max(0.0f, caster->GetTotalAttackPowerValue(BASE_ATTACK)) * SoulrotAttackPowerCoefficient;

        if (caster && caster->GetEntry() == NPC_SPECTRAL_WARDEN && info->Id == SPELL_SPECTRAL_SMASH &&
            info->SpellFamilyName == 36 && index == EFFECT_0)
            if (Unit* owner = caster->GetOwner(); owner && owner->IsPlayer() && owner->getClass() == CLASS_REAPER)
                value += std::max(0.0f, owner->GetTotalAttackPowerValue(BASE_ATTACK)) *
                    SpectralSmashAttackPowerCoefficient;
    }
};
}

bool HandleAscensionReaperResource(Player* player, uint32 spellId, int32 amount)
{
    if (player->getClass() != CLASS_REAPER || spellId != SPELL_REAPED_SOUL)
        return false;
    Aura* aura = player->GetAura(spellId, player->GetGUID());
    uint8 previous = aura ? aura->GetStackAmount() : 0;
    if (aura)
        aura->ModStackAmount(amount);
    else if (amount > 0)
        if (Aura* created = player->AddAura(spellId, player); created && amount > 1)
            created->ModStackAmount(amount - 1);
    aura = player->GetAura(spellId, player->GetGUID());
    if (aura && aura->GetStackAmount() > previous && player->IsAlive())
    {
        uint8 const soulStacks = aura->GetStackAmount();
        if (player->HasAura(SPELL_SOUL_SPLINTERS))
            player->CastSpell(player, SPELL_SOUL_SPLINTER, true);
        ApplyHarvestedSoulTalents(player, soulStacks, soulStacks - previous);
    }
    return true;
}

void ApplyAscensionReaperSoulInfusionGained(Player* player)
{
    if (!player || player->getClass() != CLASS_REAPER || !player->IsAlive())
        return;

    CastTalentTrigger(player, SPELL_DAMNED, SPELL_DAMNED_HASTE);
    CastTalentTrigger(player, SPELL_PURGATORY, SPELL_PURGATORY_DAMAGE);
    CastTalentTrigger(player, SPELL_DOMINION, SPELL_DOMINION_ARMOR);
}

void ApplyAscensionReaperSoulInfusionSpent(Player* player)
{
    if (!player || player->getClass() != CLASS_REAPER || !player->IsAlive())
        return;

    CastTalentTrigger(player, SPELL_ESSENCE_INVIGORATION, SPELL_ESSENCE_INVIGORATION_HEAL);
    if (player->HasAura(SPELL_TORMENTOR))
        if (SpellInfo const* reduction = sSpellMgr->GetSpellInfo(SPELL_TORMENTOR_COOLDOWN))
            player->ModifySpellCooldown(SPELL_TORMENTED_SOULS, reduction->Effects[EFFECT_0].CalcValue(player));
}

bool HasAscensionReaperSpectralReaperDagger(Unit const* unit)
{
    Creature const* creature = unit ? unit->ToCreature() : nullptr;
    if (!creature || creature->GetEntry() != NPC_SPECTRAL_REAPER)
        return false;

    auto const* ai = dynamic_cast<npc_ascension_reaper_spectral_reaper const*>(creature->AI());
    return ai && ai->HasDaggerSnapshot();
}

void AddSC_AscensionReaperTalents()
{
    new reaper_essence_invigoration_metadata();
    RegisterSpellScript(spell_ascension_reaper_essence_invigoration_heal);
    RegisterSpellScript(aura_ascension_reaper_dark_soul);
    RegisterSpellScript(spell_ascension_soul_capture);
    RegisterSpellScript(aura_ascension_harvester);
    RegisterSpellScript(aura_ascension_jailers_call);
    RegisterSpellScript(aura_ascension_reaper_blood_frenzy);
    RegisterSpellScript(aura_ascension_reaper_ghastly_form);
    RegisterSpellScript(spell_ascension_reaper_weakened_souls);
    RegisterCreatureAI(npc_ascension_reaper_spectral_warden);
    RegisterCreatureAI(npc_ascension_reaper_spectral_reaper);
    new reaper_spectral_guardian_stats();
    new reaper_spectral_threat_redirect();
    new reaper_spectral_summon_owner_auras();
    new reaper_talent_events();
}
