/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_BATTLE_RESURRECTION_H
#define ASCENSION_BATTLE_RESURRECTION_H

#include <cstdint>

class Map;

namespace Ascension::BattleResurrection
{
constexpr std::uint32_t MediumRaidPlayers = 16;
constexpr std::uint32_t LargeRaidPlayers = 25;
constexpr std::uint32_t SmallRaidCharges = 1;
constexpr std::uint32_t MediumRaidCharges = 2;
constexpr std::uint32_t LargeRaidCharges = 3;
constexpr std::uint32_t MythicPlusCharges = 1;

constexpr std::uint32_t RaidCharges(std::uint32_t players)
{
    if (players >= LargeRaidPlayers)
        return LargeRaidCharges;

    return players >= MediumRaidPlayers ? MediumRaidCharges : SmallRaidCharges;
}

void SetEncounterCharges(std::uint32_t mapId, std::uint32_t bossId, std::uint32_t charges);
std::uint32_t EncounterCharges(std::uint32_t mapId, std::uint32_t bossId, std::uint32_t players);

class Budget
{
public:
    void Start(std::uint32_t charges)
    {
        _total = charges;
        _remaining = charges;
    }

    [[nodiscard]] bool Available() const { return _remaining > 0; }

    bool Consume()
    {
        if (!_remaining)
            return false;

        --_remaining;
        return true;
    }

    [[nodiscard]] std::uint32_t Remaining() const { return _remaining; }
    [[nodiscard]] std::uint32_t Total() const { return _total; }

private:
    std::uint32_t _total = 0;
    std::uint32_t _remaining = 0;
};

void StartMythicPlusRun(Map* map);
void StartEncounter(Map* map, std::uint32_t bossId);
}

#endif
