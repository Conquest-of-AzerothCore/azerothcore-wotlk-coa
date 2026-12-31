#include "AscensionRunemasterEngravingPolicy.h"
#include <gtest/gtest.h>

namespace Policy = AscensionRunemasterEngravingPolicy;

TEST(RunemasterEngravingPolicy, WeaponDpsUsesTheAverageDamageOverTheAttackTime)
{
    EXPECT_NEAR(Policy::WeaponDps(73.62f, 103.34f, 2800), 31.6f, 0.001f);
    EXPECT_FLOAT_EQ(Policy::WeaponDps(1.0f, 1.0f, 1000), 1.0f);
    EXPECT_FLOAT_EQ(Policy::WeaponDps(73.62f, 103.34f, 0), 0.0f);
}

TEST(RunemasterEngravingPolicy, DamageIsUnchangedAtOneWeaponDpsPerLevel)
{
    for (std::uint8_t level : { 1, 20, 60, 80 })
        EXPECT_FLOAT_EQ(Policy::DamageFactor(float(level), level), 1.0f);
}

TEST(RunemasterEngravingPolicy, CosmeticWeaponsLoseHalfOfTheEngravingDamage)
{
    EXPECT_FLOAT_EQ(Policy::DamageFactor(0.0f, 60), 0.5f);
    EXPECT_NEAR(Policy::DamageFactor(1.0f, 60), 0.5083f, 0.0001f);
}

TEST(RunemasterEngravingPolicy, DamageGrowsWithWeaponDps)
{
    EXPECT_NEAR(Policy::DamageFactor(47.6f, 60), 0.8967f, 0.0001f);
    EXPECT_NEAR(Policy::DamageFactor(72.9f, 60), 1.1075f, 0.0001f);
}
