/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionRunemasterBrand.h"
#include "AscensionRunemasterEngravingPolicy.h"
#include "AscensionSpecialization.h"
#include "GameTime.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <array>
#include <limits>
#include <set>

namespace
{
constexpr uint32 SPECIALIZATION_ENGRAVEMENT = 61;
constexpr uint32 SPELL_RUNIC_BRAND_MARK = 712323;
constexpr uint32 SPELL_RUNIC_EXPLOSION = 712324;
constexpr uint32 SPELL_GENESIS = 500501;
constexpr uint32 SPELL_GENESIS_DAMAGE = 500502;
constexpr uint32 SPELL_FRIGID_FUSION = 803225;
constexpr uint32 SPELL_FRIGID_FUSION_DAMAGE = 572338;
constexpr uint32 SPELL_FRIGID_ELEMENTS = 707654;
constexpr uint32 SPELL_FIRE_ENGRAVING = 653211;
constexpr uint32 SPELL_FIREBRAND = 653210;
constexpr uint32 SPELL_WATER_ENGRAVING = 653214;
constexpr uint32 SPELL_WATER_ENGRAVING_DRAIN = 653261;
constexpr uint32 SPELL_ICE_ENGRAVING = 653266;
constexpr uint32 SPELL_ICE_ENGRAVING_STRIKE = 653217;
constexpr uint32 SPELL_ARCANE_ENGRAVING = 653267;
constexpr uint32 SPELL_ARCANE_ENGRAVING_MARK = 653263;
constexpr uint32 SPELL_AIR_ENGRAVING_DAMAGE = 653226;
constexpr uint32 SPELL_EARTH_ENGRAVING_DAMAGE = 653272;
constexpr uint32 SPELL_WATER_ENGRAVING_FROST = 712492;
constexpr uint32 SPELL_ARCANE_ENGRAVING_STORED_HEALING = 712493;
constexpr uint32 SPELL_CONVERGENCE_DAMAGE = 560241;

struct WeaponEngraving
{
    uint32 Aura;
    uint32 Effect;
};

constexpr WeaponEngraving WeaponEngravings[] =
{
    {SPELL_FIRE_ENGRAVING, SPELL_FIREBRAND},
    {SPELL_WATER_ENGRAVING, SPELL_WATER_ENGRAVING_DRAIN},
    {SPELL_ICE_ENGRAVING, SPELL_ICE_ENGRAVING_STRIKE},
    {SPELL_ARCANE_ENGRAVING, SPELL_ARCANE_ENGRAVING_MARK}
};

bool IsRunemaster(Unit const* unit)
{
    return unit && unit->IsPlayer() && unit->getClass() == CLASS_SPIRIT_MAGE;
}

bool IsRunicBrand(uint32 id)
{
    return id == 712299 || (id >= 712301 && id <= 712307);
}

bool IsBrandRuneblade(uint32 id)
{
    return id == 707141 || (id >= 707143 && id <= 707148) || (id >= 573444 && id <= 573447);
}

class spell_ascension_runemaster_brand : public SpellScript
{
    PrepareSpellScript(spell_ascension_runemaster_brand);

    bool Validate(SpellInfo const* info) override
    {
        return info && IsRunicBrand(info->Id) && info->SpellFamilyName == uint32(CLASS_SPIRIT_MAGE) + 6 &&
            info->Effects[EFFECT_2].Effect == SPELL_EFFECT_TRIGGER_SPELL &&
            info->Effects[EFFECT_2].TriggerSpell == SPELL_RUNIC_BRAND_MARK &&
            ValidateSpellInfo({SPELL_RUNIC_BRAND_MARK});
    }

    bool Load() override
    {
        Unit* caster = GetCaster();
        return caster && caster->IsPlayer() && caster->getClass() == CLASS_SPIRIT_MAGE;
    }

    void PreventEarlyMark(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void MarkSuccessfulTarget()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!target || target == caster || caster->IsFriendlyTo(target) || !_marked.insert(target->GetGUID()).second)
            return;

        caster->CastSpell(target, SPELL_RUNIC_BRAND_MARK, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_ascension_runemaster_brand::PreventEarlyMark,
            EFFECT_2, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_runemaster_brand::PreventEarlyMark,
            EFFECT_2, SPELL_EFFECT_TRIGGER_SPELL);
        AfterHit += SpellHitFn(spell_ascension_runemaster_brand::MarkSuccessfulTarget);
    }

