/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionPing.h"
#include "gtest/gtest.h"

#include <cmath>
#include <limits>
#include <vector>

namespace
{
using namespace AscensionPing;

std::vector<uint8> Bytes(WorldPacket const& packet)
{
    return { packet.contents(), packet.contents() + packet.size() };
}

WorldPacket SendHeader(uint8 version, uint8 kind, uint8 type, uint32 pinId)
{
    WorldPacket packet(SendOpcode, 64);
    packet << version << kind << type << pinId;
    return packet;
}

WorldPacket UnitSend(uint8 version = 1, uint8 kind = 0, uint8 type = 0)
{
    WorldPacket packet = SendHeader(version, kind, type, 77);
    packet << uint64(0x1122334455667788ULL) << uint8(1) << 0.5f << 0.25f;
    return packet;
}

WorldPacket PointSend(float x = 1.5f, uint8 type = 1)
{
    WorldPacket packet = SendHeader(1, 1, type, 78);
    packet << uint32(530) << x << -2.5f << 3.5f << uint64(0xAABBCCDDULL);
    return packet;
}

WorldPacket ActionSend(uint8 type = 6)
{
    WorldPacket packet = SendHeader(1, 2, type, 79);
    packet << uint32(133) << uint32(6948) << uint32(11) << int32(30000) << int32(-1);
    return packet;
}

WorldPacket Truncated(WorldPacket const& source)
{
    WorldPacket packet(source.GetOpcode(), source.size());
    packet.append(source.contents(), source.size() - 1);
    return packet;
}
}

TEST(AscensionPing, BuildStateLayout)
{
    WorldPacket packet = BuildState({ true, 2, 5, 5000, 3000, 300 });

    std::vector<uint8> const expected = { 0x01, 0x01, 0x02, 0x05, 0x88, 0x13, 0xB8, 0x0B, 0x2C, 0x01 };
    EXPECT_EQ(packet.GetOpcode(), StateOpcode);
    EXPECT_EQ(Bytes(packet), expected);
}

TEST(AscensionPing, BuildStateDisabled)
{
    WorldPacket packet = BuildState({ false, 0, 0, 0, 0, 0 });

    std::vector<uint8> const expected = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
    EXPECT_EQ(Bytes(packet), expected);
}

TEST(AscensionPing, ParseHello)
{
    WorldPacket packet(HelloOpcode, 1);
    packet << uint8(1);
    ASSERT_TRUE(ParseHello(packet).has_value());
    EXPECT_EQ(*ParseHello(packet), 1);

    WorldPacket future(HelloOpcode, 1);
    future << uint8(2);
    EXPECT_FALSE(ParseHello(future).has_value());
    EXPECT_FALSE(ParseHello(WorldPacket(HelloOpcode, 0)).has_value());
}

TEST(AscensionPing, ParseSendUnit)
{
    auto const send = ParseSend(UnitSend());

    ASSERT_TRUE(send.has_value());
    EXPECT_EQ(send->Kind, Kind::Unit);
    EXPECT_EQ(send->Type, 0);
    EXPECT_EQ(send->PinId, 77u);
    auto const* unit = std::get_if<UnitPayload>(&send->Payload);
    ASSERT_NE(unit, nullptr);
    EXPECT_EQ(unit->Target, 0x1122334455667788ULL);
    EXPECT_EQ(unit->Flags, 1);
    EXPECT_FLOAT_EQ(unit->Health, 0.5f);
    EXPECT_FLOAT_EQ(unit->Mana, 0.25f);
}

TEST(AscensionPing, ParseSendPoint)
{
    auto const send = ParseSend(PointSend());

    ASSERT_TRUE(send.has_value());
    EXPECT_EQ(send->Kind, Kind::Point);
    EXPECT_EQ(send->Type, 1);
    EXPECT_EQ(send->PinId, 78u);
    auto const* point = std::get_if<PointPayload>(&send->Payload);
    ASSERT_NE(point, nullptr);
    EXPECT_EQ(point->MapId, 530u);
    EXPECT_FLOAT_EQ(point->X, 1.5f);
    EXPECT_FLOAT_EQ(point->Y, -2.5f);
    EXPECT_FLOAT_EQ(point->Z, 3.5f);
    EXPECT_EQ(point->Transport, 0xAABBCCDDULL);
}

