/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionArmorPenetration.h"
#include "AscensionReaperSoulStrike.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "DBCStores.h"
#include "DynamicObject.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <array>
#include <list>
#include <memory>
#include <utility>

namespace
{
constexpr uint32 SPELL_THRESH = 505170;
constexpr uint32 SPELL_THRESH_TRANSFORM = 525058;
constexpr uint32 SPELL_BLOODSHATTER = 505326;
constexpr uint32 SPELL_BLOODSHATTER_TRANSFORM = 525299;
constexpr uint32 SPELL_SOULSTONE_LURE = 561376;
constexpr uint32 SPELL_SOULSTONE_LURE_AURA = 561826;
constexpr uint32 NPC_SOULSTONE_LURE = 557911;
constexpr uint32 SUMMON_PROPERTIES_STATIONARY = 64;
constexpr uint32 SPELL_DEATHBRINGER = 573040;
constexpr uint32 SPELL_APPARITION = 705389;
constexpr uint32 SPELL_SOULS_FOR_SLAUGHTER_DAMAGE = 575847;
constexpr uint32 SPELL_HARVESTING_GROUNDS = 705413;
constexpr uint32 SPELL_HARVESTING_GROUNDS_PULL = 707231;
constexpr uint32 SPELL_HARVESTING_GROUNDS_SLOW = 707591;
constexpr uint32 NPC_HARVESTING_GROUNDS = 300662;
constexpr uint32 SPELL_REAPER_PASSIVE = 805684;
constexpr uint32 SPELL_SOUL_FRAGMENT = 805077;
constexpr uint32 SPELL_ANIMA_AMBUSH = 705425;
constexpr uint32 SPELL_SOULROT_MURDER_BONUS = 807085;
constexpr int32 SoulStrikeWeaponPercent = 85;
constexpr std::array<uint32, 6> ResolvedHealSpells = {500522, 504306, 504565, 520419, 807420, 807545};
constexpr uint32 SPELL_SINISTER_LITANY = 805185;
constexpr uint32 SPELL_RELIQUARY_SOUL_BOLT = 500627;
constexpr std::array<uint32, 3> ReliquaryProjectiles = {500635, 500636, 500637};
constexpr uint32 SPELL_SOULBENDER = 804004;
constexpr uint32 SPELL_SOULBENDER_ENERGIZE = 355463;
constexpr uint32 SPELL_DECIMATE = 500523;
constexpr uint32 SPELL_WRAITHBLADE = 805258;
constexpr uint32 SPELL_GHOST_FORM = 561083;
constexpr uint32 SPELL_ESSENCE_BINDER_BUFF = 800436;
constexpr uint32 SPELL_ESSENCE_BINDER_DEBUFF = 800437;
constexpr int32 EssenceBinderMaxHealthPercent = 3;
constexpr int32 EssenceBinderAttackPowerPercent = -10;
constexpr uint32 SPELL_TORMENTED_SOULS_BUFF = 500481;
constexpr std::array<uint32, 2> SpectreStrengthRanks = {804671, 807886};
constexpr uint32 SPELL_BOLSTERED_FORM = 680337;
constexpr int32 BolsteredFormDamageTakenPercent = -25;
constexpr int32 BolsteredFormParryPercent = 25;
constexpr uint32 BolsteredFormCooldownMs = 90000;
constexpr std::array<uint32, 3> BattlegroundFlagAuras = {23333, 23335, 34976};
constexpr std::array<uint32, 4> GhastlyScreechRanks = {806146, 807719, 807720, 807721};

void SetPercentAura(SpellEffectInfo& effect, AuraType aura, int32 percent)
{
    effect.ApplyAuraName = aura;
    effect.BasePoints = percent - 1;
    effect.DieSides = 1;
    effect.RealPointsPerLevel = 0.0f;
    effect.MiscValue = 0;
}

bool IsSpectreStrength(uint32 spellId)
{
    return std::ranges::find(SpectreStrengthRanks, spellId) != SpectreStrengthRanks.end();
}

class reaper_spectre_strength_rating : public UnitScript
{
public:
    reaper_spectre_strength_rating() : UnitScript("reaper_spectre_strength_rating", true,
        {UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override { Update(unit, aura); }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        Update(unit, application ? application->GetBase() : nullptr);
    }

private:
    static void Update(Unit* unit, Aura const* aura)
    {
        if (Player* player = unit && aura && IsSpectreStrength(aura->GetId()) ? unit->ToPlayer() : nullptr)
            player->UpdateRating(CR_ARMOR_PENETRATION);
    }
};

class reaper_spell_contracts : public GlobalScript
{
public:
    reaper_spell_contracts() : GlobalScript("reaper_spell_contracts",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->SpellFamilyName != 36)
            return;

