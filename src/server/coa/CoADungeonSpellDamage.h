/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#ifndef COA_DUNGEON_SPELL_DAMAGE_H
#define COA_DUNGEON_SPELL_DAMAGE_H

#include <cstdint>
#include <optional>

class Creature;
class SpellInfo;
class Unit;

namespace DungeonSpellDamage
{
struct TrashCaps
{
    std::optional<std::int32_t> heroic;
    std::optional<std::int32_t> mythic;
};

class TestOverride
{
public:
    explicit TestOverride(TrashCaps const& caps);
    ~TestOverride();
    TestOverride(TestOverride const&) = delete;
    TestOverride& operator=(TestOverride const&) = delete;
};

bool IsDungeonBossEntry(std::uint32_t entry);
bool IsHealthShare(SpellInfo const* spellInfo);
Creature const* MythicBossBehind(Unit const* attacker);
bool IsMythicBossSpell(Unit const* target, Unit const* attacker);
}

#endif
