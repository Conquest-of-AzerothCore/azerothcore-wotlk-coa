#include "AscensionSpecLoot.h"
#include "ItemTemplate.h"
#include <gtest/gtest.h>

using AscensionSpecLoot::Choose;
using AscensionSpecLoot::ItemView;
using AscensionSpecLoot::Profile;
using AscensionSpecLoot::Rolls;
using AscensionSpecLoot::SpecRole;

namespace
{
ItemView Armor(uint32 subClass, uint32 inventoryType, AscensionSpecLoot::StatList stats)
{
    return { ITEM_CLASS_ARMOR, subClass, inventoryType, std::move(stats) };
}

ItemView Weapon(uint32 subClass, uint32 inventoryType, AscensionSpecLoot::StatList stats)
{
    return { ITEM_CLASS_WEAPON, subClass, inventoryType, std::move(stats) };
}

Profile Caster()
{
    Profile profile;
    profile.ArmorSubclass = ITEM_SUBCLASS_ARMOR_CLOTH;
    profile.WeaponStyles = AscensionSpecLoot::STYLE_STAFF | AscensionSpecLoot::STYLE_ONE_HAND |
        AscensionSpecLoot::STYLE_HELD | AscensionSpecLoot::STYLE_WAND;
    profile.Weights[ITEM_MOD_INTELLECT] = 0.4f;
    profile.Weights[ITEM_MOD_SPIRIT] = 0.5f;
    profile.Weights[ITEM_MOD_SPELL_POWER] = 1.0f;
    profile.Weights[ITEM_MOD_CRIT_RATING] = 0.9f;
    return profile;
}

Profile PlateTank()
{
    Profile profile;
    profile.Role = SpecRole::Tank;
    profile.ArmorSubclass = ITEM_SUBCLASS_ARMOR_PLATE;
    profile.WeaponStyles = AscensionSpecLoot::STYLE_ONE_HAND | AscensionSpecLoot::STYLE_SHIELD;
    profile.Weights[ITEM_MOD_STRENGTH] = 2.0f;
    profile.Weights[ITEM_MOD_STAMINA] = 1.1f;
    profile.Weights[ITEM_MOD_ATTACK_POWER] = 1.0f;
    profile.Weights[ITEM_MOD_DEFENSE_SKILL_RATING] = 1.05f;
    profile.Weights[ITEM_MOD_DODGE_RATING] = 0.9f;
    return profile;
}

Rolls Rolled(bool school, bool tank, bool healer)
{
    Rolls rolls;
    rolls.School = school;
    rolls.TankStats = tank;
    rolls.HealerStats = healer;
    return rolls;
}
}

TEST(SpecLootProfile, PlateSpecNeverTakesLowerArmor)
{
    std::vector<ItemView> const items = {
        Armor(ITEM_SUBCLASS_ARMOR_LEATHER, INVTYPE_CHEST, { { ITEM_MOD_STRENGTH, 30 }, { ITEM_MOD_DEFENSE_SKILL_RATING, 20 } }),
        Armor(ITEM_SUBCLASS_ARMOR_PLATE, INVTYPE_CHEST, { { ITEM_MOD_STRENGTH, 20 }, { ITEM_MOD_DEFENSE_SKILL_RATING, 10 } }),
    };
    EXPECT_EQ(Choose(PlateTank(), items, Rolled(true, true, true), 0.8f), std::vector<std::size_t>({ 1 }));
}

TEST(SpecLootProfile, CloaksAndJewelryIgnoreTheArmorClass)
{
    std::vector<ItemView> const items = {
        Armor(ITEM_SUBCLASS_ARMOR_CLOTH, INVTYPE_CLOAK, { { ITEM_MOD_SPELL_POWER, 20 } }),
        Armor(ITEM_SUBCLASS_ARMOR_MISC, INVTYPE_FINGER, { { ITEM_MOD_SPELL_POWER, 20 } }),
    };
    EXPECT_EQ(Choose(Caster(), items, Rolled(true, true, true), 0.8f), std::vector<std::size_t>({ 0, 1 }));
}