    std::set<ObjectGuid> _marked;
};

class spell_ascension_runemaster_brand_runeblade : public SpellScript
{
    PrepareSpellScript(spell_ascension_runemaster_brand_runeblade);

    bool Validate(SpellInfo const* info) override
    {
        return info && IsBrandRuneblade(info->Id) && info->SpellFamilyName == uint32(CLASS_SPIRIT_MAGE) + 6 &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
            info->Effects[EFFECT_1].Effect == SPELL_EFFECT_TRIGGER_SPELL &&
            info->Effects[EFFECT_1].TriggerSpell == SPELL_RUNIC_EXPLOSION &&
            ValidateSpellInfo({SPELL_RUNIC_BRAND_MARK, SPELL_RUNIC_EXPLOSION});
    }

    bool Load() override
    {
        Unit* caster = GetCaster();
        return caster && caster->IsPlayer() && caster->getClass() == CLASS_SPIRIT_MAGE;
    }

    void PreventUnconditionalExplosion(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void SpendMarkOnSuccessfulHit(SpellEffIndex)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!target || target == caster || caster->IsFriendlyTo(target) || !_processed.insert(target->GetGUID()).second)
            return;

        Unit* damageCaster = GetOriginalCaster();
        if (target->IsImmunedToDamage(damageCaster ? damageCaster : caster, GetSpellInfo()))
            return;

        Aura* mark = target->GetAura(SPELL_RUNIC_BRAND_MARK, caster->GetGUID());
        if (!mark || !mark->IsUsingCharges() || !mark->GetCharges())
            return;

        mark->ModCharges(-1);
        _pending.insert(target->GetGUID());
    }

    void ExplodeAfterHit()
    {
        Unit* target = GetHitUnit();
        if (!target || !_pending.erase(target->GetGUID()))
            return;

        GetCaster()->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
            SPELL_RUNIC_EXPLOSION, true);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_ascension_runemaster_brand_runeblade::PreventUnconditionalExplosion,
            EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_runemaster_brand_runeblade::PreventUnconditionalExplosion,
            EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
        OnEffectHitTarget += SpellEffectFn(spell_ascension_runemaster_brand_runeblade::SpendMarkOnSuccessfulHit,
            EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        AfterHit += SpellHitFn(spell_ascension_runemaster_brand_runeblade::ExplodeAfterHit);
    }

    std::set<ObjectGuid> _processed;
    std::set<ObjectGuid> _pending;
};

class runemaster_genesis_accumulation : public UnitScript
{
public:
    runemaster_genesis_accumulation() : UnitScript("runemaster_genesis_accumulation", true, {UNITHOOK_ON_DAMAGE}) { }

    void OnDamage(Unit* attacker, Unit* victim, uint32& damage) override
    {
        if (!damage || !victim || attacker == victim || !IsRunemaster(attacker))
            return;
        for (uint32 spell : {SPELL_GENESIS, SPELL_FRIGID_FUSION})
            if (Aura* accumulator = victim->GetAura(spell, attacker->GetGUID()))
                accumulator->SetScriptValue(spell, accumulator->GetScriptValue(spell) + damage);
    }
};

class aura_ascension_runemaster_genesis : public AuraScript
{
    PrepareAuraScript(aura_ascension_runemaster_genesis);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_GENESIS_DAMAGE});
    }

    void Unleash(AuraEffect const*, AuraEffectHandleModes)
    {
        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !IsRunemaster(caster) ||
            !caster->IsAlive() || !target->IsAlive())
            return;
        uint64 const amount = GetAura()->GetScriptValue(SPELL_GENESIS) *
            std::clamp(GetSpellInfo()->Effects[EFFECT_1].MiscValueB, 0, 100) / 100;
        if (amount)
            caster->CastCustomSpell(SPELL_GENESIS_DAMAGE, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())), target, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_runemaster_genesis::Unleash, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_runemaster_frigid_fusion : public AuraScript
{
    PrepareAuraScript(aura_ascension_runemaster_frigid_fusion);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_FRIGID_FUSION_DAMAGE, SPELL_FRIGID_ELEMENTS});
    }

    void Release(AuraEffect const*, AuraEffectHandleModes)
    {
        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE || !IsRunemaster(caster) ||
            !caster->IsAlive() || !target->IsAlive())
            return;
        int32 percent = GetSpellInfo()->Effects[EFFECT_1].MiscValueB;
        if (AuraEffect const* elements = caster->GetAuraEffect(SPELL_FRIGID_ELEMENTS, EFFECT_2))
            percent += elements->GetAmount();
        uint64 const amount = GetAura()->GetScriptValue(SPELL_FRIGID_FUSION) * std::clamp(percent, 0, 100) / 100;
        if (amount)
            caster->CastCustomSpell(SPELL_FRIGID_FUSION_DAMAGE, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())), target, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_runemaster_frigid_fusion::Release, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_ascension_runemaster_genesis_damage : public SpellScript
{
    PrepareSpellScript(spell_ascension_runemaster_genesis_damage);

    bool Load() override
    {
        return IsRunemaster(GetCaster());
    }

    void TriggerWeaponEngraving()
    {
        Unit* target = GetHitUnit();
        if (!target || GetHitDamage() <= 0)
            return;
        TriggerRunemasterWeaponEngravings(GetCaster(), target);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_ascension_runemaster_genesis_damage::TriggerWeaponEngraving);
    }
};