TEST(AscensionPing, ParseSendAction)
{
    auto const send = ParseSend(ActionSend(9));

    ASSERT_TRUE(send.has_value());
    EXPECT_EQ(send->Kind, Kind::Action);
    EXPECT_EQ(send->Type, 9);
    EXPECT_EQ(send->PinId, 79u);
    auto const* action = std::get_if<ActionPayload>(&send->Payload);
    ASSERT_NE(action, nullptr);
    EXPECT_EQ(action->SpellId, 133u);
    EXPECT_EQ(action->ItemId, 6948u);
    EXPECT_EQ(action->SpellCategoryId, 11u);
    EXPECT_EQ(action->DurationMs, 30000);
    EXPECT_EQ(action->RemainingMs, -1);
}

TEST(AscensionPing, ParseSendIgnoresTrailingBytes)
{
    WorldPacket packet = UnitSend();
    packet << uint32(0xDEADBEEF);

    EXPECT_TRUE(ParseSend(packet).has_value());
}

TEST(AscensionPing, ParseSendRejects)
{
    EXPECT_FALSE(ParseSend(UnitSend(2)).has_value());
    EXPECT_FALSE(ParseSend(UnitSend(1, 3)).has_value());
    EXPECT_FALSE(ParseSend(UnitSend(1, 0, 10)).has_value());
    EXPECT_FALSE(ParseSend(UnitSend(1, 0, 6)).has_value());
    EXPECT_FALSE(ParseSend(PointSend(1.5f, 7)).has_value());
    EXPECT_FALSE(ParseSend(ActionSend(2)).has_value());
    EXPECT_FALSE(ParseSend(ActionSend(5)).has_value());
    EXPECT_FALSE(ParseSend(Truncated(UnitSend())).has_value());
    EXPECT_FALSE(ParseSend(Truncated(PointSend())).has_value());
    EXPECT_FALSE(ParseSend(Truncated(ActionSend())).has_value());
    EXPECT_FALSE(ParseSend(WorldPacket(SendOpcode, 0)).has_value());
}

TEST(AscensionPing, ParseSendRejectsNonFiniteCoordinates)
{
    EXPECT_FALSE(ParseSend(PointSend(std::numeric_limits<float>::quiet_NaN())).has_value());
    EXPECT_FALSE(ParseSend(PointSend(std::numeric_limits<float>::infinity())).has_value());
}

TEST(AscensionPing, BuildReceiveUnitCarriesPosition)
{
    Send send{ Kind::Unit, 3, 42, UnitPayload{ 0x0102030405060708ULL, 1, 1.0f, 0.0f } };

    WorldPacket packet = BuildReceive(0x1112131415161718ULL, send, 4000, PointPayload{ 571, 1.0f, 2.0f, 3.0f, 0 });

    std::vector<uint8> const expected = {
        0x01,
        0x18, 0x17, 0x16, 0x15, 0x14, 0x13, 0x12, 0x11,
        0x00, 0x03,
        0x2A, 0x00, 0x00, 0x00,
        0xA0, 0x0F, 0x00, 0x00,
        0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01,
        0x01,
        0x00, 0x00, 0x80, 0x3F,
        0x00, 0x00, 0x00, 0x00,
        0x3B, 0x02, 0x00, 0x00,
        0x00, 0x00, 0x80, 0x3F,
        0x00, 0x00, 0x00, 0x40,
        0x00, 0x00, 0x40, 0x40 };
    EXPECT_EQ(packet.GetOpcode(), ReceiveOpcode);
    EXPECT_EQ(Bytes(packet), expected);
}

