/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionLfgClassRolesPolicy.h"
#include <gtest/gtest.h>
#include <vector>

namespace
{
constexpr std::uint8_t D = lfg::PLAYER_ROLE_DAMAGE;
constexpr std::uint8_t T = lfg::PLAYER_ROLE_TANK;
constexpr std::uint8_t H = lfg::PLAYER_ROLE_HEALER;

struct ClassCase
{
    char const* Name;
    std::vector<std::uint16_t> Specializations;
    std::uint8_t Roles;
};

std::vector<ClassCase> const Classes = {
    { "Barbarian", { 1, 2, 3 }, D },
    { "Witch Doctor", { 4, 5, 6 }, D | H },
    { "Felsworn", { 7, 8, 9 }, D | T },
    { "Witch Hunter", { 10, 11, 12, 97 }, D | T },
    { "Stormbringer", { 13, 14, 15 }, D },
    { "Knight of Xoroth", { 16, 17, 18 }, D | T },
    { "Guardian", { 19, 20, 21 }, D | T },
    { "Templar", { 22, 23, 24 }, D | T },
    { "Bloodmage", { 25, 26, 27, 99 }, D | T | H },
    { "Ranger", { 28, 29, 30 }, D },
    { "Chronomancer", { 31, 32, 33 }, D | H },
    { "Necromancer", { 34, 35, 36 }, D },
    { "Pyromancer", { 37, 38, 39 }, D | H },
    { "Cultist", { 40, 41, 42, 96 }, D | T | H },
    { "Starcaller", { 43, 44, 45, 100 }, D | T | H },
    { "Sun Cleric", { 46, 47, 48, 98 }, D | T | H },
    { "Tinker", { 49, 50, 51 }, D | H },
    { "Venomancer", { 52, 53, 54, 101 }, D | T | H },
    { "Reaper", { 55, 56, 57 }, D | T },
    { "Primalist", { 58, 59, 60, 95 }, D | T | H },
    { "Runemaster", { 61, 62, 63 }, D },
};
}

TEST(LfgClassRoles, EachClassQueuesOnlyAsItsSpecializationRoles)
{
    for (ClassCase const& c : Classes)
        EXPECT_EQ(LfgClassRoles::RolesOf(c.Specializations), c.Roles) << c.Name;
}

TEST(LfgClassRoles, DamageOnlyClassCannotTankOrHeal)
{
    std::uint8_t const roles = LfgClassRoles::RolesOf(std::vector<std::uint16_t>{ 1, 2, 3 });
    EXPECT_FALSE(roles & T);
    EXPECT_FALSE(roles & H);
    EXPECT_TRUE(roles & D);
}

TEST(LfgClassRoles, TankClassMayPickTankAndDamageTogether)
{
    std::uint8_t const roles = LfgClassRoles::RolesOf(std::vector<std::uint16_t>{ 19, 20, 21 });
    EXPECT_EQ(roles & (T | D), T | D);
}
