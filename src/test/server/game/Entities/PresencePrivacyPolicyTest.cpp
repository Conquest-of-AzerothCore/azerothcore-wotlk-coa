#include "AscensionPresencePrivacyPolicy.h"
#include <gtest/gtest.h>

using PresencePrivacy::Hidden;

TEST(PresencePrivacy, MercenariesAreHiddenFromBothFactions)
{
    EXPECT_TRUE(Hidden(true, false, true));
    EXPECT_TRUE(Hidden(false, false, true));
}

TEST(PresencePrivacy, HighRiskIsHiddenOnlyFromTheOppositeFaction)
{
    EXPECT_TRUE(Hidden(false, true, false));
    EXPECT_FALSE(Hidden(true, true, false));
}

TEST(PresencePrivacy, OtherPlayersStayVisible)
{
    EXPECT_FALSE(Hidden(true, false, false));
    EXPECT_FALSE(Hidden(false, false, false));
}