TEST(AscensionPing, BuildReceiveUnitWithoutPositionIsZeroed)
{
    Send send{ Kind::Unit, 0, 1, UnitPayload{ 1, 0, 0.0f, 0.0f } };

    WorldPacket packet = BuildReceive(2, send, 1000, std::nullopt);

    ASSERT_EQ(packet.size(), 1u + 8 + 1 + 1 + 4 + 4 + 8 + 1 + 4 + 4 + 16);
    std::vector<uint8> const tail(16, 0);
    EXPECT_EQ(std::vector<uint8>(packet.contents() + packet.size() - 16, packet.contents() + packet.size()), tail);
}

TEST(AscensionPing, BuildReceivePointAndActionSizes)
{
    PointPayload point{ 530, 1.5f, -2.5f, 3.5f, 9 };
    WorldPacket pointPacket = BuildReceive(5, Send{ Kind::Point, 1, 8, point }, 3000, std::nullopt);
    EXPECT_EQ(pointPacket.size(), 1u + 8 + 1 + 1 + 4 + 4 + 4 + 12 + 8);

    ActionPayload action{ 133, 6948, 11, 30000, 500 };
    WorldPacket actionPacket = BuildReceive(5, Send{ Kind::Action, 2, 6, action }, 3000, std::nullopt);
    EXPECT_EQ(actionPacket.size(), 1u + 8 + 1 + 1 + 4 + 4 + 20);
}

TEST(AscensionPing, BuildResultLayout)
{
    WorldPacket packet = BuildResult(0x01020304, Result::FailedSpamming);

    std::vector<uint8> const expected = { 0x01, 0x04, 0x03, 0x02, 0x01, 0x02 };
    EXPECT_EQ(packet.GetOpcode(), ResultOpcode);
    EXPECT_EQ(Bytes(packet), expected);
}

TEST(AscensionPing, BuildCancelLayout)
{
    WorldPacket packet = BuildCancel(0x1112131415161718ULL, 0);

    std::vector<uint8> const expected = {
        0x01, 0x18, 0x17, 0x16, 0x15, 0x14, 0x13, 0x12, 0x11, 0x00, 0x00, 0x00, 0x00 };
    EXPECT_EQ(packet.GetOpcode(), CancelOpcode);
    EXPECT_EQ(Bytes(packet), expected);
}

TEST(AscensionPing, ParseSetRestrict)
{
    WorldPacket packet(SetRestrictOpcode, 2);
    packet << uint8(1) << uint8(3);

    ASSERT_TRUE(ParseSetRestrict(packet).has_value());
    EXPECT_EQ(*ParseSetRestrict(packet), 3);
}

TEST(AscensionPing, ParseSetRestrictRejects)
{
    WorldPacket badValue(SetRestrictOpcode, 2);
    badValue << uint8(1) << uint8(4);
    EXPECT_FALSE(ParseSetRestrict(badValue).has_value());

    WorldPacket badVersion(SetRestrictOpcode, 2);
    badVersion << uint8(2) << uint8(1);
    EXPECT_FALSE(ParseSetRestrict(badVersion).has_value());

    WorldPacket shortPacket(SetRestrictOpcode, 1);
    shortPacket << uint8(1);
    EXPECT_FALSE(ParseSetRestrict(shortPacket).has_value());
}

TEST(AscensionPing, SubjectTypeValues)
{
    EXPECT_EQ(uint8(SubjectType::Attack), 0);
    EXPECT_EQ(uint8(SubjectType::Warning), 1);
    EXPECT_EQ(uint8(SubjectType::Assist), 2);
    EXPECT_EQ(uint8(SubjectType::OnMyWay), 3);
    EXPECT_EQ(uint8(SubjectType::AlertThreat), 4);
    EXPECT_EQ(uint8(SubjectType::AlertNotThreat), 5);
    EXPECT_EQ(uint8(SubjectType::ActionReady), 6);
    EXPECT_EQ(uint8(SubjectType::ActionOnCooldown), 7);
    EXPECT_EQ(uint8(SubjectType::ActionUnavailable), 8);
    EXPECT_EQ(uint8(SubjectType::ActionNotReady), 9);
    EXPECT_EQ(uint8(SubjectType::Max), 10);
}
