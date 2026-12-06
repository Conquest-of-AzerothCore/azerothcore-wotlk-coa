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

std::vector<uint8> Encode(Trailer const& trailer)
{
    std::optional<std::vector<uint8>> const bytes = EncodeTrailer(trailer);
    EXPECT_TRUE(bytes.has_value());
    return bytes.value_or(std::vector<uint8>{});
}

std::vector<uint8> ValidBytes()
{
    return Encode(MakeTrailer({ MakeComponent(1, 0x11), MakeComponent(2, 0x22) }));
}

std::vector<uint8> WithComponentAppended(std::vector<uint8> bytes, Component const& extra)
{
    size_t const footerPos = bytes.size() - TrailerFooterSize;
    std::vector<uint8> appended{ extra.kind };
    appended.insert(appended.end(), extra.hash.begin(), extra.hash.end());
    bytes.insert(bytes.begin() + footerPos, appended.begin(), appended.end());
    bytes[2] += 1;
    size_t const payloadLen = bytes.size() - TrailerFooterSize;
    bytes[bytes.size() - 6] = uint8(payloadLen & 0xFF);
    bytes[bytes.size() - 5] = uint8(payloadLen >> 8);
    return bytes;
}

std::vector<uint8> WithKind(uint8 kind)
{
    std::vector<uint8> bytes = ValidBytes();
    bytes[PayloadHeaderSize + ComponentSize] = kind;
    return bytes;
}

TailEvaluation Evaluate(std::vector<uint8> const& bytes, bool enabled, bool required)
{
    return EvaluateTail(bytes.data(), int32(bytes.size()), enabled, required);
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
    std::vector<uint8> const bytes = Encode(original);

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

    EXPECT_EQ(Encode(MakeTrailer({ MakeComponent(1, 0x11) })), expected);

    Trailer parsed;
    ASSERT_EQ(ParseTrailer(expected.data(), expected.size(), parsed), ParseResult::Ok);
    EXPECT_EQ(parsed.components.size(), 1u);
}

TEST(Hwid, Parse_MaxSize)
{
    Trailer full = MakeTrailer({});
    for (uint8 i = 0; i < MaxComponents; ++i)
        full.components.push_back(MakeComponent(MinKind + i % MaxKind, uint8(0x10 + i)));

    EXPECT_EQ(Encode(full).size(), MaxTrailerSize);
    EXPECT_EQ(MaxTrailerSize, 273u);
    EXPECT_EQ(Parse(Encode(full)), ParseResult::Malformed);

    full.components.pop_back();
    EXPECT_EQ(Parse(Encode(full)), ParseResult::Ok);
}

TEST(Hwid, Parse_ZeroComponents)
{
    Trailer parsed;
    std::vector<uint8> const bytes = Encode(MakeTrailer({}));
    ASSERT_EQ(ParseTrailer(bytes.data(), bytes.size(), parsed), ParseResult::Ok);
    EXPECT_TRUE(parsed.components.empty());
}

TEST(Hwid, Parse_WrongMagic)
{
    for (size_t magicByte = 0; magicByte < 4; ++magicByte)
    {
        std::vector<uint8> bytes = ValidBytes();
        bytes[bytes.size() - 4 + magicByte] ^= 0x20;
        EXPECT_EQ(Parse(bytes), ParseResult::Malformed) << magicByte;
    }
}

TEST(Hwid, Parse_WrongVersion)
{
    std::vector<uint8> bytes = ValidBytes();
    bytes[0] = 2;
    EXPECT_EQ(Parse(bytes), ParseResult::Malformed);
}

TEST(Hwid, Parse_CountOver8)
{
    Trailer full = MakeTrailer({});
    for (uint8 i = 0; i < MaxComponents; ++i)
        full.components.push_back(MakeComponent(MinKind + i % MaxKind, uint8(0x10 + i)));

    EXPECT_EQ(Parse(WithComponentAppended(Encode(full), MakeComponent(4, 0x44))), ParseResult::Malformed);
}

