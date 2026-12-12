#include "AzzarFaireRainbowRaceSession.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Player.h"
#include "WorldSession.h"
#include <algorithm>
#include <cctype>
#include <string>

using namespace Acore::ChatCommands;

namespace
{
    namespace RR = AzzarFaire::RainbowRace;

    RR::Session* SessionFor(ChatHandler* handler)
    {
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        RR::Session* session = player ? RR::FindSession(player->GetMap()) : nullptr;
        if (!session)
            handler->SendErrorMessage("No Rainbow Race session in this instance.");
        return session;
    }

    bool Done(ChatHandler* handler, bool applied, std::string_view text, std::string_view refused)
    {
        if (!applied)
        {
            handler->SendErrorMessage(refused, false);
            return false;
        }
        handler->SendSysMessage(text);
        return true;
    }

    bool HandleSessionStart(ChatHandler* handler)
    {
        Player* player = handler->GetSession()->GetPlayer();
        if (!RR::StartGame(player))
        {
            handler->SendErrorMessage("You or your group are already in a race or on the way to one.");
            return false;
        }
        handler->SendSysMessage("Rainbow Race started; you and your group are on the way to the grid.");
        return true;
    }

    bool HandleSessionStop(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        if (!session)
            return false;
        session->Stop();
        handler->SendSysMessage("Rainbow Race stopped; everyone goes back to the Faire.");
        return true;
    }

    bool HandleSessionInfo(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        if (!session)
            return false;
        handler->SendSysMessage(session->Describe());
        return true;
    }

    bool HandleRoundReady(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->ReadyAll(), "Every racer is ready.",
            "Racers can only be readied in the lobby.");
    }

    bool HandleCountdownSkip(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->SkipCountdown(), "Rainbow Race countdown skipped.",
            "The countdown can only be skipped once everyone is ready.");
    }

    bool HandleRoundEnd(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->ForceEnd(), "Rainbow Race ended.",
            "A race can only be ended while it runs.");
    }

    bool HandlePodiumSkip(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->SkipPodium(), "Podium skipped; the exit portal is up.",
            "The podium can only be skipped while it is shown.");
    }

    Player* Racer(ChatHandler* handler)
    {
        return handler->GetSession()->GetPlayer();
    }

    bool HandleRacerItem(ChatHandler* handler, std::string name)
    {
        std::ranges::transform(name, name.begin(), [](unsigned char letter) { return char(std::tolower(letter)); });
        std::optional<RR::ItemKind> const kind = RR::ItemFromKey(name);
        if (!kind)
        {
            handler->SendErrorMessage(
                "Items: oil, acc1, acc2, acc3, bomb, static, shrink, bullet, first, target, mortar.");
            return false;
        }
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->GiveItem(Racer(handler), *kind),
            "You hold " + std::string(RR::Info(*kind).name) + ".", "You are not racing here, or both slots are full.");
    }

    bool HandleRacerCoins(ChatHandler* handler, uint32 coins)
    {
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetCoins(Racer(handler), coins), "Coins set.",
            "You are not racing here.");
    }

    bool HandleRacerUse(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->UseItem(Racer(handler)), "Item used.",
            "No item could be used now.");
    }

    bool HandleRacerHorn(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->Horn(Racer(handler)), "Honk.", "The horn is not ready.");
    }

    bool HandleRacerReturn(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->Return(Racer(handler)), "Back to the track.",
            "You can only return while you race.");
    }

    bool HandleRacerFinish(ChatHandler* handler)
    {
        RR::Session* session = SessionFor(handler);
        return session && Done(handler, session->Finish(Racer(handler)), "You crossed the finish line.",
            "You can only finish while you race.");
    }

    bool HandleRacerTeleport(ChatHandler* handler, int32 point)
    {
        Player* player = Racer(handler);
        int32 const wrapped = RR::Wrap(point);
        RR::Point const at = RR::TrackPoint(wrapped);
        float const heading = RR::Heading(wrapped);
        if (player->GetMapId() == RR::MapId)
            player->NearTeleportTo(at.x, at.y, at.z + 1.0f, heading);
        else
            player->TeleportTo(RR::MapId, at.x, at.y, at.z + 1.0f, heading);
        handler->PSendSysMessage("Track point {} of {}.", wrapped, RR::TrackSize);
        return true;
    }
}

namespace AzzarFaire::RainbowRace
{
    ChatCommandTable const& CommandTable()
    {
        static ChatCommandTable const sessionTable =
        {
            { "start", HandleSessionStart, SEC_ADMINISTRATOR, Console::No },
            { "stop", HandleSessionStop, SEC_ADMINISTRATOR, Console::No },
            { "info", HandleSessionInfo, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const countdownTable =
        {
            { "skip", HandleCountdownSkip, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const podiumTable =
        {
            { "skip", HandlePodiumSkip, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const roundTable =
        {
            { "ready", HandleRoundReady, SEC_ADMINISTRATOR, Console::No },
            { "countdown", countdownTable },
            { "end", HandleRoundEnd, SEC_ADMINISTRATOR, Console::No },
            { "podium", podiumTable },
        };
        static ChatCommandTable const racerTable =
        {
            { "item", HandleRacerItem, SEC_ADMINISTRATOR, Console::No },
            { "coins", HandleRacerCoins, SEC_ADMINISTRATOR, Console::No },
            { "use", HandleRacerUse, SEC_ADMINISTRATOR, Console::No },
            { "horn", HandleRacerHorn, SEC_ADMINISTRATOR, Console::No },
            { "return", HandleRacerReturn, SEC_ADMINISTRATOR, Console::No },
            { "finish", HandleRacerFinish, SEC_ADMINISTRATOR, Console::No },
            { "tp", HandleRacerTeleport, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const table =
        {
            { "session", sessionTable },
            { "round", roundTable },
            { "racer", racerTable },
        };
        return table;
    }
}