void ApplyGenesisContracts(SpellInfo* info)
{
    SpellEffectInfo const& brand = info->Effects[EFFECT_0];
    SpellEffectInfo& accumulation = info->Effects[EFFECT_1];
    if (info->Id == SPELL_GENESIS && accumulation.IsAura(SPELL_AURA_SCHOOL_ABSORB) && accumulation.MiscValueB == 50 &&
        brand.IsAura(SPELL_AURA_DUMMY) && brand.TriggerSpell == SPELL_GENESIS_DAMAGE)
        accumulation.ApplyAuraName = SPELL_AURA_DUMMY;

    if (info->Id == SPELL_GENESIS_DAMAGE && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
        !info->Effects[EFFECT_1].Effect && !info->Effects[EFFECT_2].Effect)
    {
        info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
        info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
        info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
        info->AscensionInheritsResolvedAmount = true;
        info->AscensionInheritsPowerScaling = true;
        info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
    }
}

void ApplyFrigidFusionContracts(SpellInfo* info)
{
    SpellEffectInfo const& fusion = info->Effects[EFFECT_0];
    SpellEffectInfo& accumulation = info->Effects[EFFECT_1];
    if (info->Id == SPELL_FRIGID_FUSION && accumulation.IsAura(SPELL_AURA_SCHOOL_ABSORB) &&
        accumulation.MiscValueB == 20 && fusion.IsAura(SPELL_AURA_DUMMY) &&
        fusion.TriggerSpell == SPELL_FRIGID_FUSION_DAMAGE)
        accumulation.ApplyAuraName = SPELL_AURA_DUMMY;

    if (info->Id == SPELL_FRIGID_FUSION_DAMAGE && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE)
    {
        info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
        info->AscensionInheritsResolvedAmount = true;
        info->AscensionInheritsPowerScaling = true;
        info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
    }
}

enum class WeaponHand
{
    Main,
    Off,
    None
};

ObjectGuid EquippedWeaponGuid(Player const* player, uint8 slot)
{
    Item const* weapon = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
    return weapon ? weapon->GetGUID() : ObjectGuid::Empty;
}

WeaponHand HandOfEngraving(Player const* player, ObjectGuid engravedWeapon)
{
    if (!engravedWeapon)
        return WeaponHand::None;
    if (engravedWeapon == EquippedWeaponGuid(player, EQUIPMENT_SLOT_MAINHAND))
        return WeaponHand::Main;
    if (engravedWeapon == EquippedWeaponGuid(player, EQUIPMENT_SLOT_OFFHAND))
        return WeaponHand::Off;
    return WeaponHand::None;
}

WeaponHand OtherHand(WeaponHand hand)
{
    return hand == WeaponHand::Main ? WeaponHand::Off : WeaponHand::Main;
}

bool HasSameEngravingOnHand(Player const* player, uint32 engraving, WeaponHand hand)
{
    ObjectGuid const weapon = EquippedWeaponGuid(player,
        hand == WeaponHand::Main ? EQUIPMENT_SLOT_MAINHAND : EQUIPMENT_SLOT_OFFHAND);
    return weapon && player->GetAura(engraving, player->GetGUID(), weapon);
}

struct EngravingDraw
{
    ProcEventInfo const* Event = nullptr;
    Spell const* Cast = nullptr;
    DamageInfo const* Damage = nullptr;
    ObjectGuid Owner;
    ObjectGuid Victim;
    Milliseconds Time = 0ms;
    WeaponAttackType AttackType = BASE_ATTACK;
    WeaponHand Hand = WeaponHand::None;

