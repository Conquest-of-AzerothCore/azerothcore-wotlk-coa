/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef BOSS_CONTROL_RULES_POLICY_H
#define BOSS_CONTROL_RULES_POLICY_H

#include "DungeonModePolicy.h"
#include <cstdint>
#include <vector>

namespace BossControl
{
    enum RuleFlags : std::uint8_t
    {
        RULE_SPARE_TANKS_AND_HEALERS = 0x01,
        RULE_SPARE_LONE_PLAYER = 0x02,
        RULE_SPARE_EVERY_PLAYER = 0x04,
        RULE_ALL = RULE_SPARE_TANKS_AND_HEALERS | RULE_SPARE_LONE_PLAYER | RULE_SPARE_EVERY_PLAYER,
    };

    struct Rules
    {
        std::uint8_t flags = RULE_SPARE_TANKS_AND_HEALERS;
        std::uint8_t modes = DungeonMode::All;
    };

    // A boss without rows keeps the default rules on every mode; a boss with rows has no rule on a mode none covers.
    inline Rules SelectRules(std::vector<Rules> const& rows, std::uint8_t mode)
    {
        if (rows.empty())
            return Rules();

        for (Rules const& row : rows)
            if (DungeonMode::Allows(row.modes, mode))
                return row;

        return Rules{ 0, DungeonMode::All };
    }

    inline bool OverlapsAny(std::vector<Rules> const& rows, std::uint8_t modes)
    {
        for (Rules const& row : rows)
            if (row.modes & modes)
                return true;

        return false;
    }
}

#endif
