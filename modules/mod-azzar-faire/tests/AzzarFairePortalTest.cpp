#include "AzzarFairePortal.h"
#include <gtest/gtest.h>

using namespace AzzarFaire;

TEST(AzzarFaire, CityPortalIsHiddenOnlyWhenTheFaireIsDisabled)
{
    EXPECT_TRUE(IsCityPortalHidden(false, CityPortalEntry));
    EXPECT_FALSE(IsCityPortalHidden(true, CityPortalEntry));
}

TEST(AzzarFaire, OtherPortalsStayWhenTheFaireIsDisabled)
{
    EXPECT_EQ(CityPortalEntry, 2300600u);
    EXPECT_FALSE(IsCityPortalHidden(false, 9997186));
    EXPECT_FALSE(IsCityPortalHidden(true, 9997186));
}

TEST(AzzarFaire, CityPortalTakesTheHiddenPhaseWhenDisabledAndItsSpawnPhaseWhenEnabled)
{
    EXPECT_EQ(CityPortalPhaseMask(false, 1), HiddenPhaseMask);
    EXPECT_EQ(CityPortalPhaseMask(true, 1), 1u);
    EXPECT_EQ(CityPortalPhaseMask(true, 3), 3u);
}

TEST(AzzarFaire, PortalOverrideWinsOverTheConfiguredSwitch)
{
    EXPECT_FALSE(EffectivePortalEnabled(true, PortalOverride::Hidden));
    EXPECT_TRUE(EffectivePortalEnabled(false, PortalOverride::Shown));
    EXPECT_TRUE(EffectivePortalEnabled(true, PortalOverride::None));
    EXPECT_FALSE(EffectivePortalEnabled(false, PortalOverride::None));
}
