/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "HwidTrailer.h"
#include <algorithm>
#include <gtest/gtest.h>

using namespace Acore::Hwid;

namespace
{
Component MakeComponent(uint8 kind, uint8 fill)
{
    Component component;
    component.kind = kind;
    component.hash.fill(fill);
    return component;
}

Trailer MakeTrailer(std::vector<Component> components)
{
    return Trailer{ TrailerVersion, 0, std::move(components) };
}

std::vector<uint8> ValidBytes()
{
    return EncodeTrailer(MakeTrailer({ MakeComponent(1, 0x11), MakeComponent(2, 0x22) }));
}

ParseResult Parse(std::vector<uint8> const& bytes)
{
    Trailer parsed;
    return ParseTrailer(bytes.data(), bytes.size(), parsed);
}

std::function<bool(Component const&)> BannedKinds(std::vector<uint8> kinds)
{
    return [kinds](Component const& component)
    {
        return std::find(kinds.begin(), kinds.end(), component.kind) != kinds.end();
    };
}
}

TEST(Hwid, Parse_Empty_NoTrailer)
{
    Trailer parsed;
    EXPECT_EQ(ParseTrailer(nullptr, 0, parsed), ParseResult::NoTrailer);
}

TEST(Hwid, Parse_RoundTrip)
{
    Trailer original = MakeTrailer({ MakeComponent(1, 0x11), MakeComponent(7, 0xAB) });
    original.platform = 3;
    std::vector<uint8> const bytes = EncodeTrailer(original);

    Trailer parsed;
    ASSERT_EQ(ParseTrailer(bytes.data(), bytes.size(), parsed), ParseResult::Ok);
    EXPECT_EQ(parsed.version, original.version);
    EXPECT_EQ(parsed.platform, original.platform);
    ASSERT_EQ(parsed.components.size(), 2u);
    for (size_t i = 0; i < 2; ++i)
    {
        EXPECT_EQ(parsed.components[i].kind, original.components[i].kind);
        EXPECT_EQ(parsed.components[i].hash, original.components[i].hash);
    }
}

TEST(Hwid, Parse_Golden)
{
    std::vector<uint8> expected = { 0x01, 0x00, 0x01, 0x01 };
    expected.insert(expected.end(), 32, 0x11);
    expected.insert(expected.end(), { 0x24, 0x00, 0x43, 0x48, 0x57, 0x31 });

    EXPECT_EQ(EncodeTrailer(MakeTrailer({ MakeComponent(1, 0x11) })), expected);

    Trailer parsed;
    ASSERT_EQ(ParseTrailer(expected.data(), expected.size(), parsed), ParseResult::Ok);
    EXPECT_EQ(parsed.components.size(), 1u);
}

TEST(Hwid, Parse_MaxSize)
{
    Trailer full = MakeTrailer({});
    for (uint8 i = 0; i < MaxComponents; ++i)
        full.components.push_back(MakeComponent(i, i));

    std::vector<uint8> const bytes = EncodeTrailer(full);
    EXPECT_EQ(bytes.size(), MaxTrailerSize);
    EXPECT_EQ(MaxTrailerSize, 273u);
    EXPECT_EQ(Parse(bytes), ParseResult::Ok);
}

TEST(Hwid, Parse_ZeroComponents)
{
    Trailer parsed;
    std::vector<uint8> const bytes = EncodeTrailer(MakeTrailer({}));
    ASSERT_EQ(ParseTrailer(bytes.data(), bytes.size(), parsed), ParseResult::Ok);
    EXPECT_TRUE(parsed.components.empty());
}

TEST(Hwid, Parse_WrongMagic)
{
    std::vector<uint8> bytes = ValidBytes();
    bytes.back() = '2';
    EXPECT_EQ(Parse(bytes), ParseResult::Malformed);
}

