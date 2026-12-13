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

#include "Hyperlinks.h"
#include "WorldMock.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <memory>
#include <string>

namespace
{
std::string L(std::string const& data, std::string const& text = "Map Pin Location", std::string const& color = "ffffff00")
{
    return "|c" + color + "|Hworldmap:" + data + "|h[" + text + "]|h|r";
}

class HyperlinksWorldMapTest : public ::testing::TestWithParam<int32>
{
protected:
    void SetUp() override
    {
        _previousWorld = std::move(sWorld);
        _worldMock = new ::testing::NiceMock<WorldMock>();
        ON_CALL(*_worldMock, getIntConfig(CONFIG_CHAT_STRICT_LINK_CHECKING_SEVERITY)).WillByDefault(::testing::Return(GetParam()));
        sWorld.reset(_worldMock);
    }

    void TearDown() override
    {
        sWorld = std::move(_previousWorld);
    }

    static bool Check(std::string const& str)
    {
        return Acore::Hyperlinks::CheckAllLinks(str);
    }

    std::unique_ptr<IWorld> _previousWorld;
    ::testing::NiceMock<WorldMock>* _worldMock = nullptr;
};
}

// cppcheck-suppress syntaxError
TEST_P(HyperlinksWorldMapTest, AcceptsValidPins)
{
    EXPECT_TRUE(Check(L("1519:4520:6310")));
    EXPECT_TRUE(Check(L("1:0:0")));
    EXPECT_TRUE(Check(L("65535:10000:10000")));
}

TEST_P(HyperlinksWorldMapTest, RejectsOutOfRangeValues)
{
    EXPECT_FALSE(Check(L("0:1:1")));
    EXPECT_FALSE(Check(L("65536:1:1")));
    EXPECT_FALSE(Check(L("5:10001:1")));
    EXPECT_FALSE(Check(L("5:1:10001")));
}

TEST_P(HyperlinksWorldMapTest, RejectsMalformedData)
{
    EXPECT_FALSE(Check(L("5:1")));
    EXPECT_FALSE(Check(L("5:1:1:1")));
    EXPECT_FALSE(Check(L("5:a:1")));
    EXPECT_FALSE(Check(L("5:-1:1")));
    EXPECT_FALSE(Check(L("")));
    EXPECT_FALSE(Check(L("5:1:")));
    EXPECT_FALSE(Check(L("5:1:1:")));
}

TEST_P(HyperlinksWorldMapTest, RejectsWrongColor)
{
    EXPECT_FALSE(Check(L("5:1:1", "Map Pin Location", "ff71d5ff")));
}

TEST_P(HyperlinksWorldMapTest, TextIsOnlyCheckedAtSeverityOne)
{
    EXPECT_EQ(Check(L("5:1:1", "Free gold")), GetParam() < 1);
}

TEST_P(HyperlinksWorldMapTest, AcceptsPinNextToOtherLinksAndEscapedPipes)
{
    std::string const area = "|cffffffff|Harea:1|h[Somewhere]|h|r";
    EXPECT_TRUE(Check("go " + L("5:1:1") + " "));
    EXPECT_TRUE(Check("a || b " + L("5:1:1") + " " + area + " ||"));
    EXPECT_FALSE(Check(area + " " + L("0:1:1")));
}

TEST_P(HyperlinksWorldMapTest, RejectsTextureEscapeInText)
{
    EXPECT_FALSE(Check(L("5:1:1", "Map Pin |TInterface\\Icons\\x:0|t Location")));
}

INSTANTIATE_TEST_SUITE_P(Severity, HyperlinksWorldMapTest, ::testing::Values(0, 1));
