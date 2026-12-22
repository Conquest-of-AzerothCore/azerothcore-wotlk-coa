/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBazaarTokenCap.h"
#include <gtest/gtest.h>

TEST(BazaarTokenCapMessage, DefaultWindowReadsPerHour)
{
    EXPECT_EQ(AscensionBazaarTokenCap::LimitMessage(1250, 3600, 42),
        "You have reached the limit of 1250 Bazaar Tokens per hour. You can earn Bazaar Tokens again in 42 min.");
}

TEST(BazaarTokenCapMessage, LongerWindowNamesItsOwnLength)
{
    EXPECT_EQ(AscensionBazaarTokenCap::LimitMessage(1250, 7200, 90),
        "You have reached the limit of 1250 Bazaar Tokens per 2 hours. You can earn Bazaar Tokens again in 90 min.");
    EXPECT_EQ(AscensionBazaarTokenCap::LimitMessage(1250, 5400, 62),
        "You have reached the limit of 1250 Bazaar Tokens per 90 minutes. You can earn Bazaar Tokens again in 62 min.");
}

TEST(BazaarTokenCapMessage, WindowWithoutWholeMinutesReadsInSeconds)
{
    EXPECT_EQ(AscensionBazaarTokenCap::LimitMessage(10, 30, 1),
        "You have reached the limit of 10 Bazaar Tokens per 30 seconds. You can earn Bazaar Tokens again in 1 min.");
    EXPECT_EQ(AscensionBazaarTokenCap::LimitMessage(10, 90, 2),
        "You have reached the limit of 10 Bazaar Tokens per 90 seconds. You can earn Bazaar Tokens again in 2 min.");
}

TEST(BazaarTokenCapMessage, RemainingTimeIsAtLeastOneMinute)
{
    EXPECT_EQ(AscensionBazaarTokenCap::LimitMessage(10, 60, 0),
        "You have reached the limit of 10 Bazaar Tokens per minute. You can earn Bazaar Tokens again in 1 min.");
}