TEST(SpecLootProfile, CasterGetsSpellPowerOnTheSchoolRollAndOtherwiseNot)
{
    std::vector<ItemView> const items = {
        Armor(ITEM_SUBCLASS_ARMOR_CLOTH, INVTYPE_HEAD, { { ITEM_MOD_INTELLECT, 20 }, { ITEM_MOD_SPELL_POWER, 20 } }),
        Armor(ITEM_SUBCLASS_ARMOR_CLOTH, INVTYPE_HEAD, { { ITEM_MOD_INTELLECT, 20 }, { ITEM_MOD_SPIRIT, 20 } }),
    };
    EXPECT_EQ(Choose(Caster(), items, Rolled(true, true, true), 0.0f), std::vector<std::size_t>({ 0 }));
    EXPECT_EQ(Choose(Caster(), items, Rolled(false, true, true), 0.0f), std::vector<std::size_t>({ 1 }));
}

TEST(SpecLootProfile, TankGetsTankStatsOnTheTankRoll)
{
    std::vector<ItemView> const items = {
        Armor(ITEM_SUBCLASS_ARMOR_PLATE, INVTYPE_LEGS, { { ITEM_MOD_STRENGTH, 30 }, { ITEM_MOD_ATTACK_POWER, 40 } }),
        Armor(ITEM_SUBCLASS_ARMOR_PLATE, INVTYPE_LEGS, { { ITEM_MOD_STAMINA, 30 }, { ITEM_MOD_DEFENSE_SKILL_RATING, 20 } }),
    };
    EXPECT_EQ(Choose(PlateTank(), items, Rolled(true, true, true), 0.0f), std::vector<std::size_t>({ 1 }));
    EXPECT_EQ(Choose(PlateTank(), items, Rolled(true, false, true), 0.0f), std::vector<std::size_t>({ 0 }));
}

TEST(SpecLootProfile, HealerPrefersSpiritOrMp5)
{
    Profile healer = Caster();
    healer.Role = SpecRole::Healer;
    healer.Weights[ITEM_MOD_MANA_REGENERATION] = 2.5f;
    std::vector<ItemView> const items = {
        Armor(ITEM_SUBCLASS_ARMOR_CLOTH, INVTYPE_HANDS, { { ITEM_MOD_SPELL_POWER, 20 }, { ITEM_MOD_CRIT_RATING, 15 } }),
        Armor(ITEM_SUBCLASS_ARMOR_CLOTH, INVTYPE_HANDS, { { ITEM_MOD_SPELL_POWER, 20 }, { ITEM_MOD_MANA_REGENERATION, 6 } }),
    };
    EXPECT_EQ(Choose(healer, items, Rolled(true, true, true), 0.0f), std::vector<std::size_t>({ 1 }));
    EXPECT_EQ(Choose(healer, items, Rolled(true, true, false), 0.0f), std::vector<std::size_t>({ 0 }));
}

TEST(SpecLootProfile, CasterSkipsTwoHandedAxesButTakesStaves)
{
    std::vector<ItemView> const items = {
        Weapon(ITEM_SUBCLASS_WEAPON_AXE2, INVTYPE_2HWEAPON, { { ITEM_MOD_SPELL_POWER, 40 } }),
        Weapon(ITEM_SUBCLASS_WEAPON_STAFF, INVTYPE_2HWEAPON, { { ITEM_MOD_SPELL_POWER, 40 } }),
        Armor(ITEM_SUBCLASS_ARMOR_SHIELD, INVTYPE_SHIELD, { { ITEM_MOD_SPELL_POWER, 40 } }),
    };
    EXPECT_EQ(Choose(Caster(), items, Rolled(true, true, true), 0.8f), std::vector<std::size_t>({ 1 }));
}

