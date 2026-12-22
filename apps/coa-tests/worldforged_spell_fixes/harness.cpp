#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <iterator>
using uint32 = std::uint32_t;
using int32 = std::int32_t;
enum AuraType : uint32
{
    SPELL_AURA_NONE = 0,
    SPELL_AURA_PERIODIC_DAMAGE = 3,
    SPELL_AURA_DUMMY = 4,
    SPELL_AURA_PERIODIC_ENERGIZE = 24,
    SPELL_AURA_PROC_TRIGGER_SPELL = 42,
    SPELL_AURA_MOD_POWER_REGEN = 85,
    SPELL_AURA_MOD_RATING = 189,
    SPELL_AURA_PERIODIC_DUMMY = 226,
    SPELL_AURA_ASCENSION_PROC_PERCENT_EVENT = 354,
};
enum Powers : int32
{
    POWER_MANA = 0,
    POWER_RAGE = 1,
};
enum SpellEffIndex : uint32
{
    EFFECT_0 = 0,
};
enum WeaponAttackType
{
    BASE_ATTACK,
    OFF_ATTACK,
    RANGED_ATTACK,
};
constexpr uint32 SPELL_EFFECT_APPLY_AURA = 6;
constexpr uint32 SPELL_EFFECT_SCHOOL_DAMAGE = 2;
constexpr uint32 SPELL_EFFECT_HEAL = 10;
constexpr uint32 SPELL_EFFECT_SUMMON = 28;
constexpr uint32 SPELLFAMILY_GENERIC = 0;
constexpr uint32 SPELLFAMILY_PRIEST = 6;
constexpr uint32 SPELLFAMILY_DRUID = 7;
constexpr uint32 SPELLFAMILY_HUNTER = 9;
constexpr uint32 SPELLFAMILY_SHAMAN = 11;
constexpr uint32 SPELL_DAMAGE_CLASS_NONE = 0;
constexpr uint32 SPELL_DAMAGE_CLASS_MAGIC = 1;
constexpr uint32 SPELL_DAMAGE_CLASS_MELEE = 2;
constexpr uint32 SPELL_DAMAGE_CLASS_RANGED = 3;
constexpr int32 ITEM_SUBCLASS_MASK_WEAPON_RANGED = (1 << 2) | (1 << 3) | (1 << 16) | (1 << 18) | (1 << 19);
constexpr int32 THISTLEFUR_SUBCLASS_MASK = 262156;
enum SpellAttr0 : uint32
{
    SPELL_ATTR0_USES_RANGED_SLOT = 0x2,
};
constexpr uint32 SPELL_ATTR2_CANT_CRIT = 0x20000000;
constexpr uint32 SPELL_ATTR3_IGNORE_CASTER_MODIFIERS = 0x20000000;
struct SpellDurationEntry
{
    uint32 ID;
    int32 Duration[3];
};
SpellDurationEntry const Durations[] = { { 1, { 10000, 0, 10000 } }, { 8, { 15000, 0, 15000 } },
    { 9, { 30000, 0, 30000 } }, { 18, { 20000, 0, 20000 } }, { 29, { 12000, 0, 12000 } },
    { 21, { -1, 0, -1 } }, { 31, { 8000, 0, 8000 } }, { 63, { 25000, 0, 25000 } } };
struct DurationStore
{
    SpellDurationEntry const* LookupEntry(uint32 id) const
    {
        for (SpellDurationEntry const& entry : Durations)
            if (entry.ID == id)
                return &entry;
        return nullptr;
    }
} sSpellDurationStore;
class SpellEffectInfo
{
public:
    uint32 Effect = 0;
    AuraType ApplyAuraName = SPELL_AURA_NONE;
    uint32 Amplitude = 0;
    int32 BasePoints = 0;
    int32 DieSides = 1;
    int32 MiscValue = 0;
    uint32 TriggerSpell = 0;
    bool IsAura(AuraType aura) const { return Effect == SPELL_EFFECT_APPLY_AURA && ApplyAuraName == aura; }
};
class SpellInfo
{
public:
    uint32 Id = 0;
    uint32 SpellFamilyName = 0;
    uint32 DmgClass = SPELL_DAMAGE_CLASS_MAGIC;
    bool RangedWeapon = false;
    uint32 Attributes = 0;
    uint32 AttributesEx2 = 0;
    uint32 AttributesEx3 = 0;
    bool AscensionInheritsResolvedAmount = false;
    bool AscensionInheritsPowerScaling = false;
    int32 EquippedItemClass = -1;
    int32 EquippedItemSubClassMask = 0;
    bool UseRangedAttackPowerForDamage = false;
    SpellDurationEntry const* DurationEntry = nullptr;
    std::array<SpellEffectInfo, 3> Effects;
    int32 GetMaxDuration() const { return DurationEntry ? DurationEntry->Duration[2] : 0; }
    bool IsRangedWeaponSpell() const
    {
        return RangedWeapon || (EquippedItemSubClassMask & ITEM_SUBCLASS_MASK_WEAPON_RANGED);
    }
    bool HasAttribute(SpellAttr0 attribute) const { return Attributes & attribute; }
};

