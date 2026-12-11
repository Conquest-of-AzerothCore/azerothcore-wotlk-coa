#include "AzzarFairePortal.h"
#include "Config.h"
#include "GameObject.h"
#include "Log.h"
#include "ScriptMgr.h"
#include <atomic>

namespace
{
    std::atomic<bool> FaireEnabled = true;

    void ApplyCityPortalPhase(GameObject* portal)
    {
        GameObjectData const* spawn = portal->GetGameObjectData();
        uint32 const spawnPhaseMask = spawn && spawn->phaseMask ? spawn->phaseMask : PHASEMASK_NORMAL;
        bool const enabled = FaireEnabled.load(std::memory_order_relaxed);
        uint32 const phaseMask = AzzarFaire::CityPortalPhaseMask(enabled, spawnPhaseMask);
        if (portal->GetPhaseMask() == phaseMask)
            return;

        portal->SetPhaseMask(phaseMask, true);
        LOG_INFO("module", "Azzar Faire city portal {} {}.", portal->GetSpawnId(), enabled ? "shown" : "hidden");
    }
}

class AzzarFaireConfig final : public WorldScript
{
public:
    AzzarFaireConfig() : WorldScript("AzzarFaireConfig", { WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        FaireEnabled.store(sConfigMgr->GetOption<bool>("AzzarFaire.Enable", true), std::memory_order_relaxed);
    }
};

class AzzarFaireCityPortal final : public AllGameObjectScript
{
public:
    AzzarFaireCityPortal() : AllGameObjectScript("AzzarFaireCityPortal") { }

    void OnGameObjectAddWorld(GameObject* object) override
    {
        if (object->GetEntry() == AzzarFaire::CityPortalEntry)
            ApplyCityPortalPhase(object);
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
