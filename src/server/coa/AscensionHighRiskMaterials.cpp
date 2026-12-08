/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionHighRiskMaterials.h"
#include "AscensionHighRiskMaterialsPolicy.h"
#include "Config.h"
#include "Creature.h"
#include "DBCStores.h"
#include "DBCStructure.h"
#include "GameObject.h"
#include "Item.h"
#include "LootMgr.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "WorldSession.h"
#include <atomic>

namespace HighRiskMaterials
{
namespace
{
std::atomic<float> miningChance{DefaultMiningChance};
std::atomic<float> herbalismChance{DefaultHerbalismChance};
std::atomic<float> skinningChance{DefaultSkinningChance};
std::atomic<float> disenchantRareChance{DefaultDisenchantRareChance};
std::atomic<float> disenchantEpicChance{DefaultDisenchantEpicChance};
std::atomic_bool forceGuaranteedForTests{false};

Rates CurrentRates()
{
    return {
        miningChance.load(std::memory_order_relaxed),
        herbalismChance.load(std::memory_order_relaxed),
        skinningChance.load(std::memory_order_relaxed),
        disenchantRareChance.load(std::memory_order_relaxed),
        disenchantEpicChance.load(std::memory_order_relaxed)
    };
}

NodeKind ClassifyNode(GameObjectTemplate const* info)
{
    if (!info || info->type != GAMEOBJECT_TYPE_CHEST)
        return NodeKind::None;
    uint32 const lockId = info->GetLockId();
    LockEntry const* lock = lockId ? sLockStore.LookupEntry(lockId) : nullptr;
    if (!lock)
        return NodeKind::None;
    for (uint8 i = 0; i < MAX_LOCK_CASE; ++i)
    {
        if (lock->Type[i] != LOCK_KEY_SKILL || lock->Skill[i] == 0)
            continue;
        if (lock->Index[i] == LOCKTYPE_MINING)
            return NodeKind::Mining;
        if (lock->Index[i] == LOCKTYPE_HERBALISM)
            return NodeKind::Herbalism;
    }
    return NodeKind::None;
}

class MaterialsConfig final : public WorldScript
{
public:
    MaterialsConfig() : WorldScript("highrisk_materials_config", {WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_AFTER_CONFIG_LOAD}) { }

    void OnStartup() override { Load(); }

    void OnAfterConfigLoad(bool) override { Load(); }

private:
    static void Load()
    {
        miningChance.store(ClampChance(sConfigMgr->GetOption<float>(
            "HighRisk.Materials.MiningChance", DefaultMiningChance)), std::memory_order_relaxed);
        herbalismChance.store(ClampChance(sConfigMgr->GetOption<float>(
            "HighRisk.Materials.HerbalismChance", DefaultHerbalismChance)), std::memory_order_relaxed);
        skinningChance.store(ClampChance(sConfigMgr->GetOption<float>(
            "HighRisk.Materials.SkinningChance", DefaultSkinningChance)), std::memory_order_relaxed);
        disenchantRareChance.store(ClampChance(sConfigMgr->GetOption<float>(
            "HighRisk.Materials.DisenchantRareChance", DefaultDisenchantRareChance)), std::memory_order_relaxed);
        disenchantEpicChance.store(ClampChance(sConfigMgr->GetOption<float>(
            "HighRisk.Materials.DisenchantEpicChance", DefaultDisenchantEpicChance)), std::memory_order_relaxed);
    }
};

class MaterialsLoot final : public MiscScript
{
public:
    MaterialsLoot() : MiscScript("highrisk_materials_loot", {MISCHOOK_ON_AFTER_LOOT_TEMPLATE_PROCESS}) { }

    void OnAfterLootTemplateProcess(Loot* loot, LootTemplate const*, LootStore const& store, Player* owner, bool,
        bool, uint16) override
    {
        if (!loot || !owner || !owner->GetSession() || owner->GetSession()->IsBot()
            || loot->items.size() >= MAX_NR_LOOT_ITEMS)
            return;

        Rates const rates = CurrentRates();
        bool const guaranteed = forceGuaranteedForTests.load(std::memory_order_relaxed);

        if (&store == &LootTemplates_Disenchant)
        {
            ItemTemplate const* proto = nullptr;
            if (loot->containerGUID.IsItem())
            {
                if (Item const* item = owner->GetItemByGuid(loot->containerGUID))
                    proto = item->GetTemplate();
            }
            else if (loot->sourceItemEntry)
                proto = sObjectMgr->GetItemTemplate(loot->sourceItemEntry);
            if (!proto)
                return;
            bool const weaponOrArmor = proto->Class == ITEM_CLASS_WEAPON || proto->Class == ITEM_CLASS_ARMOR;
            if (!IsBloodforgedEquipment(proto->ItemId, weaponOrArmor, proto->Name1, proto->Description))
                return;
            float const chance = DisenchantChance(proto->Quality, rates);
            if (chance <= 0.0f)
                return;
            if (guaranteed || roll_chance_f(chance))
                loot->AddItem(LootStoreItem(ItemEchoesOfBlood, 0, 100.0f, false, LOOT_MODE_DEFAULT, 0, 1, 1));
            return;
        }

        if (&store != &LootTemplates_Gameobject && &store != &LootTemplates_Skinning)
            return;
        if (!EligibleRuleset(owner->HasAura(HighRiskAura), owner->HasAura(WarModeAura), owner->HasAura(PveAura)))
            return;
        Map* map = owner->FindMap();
        if (!map)
            return;

        if (&store == &LootTemplates_Gameobject)
        {
            if (!loot->sourceWorldObjectGUID.IsGameObject())
                return;
            GameObject const* object = map->GetGameObject(loot->sourceWorldObjectGUID);
            if (!object || !EligibleGatheringZone(object->GetZoneId(), map->Instanceable()))
                return;
            NodeKind const kind = ClassifyNode(object->GetGOInfo());
            uint32 const entry = NodeMaterial(kind);
            float const chance = NodeChance(kind, rates);
            if (!entry || chance <= 0.0f)
                return;
            if (guaranteed || roll_chance_f(chance))
                loot->AddItem(LootStoreItem(entry, 0, 100.0f, false, LOOT_MODE_DEFAULT, 0, 1, 1));
            return;
        }

        if (!loot->sourceWorldObjectGUID.IsCreatureOrVehicle())
            return;
        Creature const* creature = map->GetCreature(loot->sourceWorldObjectGUID);
        if (!creature || creature->IsPet() || creature->GetCharmerOrOwnerGUID()
            || creature->GetCreatureType() == CREATURE_TYPE_CRITTER
            || creature->GetCreatureTemplate()->GetRequiredLootSkill() != SKILL_SKINNING
            || !EligibleGatheringZone(creature->GetZoneId(), map->Instanceable()))
            return;
        if (rates.skinningChance <= 0.0f)
            return;
        if (guaranteed || roll_chance_f(rates.skinningChance))
            loot->AddItem(LootStoreItem(ItemFeralhide, 0, 100.0f, false, LOOT_MODE_DEFAULT, 0, 1, 1));
    }
};
}

bool ForceGuaranteedForTests()
{
    return forceGuaranteedForTests.load(std::memory_order_relaxed);
}

void SetForceGuaranteedForTests(bool enabled)
{
    forceGuaranteedForTests.store(enabled, std::memory_order_relaxed);
}
}

void AddSC_AscensionHighRiskMaterials()
{
    new HighRiskMaterials::MaterialsConfig();
    new HighRiskMaterials::MaterialsLoot();
}
