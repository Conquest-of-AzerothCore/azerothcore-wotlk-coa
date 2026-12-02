#include <array>
#include <cassert>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <set>
using uint32 = std::uint32_t;
using int32 = std::int32_t;
enum AuraType : uint32
{
    SPELL_AURA_NONE = 0,
    SPELL_AURA_PERIODIC_DAMAGE = 3,
    SPELL_AURA_PERIODIC_ENERGIZE = 24,
    SPELL_AURA_MOD_POWER_REGEN = 85,
    SPELL_AURA_MOD_RATING = 189,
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
struct SpellDurationEntry
{
    uint32 ID;
    int32 Duration[3];
};
SpellDurationEntry const Durations[] = { { 1, { 10000, 0, 10000 } }, { 8, { 15000, 0, 15000 } },
    { 9, { 30000, 0, 30000 } }, { 18, { 20000, 0, 20000 } }, { 29, { 12000, 0, 12000 } },
    { 31, { 8000, 0, 8000 } }, { 63, { 25000, 0, 25000 } } };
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
    bool IsAura(AuraType aura) const { return Effect == SPELL_EFFECT_APPLY_AURA && ApplyAuraName == aura; }
};
class SpellInfo
{
public:
    uint32 Id = 0;
    uint32 SpellFamilyName = 0;
    uint32 DmgClass = SPELL_DAMAGE_CLASS_MAGIC;
    bool RangedWeapon = false;
    bool UseRangedAttackPowerForDamage = false;
    bool UseMeleeAttackPowerForDamage = false;
    SpellDurationEntry const* DurationEntry = nullptr;
    std::array<SpellEffectInfo, 3> Effects;
    int32 GetMaxDuration() const { return DurationEntry ? DurationEntry->Duration[2] : 0; }
    bool IsRangedWeaponSpell() const { return RangedWeapon; }
};

SpellInfo* Loaded = nullptr;
std::set<uint32> FixedIds;

void ApplySpellFix(std::initializer_list<uint32> spellIds, void(*fix)(SpellInfo*))
{
    for (uint32 spellId : spellIds)
    {
        FixedIds.insert(spellId);
        if (Loaded && Loaded->Id == spellId)
            fix(Loaded);
    }
}

// ACTUAL_SOURCE

WeaponAttackType SelectedAttackPower(SpellInfo const* spellProto)
{
    // ACTUAL_SELECTOR
    return attType;
}

void Fix(SpellInfo& spellInfo)
{
    Loaded = &spellInfo;
    ApplyWorldforgedItemSpellFixes();
    Loaded = nullptr;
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
        { { 901964, 313894, 317894, 321894 }, SPELLFAMILY_GENERIC, SPELL_DAMAGE_CLASS_NONE, false },
    };
    for (Expected const& group : ranged)
        for (uint32 id : group.ids)
        {
            SpellInfo spell = Spell(id, group.family, group.damageClass, group.rangedWeapon);
            assert(SelectedAttackPower(&spell) == BASE_ATTACK);
            Fix(spell);
            assert(spell.UseRangedAttackPowerForDamage && !spell.UseMeleeAttackPowerForDamage);
            assert(SelectedAttackPower(&spell) == RANGED_ATTACK);
        }

    Expected const melee[] = {
        { { 303065, 312881, 316881, 320881, 304238, 313428, 317428, 321428 }, SPELLFAMILY_GENERIC,
            SPELL_DAMAGE_CLASS_RANGED, true },
        { { 201063 }, SPELLFAMILY_HUNTER, SPELL_DAMAGE_CLASS_RANGED, true },
    };
    for (Expected const& group : melee)
        for (uint32 id : group.ids)
        {
            SpellInfo spell = Spell(id, group.family, group.damageClass, group.rangedWeapon);
            assert(SelectedAttackPower(&spell) == RANGED_ATTACK);
            Fix(spell);
            assert(spell.UseMeleeAttackPowerForDamage && !spell.UseRangedAttackPowerForDamage);
            assert(SelectedAttackPower(&spell) == BASE_ATTACK);
        }

    for (SpellInfo changed : { Spell(304243, 0, SPELL_DAMAGE_CLASS_RANGED, true),
             Spell(304113, 9, SPELL_DAMAGE_CLASS_RANGED, false), Spell(303065, 0, SPELL_DAMAGE_CLASS_MELEE, true),
             Spell(201063, 0, SPELL_DAMAGE_CLASS_RANGED, true), Spell(312303, 0, SPELL_DAMAGE_CLASS_RANGED, true) })
    {
        Fix(changed);
        assert(!changed.UseRangedAttackPowerForDamage && !changed.UseMeleeAttackPowerForDamage);
    }

    SpellInfo flagged = Spell(2, 0, SPELL_DAMAGE_CLASS_NONE, false);
    flagged.UseRangedAttackPowerForDamage = true;
    assert(SelectedAttackPower(&flagged) == RANGED_ATTACK);
}

void CheckSpellValues()
{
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

int main()
{
    CheckAttackPower();
    CheckSpellValues();
    std::set<uint32> const listed = { 304243, 313439, 317439, 321439, 304070, 313102, 317102, 321102, 304113, 313186,
        317186, 321186, 202024, 312521, 316521, 320521, 901964, 313894, 317894, 321894, 303065, 312881, 316881, 320881,
        304238, 313428, 317428, 321428, 201063, 312430, 316430, 320430, 312373, 316373, 320373, 312272, 316272, 320272,
        304184, 313330, 317330, 321330, 304176, 313313, 317313, 321313 };
    assert(FixedIds == listed);
    std::cout << "PASS: Worldforged arrows, Scalding Shells and Arcane Bolt use ranged AP; Thistlefur, Blessed Shell "
                 "and Fiery Charge use melee AP; Branch of Mourning ticks 70/78/85, Moltenflow tiers heal "
                 "73-98/84-113/97-130, Eldara tiers last 12 sec, baby murlocs last 10/15/20/25 sec, Corrupted Mana "
                 "grants 200/252/288/328 mana\n";
    return 0;
}