        if (std::find(GhastlyScreechRanks.begin(), GhastlyScreechRanks.end(), info->Id) != GhastlyScreechRanks.end() &&
            info->Mechanic == MECHANIC_SILENCE &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_INTERRUPT_CAST &&
            info->Effects[EFFECT_0].Mechanic == MECHANIC_INTERRUPT &&
            info->Effects[EFFECT_1].Mechanic == MECHANIC_SILENCE)
            info->Mechanic = MECHANIC_NONE;

        if (sSpellMgr->GetFirstSpellInChain(info->Id) == SPELL_WRAITHBLADE)
            info->AscensionIgnoreAbsorbAndResistance = true;

        if (info->Id == SPELL_ESSENCE_BINDER_BUFF &&
            info->Effects[EFFECT_1].ApplyAuraName == SPELL_AURA_MOD_INCREASE_HEALTH)
            SetPercentAura(info->Effects[EFFECT_1], SPELL_AURA_MOD_INCREASE_HEALTH_PERCENT,
                EssenceBinderMaxHealthPercent);
        if (info->Id == SPELL_ESSENCE_BINDER_DEBUFF &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_MOD_STAT)
            SetPercentAura(info->Effects[EFFECT_0], SPELL_AURA_MOD_ATTACK_POWER_PCT, EssenceBinderAttackPowerPercent);
        if (info->Id == SPELL_BOLSTERED_FORM &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_MOD_RESISTANCE_PCT &&
            info->Effects[EFFECT_2].ApplyAuraName == SPELL_AURA_MOD_PARRY_PERCENT)
        {
            SetPercentAura(info->Effects[EFFECT_0], SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN,
                BolsteredFormDamageTakenPercent);
            info->Effects[EFFECT_0].MiscValue = SPELL_SCHOOL_MASK_ALL;
            SetPercentAura(info->Effects[EFFECT_2], SPELL_AURA_MOD_PARRY_PERCENT, BolsteredFormParryPercent);
            info->RecoveryTime = BolsteredFormCooldownMs;
        }

        if (IsSpectreStrength(info->Id) &&
            info->Effects[EFFECT_1].ApplyAuraName == SPELL_AURA_MOD_ARMOR_PENETRATION_PCT)
            info->Effects[EFFECT_1].MiscValueB = AscensionArmorPenetration::PercentOfRating;

        if (info->Id == SPELL_TORMENTED_SOULS_BUFF)
        {
            info->ProcCharges = 1;
            info->AttributesEx7 |= SPELL_ATTR7_DISPEL_REMOVES_CHARGES;
        }

        if (info->Id == SPELL_SOULBENDER &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_PROC_TRIGGER_SPELL &&
            info->Effects[EFFECT_0].TriggerSpell == SPELL_SOULBENDER_ENERGIZE)
        {
            info->ProcFlags = PROC_FLAG_DONE_SPELL_MELEE_DMG_CLASS;
            info->Effects[EFFECT_0].SpellClassMask = flag96(4, 0, 0);
        }

        if (info->Id == SPELL_HARVESTING_GROUNDS &&
            info->Effects[EFFECT_1].Effect == SPELL_EFFECT_SUMMON &&
            info->Effects[EFFECT_1].MiscValue == NPC_HARVESTING_GROUNDS)
            info->Effects[EFFECT_1].MiscValueB = SUMMON_PROPERTIES_STATIONARY;
        if (info->Id == SPELL_HARVESTING_GROUNDS_SLOW &&
            info->Effects[EFFECT_1].ApplyAuraName == SPELL_AURA_MOD_DECREASE_SPEED)
            info->DurationEntry = sSpellDurationStore.LookupEntry(8);

        if (info->Id == SPELL_SOULS_FOR_SLAUGHTER_DAMAGE &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE)
        {
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
            info->AttributesEx |= SPELL_ATTR1_NO_REFLECTION;
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS | SPELL_ATTR3_SUPPRESS_CASTER_PROCS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AttributesEx5 |= SPELL_ATTR5_NO_PARTIAL_RESISTS;
            info->AttributesEx7 |= SPELL_ATTR7_NO_ATTACK_MISS | SPELL_ATTR7_NO_ATTACK_DODGE |
                SPELL_ATTR7_NO_ATTACK_PARRY;
        }