// ACTUAL_SOURCE

WeaponAttackType SelectedAttackPower(SpellInfo const* spellProto)
{
    // ACTUAL_SELECTOR
    return attType;
}

void Fix(SpellInfo& spellInfo)
{
    ApplyWorldforgedItemSpellContracts(&spellInfo);
}

SpellInfo Spell(uint32 id, uint32 family, uint32 damageClass, bool rangedWeapon)
{
    SpellInfo info;
    info.Id = id;
    info.SpellFamilyName = family;
    info.DmgClass = damageClass;
    info.RangedWeapon = rangedWeapon;
    return info;
}

SpellInfo Aura(uint32 id, uint32 family, AuraType aura, int32 basePoints, uint32 amplitude, uint32 durationId)
{
    SpellInfo info;
    info.Id = id;
    info.SpellFamilyName = family;
    info.DurationEntry = sSpellDurationStore.LookupEntry(durationId);
    info.Effects[0].Effect = SPELL_EFFECT_APPLY_AURA;
    info.Effects[0].ApplyAuraName = aura;
    info.Effects[0].BasePoints = basePoints;
    info.Effects[0].Amplitude = amplitude;
    return info;
}

void CheckAttackPower()
{
    struct Expected { std::initializer_list<uint32> ids; uint32 family; uint32 damageClass; bool rangedWeapon; };
    Expected const ranged[] = {
        { { 304243, 313439, 317439, 321439 }, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_MELEE, true },
        { { 304070, 313102, 317102, 321102, 304113, 313186, 317186, 321186, 202024, 312521, 316521, 320521 },
            SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_RANGED, false },
        { { 901964, 313894, 317894, 321894, 313289, 317289, 321289 }, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_NONE,
            false },
    };
    for (Expected const& group : ranged)
        for (uint32 id : group.ids)
        {
            SpellInfo spell = Spell(id, group.family, group.damageClass, group.rangedWeapon);
            assert(SelectedAttackPower(&spell) == BASE_ATTACK);
            Fix(spell);
            assert(spell.UseRangedAttackPowerForDamage);
            assert(SelectedAttackPower(&spell) == RANGED_ATTACK);
        }

    for (uint32 id : { 303065u, 312881u, 316881u, 320881u })
    {
        SpellInfo thorns = Spell(id, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_RANGED, false);
        thorns.EquippedItemSubClassMask = THISTLEFUR_SUBCLASS_MASK;
        assert(SelectedAttackPower(&thorns) == RANGED_ATTACK);
        Fix(thorns);
        assert(thorns.EquippedItemSubClassMask == 0 && !thorns.UseRangedAttackPowerForDamage);
        assert(SelectedAttackPower(&thorns) == BASE_ATTACK);

        SpellInfo equipped = Spell(id, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_RANGED, false);
        equipped.EquippedItemClass = 2;
        equipped.EquippedItemSubClassMask = THISTLEFUR_SUBCLASS_MASK;
        Fix(equipped);
        assert(equipped.EquippedItemSubClassMask == THISTLEFUR_SUBCLASS_MASK);

        SpellInfo rangedSlot = Spell(id, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_RANGED, false);
        rangedSlot.Attributes = SPELL_ATTR0_USES_RANGED_SLOT;
        rangedSlot.EquippedItemSubClassMask = THISTLEFUR_SUBCLASS_MASK;
        Fix(rangedSlot);
        assert(rangedSlot.EquippedItemSubClassMask == THISTLEFUR_SUBCLASS_MASK);
    }

    SpellInfo fieryCharge = Spell(201063, SPELLFAMILY_HUNTER, SPELL_DAMAGE_CLASS_RANGED, true);
    assert(SelectedAttackPower(&fieryCharge) == RANGED_ATTACK);
    Fix(fieryCharge);
    assert(fieryCharge.DmgClass == SPELL_DAMAGE_CLASS_MELEE && SelectedAttackPower(&fieryCharge) == BASE_ATTACK);
    for (uint32 id : { 312303u, 316303u, 320303u })
    {
        SpellInfo tier = Spell(id, SPELLFAMILY_HUNTER, SPELL_DAMAGE_CLASS_MELEE, true);
        Fix(tier);
        assert(tier.DmgClass == SPELL_DAMAGE_CLASS_MELEE && SelectedAttackPower(&tier) == BASE_ATTACK);
    }
    SpellInfo otherCharge = Spell(201063, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_RANGED, true);
    Fix(otherCharge);
    assert(otherCharge.DmgClass == SPELL_DAMAGE_CLASS_RANGED);

    Expected const nativeRanged[] = {
        { { 304238, 313428, 317428, 321428 }, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_RANGED, true },
    };
    for (Expected const& group : nativeRanged)
        for (uint32 id : group.ids)
        {
            SpellInfo spell = Spell(id, group.family, group.damageClass, group.rangedWeapon);
            Fix(spell);
            assert(!spell.UseRangedAttackPowerForDamage);
            assert(SelectedAttackPower(&spell) == RANGED_ATTACK);
        }

    for (SpellInfo changed : { Spell(304243, 0, SPELL_DAMAGE_CLASS_RANGED, true),
             Spell(304113, 9, SPELL_DAMAGE_CLASS_RANGED, false), Spell(303065, 0, SPELL_DAMAGE_CLASS_MELEE, true),
             Spell(201063, 0, SPELL_DAMAGE_CLASS_RANGED, true), Spell(312303, 0, SPELL_DAMAGE_CLASS_RANGED, true) })
    {
        Fix(changed);
        assert(!changed.UseRangedAttackPowerForDamage);
    }

    SpellInfo flagged = Spell(2, 0, SPELL_DAMAGE_CLASS_NONE, false);
    flagged.UseRangedAttackPowerForDamage = true;
    assert(SelectedAttackPower(&flagged) == RANGED_ATTACK);
}

