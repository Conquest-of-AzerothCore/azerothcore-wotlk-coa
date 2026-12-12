#include "AzzarFaireWonkaWonkaSession.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Player.h"
#include "WorldSession.h"

using namespace Acore::ChatCommands;

namespace
{
    AzzarFaire::WonkaWonka::Session* SessionFor(ChatHandler* handler)
    {
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        AzzarFaire::WonkaWonka::Session* session =
            player ? AzzarFaire::WonkaWonka::FindSession(player->GetMap()) : nullptr;
        if (!session)
            handler->SendErrorMessage("No Wonka Wonka! session in this instance.");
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
        if (!AzzarFaire::WonkaWonka::StartGame(player))
        {
            handler->SendErrorMessage("A Wonka Wonka! start is already pending for you or your group.");
            return false;
        }
        handler->SendSysMessage("Wonka Wonka! session started; you and your group are on the way to the tent.");
        return true;
    }

    bool HandleSessionStop(ChatHandler* handler)
    {
        AzzarFaire::WonkaWonka::Session* session = SessionFor(handler);
        if (!session)
            return false;
        session->Stop();
        handler->SendSysMessage("Wonka Wonka! session stopped; everyone goes back to the Faire.");
        return true;
    }

    bool HandleSessionInfo(ChatHandler* handler)
    {
        AzzarFaire::WonkaWonka::Session* session = SessionFor(handler);
        if (!session)
            return false;
        handler->SendSysMessage(session->Describe());
        return true;
    }

    bool HandleRoundTime(ChatHandler* handler, uint32 seconds)
    {
        AzzarFaire::WonkaWonka::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetTimeLeft(seconds), "Wonka Wonka! time left set.",
            "The time can only be set while a round is played.");
    }

    bool HandleCountdownSkip(ChatHandler* handler)
    {
        AzzarFaire::WonkaWonka::Session* session = SessionFor(handler);
        return session && Done(handler, session->SkipCountdown(), "Wonka Wonka! countdown skipped.",
            "The countdown can only be skipped at the ready check or during the countdown.");
    }

    bool HandleRoundEnd(ChatHandler* handler)
    {
        AzzarFaire::WonkaWonka::Session* session = SessionFor(handler);
        return session && Done(handler, session->ForceEnd(), "Wonka Wonka! round ended.",
            "A round can only be ended while it is played.");
    }

    bool Spawn(ChatHandler* handler, AzzarFaire::WonkaWonka::SpawnKind kind)
    {
        AzzarFaire::WonkaWonka::Session* session = SessionFor(handler);
        return session && Done(handler, session->Spawn(kind, handler->GetSession()->GetPlayer()),
            "Wonka Wonka! spawn sent.",
            "Spawns can only be sent while a round is played.");
    }

    bool HandleSpawnStorm(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::WonkaWonka::SpawnKind::Storm);
    }

    bool HandleSpawnHydras(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::WonkaWonka::SpawnKind::Hydras);
    }

    bool HandleSpawnBomb(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::WonkaWonka::SpawnKind::Bomb);
    }

    bool HandleSpawnGrenade(ChatHandler* handler)
    {
        AzzarFaire::WonkaWonka::Session* session = SessionFor(handler);
        return session && Done(handler, session->GiveGrenades(handler->GetSession()->GetPlayer()),
            "3 hand grenades (button 4).", "Only a member of this game can get hand grenades.");
    }
}

namespace AzzarFaire::WonkaWonka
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
        static ChatCommandTable const roundTable =
        {
            { "countdown", countdownTable },
            { "time", HandleRoundTime, SEC_ADMINISTRATOR, Console::No },
            { "end", HandleRoundEnd, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const spawnTable =
        {
            { "storm", HandleSpawnStorm, SEC_ADMINISTRATOR, Console::No },
            { "hydras", HandleSpawnHydras, SEC_ADMINISTRATOR, Console::No },
            { "bomb", HandleSpawnBomb, SEC_ADMINISTRATOR, Console::No },
            { "grenade", HandleSpawnGrenade, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const table =
        {
            { "session", sessionTable },
            { "round", roundTable },
            { "spawn", spawnTable },
        };
        return table;
    }
}
