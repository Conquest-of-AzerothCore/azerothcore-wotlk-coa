#include "AzzarFairePortal.h"
#include "Config.h"
#include "GameObject.h"
#include "Log.h"
#include "Map.h"
#include "MapMgr.h"
#include "ScriptMgr.h"
#include <atomic>
#include <mutex>
#include <utility>
#include <vector>

namespace
{
    std::atomic<bool> ConfiguredEnabled = true;
    std::atomic<AzzarFaire::PortalOverride> Override = AzzarFaire::PortalOverride::None;
    std::mutex LoadedPortalsLock;
    std::vector<std::pair<uint32, ObjectGuid>> LoadedPortals;

    bool PortalsEnabled()
    {
        return AzzarFaire::EffectivePortalEnabled(ConfiguredEnabled.load(std::memory_order_relaxed),
            Override.load(std::memory_order_relaxed));
    }

    void ApplyCityPortalPhase(GameObject* portal)
    {
        GameObjectData const* spawn = portal->GetGameObjectData();
        uint32 const spawnPhaseMask = spawn && spawn->phaseMask ? spawn->phaseMask : PHASEMASK_NORMAL;
        bool const enabled = PortalsEnabled();
        uint32 const phaseMask = AzzarFaire::CityPortalPhaseMask(enabled, spawnPhaseMask);
        if (portal->GetPhaseMask() == phaseMask)
            return;

        portal->SetPhaseMask(phaseMask, true);
        LOG_INFO("module", "Azzar Faire city portal {} {}.", portal->GetSpawnId(), enabled ? "shown" : "hidden");
    }

    void ApplyToLoadedPortals()
    {
        std::vector<std::pair<uint32, ObjectGuid>> portals;
        {
            std::lock_guard<std::mutex> guard(LoadedPortalsLock);
            portals = LoadedPortals;
        }

        for (auto const& [mapId, guid] : portals)
            if (Map* map = sMapMgr->FindBaseMap(mapId))
                if (GameObject* portal = map->GetGameObject(guid))
                    ApplyCityPortalPhase(portal);
    }
}

namespace AzzarFaire
{
    void SetPortalOverride(PortalOverride portalOverride)
    {
        Override.store(portalOverride, std::memory_order_relaxed);
        ApplyToLoadedPortals();
    }

    PortalOverride GetPortalOverride()
    {
        return Override.load(std::memory_order_relaxed);
    }

    bool GetConfiguredPortalEnabled()
    {
        return ConfiguredEnabled.load(std::memory_order_relaxed);
    }
}

class AzzarFaireConfig final : public WorldScript
{
public:
    AzzarFaireConfig() : WorldScript("AzzarFaireConfig", { WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        ConfiguredEnabled.store(sConfigMgr->GetOption<bool>("AzzarFaire.Enable", true), std::memory_order_relaxed);
        Override.store(AzzarFaire::PortalOverride::None, std::memory_order_relaxed);
    }
};

class AzzarFaireCityPortal final : public AllGameObjectScript
{
public:
    AzzarFaireCityPortal() : AllGameObjectScript("AzzarFaireCityPortal") { }

    void OnGameObjectAddWorld(GameObject* object) override
    {
        if (object->GetEntry() != AzzarFaire::CityPortalEntry)
            return;

        {
            std::lock_guard<std::mutex> guard(LoadedPortalsLock);
            LoadedPortals.emplace_back(object->GetMapId(), object->GetGUID());
        }
        ApplyCityPortalPhase(object);
    }

    void OnGameObjectRemoveWorld(GameObject* object) override
    {
        if (object->GetEntry() != AzzarFaire::CityPortalEntry)
            return;

        std::lock_guard<std::mutex> guard(LoadedPortalsLock);
        std::erase(LoadedPortals, std::make_pair(object->GetMapId(), object->GetGUID()));
    }

    void OnGameObjectUpdate(GameObject* object, uint32 /*diff*/) override
    {
        if (object->GetEntry() == AzzarFaire::CityPortalEntry)
            ApplyCityPortalPhase(object);
    }
};

void AddSC_azzar_faire_portal()
{
    new AzzarFaireConfig();
    new AzzarFaireCityPortal();
}