TEST(SpecLootProfile, AttackPowerAndAgilityCostTheSameBudget)
{
    Profile agile;
    agile.Weights[ITEM_MOD_AGILITY] = 2.0f;
    agile.Weights[ITEM_MOD_ATTACK_POWER] = 1.0f;
    EXPECT_FLOAT_EQ(AscensionSpecLoot::Fitness(agile, { { ITEM_MOD_AGILITY, 20 } }),
        AscensionSpecLoot::Fitness(agile, { { ITEM_MOD_ATTACK_POWER, 40 } }));
    EXPECT_GT(AscensionSpecLoot::Fitness(agile, { { ITEM_MOD_AGILITY, 20 } }),
        AscensionSpecLoot::Fitness(agile, { { ITEM_MOD_INTELLECT, 20 } }));
}

TEST(SpecLootProfile, MainStatsAreWeightedTogether)
{
    Profile hybrid;
    hybrid.ArmorSubclass = ITEM_SUBCLASS_ARMOR_PLATE;
    hybrid.Weights[ITEM_MOD_STRENGTH] = 2.2f;
    hybrid.Weights[ITEM_MOD_INTELLECT] = 1.2f;
    hybrid.Weights[ITEM_MOD_SPELL_POWER] = 1.0f;
    hybrid.Weights[ITEM_MOD_ATTACK_POWER] = 0.75f;
    std::vector<ItemView> const items = {
        Armor(ITEM_SUBCLASS_ARMOR_PLATE, INVTYPE_HEAD, { { ITEM_MOD_STRENGTH, 20 }, { ITEM_MOD_SPELL_POWER, 20 } }),
        Armor(ITEM_SUBCLASS_ARMOR_PLATE, INVTYPE_HEAD, { { ITEM_MOD_INTELLECT, 20 }, { ITEM_MOD_SPELL_POWER, 20 } }),
        Armor(ITEM_SUBCLASS_ARMOR_PLATE, INVTYPE_HEAD, { { ITEM_MOD_AGILITY, 20 }, { ITEM_MOD_SPELL_POWER, 20 } }),
    };
    EXPECT_EQ(Choose(hybrid, items, Rolled(true, true, true), 0.6f), std::vector<std::size_t>({ 0, 1 }));
}

TEST(SpecLootProfile, FitnessBandIsMeasuredPerSlot)
{
    std::vector<ItemView> const items = {
        Weapon(ITEM_SUBCLASS_WEAPON_STAFF, INVTYPE_2HWEAPON, { { ITEM_MOD_SPELL_POWER, 60 } }),
        Armor(ITEM_SUBCLASS_ARMOR_CLOTH, INVTYPE_HEAD, { { ITEM_MOD_STAMINA, 30 }, { ITEM_MOD_SPELL_POWER, 10 } }),
        Armor(ITEM_SUBCLASS_ARMOR_CLOTH, INVTYPE_HEAD, { { ITEM_MOD_STAMINA, 60 }, { ITEM_MOD_SPELL_POWER, 4 } }),
        Armor(ITEM_SUBCLASS_ARMOR_CLOTH, INVTYPE_ROBE, { { ITEM_MOD_STAMINA, 30 }, { ITEM_MOD_SPELL_POWER, 10 } }),
    };
    EXPECT_EQ(Choose(Caster(), items, Rolled(true, true, true), 0.6f), std::vector<std::size_t>({ 0, 1, 3 }));
}

TEST(SpecLootProfile, OffHandGearHasItsOwnFitnessBand)
{
    std::vector<ItemView> const items = {
        Weapon(ITEM_SUBCLASS_WEAPON_SWORD, INVTYPE_WEAPON, { { ITEM_MOD_STRENGTH, 30 }, { ITEM_MOD_DEFENSE_SKILL_RATING, 5 } }),
        Armor(ITEM_SUBCLASS_ARMOR_SHIELD, INVTYPE_SHIELD, { { ITEM_MOD_STAMINA, 30 }, { ITEM_MOD_DEFENSE_SKILL_RATING, 20 } }),
    };
    EXPECT_EQ(Choose(PlateTank(), items, Rolled(true, true, true), 0.6f), std::vector<std::size_t>({ 0, 1 }));
}
