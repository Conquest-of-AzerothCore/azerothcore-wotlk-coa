#include "AzzarFairePortal.h"
#include "AzzarFaireDuckHuntSession.h"
#include "AzzarFaireVerticalAscentSession.h"
#include "AzzarFaireWonkaWonkaSession.h"
#include "AzzarFaireRainbowRaceSession.h"
#include "AzzarFaireShadowEyeSession.h"
#include "AzzarFaireAbyssSession.h"
#include "AzzarFaireBulletRomperSession.h"
#include "Chat.h"
#include "CommandScript.h"
#include <string_view>

using namespace Acore::ChatCommands;

namespace
{
    std::string_view OverrideName(AzzarFaire::PortalOverride portalOverride)
    {
        switch (portalOverride)
        {
            case AzzarFaire::PortalOverride::Shown:
                return "show";
            case AzzarFaire::PortalOverride::Hidden:
                return "hide";
            default:
                return "none";
        }
    }

    bool HandlePortalShow(ChatHandler* handler)
    {
        AzzarFaire::SetPortalOverride(AzzarFaire::PortalOverride::Shown);
        handler->SendSysMessage("Azzar Faire city portals: shown (command override).");
        return true;
    }

    bool HandlePortalHide(ChatHandler* handler)
    {
        AzzarFaire::SetPortalOverride(AzzarFaire::PortalOverride::Hidden);
        handler->SendSysMessage("Azzar Faire city portals: hidden (command override).");
        return true;
    }

    bool HandlePortalInfo(ChatHandler* handler)
    {
        AzzarFaire::PortalOverride const portalOverride = AzzarFaire::GetPortalOverride();
        bool const configured = AzzarFaire::GetConfiguredPortalEnabled();
        handler->PSendSysMessage("Azzar Faire city portals are {}. AzzarFaire.Enable = {}. Command override: {}.",
            AzzarFaire::EffectivePortalEnabled(configured, portalOverride) ? "shown" : "hidden", configured ? 1 : 0,
            OverrideName(portalOverride));
        return true;
    }
}

class AzzarFaireCommands final : public CommandScript
{
public:
    AzzarFaireCommands() : CommandScript("AzzarFaireCommands") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable portalTable =
        {
            { "show", HandlePortalShow, SEC_GAMEMASTER, Console::Yes },
            { "hide", HandlePortalHide, SEC_GAMEMASTER, Console::Yes },
            { "info", HandlePortalInfo, SEC_GAMEMASTER, Console::Yes },
        };
        static ChatCommandTable azzarTable =
        {
            { "portal", portalTable },
            { "duckhunt", AzzarFaire::DuckHunt::CommandTable() },
            { "verticalascent", AzzarFaire::VerticalAscent::CommandTable() },
            { "wonkawonka", AzzarFaire::WonkaWonka::CommandTable() },
            { "rainbowrace", AzzarFaire::RainbowRace::CommandTable() },
            { "shadoweye", AzzarFaire::ShadowEye::CommandTable() },
            { "abyss", AzzarFaire::Abyss::CommandTable() },
            { "bulletromper", AzzarFaire::BulletRomper::CommandTable() },
        };
        static ChatCommandTable commandTable =
        {
            { "azzar", azzarTable },
        };
        return commandTable;
    }
};

void AddSC_azzar_faire_commands()
{
    new AzzarFaireCommands();
}
