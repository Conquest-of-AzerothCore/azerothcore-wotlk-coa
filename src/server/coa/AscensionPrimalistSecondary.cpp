/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionAreaPoolCap.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <limits>

namespace
{
enum PrimalistSecondarySpells : uint32
{
    SPELL_ANCIENT_OF_LORE = 805105,
    SPELL_ANCIENT_SLOW = 504369,
    SPELL_VOLCANIC_BLAST = 681353,
    SPELL_HAMMER_OF_LIFE_HEAL = 806073,
    SPELL_HAMMER_OF_LIFE_DAMAGE = 807651,
    SPELL_CRACKING_EARTH = 560145,
    SPELL_CRACKING_STACK = 560146,
    SPELL_EARTHS_EMBRACE = 806143,
    SPELL_EMBRACED_BY_EARTH = 561037,
    SPELL_EMBRACE_DISORIENT = 706200,
    SPELL_GAZE = 805919,
    SPELL_GAZE_SLOW = 572908,
    SPELL_SAVAGE_FRENZY = 806549,
    SPELL_SAVAGE_FRENZY_OWNER = 807286,
    SPELL_TOTEM_WARRIOR = 704099,
    SPELL_TOTEM_WARRIOR_HIT = 555732,
    SPELL_WILDCLAW_OFFHAND = 504240,
    SPELL_BOON_OF_THE_BEAR = 500939,
    SPELL_STONE_GRIP = 800145,
    SPELL_ELEMENTAL_CASCADE_HEAL = 570051,
    SPELL_RAGING_EARTH = 681089
};

bool IsTerrasurge(uint32 id)
{
    switch (id)
    {
        case 681119:
        case 681223:
        case 681224:
        case 681225:
        case 681226:
        case 681227:
        case 574160:
        case 574161:
        case 574162:
            return true;
        default:
            return false;
    }
}

bool IsSeismicWave(uint32 id)
{
    return id == 805462 || (id >= 572873 && id <= 572878);
}

class primalist_secondary_auras : public UnitScript
{
public:
    primalist_secondary_auras() : UnitScript("primalist_secondary_auras", true,
        {UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        Player* player = unit ? unit->ToPlayer() : nullptr;
        if (player && player->getClass() == CLASS_WILDWALKER && aura &&
            aura->GetId() == SPELL_ANCIENT_OF_LORE && aura->GetCasterGUID() == player->GetGUID() &&
            !player->HasAura(SPELL_ANCIENT_SLOW, player->GetGUID()))
            player->AddAura(SPELL_ANCIENT_SLOW, player);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode mode) override
    {
        Player* player = unit ? unit->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_WILDWALKER || !application)
            return;
        Aura* aura = application->GetBase();
        if (aura->GetCasterGUID() != player->GetGUID())
            return;
        if (aura->GetId() == SPELL_ANCIENT_OF_LORE)
            player->RemoveAurasDueToSpell(SPELL_ANCIENT_SLOW, player->GetGUID());
        if (aura->GetId() == SPELL_CRACKING_EARTH)
            player->RemoveAurasDueToSpell(SPELL_CRACKING_STACK, player->GetGUID());
        if (aura->GetId() == SPELL_EARTHS_EMBRACE && mode == AURA_REMOVE_BY_EXPIRE &&
            player->IsAlive() && player->IsInWorld() && player->HasAura(SPELL_EMBRACED_BY_EARTH, player->GetGUID()))
            player->CastSpell(player, SPELL_EMBRACE_DISORIENT, true);
    }
};

class spell_ascension_totem_warrior : public SpellScript
{
    PrepareSpellScript(spell_ascension_totem_warrior);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_TOTEM_WARRIOR, SPELL_TOTEM_WARRIOR_HIT, SPELL_BOON_OF_THE_BEAR});
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_WILDWALKER &&
            GetSpellInfo()->Id != SPELL_WILDCLAW_OFFHAND;
    }

    void Repeat()
    {
        Unit* owner = GetCaster();
        Unit* victim = GetHitUnit();
        if (!victim || !victim->IsAlive() || owner->IsFriendlyTo(victim) || GetHitDamage() <= 0 ||
            !owner->HasAura(SPELL_BOON_OF_THE_BEAR, owner->GetGUID()))
            return;

        if (AuraEffect const* talent = owner->GetAuraEffect(SPELL_TOTEM_WARRIOR, EFFECT_0, owner->GetGUID()))
        {
            int32 amount = int32(int64(GetHitDamage()) * std::clamp(talent->GetAmount(), 0, 100) / 100);
            if (amount)
                owner->CastCustomSpell(SPELL_TOTEM_WARRIOR_HIT, SPELLVALUE_BASE_POINT0, amount, victim,
                    TRIGGERED_FULL_MASK, nullptr, talent);
        }
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_ascension_totem_warrior::Repeat);
    }
};

