/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Util.h"
#include "gtest/gtest.h"

/**
 * @brief Tests for melee/ranged spell crit damage ordering (issue #24976)
 *
 * The inline melee/ranged spell crit code in CalculateSpellDamageTaken previously
 * applied SPELLMOD_CRIT_DAMAGE_BONUS BEFORE aura percentage modifiers. Both
 * CalculateSpellDamageTaken and SpellCriticalDamageBonus scale only the critical
 * bonus portion with aura % modifiers FIRST, then apply SPELLMOD_CRIT_DAMAGE_BONUS:
 *
 *   1. Initialize crit_bonus to base damage (100% bonus for melee/ranged)
 *   2. Apply aura % modifiers to crit_bonus and clamp negatives to 0
 *   3. Apply SPELLMOD_CRIT_DAMAGE_BONUS to crit_bonus and clamp negatives to 0
 *   4. Recombine damage + crit_bonus
 *
 * With bonus-only aura scaling on +100% base crit bonus:
 *   100% * 1.03 = 103%          (aura % on bonus first)
 *   103% * 140% = 144.2%        (talent mod on bonus second)
 *   100% + 144.2% = 244.2%      (recombine)
 */

namespace
{

/**
 * Replicates the bonus-only inline crit code (aura % first on bonus,
 * matching CalculateSpellDamageTaken and SpellCriticalDamageBonus) for melee/ranged spells.
 *
 * @param damage      Base spell damage before crit
 * @param auraCritMod Aura crit % modifier (e.g. 3 for meta gem +3%)
 * @param spellModPct SPELLMOD_CRIT_DAMAGE_BONUS % (e.g. 40 for Mortal Shots)
 */
int32 CorrectCritOrder(int32 damage, float auraCritMod, float spellModPct)
{
    // Step 1: crit_bonus = damage (100% bonus for melee/ranged)
    int32 crit_bonus = damage;

    // Step 2: Apply aura % modifiers FIRST to bonus only, clamping negative bonus to 0
    if (crit_bonus != 0 && auraCritMod != 0.0f)
    {
        AddPct(crit_bonus, auraCritMod);
        if (crit_bonus < 0)
            crit_bonus = 0;
    }

    // Step 3: Apply talent mod to the bonus and clamp negative bonus to 0
    AddPct(crit_bonus, spellModPct);
    if (crit_bonus < 0)
        crit_bonus = 0;

    // Step 4: Recombine
    return crit_bonus + damage;
}

/**
 * Replicates the OLD inline crit code (wrong ordering):
 * SPELLMOD_CRIT_DAMAGE_BONUS applied BEFORE aura % modifiers.
 */
int32 OldWrongCritOrder(int32 damage, float auraCritMod, float spellModPct)
{
    // OLD Step 1: talent mod on base bonus FIRST (wrong)
    uint32 crit_bonus = damage;
    AddPct(crit_bonus, spellModPct);
    int32 totalDamage = damage + static_cast<int32>(crit_bonus);

    // OLD Step 2: aura % on full total SECOND
    if (auraCritMod != 0.0f)
        AddPct(totalDamage, auraCritMod);

    return totalDamage;
}

} // namespace

class SpellCritDamageBonusOrderTest : public ::testing::Test {};

// No modifiers: both orderings produce 2x damage
TEST_F(SpellCritDamageBonusOrderTest, NoModifiers)
{
    EXPECT_EQ(CorrectCritOrder(1000, 0.0f, 0.0f), 2000);
    EXPECT_EQ(OldWrongCritOrder(1000, 0.0f, 0.0f), 2000);
}

// Only aura mod, no talent mod: scales the +100% crit bonus only
TEST_F(SpellCritDamageBonusOrderTest, OnlyAuraMod)
{
    EXPECT_EQ(CorrectCritOrder(1000, 30.0f, 0.0f), 2300);
    EXPECT_EQ(OldWrongCritOrder(1000, 30.0f, 0.0f), 2600);
}

// Only talent mod, no aura mod: both orderings match
TEST_F(SpellCritDamageBonusOrderTest, OnlyTalentMod)
{
    // Bonus-only: crit_bonus = 1000, * 1.03 = 1030, + 1000 = 2030
    // Old: crit_bonus = 1000 * 1.03 = 1030, total = 2030
    EXPECT_EQ(CorrectCritOrder(1000, 0.0f, 3.0f), 2030);
    EXPECT_EQ(OldWrongCritOrder(1000, 0.0f, 3.0f), 2030);
}

// Issue #24976 exact scenario with bonus-only aura scaling: Hunter Steady Shot
//
//   damage = 320, meta gem = 3% aura, Mortal Shots etc = 40% SPELLMOD
//
//   Bonus-only order (aura % on bonus first, then SPELLMOD):
//     100% * 1.03 = 103%    -> 320 * 1.03 = 329 (integer truncation)
//     103% * 140% = 144.2%  -> 329 * 1.40 = 460 (integer truncation)
//     100% + 144.2%         -> 320 + 460  = 780
//
//   Old whole-hit wrong order:
//     crit_bonus = 320 * 1.40 = 448
//     damage = 320 + 448 = 768
//     768 * 1.03 = 791
TEST_F(SpellCritDamageBonusOrderTest, Issue24976_HunterSteadyShot)
{
    int32 damage = 320;
    float auraMod = 3.0f;    // meta gem: +3% crit damage
    float talentMod = 40.0f; // Mortal Shots etc: +40% SPELLMOD_CRIT_DAMAGE_BONUS

    EXPECT_EQ(OldWrongCritOrder(damage, auraMod, talentMod), 791);
    EXPECT_EQ(CorrectCritOrder(damage, auraMod, talentMod), 780);
    EXPECT_LT(CorrectCritOrder(damage, auraMod, talentMod),
              OldWrongCritOrder(damage, auraMod, talentMod));
}

// Both modifiers with larger values: bonus-only scaling diverges from whole-hit scaling
TEST_F(SpellCritDamageBonusOrderTest, BothMods_LargerValues)
{
    int32 damage = 1000;
    float auraMod = 3.0f;
    float talentMod = 40.0f;

    // Bonus-only: 1000 * 1.03 = 1030, * 1.40 = 1442, + 1000 = 2442
    EXPECT_EQ(CorrectCritOrder(damage, auraMod, talentMod), 2442);

    // Old whole-hit wrong order: 1000 * 1.40 = 1400, total = 2400, * 1.03 = 2472
    EXPECT_EQ(OldWrongCritOrder(damage, auraMod, talentMod), 2472);

    EXPECT_LT(CorrectCritOrder(damage, auraMod, talentMod),
              OldWrongCritOrder(damage, auraMod, talentMod));
}

// Negative aura crit reduction clamps crit_bonus at 0 before and after talent mod
TEST_F(SpellCritDamageBonusOrderTest, NegativeAuraModClampedToZero)
{
    EXPECT_EQ(CorrectCritOrder(1000, -150.0f, 40.0f), 1000);
}