TEST(Hwid, Parse_DuplicateKinds)
{
    EXPECT_EQ(Parse(WithComponentAppended(ValidBytes(), MakeComponent(1, 0x33))), ParseResult::Malformed);
    EXPECT_EQ(Parse(WithComponentAppended(ValidBytes(), MakeComponent(2, 0x22))), ParseResult::Malformed);
    EXPECT_EQ(Parse(WithComponentAppended(ValidBytes(), MakeComponent(3, 0x33))), ParseResult::Ok);
}

TEST(Hwid, Parse_KindOutsideRange)
{
    for (uint8 kind : { 0, 8, 9, 255 })
        EXPECT_EQ(Parse(WithKind(kind)), ParseResult::Malformed) << int(kind);

    for (uint8 kind = MinKind; kind <= MaxKind; ++kind)
        EXPECT_EQ(Parse(WithKind(kind)), kind == 1 ? ParseResult::Malformed : ParseResult::Ok) << int(kind);
}

TEST(Hwid, Parse_AllZeroHash)
{
    EXPECT_EQ(Parse(Encode(MakeTrailer({ MakeComponent(1, 0x00) }))), ParseResult::Malformed);
    EXPECT_EQ(Parse(WithComponentAppended(ValidBytes(), MakeComponent(5, 0x00))), ParseResult::Malformed);

    Component almostZero = MakeComponent(1, 0x00);
    almostZero.hash.back() = 0x01;
    EXPECT_EQ(Parse(Encode(MakeTrailer({ almostZero }))), ParseResult::Ok);
}

TEST(Hwid, Encode_RefusesMoreThanMaxComponents)
{
    Trailer tooMany = MakeTrailer({});
    for (size_t i = 0; i < MaxComponents + 1; ++i)
        tooMany.components.push_back(MakeComponent(1, 0x11));
    EXPECT_FALSE(EncodeTrailer(tooMany).has_value());

    tooMany.components.resize(256, MakeComponent(1, 0x11));
    EXPECT_FALSE(EncodeTrailer(tooMany).has_value());
}

