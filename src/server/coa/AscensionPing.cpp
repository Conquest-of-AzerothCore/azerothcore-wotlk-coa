/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionPing.h"

#include <cmath>

namespace AscensionPing
{
namespace
{
bool KindMatchesType(Kind kind, uint8 type)
{
    if (type >= uint8(SubjectType::Max))
        return false;

    bool const actionType = type >= uint8(SubjectType::ActionReady);
    return (kind == Kind::Action) == actionType;
}

bool Finite(float value)
{
    return std::isfinite(value);
}

std::optional<uint8> ReadVersionAndByte(WorldPacket const& packet)
{
    try
    {
        ByteBuffer buffer(packet);
        uint8 version;
        uint8 value;
        buffer >> version >> value;
        if (version != Version)
            return std::nullopt;

        return value;
    }
    catch (ByteBufferException const&)
    {
        return std::nullopt;
    }
}

void Append(ByteBuffer& data, UnitPayload const& unit)
{
    data << unit.Target << unit.Flags << unit.Health << unit.Mana;
}

void Append(ByteBuffer& data, PointPayload const& point)
{
    data << point.MapId << point.X << point.Y << point.Z << point.Transport;
}

void Append(ByteBuffer& data, ActionPayload const& action)
{
    data << action.SpellId << action.ItemId << action.SpellCategoryId << action.DurationMs << action.RemainingMs;
}
}

std::optional<uint8> ParseHello(WorldPacket const& packet)
{
    if (packet.size() < 1 || packet.read<uint8>(0) != Version)
        return std::nullopt;

    return Version;
}

std::optional<Send> ParseSend(WorldPacket const& packet)
{
    try
    {
        ByteBuffer buffer(packet);
        uint8 version;
        uint8 kindValue;
        Send send{};
        buffer >> version >> kindValue >> send.Type >> send.PinId;
        if (version != Version || kindValue > uint8(Kind::Action))
            return std::nullopt;

        send.Kind = Kind(kindValue);
        if (!KindMatchesType(send.Kind, send.Type))
            return std::nullopt;

        switch (send.Kind)
        {
            case Kind::Unit:
            {
                UnitPayload unit{};
                buffer >> unit.Target >> unit.Flags >> unit.Health >> unit.Mana;
                send.Payload = unit;
                break;
            }
            case Kind::Point:
            {
                PointPayload point{};
                buffer >> point.MapId >> point.X >> point.Y >> point.Z >> point.Transport;
                if (!Finite(point.X) || !Finite(point.Y) || !Finite(point.Z))
                    return std::nullopt;

                send.Payload = point;
                break;
            }
            case Kind::Action:
            {
                ActionPayload action{};
                buffer >> action.SpellId >> action.ItemId >> action.SpellCategoryId >> action.DurationMs
                    >> action.RemainingMs;
                send.Payload = action;
                break;
            }
        }

        return send;
    }
    catch (ByteBufferException const&)
    {
        return std::nullopt;
    }
}

std::optional<uint8> ParseSetRestrict(WorldPacket const& packet)
{
    std::optional<uint8> value = ReadVersionAndByte(packet);
    if (value && *value >= uint8(RestrictTo::Max))
        return std::nullopt;

    return value;
}

WorldPacket BuildState(State const& state)
{
    WorldPacket data(StateOpcode, 10);
    data << Version << uint8(state.Enabled ? StateFlagEnabled : 0) << state.RestrictTo << state.Burst
        << state.WindowMs << state.CooldownMs << state.MaxPointDistance;
    return data;
}

WorldPacket BuildReceive(uint64 sender, Send const& send, uint32 durationMs, std::optional<PointPayload> unitPosition)
{
    WorldPacket data(ReceiveOpcode, 64);
    data << Version << sender << uint8(send.Kind) << send.Type << send.PinId << durationMs;
    if (auto const* unit = std::get_if<UnitPayload>(&send.Payload))
    {
        Append(data, *unit);
        PointPayload const position = unitPosition.value_or(PointPayload{});
        data << position.MapId << position.X << position.Y << position.Z;
    }
    else if (auto const* point = std::get_if<PointPayload>(&send.Payload))
        Append(data, *point);
    else
        Append(data, std::get<ActionPayload>(send.Payload));

    return data;
}

WorldPacket BuildResult(uint32 pinId, Result result)
{
    WorldPacket data(ResultOpcode, 6);
    data << Version << pinId << uint8(result);
    return data;
}

WorldPacket BuildCancel(uint64 sender, uint32 pinId)
{
    WorldPacket data(CancelOpcode, 13);
    data << Version << sender << pinId;
    return data;
}
}
