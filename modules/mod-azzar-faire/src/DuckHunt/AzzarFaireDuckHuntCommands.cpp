#include "AzzarFaireDuckHuntSession.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Player.h"
#include "WorldSession.h"

using namespace Acore::ChatCommands;

namespace
{
    AzzarFaire::DuckHunt::Session* SessionFor(ChatHandler* handler)
    {
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        AzzarFaire::DuckHunt::Session* session = player ? AzzarFaire::DuckHunt::FindSession(player->GetMap()) : nullptr;
        if (!session)
            handler->SendErrorMessage("No Duck Hunt session in this instance.");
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
        if (AzzarFaire::DuckHunt::HasPendingStart(player->GetGUID()) || !AzzarFaire::DuckHunt::RegisterStart(player))
        {
            handler->SendErrorMessage("A Duck Hunt start is already pending for you or your group.");
            return false;
        }
        handler->SendSysMessage("Duck Hunt session started; you and your group are on the way to the arena.");
        return true;
    }

    bool HandleSessionStop(ChatHandler* handler)
    {
        AzzarFaire::DuckHunt::Session* session = SessionFor(handler);
        if (!session)
            return false;
        session->Stop();
        handler->SendSysMessage("Duck Hunt session stopped; everyone goes back to the Faire.");
        return true;
    }

    bool HandleSessionInfo(ChatHandler* handler)
    {
        AzzarFaire::DuckHunt::Session* session = SessionFor(handler);
        if (!session)
            return false;
        handler->SendSysMessage(session->Describe());
        return true;
    }

    bool HandleRoundSet(ChatHandler* handler, uint32 round)
    {
        AzzarFaire::DuckHunt::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetRound(round), "The next Duck Hunt countdown starts that round.",
            "The round can only be set in the lobby, to 1 or more.");
    }

    bool HandleCountdownSkip(ChatHandler* handler)
    {
        AzzarFaire::DuckHunt::Session* session = SessionFor(handler);
        return session && Done(handler, session->SkipCountdown(), "Duck Hunt countdown skipped.",
            "The countdown can only be skipped in the lobby or during the countdown.");
    }

    bool HandleRoundTime(ChatHandler* handler, uint32 seconds)
    {
        AzzarFaire::DuckHunt::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetTimeLeft(seconds), "Duck Hunt time left set.",
            "The time can only be set while a round is played.");
    }

    bool HandleRoundEndWin(ChatHandler* handler)
    {
        AzzarFaire::DuckHunt::Session* session = SessionFor(handler);
        return session && Done(handler, session->ForceEnd(true), "Duck Hunt round ended as a victory.",
            "A round can only be ended while it is played.");
    }

    bool HandleRoundEndLose(ChatHandler* handler)
    {
        AzzarFaire::DuckHunt::Session* session = SessionFor(handler);
        return session && Done(handler, session->ForceEnd(false), "Duck Hunt round ended as a defeat.",
            "A round can only be ended while it is played.");
    }

    bool Spawn(ChatHandler* handler, AzzarFaire::DuckHunt::SpawnKind kind)
    {
        AzzarFaire::DuckHunt::Session* session = SessionFor(handler);
        return session && Done(handler, session->Spawn(kind), "Duck Hunt spawn sent.",
            "Spawns can only be sent while a round is played.");
    }

    bool HandleSpawnGolden(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::DuckHunt::SpawnKind::Golden);
    }

    bool HandleSpawnFrogs(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::DuckHunt::SpawnKind::Frogs);
    }

    bool HandleSpawnBear(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::DuckHunt::SpawnKind::Bear);
    }

    bool HandleSpawnBomb(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::DuckHunt::SpawnKind::Bomb);
    }
}

namespace AzzarFaire::DuckHunt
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
        static ChatCommandTable const endTable =
        {
            { "win", HandleRoundEndWin, SEC_ADMINISTRATOR, Console::No },
            { "lose", HandleRoundEndLose, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const roundTable =
        {
            { "set", HandleRoundSet, SEC_ADMINISTRATOR, Console::No },
            { "countdown", countdownTable },
            { "time", HandleRoundTime, SEC_ADMINISTRATOR, Console::No },
            { "end", endTable },
        };
        static ChatCommandTable const spawnTable =
        {
            { "golden", HandleSpawnGolden, SEC_ADMINISTRATOR, Console::No },
            { "frogs", HandleSpawnFrogs, SEC_ADMINISTRATOR, Console::No },
            { "bear", HandleSpawnBear, SEC_ADMINISTRATOR, Console::No },
            { "bomb", HandleSpawnBomb, SEC_ADMINISTRATOR, Console::No },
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