    bool SameEvent(EngravingDraw const& other) const
    {
        return Event == other.Event && Cast == other.Cast && Damage == other.Damage && Owner == other.Owner &&
            Victim == other.Victim && Time == other.Time && AttackType == other.AttackType;
    }
};

thread_local std::array<EngravingDraw, 4> EngravingDraws;
thread_local std::size_t NextEngravingDraw = 0;

WeaponHand DrawnEngravingHand(Player const* player, ProcEventInfo& eventInfo)
{
    Unit const* target = eventInfo.GetActionTarget();
    DamageInfo const* damage = eventInfo.GetDamageInfo();
    EngravingDraw draw{&eventInfo, eventInfo.GetProcSpell(), damage, player->GetGUID(),
        target ? target->GetGUID() : ObjectGuid::Empty, GameTime::GetGameTimeMS(),
        damage ? damage->GetAttackType() : BASE_ATTACK};
    for (EngravingDraw const& made : EngravingDraws)
        if (made.Hand != WeaponHand::None && made.SameEvent(draw))
            return made.Hand;
    draw.Hand = urand(0, 1) ? WeaponHand::Off : WeaponHand::Main;
    EngravingDraws[NextEngravingDraw] = draw;
    NextEngravingDraw = (NextEngravingDraw + 1) % EngravingDraws.size();
    return draw.Hand;
}

bool IsWeaponEngravingPayload(uint32 spellId)
{
    switch (spellId)
    {
        case SPELL_FIREBRAND:
        case SPELL_WATER_ENGRAVING_DRAIN:
        case SPELL_ICE_ENGRAVING_STRIKE:
        case SPELL_ARCANE_ENGRAVING_MARK:
        case SPELL_AIR_ENGRAVING_DAMAGE:
        case SPELL_EARTH_ENGRAVING_DAMAGE:
        case SPELL_WATER_ENGRAVING_FROST:
        case SPELL_ARCANE_ENGRAVING_STORED_HEALING:
        case SPELL_CONVERGENCE_DAMAGE:
            return true;
        default:
            return false;
    }
}

bool IsWeaponScaledEngravingDamage(uint32 spellId)
{
    return spellId == SPELL_FIREBRAND || spellId == SPELL_ICE_ENGRAVING_STRIKE ||
        spellId == SPELL_ARCANE_ENGRAVING_MARK || spellId == SPELL_EARTH_ENGRAVING_DAMAGE;
}

float EquippedWeaponDps(Player const* player, WeaponAttackType attackType)
{
    float minimumDamage = 0.0f;
    float maximumDamage = 0.0f;
    for (uint8 i = 0; i < MAX_ITEM_PROTO_DAMAGES; ++i)
    {
        minimumDamage += player->GetWeaponDamageRange(attackType, MINDAMAGE, i);
        maximumDamage += player->GetWeaponDamageRange(attackType, MAXDAMAGE, i);
    }
    return AscensionRunemasterEngravingPolicy::WeaponDps(minimumDamage, maximumDamage,
        player->GetAttackTime(attackType));
}

float AverageMeleeWeaponDps(Player const* player)
{
    float totalDps = 0.0f;
    uint8 weapons = 0;
    for (WeaponAttackType attackType : {BASE_ATTACK, OFF_ATTACK})
        if (player->HasWeaponForAttack(attackType))
        {
            totalDps += EquippedWeaponDps(player, attackType);
            ++weapons;
        }
    return weapons ? totalDps / float(weapons) : 0.0f;
}

class runemaster_engraving_weapon_scaling : public UnitScript
{
public:
    runemaster_engraving_weapon_scaling() : UnitScript("runemaster_engraving_weapon_scaling", true,
        {UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN, UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK}) { }

    void ModifySpellDamageTaken(Unit*, Unit* attacker, int32& damage, SpellInfo const* info) override
    {
        Scale(attacker, damage, info);
    }

    void ModifyPeriodicDamageAurasTick(Unit*, Unit* attacker, uint32& damage, SpellInfo const* info) override
    {
        Scale(attacker, damage, info);
    }

private:
    template<class Amount>
    static void Scale(Unit const* attacker, Amount& damage, SpellInfo const* info)
    {
        if (!info || !IsWeaponScaledEngravingDamage(info->Id) || !IsRunemaster(attacker))
            return;
        Player const* player = attacker->ToPlayer();
        if (GetAscensionActiveSpecialization(player) != SPECIALIZATION_ENGRAVEMENT)
            return;
        damage = Amount(float(damage) * AscensionRunemasterEngravingPolicy::DamageFactor(
            AverageMeleeWeaponDps(player), player->GetLevel()));
    }
};
}