void CheckSpellValues()
{
    struct Bolt { uint32 id; int32 damage; };
    Bolt const bolts[] = { { 901964, 30 }, { 313894, 76 }, { 317894, 98 }, { 321894, 112 } };
    int32 previousBolt = 0;
    for (Bolt const& expected : bolts)
    {
        SpellInfo bolt = Spell(expected.id, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_NONE, false);
        bolt.Effects[0].Effect = SPELL_EFFECT_SCHOOL_DAMAGE;
        bolt.Effects[0].BasePoints = 29;
        Fix(bolt);
        assert(bolt.Effects[0].BasePoints + 1 == expected.damage && expected.damage > previousBolt);
        Fix(bolt);
        assert(bolt.Effects[0].BasePoints + 1 == expected.damage);
        previousBolt = expected.damage;
    }
    SpellInfo otherBolt = Spell(313894, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_NONE, false);
    otherBolt.Effects[0].Effect = SPELL_EFFECT_SCHOOL_DAMAGE;
    otherBolt.Effects[0].BasePoints = 40;
    Fix(otherBolt);
    assert(otherBolt.Effects[0].BasePoints == 40);

    uint32 const branchIds[] = { 312430, 316430, 320430 };
    int32 const branchBefore[] = { 50, 58, 65 };
    int32 const branchTick[] = { 70, 78, 85 };
    for (int i = 0; i < 3; ++i)
    {
        SpellInfo tick = Aura(branchIds[i], SPELLFAMILY_PRIEST, SPELL_AURA_PERIODIC_DAMAGE, branchBefore[i], 3000, 0);
        Fix(tick);
        assert(tick.Effects[0].BasePoints + 1 == branchTick[i]);
        Fix(tick);
        assert(tick.Effects[0].BasePoints + 1 == branchTick[i]);
    }

    struct Heal { uint32 id; int32 basePoints; int32 dieSides; int32 low; int32 high; };
    Heal const heals[] = { { 312373, 44, 13, 73, 98 }, { 316373, 51, 15, 84, 113 }, { 320373, 57, 17, 97, 130 } };
    int32 previousLow = 70;
    for (Heal const& expected : heals)
    {
        SpellInfo heal = Aura(expected.id, SPELLFAMILY_SHAMAN, SPELL_AURA_NONE, expected.basePoints, 0, 0);
        heal.Effects[0].Effect = SPELL_EFFECT_HEAL;
        heal.Effects[0].DieSides = expected.dieSides;
        Fix(heal);
        SpellEffectInfo const& effect = heal.Effects[0];
        assert(effect.BasePoints + 1 == expected.low && effect.BasePoints + effect.DieSides == expected.high);
        assert(expected.low > previousLow);
        previousLow = expected.low;
    }

    for (uint32 id : { 312272u, 316272u, 320272u })
    {
        SpellInfo buff = Aura(id, SPELLFAMILY_SHAMAN, SPELL_AURA_MOD_RATING, 11, 0, 31);
        Fix(buff);
        assert(buff.GetMaxDuration() == 12000);
    }

    uint32 const murlocIds[] = { 304184, 313330, 317330, 321330 };
    int32 const murlocDuration[] = { 10000, 15000, 20000, 25000 };
    for (int i = 0; i < 4; ++i)
    {
        SpellInfo summon = Aura(murlocIds[i], SPELLFAMILY_GENERIC, SPELL_AURA_NONE, 0, 0, 9);
        summon.Effects[0].Effect = SPELL_EFFECT_SUMMON;
        summon.Effects[0].MiscValue = 304184;
        Fix(summon);
        assert(summon.GetMaxDuration() == murlocDuration[i]);
        assert(summon.Effects[0].MiscValue == 18152);
    }
    SpellInfo otherSummon = Aura(304184, SPELLFAMILY_DRUID, SPELL_AURA_NONE, 0, 0, 9);
    otherSummon.Effects[0].Effect = SPELL_EFFECT_SUMMON;
    otherSummon.Effects[0].MiscValue = 304184;
    Fix(otherSummon);
    assert(otherSummon.GetMaxDuration() == 30000 && otherSummon.Effects[0].MiscValue == 304184);

    struct Mana { uint32 id; AuraType aura; int32 basePoints; uint32 amplitude; int32 total; };
    Mana const mana[] = {
        { 304176, SPELL_AURA_PERIODIC_ENERGIZE, 49, 800, 200 },
        { 313313, SPELL_AURA_MOD_POWER_REGEN, 250, 0, 252 },
        { 317313, SPELL_AURA_MOD_POWER_REGEN, 288, 0, 288 },
        { 321313, SPELL_AURA_MOD_POWER_REGEN, 325, 0, 328 },
    };
    for (Mana const& expected : mana)
    {
        SpellInfo energize = Aura(expected.id, SPELLFAMILY_DRUID, expected.aura, expected.basePoints,
            expected.amplitude, 0);
        energize.Effects[0].MiscValue = POWER_RAGE;
        Fix(energize);
        SpellEffectInfo const& effect = energize.Effects[0];
        assert(effect.ApplyAuraName == SPELL_AURA_PERIODIC_ENERGIZE && effect.MiscValue == POWER_MANA);
        assert(effect.Amplitude == 1000);
        assert((4000 / int32(effect.Amplitude)) * (effect.BasePoints + 1) == expected.total);
    }

    for (SpellInfo changed : { Aura(312430, SPELLFAMILY_DRUID, SPELL_AURA_PERIODIC_DAMAGE, 50, 3000, 0),
             Aura(312430, SPELLFAMILY_PRIEST, SPELL_AURA_PERIODIC_DAMAGE, 51, 3000, 0),
             Aura(313313, SPELLFAMILY_PRIEST, SPELL_AURA_MOD_POWER_REGEN, 250, 0, 0),
             Aura(313313, SPELLFAMILY_DRUID, SPELL_AURA_MOD_RATING, 250, 0, 0),
             Aura(201147, SPELLFAMILY_PRIEST, SPELL_AURA_PERIODIC_DAMAGE, 60, 3000, 0) })
    {
        SpellInfo before = changed;
        Fix(changed);
        assert(changed.Effects[0].BasePoints == before.Effects[0].BasePoints);
        assert(changed.Effects[0].ApplyAuraName == before.Effects[0].ApplyAuraName);
    }
    SpellInfo otherBuff = Aura(312272, SPELLFAMILY_DRUID, SPELL_AURA_MOD_RATING, 11, 0, 31);
    Fix(otherBuff);
    assert(otherBuff.GetMaxDuration() == 8000);
}

