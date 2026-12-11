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