void ForgetRunemasterEngravingDraws()
{
    EngravingDraws.fill(EngravingDraw());
}

void TriggerRunemasterWeaponEngravings(Unit* caster, Unit* target)
{
    for (WeaponEngraving const& engraving : WeaponEngravings)
        if (target->IsAlive() && caster->HasAura(engraving.Aura, caster->GetGUID()))
            caster->CastSpell(target, engraving.Effect, TRIGGERED_FULL_MASK);
}

bool RunemasterEngravingRollsForDamageHand(Aura const* engraving, ProcEventInfo& eventInfo)
{
    if (SpellInfo const* spell = eventInfo.GetSpellInfo())
    {
        if (spell->Id == SPELL_GENESIS_DAMAGE)
            return false;
        if (IsWeaponEngravingPayload(spell->Id) &&
            (!eventInfo.GetProcSpell() || eventInfo.GetProcSpell()->IsTriggered()))
            return false;
    }
    Player const* player = engraving->GetUnitOwner()->ToPlayer();
    WeaponHand const engravedHand = player ? HandOfEngraving(player, engraving->GetCastItemGUID()) : WeaponHand::None;
    if (engravedHand == WeaponHand::None)
        return true;
    return !HasSameEngravingOnHand(player, engraving->GetId(), OtherHand(engravedHand)) ||
        DrawnEngravingHand(player, eventInfo) == engravedHand;
}

void ApplyAscensionRunemasterBrandContracts(SpellInfo* info)
{
    if (!info || info->SpellFamilyName != uint32(CLASS_SPIRIT_MAGE) + 6)
        return;

    ApplyGenesisContracts(info);
    ApplyFrigidFusionContracts(info);

    SpellEffectInfo& fistBonus = info->Effects[EFFECT_1];
    if (info->Id == SPELL_FIRE_ENGRAVING && fistBonus.IsAura(SPELL_AURA_ADD_PCT_MODIFIER) &&
        fistBonus.MiscValue == SPELLMOD_DAMAGE && !fistBonus.SpellClassMask)
        fistBonus.SpellClassMask = flag96(0, 0, 0x00008000);

    SpellEffectInfo& effect = info->Effects[EFFECT_0];
    if (info->Id == SPELL_RUNIC_BRAND_MARK && !info->ProcFlags && !info->ProcCharges && !info->StackAmount &&
        effect.IsAura(SPELL_AURA_DUMMY) && effect.TargetA.GetTarget() == TARGET_UNIT_TARGET_ENEMY &&
        !effect.TargetB.GetTarget() && info->SpellFamilyFlags == flag96(1048576, 0, 0) &&
        !info->Effects[EFFECT_1].Effect && !info->Effects[EFFECT_2].Effect)
        info->ProcCharges = 1;

    if (info->Id == SPELL_RUNIC_EXPLOSION && effect.Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
        effect.TargetA.GetTarget() == TARGET_DEST_TARGET_ENEMY && effect.TargetB.GetTarget() == TARGET_UNIT_DEST_AREA_ENEMY &&
        info->SchoolMask == SPELL_SCHOOL_MASK_FIRE && info->SpellFamilyFlags == flag96(0, 32, 0) &&
        !info->Effects[EFFECT_1].Effect && !info->Effects[EFFECT_2].Effect)
    {
        info->SchoolMask = SPELL_SCHOOL_MASK_FIRE | SPELL_SCHOOL_MASK_ARCANE;
        effect.TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);
        info->_InitializeExplicitTargetMask();
    }
}

void AddAscensionRunemasterBrandScripts()
{
    RegisterSpellScript(spell_ascension_runemaster_brand);
    RegisterSpellScript(spell_ascension_runemaster_brand_runeblade);
    new runemaster_genesis_accumulation();
    new runemaster_engraving_weapon_scaling();
    RegisterSpellScript(aura_ascension_runemaster_genesis);
    RegisterSpellScript(aura_ascension_runemaster_frigid_fusion);
    RegisterSpellScript(spell_ascension_runemaster_genesis_damage);
}
