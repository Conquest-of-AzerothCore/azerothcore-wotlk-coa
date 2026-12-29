#ifndef AZEROTHCORE_ASCENSION_WORLD_BOSS_LOOT_H
#define AZEROTHCORE_ASCENSION_WORLD_BOSS_LOOT_H

#include "Define.h"
#include <string>

class ObjectGuid;
struct ItemTemplate;

namespace AscensionWorldBossLoot
{
void DropNoRelics(uint32 creatureEntry);
bool Blocks(ObjectGuid const& source, ItemTemplate const* proto);
std::string SetClassModelOverride(std::string model);
}

#endif