class spell_ascension_savage_frenzy : public SpellScript
{
    PrepareSpellScript(spell_ascension_savage_frenzy);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_SAVAGE_FRENZY_OWNER});
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_WILDWALKER;
    }

    SpellCastResult CheckCast()
    {
        Unit* caster = GetCaster();
        Unit* pet = caster->GetGuardianPet();
        if (!pet)
            pet = caster->GetCharm();
        if (!pet)
            return SPELL_FAILED_NO_PET;
        if (!pet->IsAlive())
            return SPELL_FAILED_TARGETS_DEAD;
        if (!caster->IsFriendlyTo(pet))
            return SPELL_FAILED_BAD_TARGETS;
        return SPELL_CAST_OK;
    }

    void BuffOwner()
    {
        if (GetHitUnit())
            GetCaster()->CastSpell(GetCaster(), SPELL_SAVAGE_FRENZY_OWNER, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_savage_frenzy::CheckCast);
        AfterHit += SpellHitFn(spell_ascension_savage_frenzy::BuffOwner);
    }
};

class aura_ascension_volcanic_blast : public AuraScript
{
    PrepareAuraScript(aura_ascension_volcanic_blast);

    bool Check(ProcEventInfo& event)
    {
        Unit* player = GetTarget();
        Unit* victim = event.GetActionTarget();
        DamageInfo const* damage = event.GetDamageInfo();
        return player->IsPlayer() && player->getClass() == CLASS_WILDWALKER && player->IsAlive() &&
            GetCaster() == player && event.GetActor() == player && victim && victim != player &&
            !player->IsFriendlyTo(victim) && damage && damage->GetDamage() &&
            (event.GetHitMask() & PROC_HIT_CRITICAL) &&
            (damage->GetSchoolMask() & (SPELL_SCHOOL_MASK_NORMAL | SPELL_SCHOOL_MASK_NATURE));
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        uint64 amount = uint64(event.GetDamageInfo()->GetDamage()) * std::clamp(effect->GetAmount(), 0, 100) / 100;
        if (amount)
            GetTarget()->CastCustomSpell(SPELL_VOLCANIC_BLAST, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())),
                event.GetActionTarget(), TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_volcanic_blast::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_volcanic_blast::Proc, EFFECT_0, AuraType(354));
    }
};

class aura_ascension_natures_blessing : public AuraScript
{
    PrepareAuraScript(aura_ascension_natures_blessing);

    bool Validate(SpellInfo const* info) override
    {
        return info->SpellFamilyName == 37 && info->Effects[EFFECT_0].ApplyAuraName == 354 &&
            info->Effects[EFFECT_0].TriggerSpell == 807561 && ValidateSpellInfo({807561});
    }

    bool Load() override
    {
        return GetUnitOwner()->IsPlayer() && GetUnitOwner()->getClass() == CLASS_WILDWALKER;
    }

    bool Check(ProcEventInfo& event)
    {
        SpellInfo const* info = event.GetSpellInfo();
        HealInfo const* heal = event.GetHealInfo();
        Unit* target = event.GetActionTarget();
        bool seismicWave = info && IsSeismicWave(info->Id);
        return seismicWave && event.GetActor() == GetTarget() && target && target->IsAlive() &&
            GetTarget()->IsFriendlyTo(target) && heal && heal->GetHeal();
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        uint64 amount = uint64(event.GetHealInfo()->GetHeal()) * std::clamp(effect->GetAmount(), 0, 100) / 100;
        if (amount)
            GetTarget()->CastCustomSpell(807561, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())),
                event.GetActionTarget(), TRIGGERED_FULL_MASK, nullptr, effect);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_natures_blessing::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_natures_blessing::Proc, EFFECT_0, AuraType(354));
    }
};

class aura_ascension_hammer_of_life : public AuraScript
{
    PrepareAuraScript(aura_ascension_hammer_of_life);