TEST(Hwid, Defaults_AreZeroedVersionOneWindows)
{
    Component const component;
    EXPECT_EQ(component.kind, 0);
    EXPECT_TRUE(std::all_of(component.hash.begin(), component.hash.end(), [](uint8 b) { return b == 0; }));

    Trailer const trailer;
    EXPECT_EQ(trailer.version, TrailerVersion);
    EXPECT_EQ(trailer.platform, PlatformWindows);
    EXPECT_TRUE(trailer.components.empty());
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

TEST(Hwid, Ban_WineNicPairIsOneDeviceClass)
{
    Trailer const wine = MakeTrailer({ MakeComponent(1, 1), MakeComponent(5, 5), MakeComponent(6, 6), MakeComponent(7, 7) });
    EXPECT_FALSE(IsBanned(wine, BannedKinds({ 5, 7 }), 2));
    EXPECT_FALSE(IsBanned(wine, BannedKinds({ 3, 6 }), 2));
    EXPECT_TRUE(IsBanned(wine, BannedKinds({ 1, 5 }), 2));
    EXPECT_TRUE(IsBanned(wine, BannedKinds({ 6, 7 }), 2));
    EXPECT_TRUE(IsBanned(wine, BannedKinds({ 5, 7 }), 1));
}

TEST(Hwid, Ban_DeviceClasses)
{
    EXPECT_EQ(DeviceClass(7), DeviceClass(5));
    EXPECT_EQ(DeviceClass(6), DeviceClass(3));
    for (uint8 kind : { 1, 2, 3, 4, 5 })
        EXPECT_EQ(DeviceClass(kind), kind);
}

TEST(Hwid, Ban_SingleComponentRuleUnchangedByClasses)
{
    EXPECT_TRUE(IsBanned(MakeTrailer({ MakeComponent(7, 7) }), BannedKinds({ 7 }), 2));
    EXPECT_FALSE(IsBanned(MakeTrailer({ MakeComponent(7, 7) }), BannedKinds({ 5 }), 2));
}

TEST(Hwid, Ban_SingleSentClassRule)
{
    Trailer const wineNic = MakeTrailer({ MakeComponent(5, 5), MakeComponent(7, 7) });
    EXPECT_TRUE(IsBanned(wineNic, BannedKinds({ 5, 7 }), 2));
    EXPECT_TRUE(IsBanned(wineNic, BannedKinds({ 5 }), 2));
    EXPECT_FALSE(IsBanned(wineNic, BannedKinds({}), 2));

    Trailer const wineNicAndUuid = MakeTrailer({ MakeComponent(1, 1), MakeComponent(5, 5), MakeComponent(7, 7) });
    EXPECT_FALSE(IsBanned(wineNicAndUuid, BannedKinds({ 5, 7 }), 2));
    EXPECT_TRUE(IsBanned(wineNicAndUuid, BannedKinds({ 1, 7 }), 2));

    EXPECT_TRUE(IsBanned(MakeTrailer({ MakeComponent(2, 2) }), BannedKinds({ 2 }), 3));
    EXPECT_FALSE(IsBanned(MakeTrailer({ MakeComponent(2, 2) }), BannedKinds({ 1 }), 3));
}

TEST(Hwid, Ban_NoMatchNeverBans)
{
    Trailer const trailer = MakeTrailer({ MakeComponent(1, 1), MakeComponent(2, 2) });
    EXPECT_FALSE(IsBanned(trailer, BannedKinds({}), 0));
}

TEST(Hwid, Accept_NotRequiredAcceptsAnything)
{
    EXPECT_TRUE(IsTrailerAccepted(std::nullopt, false));
    EXPECT_TRUE(IsTrailerAccepted(MakeTrailer({}), false));
}

TEST(Hwid, Accept_RequiredRefusesMissingTrailer)
{
    EXPECT_FALSE(IsTrailerAccepted(std::nullopt, true));
}

TEST(Hwid, Accept_RequiredRefusesEmptyWindowsTrailer)
{
    Trailer windows = MakeTrailer({});
    windows.platform = PlatformWindows;
    EXPECT_FALSE(IsTrailerAccepted(windows, true));
}

TEST(Hwid, Accept_RequiredAcceptsEmptyWineTrailer)
{
    for (uint8 platform : { 1, 2, 3 })
    {
        Trailer wine = MakeTrailer({});
        wine.platform = platform;
        EXPECT_TRUE(IsTrailerAccepted(wine, true)) << int(platform);
    }
}

TEST(Hwid, Accept_RequiredRefusesEmptyTrailerFromUnknownPlatform)
{
    for (uint8 platform : { 4, 255 })
    {
        Trailer unknown = MakeTrailer({});
        unknown.platform = platform;
        EXPECT_FALSE(IsTrailerAccepted(unknown, true)) << int(platform);
    }
}

TEST(Hwid, Accept_RequiredAcceptsComponentsFromUnknownPlatform)
{
    Trailer unknown = MakeTrailer({ MakeComponent(1, 1) });
    unknown.platform = 4;
    EXPECT_TRUE(IsTrailerAccepted(unknown, true));
}

TEST(Hwid, Accept_RequiredAcceptsComponents)
{
    EXPECT_TRUE(IsTrailerAccepted(MakeTrailer({ MakeComponent(1, 1) }), true));
}

TEST(Hwid, Tail_DisabledAcceptsAndIgnoresTrailer)
{
    TailEvaluation const evaluation = Evaluate(ValidBytes(), false, true);
    EXPECT_EQ(evaluation.decision, TailDecision::Accept);
    EXPECT_FALSE(evaluation.trailer.has_value());

    std::vector<uint8> garbage(MaxTrailerSize, 0x55);
    EXPECT_EQ(Evaluate(garbage, false, true).decision, TailDecision::Accept);
    garbage.push_back(0x55);
    EXPECT_EQ(Evaluate(garbage, false, true).decision, TailDecision::Malformed);
    EXPECT_EQ(Evaluate({}, false, true).decision, TailDecision::Accept);
}

TEST(Hwid, Tail_NegativeLengthIsMalformed)
{
    EXPECT_EQ(EvaluateTail(nullptr, -1, true, false).decision, TailDecision::Malformed);
    EXPECT_EQ(EvaluateTail(nullptr, -1, false, false).decision, TailDecision::Malformed);
}

TEST(Hwid, Tail_RequiredRefusesMissingTrailer)
{
    EXPECT_EQ(Evaluate({}, true, true).decision, TailDecision::RefuseVersion);
    EXPECT_EQ(Evaluate({}, true, false).decision, TailDecision::Accept);
}

TEST(Hwid, Tail_RequiredRefusesEmptyWindowsTrailerOnly)
{
    Trailer empty = MakeTrailer({});
    EXPECT_EQ(Evaluate(Encode(empty), true, true).decision, TailDecision::RefuseVersion);
    EXPECT_EQ(Evaluate(Encode(empty), true, false).decision, TailDecision::Accept);
    empty.platform = 1;
    EXPECT_EQ(Evaluate(Encode(empty), true, true).decision, TailDecision::Accept);
    empty.platform = 4;
    EXPECT_EQ(Evaluate(Encode(empty), true, true).decision, TailDecision::RefuseVersion);
}

TEST(Hwid, Tail_ValidTrailerIsKept)
{
    TailEvaluation const evaluation = Evaluate(ValidBytes(), true, true);
    EXPECT_EQ(evaluation.decision, TailDecision::Accept);
    ASSERT_TRUE(evaluation.trailer.has_value());
    EXPECT_EQ(evaluation.trailer->components.size(), 2u);
}

TEST(Hwid, Tail_MalformedWhenEnabled)
{
    std::vector<uint8> bytes = ValidBytes();
    bytes.back() = 0;
    EXPECT_EQ(Evaluate(bytes, true, false).decision, TailDecision::Malformed);
    EXPECT_EQ(Evaluate(WithKind(0), true, false).decision, TailDecision::Malformed);
}

TEST(Hwid, Growth_CappedPerAccount)
{
    EXPECT_EQ(BanGrowthAllowance(0), MaxBanRowsPerAccount);
    EXPECT_EQ(BanGrowthAllowance(10), MaxBanRowsPerAccount - 10);
    EXPECT_EQ(BanGrowthAllowance(MaxBanRowsPerAccount), 0u);
    EXPECT_EQ(BanGrowthAllowance(MaxBanRowsPerAccount + 5), 0u);
    EXPECT_EQ(MaxBanRowsPerAccount, 16u);
}

TEST(Hwid, Threshold_ClampedToOne)
{
    EXPECT_EQ(EffectiveMatchThreshold(-5), 1u);
    EXPECT_EQ(EffectiveMatchThreshold(0), 1u);
    EXPECT_EQ(EffectiveMatchThreshold(1), 1u);
    EXPECT_EQ(EffectiveMatchThreshold(3), 3u);
}

TEST(Hwid, CommonHash_LimitZeroCountsEverything)
{
    EXPECT_TRUE(CountsAsMatch(100000, 0));
}

TEST(Hwid, CommonHash_AboveLimitIgnored)
{
    EXPECT_TRUE(CountsAsMatch(3, 3));
    EXPECT_FALSE(CountsAsMatch(4, 3));
}

TEST(Hwid, CommonHash_FilterKeepsEverythingWhenLimitZero)
{
    std::vector<Component> const components{ MakeComponent(1, 0x11), MakeComponent(2, 0x22) };
    HashAccountCounts const counts{ { components[0].hash, 100000 }, { components[1].hash, 5 } };
    EXPECT_EQ(WithoutCommonHashes(components, counts, 0).size(), 2u);
}

TEST(Hwid, CommonHash_FilterDropsHashesAboveLimit)
{
    std::vector<Component> const components{ MakeComponent(1, 0x11), MakeComponent(2, 0x22), MakeComponent(3, 0x33) };
    HashAccountCounts const counts{ { components[0].hash, 4 }, { components[1].hash, 3 } };
    std::vector<Component> const kept = WithoutCommonHashes(components, counts, 3);
    ASSERT_EQ(kept.size(), 2u);
    EXPECT_EQ(kept[0].kind, 2);
    EXPECT_EQ(kept[1].kind, 3);
}

TEST(Hwid, CommonHash_FilterCanDropEverything)
{
    std::vector<Component> const components{ MakeComponent(1, 0x11) };
    HashAccountCounts const counts{ { components[0].hash, 50 } };
    EXPECT_TRUE(WithoutCommonHashes(components, counts, 10).empty());
}

TEST(Hwid, Extend_PermanentOutlastsTemporary)
{
    BanTerm const permanent{ 100, 100 };
    BanTerm const temporary{ 100, 999999 };
    EXPECT_TRUE(OutlastsBan(permanent, temporary));
    EXPECT_FALSE(OutlastsBan(temporary, permanent));
    EXPECT_FALSE(OutlastsBan(permanent, permanent));
}

TEST(Hwid, Extend_LaterUnbandateOutlasts)
{
    EXPECT_TRUE(OutlastsBan(BanTerm{ 100, 500 }, BanTerm{ 200, 400 }));
    EXPECT_FALSE(OutlastsBan(BanTerm{ 200, 400 }, BanTerm{ 100, 500 }));
}

TEST(Hwid, BanTarget_AccountOrCharacterAlone)
{
    EXPECT_EQ(ChooseBanTargetAccount(7, 0), std::optional<uint32>(7));
    EXPECT_EQ(ChooseBanTargetAccount(0, 9), std::optional<uint32>(9));
    EXPECT_EQ(ChooseBanTargetAccount(0, 0), std::optional<uint32>(0));
}

TEST(Hwid, BanTarget_AccountNamedAsItsOwnCharacter)
{
    EXPECT_EQ(ChooseBanTargetAccount(7, 7), std::optional<uint32>(7));
}

TEST(Hwid, BanTarget_AccountAndCharacterOfAnotherAccountIsAmbiguous)
{
    EXPECT_FALSE(ChooseBanTargetAccount(7, 9).has_value());
}

TEST(Hwid, Describe_NamesKindAndShowsLeadingHashBytes)
{
    Component disk = MakeComponent(KindSystemDisk, 0x00);
    disk.hash[0] = 0x0A;
    disk.hash[7] = 0xF1;
    disk.hash[8] = 0xEE;
    EXPECT_EQ(DescribeComponents({ disk, MakeComponent(KindHostMac, 0xAB) }),
        "Disk 0a000000000000f1, Host MAC abababababababab");
}

TEST(Hwid, Describe_EmptyForNoComponents)
{
    EXPECT_TRUE(DescribeComponents({}).empty());
}

TEST(Hwid, Describe_EveryKindHasAName)
{
    for (uint8 kind = MinKind; kind <= MaxKind; ++kind)
        EXPECT_NE(KindName(kind), "Unknown") << "kind " << uint32(kind);

    EXPECT_EQ(KindName(uint8(MaxKind + 1)), "Unknown");
}

TEST(Hwid, SessionHashes_KindThenHash)
{
    std::vector<uint8> const encoded = EncodeSessionHashes(MakeTrailer({ MakeComponent(1, 0x11), MakeComponent(7, 0xAB) }));
    ASSERT_EQ(encoded.size(), 2 * ComponentSize);
    EXPECT_EQ(encoded[0], 1);
    EXPECT_TRUE(std::all_of(encoded.begin() + 1, encoded.begin() + ComponentSize, [](uint8 b) { return b == 0x11; }));
    EXPECT_EQ(encoded[ComponentSize], 7);
    EXPECT_TRUE(std::all_of(encoded.begin() + ComponentSize + 1, encoded.end(), [](uint8 b) { return b == 0xAB; }));
}

TEST(Hwid, SessionHashes_EmptyForNoComponents)
{
    EXPECT_TRUE(EncodeSessionHashes(MakeTrailer({})).empty());
}

TEST(Hwid, SessionHashes_DecodeRoundTrip)
{
    Trailer const original = MakeTrailer({ MakeComponent(1, 0x11), MakeComponent(7, 0xAB) });
    std::optional<std::vector<Component>> const decoded = DecodeSessionHashes(EncodeSessionHashes(original));
    ASSERT_TRUE(decoded.has_value());
    ASSERT_EQ(decoded->size(), 2u);
    EXPECT_EQ((*decoded)[0].kind, 1);
    EXPECT_EQ((*decoded)[0].hash, original.components[0].hash);
    EXPECT_EQ((*decoded)[1].kind, 7);
    EXPECT_EQ((*decoded)[1].hash, original.components[1].hash);
}

TEST(Hwid, SessionHashes_DecodeEmptyIsEmpty)
{
    std::optional<std::vector<Component>> const decoded = DecodeSessionHashes({});
    ASSERT_TRUE(decoded.has_value());
    EXPECT_TRUE(decoded->empty());
}

TEST(Hwid, SessionHashes_DecodeRejectsTruncatedAndOversized)
{
    EXPECT_FALSE(DecodeSessionHashes(std::vector<uint8>(ComponentSize - 1, 0x11)).has_value());
    EXPECT_FALSE(DecodeSessionHashes(std::vector<uint8>(ComponentSize + 1, 0x11)).has_value());
    EXPECT_FALSE(DecodeSessionHashes(std::vector<uint8>((MaxComponents + 1) * ComponentSize, 0x11)).has_value());
    EXPECT_TRUE(DecodeSessionHashes(std::vector<uint8>(MaxComponents * ComponentSize, 0x11)).has_value());
}

TEST(Hwid, Secret_UsableFromMinimumLength)
{
    EXPECT_FALSE(IsUsableSecret(""));
    EXPECT_FALSE(IsUsableSecret(std::string(MinSecretLength - 1, 'a')));
    EXPECT_TRUE(IsUsableSecret(std::string(MinSecretLength, 'a')));
}

TEST(Hwid, Seal_KnownAnswer)
{
    // HMAC-SHA256("0123456789abcdef0123456789abcdef", 0x05 || 32 x 0x11)
    std::array<uint8, HashSize> const expected = {
        0xcd, 0x61, 0xbe, 0x30, 0x37, 0x30, 0x1f, 0x4d, 0x44, 0xa1, 0xb0, 0x01, 0xb6, 0x41, 0x72, 0x92,
        0x26, 0x9d, 0x75, 0x94, 0x20, 0xd7, 0x27, 0x72, 0x36, 0xb5, 0x55, 0xf9, 0x2a, 0x04, 0xa4, 0x71 };
    std::vector<Component> components{ MakeComponent(KindPrimaryMac, 0x11) };

    SealComponents(components, "0123456789abcdef0123456789abcdef");

    ASSERT_EQ(components.size(), 1u);
    EXPECT_EQ(components[0].kind, KindPrimaryMac);
    EXPECT_EQ(components[0].hash, expected);
}

TEST(Hwid, Seal_DependsOnSecretAndKind)
{
    std::vector<Component> sealed{ MakeComponent(KindPrimaryMac, 0x11), MakeComponent(KindHostMac, 0x11) };
    std::vector<Component> otherSecret = sealed;

    SealComponents(sealed, std::string(MinSecretLength, 'a'));
    SealComponents(otherSecret, std::string(MinSecretLength, 'b'));

    EXPECT_NE(sealed[0].hash, MakeComponent(KindPrimaryMac, 0x11).hash);
    EXPECT_NE(sealed[0].hash, sealed[1].hash);
    EXPECT_NE(sealed[0].hash, otherSecret[0].hash);
}

TEST(Hwid, Seal_SameInputSameHash)
{
    std::vector<Component> first{ MakeComponent(KindSystemDisk, 0x33) };
    std::vector<Component> second = first;

    SealComponents(first, std::string(MinSecretLength, 'a'));
    SealComponents(second, std::string(MinSecretLength, 'a'));

    EXPECT_EQ(first[0].hash, second[0].hash);
}
