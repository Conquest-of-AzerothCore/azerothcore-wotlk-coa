/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_PING_H
#define ASCENSION_PING_H

#include "Define.h"
#include "WorldPacket.h"

#include <optional>
#include <variant>

namespace AscensionPing
{
constexpr uint16 HelloOpcode = 0x8F8;
constexpr uint16 StateOpcode = 0x8F9;
constexpr uint16 SendOpcode = 0x8FA;
constexpr uint16 ReceiveOpcode = 0x8FB;
constexpr uint16 ResultOpcode = 0x8FC;
constexpr uint16 SetRestrictOpcode = 0x8FD;
constexpr uint16 CancelOpcode = 0x8FE;
constexpr uint8 Version = 1;
constexpr uint8 StateFlagEnabled = 0x01;

enum class Kind : uint8
{
    Unit = 0,
    Point = 1,
    Action = 2
};

enum class SubjectType : uint8
{
    Attack = 0,
    Warning = 1,
    Assist = 2,
    OnMyWay = 3,
    AlertThreat = 4,
    AlertNotThreat = 5,
    ActionReady = 6,
    ActionOnCooldown = 7,
    ActionUnavailable = 8,
    ActionNotReady = 9,
    Max = 10
};

enum class Result : uint8
{
    Success = 0,
    FailedGeneric = 1,
    FailedSpamming = 2,
    FailedDisabledByLeader = 3,
    FailedDisabledBySettings = 4,
    FailedOutOfPingArea = 5,
    FailedSquelched = 6,
    FailedUnspecified = 7,
    FailedSilent = 8
};

enum class RestrictTo : uint8
{
    None = 0,
    Lead = 1,
    Assist = 2,
    TankHealer = 3,
    Max = 4
};

struct UnitPayload
{
    uint64 Target;
    uint8 Flags;
    float Health;
    float Mana;
};

struct PointPayload
{
    uint32 MapId;
    float X;
    float Y;
    float Z;
    uint64 Transport;
};

struct ActionPayload
{
    uint32 SpellId;
    uint32 ItemId;
    uint32 SpellCategoryId;
    int32 DurationMs;
    int32 RemainingMs;
};

struct Send
{
    AscensionPing::Kind Kind;
    uint8 Type;
    uint32 PinId;
    std::variant<UnitPayload, PointPayload, ActionPayload> Payload;
};

struct State
{
    bool Enabled;
    uint8 RestrictTo;
    uint8 Burst;
    uint16 WindowMs;
    uint16 CooldownMs;
    uint16 MaxPointDistance;
};

[[nodiscard]] std::optional<uint8> ParseHello(WorldPacket const& packet);
[[nodiscard]] std::optional<Send> ParseSend(WorldPacket const& packet);
[[nodiscard]] std::optional<uint8> ParseSetRestrict(WorldPacket const& packet);
[[nodiscard]] WorldPacket BuildState(State const& state);
[[nodiscard]] WorldPacket BuildReceive(uint64 sender, Send const& send, uint32 durationMs,
    std::optional<PointPayload> unitPosition);
[[nodiscard]] WorldPacket BuildResult(uint32 pinId, Result result);
[[nodiscard]] WorldPacket BuildCancel(uint64 sender, uint32 pinId);
}

#endif
