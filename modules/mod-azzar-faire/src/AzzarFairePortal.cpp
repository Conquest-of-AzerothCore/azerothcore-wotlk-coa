#include "AzzarFairePortal.h"
#include "Config.h"
#include "GameObject.h"
#include "ScriptMgr.h"

namespace
{
    bool FaireEnabled = true;
}

class AzzarFaireConfig final : public WorldScript
{
public:
    AzzarFaireConfig() : WorldScript("AzzarFaireConfig", { WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

    void OnAfterConfigLoad(bool /*reload*/) override
    {
        FaireEnabled = sConfigMgr->GetOption<bool>("AzzarFaire.Enable", true);
    }
};

class AzzarFaireCityPortal final : public AllGameObjectScript
{
public:
    AzzarFaireCityPortal() : AllGameObjectScript("AzzarFaireCityPortal") { }

    void OnGameObjectAddWorld(GameObject* object) override
    {
        if (AzzarFaire::IsCityPortalHidden(FaireEnabled, object->GetEntry()))
            object->SetPhaseMask(AzzarFaire::HiddenPhaseMask, true);
    }
};

void AddSC_azzar_faire_portal()
{
    new AzzarFaireConfig();
    new AzzarFaireCityPortal();
}