void CheckDeadProcContracts()
{
    for (uint32 id : { 201106u, 312368u, 316368u, 320368u })
    {
        SpellInfo fang = Aura(id, SPELLFAMILY_GENERIC, SPELL_AURA_ASCENSION_PROC_PERCENT_EVENT, 99, 0, 0);
        fang.Effects[0].TriggerSpell = 201107;
        Fix(fang);
        assert(fang.Effects[0].IsAura(SPELL_AURA_PROC_TRIGGER_SPELL) && fang.Effects[0].TriggerSpell == 201107);
    }
    SpellInfo otherFang = Aura(201106, SPELLFAMILY_GENERIC, SPELL_AURA_ASCENSION_PROC_PERCENT_EVENT, 99, 0, 0);
    otherFang.Effects[0].TriggerSpell = 201108;
    Fix(otherFang);
    assert(otherFang.Effects[0].IsAura(SPELL_AURA_ASCENSION_PROC_PERCENT_EVENT));

    for (uint32 id : { 313810u, 317810u, 321810u, 985810u })
    {
        SpellInfo counter = Aura(id, SPELLFAMILY_GENERIC, SPELL_AURA_PROC_TRIGGER_SPELL, 0, 0, 29);
        Fix(counter);
        assert(counter.GetMaxDuration() == -1);
    }
    SpellInfo otherCounter = Aura(313811, SPELLFAMILY_GENERIC, SPELL_AURA_PROC_TRIGGER_SPELL, 0, 0, 29);
    Fix(otherCounter);
    assert(otherCounter.GetMaxDuration() == 12000);

    for (uint32 id : { 202070u, 312599u, 316599u, 320599u })
    {
        SpellInfo collar = Aura(id, SPELLFAMILY_GENERIC, SPELL_AURA_DUMMY, 0, 0, 0);
        Fix(collar);
        assert(collar.Effects[0].IsAura(SPELL_AURA_PERIODIC_DUMMY) && collar.Effects[0].Amplitude == 5000);
    }
    SpellInfo otherCollar = Aura(202071, SPELLFAMILY_GENERIC, SPELL_AURA_DUMMY, 0, 0, 0);
    Fix(otherCollar);
    assert(otherCollar.Effects[0].IsAura(SPELL_AURA_DUMMY) && otherCollar.Effects[0].Amplitude == 0);
}

