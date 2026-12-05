/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_ASCENSION_PING_POLICY_H
#define COA_ASCENSION_PING_POLICY_H

#include "AscensionPing.h"

#include <algorithm>
#include <cmath>
#include <deque>
#include <unordered_map>

namespace AscensionPingPolicy
{
struct Sender
{
    bool CanSpeak;
    bool InGroup;
    bool Leader;
    bool Assistant;
    bool TankOrHealer;
};

inline AscensionPing::Result Permission(Sender const& sender, uint8 restrictTo)
{
    if (!sender.CanSpeak)
        return AscensionPing::Result::FailedSquelched;

    if (!sender.InGroup)
        return AscensionPing::Result::FailedGeneric;

    if (sender.Leader)
        return AscensionPing::Result::Success;

    switch (static_cast<AscensionPing::RestrictTo>(restrictTo))
    {
        case AscensionPing::RestrictTo::None:
            return AscensionPing::Result::Success;
        case AscensionPing::RestrictTo::Assist:
            if (sender.Assistant)
                return AscensionPing::Result::Success;
            break;
        case AscensionPing::RestrictTo::TankHealer:
            if (sender.TankOrHealer)
                return AscensionPing::Result::Success;
            break;
        default:
            break;
    }

    return AscensionPing::Result::FailedDisabledByLeader;
}

class Throttle
{
public:
    bool Allow(uint64 nowMs, uint8 burst, uint32 windowMs, uint32 cooldownMs)
    {
        if (nowMs < _cooldownEnd)
            return false;

        while (!_sends.empty() && (nowMs < _sends.front() || nowMs - _sends.front() >= windowMs))
            _sends.pop_front();

        if (_sends.size() >= burst)
            return false;

        _sends.push_back(nowMs);
        if (_sends.size() >= burst)
            _cooldownEnd = nowMs + cooldownMs;

        return true;
    }

private:
    std::deque<uint64> _sends;
    uint64 _cooldownEnd = 0;
};

inline bool WithinRange(float sx, float sy, float sz, float px, float py, float pz, float maxYd)
{
    float const dx = sx - px;
    float const dy = sy - py;
    float const dz = sz - pz;
    return dx * dx + dy * dy + dz * dz <= maxYd * maxYd;
}

inline bool TransportPointWithinRange(float sx, float sy, float sz, float wx, float wy, float wz, float lx, float ly,
    float lz, float maxYd)
{
    return WithinRange(0.0f, 0.0f, 0.0f, lx, ly, lz, maxYd) && WithinRange(sx, sy, sz, wx, wy, wz, maxYd);
}

inline uint8 ThrottleBurst(uint32 configured)
{
    return uint8(std::clamp<uint32>(configured, 1, 255));
}

inline uint32 ThrottleWindowMs(uint32 configured)
{
    return std::max<uint32>(configured, 1);
}

template<typename Owner>
class AccountOwners
{
public:
    void Grant(uint32 account, Owner const* owner)
    {
        _owners[account] = owner;
    }

    bool Has(uint32 account) const
    {
        return _owners.contains(account);
    }

    bool Owns(uint32 account, Owner const* owner) const
    {
        auto const found = _owners.find(account);
        return found != _owners.end() && found->second == owner;
    }

    bool Release(uint32 account, Owner const* owner)
    {
        if (!Owns(account, owner))
            return false;

        _owners.erase(account);
        return true;
    }

    void Clear(uint32 account)
    {
        _owners.erase(account);
    }

    template<typename Visit>
    void ForEachAccount(Visit&& visit) const
    {
        for (auto const& [account, owner] : _owners)
            visit(account);
    }

private:
    std::unordered_map<uint32, Owner const*> _owners;
};

inline float Clamp01(float value)
{
    if (std::isnan(value))
        return 0.0f;

    return value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
}
}

#endif