        if (info->Id == SPELL_ANIMA_AMBUSH &&
            info->Effects[EFFECT_0].IsAura(SPELL_AURA_PERIODIC_DAMAGE))
        {
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
            info->AttributesEx |= SPELL_ATTR1_NO_REFLECTION;
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS | SPELL_ATTR3_SUPPRESS_CASTER_PROCS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AttributesEx5 |= SPELL_ATTR5_NO_PARTIAL_RESISTS;
            info->AttributesEx7 |= SPELL_ATTR7_NO_ATTACK_MISS | SPELL_ATTR7_NO_ATTACK_DODGE |
                SPELL_ATTR7_NO_ATTACK_PARRY;
        }

        if (info->Id == SPELL_SOULROT_MURDER_BONUS &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE)
        {
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
            info->AttributesEx |= SPELL_ATTR1_NO_REFLECTION;
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS | SPELL_ATTR3_SUPPRESS_CASTER_PROCS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AttributesEx5 |= SPELL_ATTR5_NO_PARTIAL_RESISTS;
            info->AttributesEx7 |= SPELL_ATTR7_NO_ATTACK_MISS | SPELL_ATTR7_NO_ATTACK_DODGE |
                SPELL_ATTR7_NO_ATTACK_PARRY;
        }

        if (info->Id == SPELL_SOULROT_MURDER_BONUS &&
            info->Effects[EFFECT_1].Effect == SPELL_EFFECT_TRIGGER_SPELL &&
            info->Effects[EFFECT_1].TriggerSpell == SPELL_SOUL_FRAGMENT)
        {
            info->Effects[EFFECT_1].Effect = 0;
            info->Effects[EFFECT_1].TriggerSpell = 0;
        }

        if (std::find(ResolvedHealSpells.begin(), ResolvedHealSpells.end(), info->Id) != ResolvedHealSpells.end() &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_HEAL)
            info->AscensionInheritsPowerScaling = true;

        if (info->Id == SPELL_REAPER_PASSIVE &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_APPLY_AURA &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_DUMMY &&
            info->Effects[EFFECT_0].MiscValue == SPELL_SCHOOL_MASK_MAGIC)
        {
            info->Attributes |= SPELL_ATTR0_PASSIVE;
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_MOD_INCREASES_SPELL_PCT_TO_HIT;
        }

        if (std::ranges::find(AscensionReaperSoulStrikeRanks, info->Id) != AscensionReaperSoulStrikeRanks.end() &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE)
            info->Effects[EFFECT_0].BasePoints = SoulStrikeWeaponPercent - info->Effects[EFFECT_0].DieSides;

        if (info->Id == SPELL_APPARITION &&
            info->Effects[EFFECT_1].ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER &&
            info->Effects[EFFECT_1].MiscValue == SPELLMOD_EFFECT1 &&
            info->Effects[EFFECT_1].SpellClassMask == flag96(0, 67108864, 0))
            info->Effects[EFFECT_1].MiscValue = SPELLMOD_EFFECT2;

        if (info->Id == SPELL_DECIMATE &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG &&
            info->Effects[EFFECT_1].Effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE &&
            info->Effects[EFFECT_0].TargetA.GetTarget() == TARGET_UNIT_CONE_ENEMY_54 &&
            info->Effects[EFFECT_1].TargetA.GetTarget() == TARGET_UNIT_CONE_ENEMY_54 &&
            info->Effects[EFFECT_0].RadiusEntry && !info->Effects[EFFECT_1].RadiusEntry)
        {
            std::swap(info->Effects[EFFECT_0].Effect, info->Effects[EFFECT_1].Effect);
            std::swap(info->Effects[EFFECT_0].BasePoints, info->Effects[EFFECT_1].BasePoints);
            info->SchoolMask = SPELL_SCHOOL_MASK_SHADOW;
            info->SpellFamilyFlags = flag96(0, 2048, 0);
            info->Effects[EFFECT_1].RadiusEntry = info->Effects[EFFECT_0].RadiusEntry;
            for (uint8 index : { EFFECT_0, EFFECT_1 })
            {
                info->Effects[index].TargetA = SpellImplicitTargetInfo(TARGET_SRC_CASTER);
                info->Effects[index].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ENEMY);
            }
        }

        if (std::find(ReliquaryProjectiles.begin(), ReliquaryProjectiles.end(), info->Id) !=
                ReliquaryProjectiles.end() &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_TRIGGER_MISSILE &&
            info->Effects[EFFECT_0].TriggerSpell == SPELL_RELIQUARY_SOUL_BOLT)
            info->Effects[EFFECT_0].TriggerSpell = 0;