bool CopiesResolvedDamage(SpellInfo const& spell)
{
    return (spell.AttributesEx2 & SPELL_ATTR2_CANT_CRIT) &&
        (spell.AttributesEx3 & SPELL_ATTR3_IGNORE_CASTER_MODIFIERS) && spell.AscensionInheritsResolvedAmount &&
        spell.AscensionInheritsPowerScaling;
}

void CheckAutoShotCopy()
{
    SpellInfo fire = Spell(201122, SPELLFAMILY_PRIEST, SPELL_DAMAGE_CLASS_MAGIC, false);
    fire.Effects[0].Effect = SPELL_EFFECT_SCHOOL_DAMAGE;
    Fix(fire);
    assert(CopiesResolvedDamage(fire));

    SpellInfo other = Spell(201123, SPELLFAMILY_PRIEST, SPELL_DAMAGE_CLASS_MAGIC, false);
    other.Effects[0].Effect = SPELL_EFFECT_SCHOOL_DAMAGE;
    Fix(other);
    assert(!CopiesResolvedDamage(other) && !other.AttributesEx2 && !other.AttributesEx3);
}

int main()
{
    CheckAttackPower();
    CheckSpellValues();
    CheckDeadProcContracts();
    CheckAutoShotCopy();
    std::cout << "PASS: Worldforged arrows, Scalding Shells, Arcane Bolt and Sorrow Bolt are switched to ranged AP; "
                 "Blessed Shell keeps its native ranged AP; Thistlefur cloak thorns and Fiery Charge use melee AP; "
                 "Branch of Mourning ticks 70/78/85, Moltenflow tiers heal 73-98/84-113/97-130, Eldara tiers last "
                 "12 sec, baby murlocs last 10/15/20/25 sec, Corrupted Mana grants 200/252/288/328 mana, Arcane Bolt "
                 "deals 30/76/98/112, Infernal Fang procs its strike, Molten Fang keeps counting, Niby's Training "
                 "Collar rechecks the demon every 5 sec and Charred Barrel copies the auto shot's damage\n";
    return 0;
}
