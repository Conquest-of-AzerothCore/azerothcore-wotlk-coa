#include "AscensionWorldBossLoot.h"
#include "Config.h"
#include "ItemTemplate.h"
#include "ObjectGuid.h"
#include <mutex>
#include <unordered_set>

namespace AscensionWorldBossLoot
{
namespace
{
std::mutex lock;
std::unordered_set<uint32> entries;
std::string classModelOverride;
}

void DropNoRelics(uint32 creatureEntry)
{
    std::lock_guard<std::mutex> guard(lock);
    entries.insert(creatureEntry);
}

bool Blocks(ObjectGuid const& source, ItemTemplate const* proto)
{
    if (proto->InventoryType != INVTYPE_RELIC || !source.IsCreatureOrVehicle())
        return false;
    std::lock_guard<std::mutex> guard(lock);
    if (!entries.contains(source.GetEntry()))
        return false;
    std::string const model = classModelOverride.empty()
        ? sConfigMgr->GetOption<std::string>("CoA.ClassModel", "coa", false) : classModelOverride;
    return model == "coa";
}

std::string SetClassModelOverride(std::string model)
{
    std::lock_guard<std::mutex> guard(lock);
    std::swap(classModelOverride, model);
    return model;
}
}