        if (info->Id == SPELL_SINISTER_LITANY &&
            info->Effects[EFFECT_2].ApplyAuraName == SPELL_AURA_MOD_DAMAGE_PERCENT_DONE &&
            info->Effects[EFFECT_2].MiscValue == SPELL_SCHOOL_MASK_ALL)
        {
            info->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_ADD_PCT_MODIFIER;
            info->Effects[EFFECT_2].MiscValue = SPELLMOD_DAMAGE;
            info->Effects[EFFECT_2].SpellClassMask = flag96(UINT32_MAX, UINT32_MAX, UINT32_MAX);
            info->ProcCharges = 1;
        }

        if (info->Id == SPELL_THRESH)
        {
            info->CasterAuraSpell = SPELL_THRESH_TRANSFORM;
            info->ExcludeCasterAuraSpell = SPELL_BLOODSHATTER_TRANSFORM;
        }
        else if (info->Id == SPELL_BLOODSHATTER)
            info->CasterAuraSpell = SPELL_BLOODSHATTER_TRANSFORM;
        else if (info->Id == SPELL_SOULSTONE_LURE && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_SUMMON &&
            info->Effects[EFFECT_0].MiscValue == NPC_SOULSTONE_LURE)
            info->Effects[EFFECT_0].MiscValueB = SUMMON_PROPERTIES_STATIONARY;
        else if (info->Id == SPELL_DEATHBRINGER &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER &&
            info->Effects[EFFECT_0].MiscValue == SPELLMOD_DURATION &&
            info->Effects[EFFECT_0].SpellClassMask == flag96(16777216, 0, 0))
            info->Effects[EFFECT_0].SpellClassMask = flag96(16777216, 536875008, 67108864);
    }
};

Creature* FindHarvestingGroundsAnchor(DynamicObject const* ground, Unit const* owner)
{
    std::list<Creature*> anchors;
    ground->GetCreatureListWithEntryInGrid(anchors, NPC_HARVESTING_GROUNDS, 5.0f);
    Creature* best = nullptr;
    float bestDistSq = 0.0f;
    for (Creature* candidate : anchors)
    {
        if (!candidate || !candidate->IsAlive() || !candidate->InSamePhase(ground) ||
            candidate->GetOwnerGUID() != owner->GetGUID())
            continue;
        float const distSq = ground->GetExactDistSq(candidate);
        if (!best || distSq < bestDistSq)
        {
            best = candidate;
            bestDistSq = distSq;
        }
    }
    return best;
}

class aura_ascension_reaper_harvesting_grounds : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_harvesting_grounds);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_HARVESTING_GROUNDS_PULL});
    }

    void Leave(AuraEffect const*, AuraEffectHandleModes)
    {
        Aura* aura = GetAura();
        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (aura->GetType() != DYNOBJ_AURA_TYPE || aura->IsRemoved() || aura->GetDuration() <= 0 ||
            !target || !target->IsAlive() || !caster || caster->IsFriendlyTo(target) ||
            target->IsImmuneToForcedMovement() || target->HasAura(SPELL_HARVESTING_GROUNDS_PULL))
            return;
        DynamicObject* ground = aura->GetDynobjOwner();
        if (!ground->IsInWorld() || !ground->IsInMap(target) || !ground->InSamePhase(target) ||
            ground->IsWithinDistInMap(target, ground->GetRadius(), true, false))
            return;
        Creature* anchor = FindHarvestingGroundsAnchor(ground, caster);
        if (!anchor)
            return;
        anchor->CastSpell(target, SPELL_HARVESTING_GROUNDS_PULL, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_reaper_harvesting_grounds::Leave,
            EFFECT_0, SPELL_AURA_MOD_MELEE_RANGED_HASTE, AURA_EFFECT_HANDLE_REAL);
    }
};

class npc_ascension_reaper_harvesting_grounds : public CreatureScript
{
public:
    npc_ascension_reaper_harvesting_grounds() : CreatureScript("npc_ascension_reaper_harvesting_grounds") { }

    struct GroundAI : public CreatureAI
    {
        explicit GroundAI(Creature* creature) : CreatureAI(creature) { }

