/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#ifndef COA_DUNGEON_SPELL_DAMAGE_H
#define COA_DUNGEON_SPELL_DAMAGE_H

#include <cstdint>
#include <optional>

class Creature;
class Map;
class SpellInfo;
class Unit;

namespace DungeonSpellDamage
{
struct SettingOverrides
{
    std::optional<std::int32_t> heroicTrashCap;
    std::optional<std::int32_t> mythicTrashCap;
    std::optional<bool> bossSpellHealthScaling;
};

class TestOverride
{
public:
    explicit TestOverride(SettingOverrides const& overrides);
    ~TestOverride();
    TestOverride(TestOverride const&) = delete;
    TestOverride& operator=(TestOverride const&) = delete;
    void SetBossSpellHealthScaling(bool enabled);
};

bool BossSpellHealthScaling();
bool IsDungeonBossEntry(std::uint32_t entry);
bool IsHealthShare(SpellInfo const* spellInfo);
Creature const* MythicBossBehind(Unit const* attacker);
bool IsMythicBossSpell(Unit const* target, Unit const* attacker, SpellInfo const* spellInfo = nullptr);
float HealthFactor(Unit const* target, Unit const* attacker, SpellInfo const* spellInfo = nullptr);

constexpr float KeystoneGrowthPerLevel = 0.02f;
constexpr float KeystoneHitCap = 0.6f;

void SetKeystoneLevelSource(std::uint32_t (*source)(Map*));
float GrowWithKeystone(Unit const* attacker, Unit const* target, float damage, float cap = KeystoneHitCap);
}

#endif