    bool Check(ProcEventInfo& event)
    {
        Unit* player = GetTarget();
        Unit* victim = event.GetActionTarget();
        DamageInfo const* damage = event.GetDamageInfo();
        return player->IsPlayer() && player->getClass() == CLASS_WILDWALKER && player->IsAlive() &&
            GetCaster() == player && event.GetActor() == player && victim && victim != player &&
            !player->IsFriendlyTo(victim) && damage && damage->GetDamage();
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        uint64 const baseDamage = uint64(event.GetDamageInfo()->GetDamage());
        uint64 const healAmount = baseDamage * std::clamp(effect->GetAmount(), 0, 100) / 100;
        AuraEffect const* damageEffect = GetAura()->GetEffect(EFFECT_2);
        int32 const damagePercent = damageEffect ? std::clamp(damageEffect->GetAmount(), 0, 100) : 0;
        uint64 const damageAmount = baseDamage * damagePercent / 100;
        if (!healAmount && !damageAmount)
            return;
        if (healAmount)
        {
            int32 const healValue = int32(std::min<uint64>(healAmount, std::numeric_limits<int32>::max()));
            GetTarget()->CastCustomSpell(SPELL_HAMMER_OF_LIFE_HEAL, SPELLVALUE_BASE_POINT0, healValue, GetTarget(),
                TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_DISALLOW_PROC_EVENTS));
        }
        if (damageAmount)
        {
            int32 const damageValue = int32(std::min<uint64>(damageAmount, std::numeric_limits<int32>::max()));
            GetTarget()->CastCustomSpell(SPELL_HAMMER_OF_LIFE_DAMAGE, SPELLVALUE_BASE_POINT0, damageValue, GetTarget(),
                TRIGGERED_FULL_MASK);
        }
    }

    void IgnoreSecondTrigger(AuraEffect const*, ProcEventInfo&)
    {
        PreventDefaultAction();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_hammer_of_life::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_hammer_of_life::Proc, EFFECT_0, AuraType(354));
        OnEffectProc += AuraEffectProcFn(aura_ascension_hammer_of_life::IgnoreSecondTrigger, EFFECT_2, AuraType(354));
    }
};

class primalist_volcanic_targets : public AllSpellScript
{
public:
    primalist_volcanic_targets() : AllSpellScript("primalist_volcanic_targets", {ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32, uint32, bool) override
    {
        Player* player = spell->GetCaster()->ToPlayer();
        if (!player || player->getClass() != CLASS_WILDWALKER || !player->IsAlive() ||
            spell->GetSpellInfo()->Id != SPELL_VOLCANIC_BLAST || miss != SPELL_MISS_NONE ||
            !target || target == player || player->IsFriendlyTo(target) ||
            !player->HasAura(SPELL_CRACKING_EARTH, player->GetGUID()))
            return;
        uint64 count = spell->GetScriptValue(SPELL_CRACKING_STACK) + 1;
        spell->SetScriptValue(SPELL_CRACKING_STACK, count);
        if (count == 5)
            player->CastSpell(player, SPELL_CRACKING_STACK, true);
    }
};

class spell_ascension_gaze_of_theradras : public SpellScript
{
    PrepareSpellScript(spell_ascension_gaze_of_theradras);

    bool Load() override { return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_WILDWALKER; }

    void Before(SpellMissInfo miss)
    {
        Unit* target = GetHitUnit();
        _newVictim = miss == SPELL_MISS_NONE && target && target->CanHaveThreatList() &&
            target->GetVictim() != GetCaster();
    }

    void After()
    {
        Unit* target = GetHitUnit();
        if (_newVictim && target && target->IsAlive() && target->HasAura(SPELL_GAZE, GetCaster()->GetGUID()))
            GetCaster()->CastSpell(target, SPELL_GAZE_SLOW, true);
    }

    void Register() override
    {
        BeforeHit += BeforeSpellHitFn(spell_ascension_gaze_of_theradras::Before);
        AfterHit += SpellHitFn(spell_ascension_gaze_of_theradras::After);
    }

    bool _newVictim = false;
};

class spell_ascension_seismic_wave : public SpellScript
{
    PrepareSpellScript(spell_ascension_seismic_wave);

    void AddHealingPower(SpellEffIndex)
    {
        int32 power = GetCaster()->SpellBaseHealingBonusDone(GetSpellInfo()->GetSchoolMask());
        SetEffectValue(GetEffectValue() + int32(power * 0.3f));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_seismic_wave::AddHealingPower, EFFECT_0, SPELL_EFFECT_HEAL);
    }
};

