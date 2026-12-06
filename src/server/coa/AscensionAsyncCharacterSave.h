/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_ASYNC_CHARACTER_SAVE_H
#define ASCENSION_ASYNC_CHARACTER_SAVE_H

#include "DatabaseEnvFwd.h"
#include "Define.h"
#include "ObjectGuid.h"

#include <functional>

namespace CoAAsyncSave
{
enum class Tag : uint8
{
    AetherialReliquary = 0,
    Prestige = 1,
    ManastormExperience = 2,
    ManastormGreedyReward = 3
};

class Reservation
{
public:
    Reservation() = default;
    ~Reservation();
    Reservation(Reservation&& other) noexcept;
    Reservation& operator=(Reservation&& other) noexcept;
    Reservation(Reservation const&) = delete;
    Reservation& operator=(Reservation const&) = delete;

    explicit operator bool() const { return _active; }
    void Commit(CharacterDatabaseTransaction trans, std::function<void(bool)> onComplete);
    void Release();

private:
    friend Reservation TryReserve(ObjectGuid guid, Tag tag, bool allowQueueSameTag);
    friend Reservation TryReserveExclusive(ObjectGuid guid, Tag tag);
    Reservation(ObjectGuid guid, Tag tag);

    ObjectGuid _guid;
    Tag _tag = Tag::AetherialReliquary;
    bool _active = false;
};

[[nodiscard]] bool HasPending(ObjectGuid::LowType guid, Tag tag);
[[nodiscard]] bool HasAnyPending(ObjectGuid::LowType guid);
[[nodiscard]] Reservation TryReserve(ObjectGuid guid, Tag tag, bool allowQueueSameTag = false);
[[nodiscard]] Reservation TryReserveExclusive(ObjectGuid guid, Tag tag);
void Drain(ObjectGuid guid);
void DrainAll();
}

#endif