        void IsSummonedBy(WorldObject* summoner) override
        {
            Unit* owner = summoner ? summoner->ToUnit() : nullptr;
            if (!owner)
                return;
            me->SetOwnerGUID(owner->GetGUID());
            me->SetCreatorGUID(owner->GetGUID());
            me->SetFaction(owner->GetFaction());
            if (owner->HasUnitFlag(UNIT_FLAG_PLAYER_CONTROLLED))
            {
                me->m_ControlledByPlayer = true;
                me->SetUnitFlag(UNIT_FLAG_PLAYER_CONTROLLED);
            }
            me->SetByteValue(UNIT_FIELD_BYTES_2, 1, owner->GetByteValue(UNIT_FIELD_BYTES_2, 1));
            me->SetIsCombatDisallowed(true);
            me->SetReactState(REACT_PASSIVE);
            me->SetCombatMovement(false);
        }

        void AttackStart(Unit*) override { }
        void UpdateAI(uint32) override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new GroundAI(creature);
    }
};

class npc_ascension_reaper_soulstone_lure : public CreatureScript
{
public:
    npc_ascension_reaper_soulstone_lure() : CreatureScript("npc_ascension_reaper_soulstone_lure") { }

    struct LureAI : public CreatureAI
    {
        explicit LureAI(Creature* creature) : CreatureAI(creature) { }

        void IsSummonedBy(WorldObject* summoner) override
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player || player->getClass() != CLASS_REAPER)
                return;

            me->SetOwnerGUID(player->GetGUID());
            me->SetCreatorGUID(player->GetGUID());
            me->SetFaction(player->GetFaction());
            me->SetReactState(REACT_PASSIVE);
            me->SetCombatMovement(false);
            me->CastSpell(me, SPELL_SOULSTONE_LURE_AURA, true);
        }

        void AttackStart(Unit*) override { }
        void UpdateAI(uint32) override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new LureAI(creature);
    }
};

class reaper_ghost_form_flag_carrier : public UnitScript
{
public:
    reaper_ghost_form_flag_carrier() : UnitScript("reaper_ghost_form_flag_carrier", true,
        {UNITHOOK_ON_AURA_APPLY}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!unit || !aura || !unit->IsPlayer())
            return;
        if (aura->GetId() == SPELL_GHOST_FORM)
        {
            for (uint32 flag : BattlegroundFlagAuras)
                unit->RemoveAurasDueToSpell(flag);
        }
        else if (std::find(BattlegroundFlagAuras.begin(), BattlegroundFlagAuras.end(), aura->GetId()) !=
            BattlegroundFlagAuras.end())
            unit->RemoveAurasDueToSpell(SPELL_GHOST_FORM);
    }
};

class aura_ascension_reaper_sinister_litany : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_sinister_litany);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo->Id == SPELL_SINISTER_LITANY &&
            spellInfo->Effects[EFFECT_2].ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER &&
            spellInfo->Effects[EFFECT_2].MiscValue == SPELLMOD_DAMAGE;
    }

    void AddPeriodicBonus(AuraEffect const* aurEff, AuraEffectHandleModes)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player || _periodicBonus)
            return;

        _periodicBonus = std::make_unique<SpellModifier>(GetAura());
        _periodicBonus->op = SPELLMOD_DOT;
        _periodicBonus->type = SPELLMOD_PCT;
        _periodicBonus->value = aurEff->GetAmount();
        _periodicBonus->mask = aurEff->GetSpellInfo()->Effects[EFFECT_2].SpellClassMask;
        _periodicBonus->spellId = SPELL_SINISTER_LITANY;
        player->AddSpellMod(_periodicBonus.get(), true);
    }

    void RemovePeriodicBonus(AuraEffect const*, AuraEffectHandleModes)
    {
        if (!_periodicBonus)
            return;

        if (Player* player = GetTarget()->ToPlayer())
            player->AddSpellMod(_periodicBonus.get(), false);
        _periodicBonus.reset();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_reaper_sinister_litany::AddPeriodicBonus, EFFECT_2,
            SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_reaper_sinister_litany::RemovePeriodicBonus, EFFECT_2,
            SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL);
    }

    std::unique_ptr<SpellModifier> _periodicBonus;
};
}

void AddSC_AscensionReaperSpellContracts()
{
    new reaper_spell_contracts();
    new reaper_spectre_strength_rating();
    RegisterSpellScript(aura_ascension_reaper_sinister_litany);
    RegisterSpellScript(aura_ascension_reaper_harvesting_grounds);
    new npc_ascension_reaper_harvesting_grounds();
    new npc_ascension_reaper_soulstone_lure();
    new reaper_ghost_form_flag_carrier();
}