TEST(Hwid, Parse_WrongVersion)
{
    std::vector<uint8> bytes = ValidBytes();
    bytes[0] = 2;
    EXPECT_EQ(Parse(bytes), ParseResult::Malformed);
}

TEST(Hwid, Parse_CountOver8)
{
    Trailer tooMany = MakeTrailer({});
    for (uint8 i = 0; i < MaxComponents + 1; ++i)
        tooMany.components.push_back(MakeComponent(i, i));

    EXPECT_EQ(Parse(EncodeTrailer(tooMany)), ParseResult::Malformed);
}

TEST(Hwid, Parse_LengthMismatch)
{
    std::vector<uint8> bytes = ValidBytes();
    bytes[bytes.size() - 6] += 1;
    EXPECT_EQ(Parse(bytes), ParseResult::Malformed);

    bytes = ValidBytes();
    bytes[2] = 3;
    EXPECT_EQ(Parse(bytes), ParseResult::Malformed);
}

TEST(Hwid, Parse_TrailingJunk)
{
    std::vector<uint8> bytes = ValidBytes();
    bytes.insert(bytes.begin(), 0x55);
    EXPECT_EQ(Parse(bytes), ParseResult::Malformed);

    bytes = ValidBytes();
    bytes.push_back(0x55);
    EXPECT_EQ(Parse(bytes), ParseResult::Malformed);
}

TEST(Hwid, Parse_Truncated)
{
    std::vector<uint8> const bytes = ValidBytes();
    for (size_t length = 1; length < bytes.size(); ++length)
    {
        Trailer parsed;
        EXPECT_EQ(ParseTrailer(bytes.data(), length, parsed), ParseResult::Malformed) << length;
        EXPECT_EQ(ParseTrailer(bytes.data() + (bytes.size() - length), length, parsed), ParseResult::Malformed)
            << length;
    }
}

TEST(Hwid, Parse_ILenLies)
{
    std::vector<uint8> const bytes = ValidBytes();
    Trailer parsed;
    for (size_t length = 1; length < 9; ++length)
        EXPECT_EQ(ParseTrailer(bytes.data(), length, parsed), ParseResult::Malformed) << length;
}

TEST(Hwid, Parse_MalformedLeavesOutputUntouched)
{
    Trailer parsed = MakeTrailer({ MakeComponent(9, 0x99) });
    std::vector<uint8> bytes = ValidBytes();
    bytes.back() = 0;
    EXPECT_EQ(ParseTrailer(bytes.data(), bytes.size(), parsed), ParseResult::Malformed);
    ASSERT_EQ(parsed.components.size(), 1u);
    EXPECT_EQ(parsed.components[0].kind, 9);
}

TEST(Hwid, Ban_Threshold)
{
    Trailer const trailer = MakeTrailer({ MakeComponent(1, 1), MakeComponent(2, 2), MakeComponent(3, 3) });
    EXPECT_FALSE(IsBanned(trailer, BannedKinds({ 1 }), 2));
    EXPECT_TRUE(IsBanned(trailer, BannedKinds({ 1, 3 }), 2));
}

TEST(Hwid, Ban_SingleComponent)
{
    Trailer const trailer = MakeTrailer({ MakeComponent(1, 1) });
    EXPECT_TRUE(IsBanned(trailer, BannedKinds({ 1 }), 2));
    EXPECT_FALSE(IsBanned(trailer, BannedKinds({ 2 }), 2));
}

TEST(Hwid, Ban_ZeroComponents)
{
    EXPECT_FALSE(IsBanned(MakeTrailer({}), BannedKinds({ 1 }), 2));
    EXPECT_FALSE(IsBanned(MakeTrailer({}), BannedKinds({ 1 }), 0));
}

TEST(Hwid, Ban_NoMatchNeverBans)
{
    Trailer const trailer = MakeTrailer({ MakeComponent(1, 1), MakeComponent(2, 2) });
    EXPECT_FALSE(IsBanned(trailer, BannedKinds({}), 0));
}