class primalist_secondary_metadata : public GlobalScript
{
public:
    primalist_secondary_metadata() : GlobalScript("primalist_secondary_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->SpellFamilyName != 37)
            return;
        if (info->Id == SPELL_SAVAGE_FRENZY_OWNER && info->SpellFamilyFlags == flag96(0, 0, 0))
            info->SpellFamilyFlags[1] |= 0x4000;
        if (info->Id == SPELL_VOLCANIC_BLAST || info->Id == SPELL_TOTEM_WARRIOR_HIT)
        {
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
            info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
        }
        if (info->Id == SPELL_CRACKING_EARTH)
        {
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
            info->ProcFlags = 0;
        }
        if (info->Id == SPELL_CRACKING_STACK)
            info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_MOD_MAX_AFFECTED_TARGETS;
        if (info->Id == SPELL_EMBRACE_DISORIENT)
            info->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_TAKE_DAMAGE;
        if (info->Id == SPELL_GAZE_SLOW)
            info->ProcCharges = 1;
        if (info->Id == SPELL_ANCIENT_SLOW || info->Id == SPELL_CRACKING_STACK || info->Id == SPELL_GAZE_SLOW)
        {
            info->AttributesCu &= ~SPELL_ATTR0_CU_FORCE_AURA_SAVING;
            info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
        }
        if (info->Id == SPELL_STONE_GRIP)
        {
            info->Effects[EFFECT_1].Effect = 0;
            info->Mechanic = MECHANIC_SAPPED;
        }
        if (IsTerrasurge(info->Id))
            info->AscensionIgnoreAbsorb = true;
        if (info->Id == SPELL_ELEMENTAL_CASCADE_HEAL &&
            info->Effects[EFFECT_0].TargetB.GetTarget() == TARGET_UNIT_DEST_AREA_ALLY)
        {
            info->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);
            info->_InitializeExplicitTargetMask();
        }
        if (IsSeismicWave(info->Id) && info->Effects[EFFECT_1].Effect == SPELL_EFFECT_SCHOOL_DAMAGE)
            info->Effects[EFFECT_1].RadiusEntry = info->Effects[EFFECT_0].RadiusEntry;
        if (info->Id == SPELL_WILDCLAW_OFFHAND || info->Id == 500693 || info->Id == 806186 || info->Id == 803140)
            info->AttributesEx3 |= SPELL_ATTR3_NOT_A_PROC;
    }
};

class primalist_resources : public PlayerScript
{
public:
    primalist_resources()
        : PlayerScript("primalist_resources", {PLAYERHOOK_ON_PLAYER_HAS_ACTIVE_POWER_TYPE})
    {
    }

    bool OnPlayerHasActivePowerType(Player const* player, Powers power) override
    {
        return player && player->getClass() == CLASS_WILDWALKER && power == POWER_RAGE;
    }
};

class primalist_raging_earth_pool_cap : public AllSpellScript
{
public:
    primalist_raging_earth_pool_cap()
        : AllSpellScript("primalist_raging_earth_pool_cap",
            {ALLSPELLHOOK_ON_SPELL_CHECK_CAST, ALLSPELLHOOK_ON_BEFORE_EFFECTS})
    {
    }

    static Position PoolPos(Spell const* spell, Unit const* caster)
    {
        if (spell->m_targets.HasDst())
            return *spell->m_targets.GetDstPos();
        return caster->GetPosition();
    }

    void OnSpellCheckCast(Spell* spell, bool strict, SpellCastResult& result) override
    {
        if (!strict || result != SPELL_CAST_OK || !spell || spell->GetSpellInfo()->Id != SPELL_RAGING_EARTH)
            return;
        Unit* caster = spell->GetCaster();
        if (caster && AscensionAreaPool::HasFreshOverlap(caster, PoolPos(spell, caster), SPELL_RAGING_EARTH, 2.5f, 1200))
            result = SPELL_FAILED_DONT_REPORT;
    }

    void OnSpellBeforeEffects(Spell* spell, Unit* caster, SpellInfo const* info) override
    {
        if (!spell || !caster || !info || info->Id != SPELL_RAGING_EARTH)
            return;
        AscensionAreaPool::PreparePool(caster, PoolPos(spell, caster), SPELL_RAGING_EARTH, 4, 2.5f, 0);
    }
};
}

void AddSC_AscensionPrimalistSecondary()
{
    new primalist_secondary_auras();
    new primalist_resources();
    new primalist_volcanic_targets();
    new primalist_secondary_metadata();
    new primalist_raging_earth_pool_cap();
    RegisterSpellScript(aura_ascension_volcanic_blast);
    RegisterSpellScript(spell_ascension_totem_warrior);
    RegisterSpellScript(spell_ascension_savage_frenzy);
    RegisterSpellScript(aura_ascension_natures_blessing);
    RegisterSpellScript(aura_ascension_hammer_of_life);
    RegisterSpellScript(spell_ascension_gaze_of_theradras);
    RegisterSpellScript(spell_ascension_seismic_wave);
}
