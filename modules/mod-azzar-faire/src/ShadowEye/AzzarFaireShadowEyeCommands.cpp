#include "AzzarFaireShadowEyeSession.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Player.h"
#include "WorldSession.h"

using namespace Acore::ChatCommands;

namespace
{
    AzzarFaire::ShadowEye::Session* SessionFor(ChatHandler* handler)
    {
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        AzzarFaire::ShadowEye::Session* session =
            player ? AzzarFaire::ShadowEye::FindSession(player->GetMap()) : nullptr;
        if (!session)
            handler->SendErrorMessage("No Shadow Eye session in this instance.");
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
        if (!AzzarFaire::ShadowEye::StartGame(player))
        {
            handler->SendErrorMessage("A mini-game start is already pending for you or your group.");
            return false;
        }
        handler->SendSysMessage("Shadow Eye session started; you and your group are on the way to the arena.");
        return true;
    }

    bool HandleSessionStop(ChatHandler* handler)
    {
        AzzarFaire::ShadowEye::Session* session = SessionFor(handler);
        if (!session)
            return false;
        session->Stop();
        handler->SendSysMessage("Shadow Eye session stopped; everyone goes back.");
        return true;
    }

    bool HandleSessionInfo(ChatHandler* handler)
    {
        AzzarFaire::ShadowEye::Session* session = SessionFor(handler);
        if (!session)
            return false;
        handler->SendSysMessage(session->Describe());
        return true;
    }

    bool HandleRoundSet(ChatHandler* handler, uint32 round)
    {
        AzzarFaire::ShadowEye::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetRound(round), "This lobby now leads into that round.",
            "The round can only be set in the lobby, to 1 through 7.");
    }

    bool HandleCountdownSkip(ChatHandler* handler)
    {
        AzzarFaire::ShadowEye::Session* session = SessionFor(handler);
        return session && Done(handler, session->SkipCountdown(), "Shadow Eye countdown advanced.",
            "The countdown can only be started from the lobby or skipped while it runs.");
    }

    bool HandleRoundTime(ChatHandler* handler, uint32 seconds)
    {
        AzzarFaire::ShadowEye::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetTimeLeft(seconds), "Shadow Eye time left set.",
            "The time can only be set while a round is played.");
    }

    bool HandleRoundEndWin(ChatHandler* handler)
    {
        AzzarFaire::ShadowEye::Session* session = SessionFor(handler);
        return session && Done(handler, session->ForceEnd(true), "Shadow Eye round ended as survived.",
            "A round can only be ended while it is played.");
    }

    bool HandleRoundEndLose(ChatHandler* handler)
    {
        AzzarFaire::ShadowEye::Session* session = SessionFor(handler);
        return session && Done(handler, session->ForceEnd(false), "Shadow Eye round ended as lost.",
            "A round can only be ended while it is played.");
    }

    bool Spawn(ChatHandler* handler, AzzarFaire::ShadowEye::SpawnKind kind)
    {
        AzzarFaire::ShadowEye::Session* session = SessionFor(handler);
        return session && Done(handler, session->Spawn(kind), "Shadow Eye spawn sent.",
            "Spawns can only be sent while a round is played.");
    }

    bool HandleSpawnCrystal(ChatHandler* handler, Optional<std::string> size)
    {
        if (size && *size != "big")
        {
            handler->SendErrorMessage("Syntax: .azzar shadoweye spawn crystal [big]");
            return false;
        }
        return Spawn(handler,
            size ? AzzarFaire::ShadowEye::SpawnKind::BigCrystal : AzzarFaire::ShadowEye::SpawnKind::Crystal);
    }

    bool HandleSpawnMark(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::ShadowEye::SpawnKind::Mark);
    }

    bool HandleSpawnTentacle(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::ShadowEye::SpawnKind::Tentacle);
    }

    bool HandleSpawnWave(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::ShadowEye::SpawnKind::VoidWave);
    }
}

namespace AzzarFaire::ShadowEye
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
            { "crystal", HandleSpawnCrystal, SEC_ADMINISTRATOR, Console::No },
            { "mark", HandleSpawnMark, SEC_ADMINISTRATOR, Console::No },
            { "tentacle", HandleSpawnTentacle, SEC_ADMINISTRATOR, Console::No },
            { "wave", HandleSpawnWave, SEC_ADMINISTRATOR, Console::No },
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
