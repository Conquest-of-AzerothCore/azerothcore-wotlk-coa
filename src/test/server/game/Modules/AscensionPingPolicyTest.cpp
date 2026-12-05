/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionPingPolicy.h"
#include "gtest/gtest.h"

#include <limits>

using namespace AscensionPingPolicy;
using AscensionPing::Result;

namespace
{
Sender Make(bool leader, bool assistant, bool tankOrHealer)
{
    return { true, true, leader, assistant, tankOrHealer };
}
}

TEST(AscensionPingPolicy, PermissionMatrix)
{
    Sender const leader = Make(true, false, false);
    Sender const assistant = Make(false, true, false);
    Sender const tankHealer = Make(false, false, true);
    Sender const plain = Make(false, false, false);

    for (uint8 restrict = 0; restrict < 4; ++restrict)
        EXPECT_EQ(Permission(leader, restrict), Result::Success) << int(restrict);

    EXPECT_EQ(Permission(assistant, 0), Result::Success);
    EXPECT_EQ(Permission(tankHealer, 0), Result::Success);
    EXPECT_EQ(Permission(plain, 0), Result::Success);

    EXPECT_EQ(Permission(assistant, 1), Result::FailedDisabledByLeader);
    EXPECT_EQ(Permission(tankHealer, 1), Result::FailedDisabledByLeader);
    EXPECT_EQ(Permission(plain, 1), Result::FailedDisabledByLeader);

    EXPECT_EQ(Permission(assistant, 2), Result::Success);
    EXPECT_EQ(Permission(tankHealer, 2), Result::FailedDisabledByLeader);
    EXPECT_EQ(Permission(plain, 2), Result::FailedDisabledByLeader);

    EXPECT_EQ(Permission(assistant, 3), Result::FailedDisabledByLeader);
    EXPECT_EQ(Permission(tankHealer, 3), Result::Success);
    EXPECT_EQ(Permission(plain, 3), Result::FailedDisabledByLeader);

    EXPECT_EQ(Permission(plain, 9), Result::FailedDisabledByLeader);
}

TEST(AscensionPingPolicy, PermissionMutedAndUngrouped)
{
    EXPECT_EQ(Permission({ false, true, true, false, false }, 0), Result::FailedSquelched);
    EXPECT_EQ(Permission({ false, false, false, false, false }, 0), Result::FailedSquelched);
    EXPECT_EQ(Permission({ true, false, false, false, false }, 0), Result::FailedGeneric);
    EXPECT_EQ(Permission({ true, false, true, false, false }, 0), Result::FailedGeneric);
}

TEST(AscensionPingPolicy, ThrottleBurstThenCooldown)
{
    Throttle throttle;

    for (uint64 t : { 0, 100, 200, 300, 400 })
        EXPECT_TRUE(throttle.Allow(t, 5, 5000, 3000)) << t;

    EXPECT_FALSE(throttle.Allow(500, 5, 5000, 3000));
    EXPECT_FALSE(throttle.Allow(3399, 5, 5000, 3000));
    EXPECT_FALSE(throttle.Allow(3400, 5, 5000, 3000));
    EXPECT_FALSE(throttle.Allow(4999, 5, 5000, 3000));
    EXPECT_TRUE(throttle.Allow(5000, 5, 5000, 3000));
}

TEST(AscensionPingPolicy, ThrottleRetailDefaults)
{
    Throttle throttle;

    EXPECT_TRUE(throttle.Allow(0, 2, 3000, 3000));
    EXPECT_TRUE(throttle.Allow(100, 2, 3000, 3000));
    EXPECT_FALSE(throttle.Allow(200, 2, 3000, 3000));
    EXPECT_FALSE(throttle.Allow(3099, 2, 3000, 3000));
    EXPECT_TRUE(throttle.Allow(3100, 2, 3000, 3000));
}

TEST(AscensionPingPolicy, ThrottleWindowSlides)
{
    Throttle spaced;
    for (uint64 i = 0; i < 5; ++i)
        EXPECT_TRUE(spaced.Allow(i * 1100, 5, 5000, 3000)) << i;

    Throttle sliding;
    EXPECT_TRUE(sliding.Allow(0, 3, 1000, 0));
    EXPECT_TRUE(sliding.Allow(400, 3, 1000, 0));
    EXPECT_TRUE(sliding.Allow(800, 3, 1000, 0));
    EXPECT_FALSE(sliding.Allow(900, 3, 1000, 0));
    EXPECT_TRUE(sliding.Allow(1000, 3, 1000, 0));
    EXPECT_FALSE(sliding.Allow(1100, 3, 1000, 0));
    EXPECT_TRUE(sliding.Allow(1400, 3, 1000, 0));
}

TEST(AscensionPingPolicy, WithinRange)
{
    EXPECT_TRUE(WithinRange(0, 0, 0, 299.9f, 0, 0, 300.0f));
    EXPECT_FALSE(WithinRange(0, 0, 0, 300.1f, 0, 0, 300.0f));
    EXPECT_FALSE(WithinRange(0, 0, 0, 200.0f, 0, 250.0f, 300.0f));
    EXPECT_TRUE(WithinRange(10, 10, 10, 10, 10, 10, 300.0f));
}

TEST(AscensionPingPolicy, TransportPointWithinRange)
{
    EXPECT_TRUE(TransportPointWithinRange(0, 0, 0, 100.0f, 0, 0, 10.0f, 5.0f, 0, 300.0f));
    EXPECT_FALSE(TransportPointWithinRange(0, 0, 0, 100.0f, 0, 0, 1000000.0f, 0, 0, 300.0f));
    EXPECT_FALSE(TransportPointWithinRange(0, 0, 0, 100.0f, 0, 0, 0, 0, 300.1f, 300.0f));
    EXPECT_FALSE(TransportPointWithinRange(0, 0, 0, 301.0f, 0, 0, 0, 0, 0, 300.0f));
}

TEST(AscensionPingPolicy, Clamp01)
{
    EXPECT_FLOAT_EQ(Clamp01(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(Clamp01(2.0f), 1.0f);
    EXPECT_FLOAT_EQ(Clamp01(0.25f), 0.25f);
    EXPECT_FLOAT_EQ(Clamp01(std::numeric_limits<float>::quiet_NaN()), 0.0f);
}
