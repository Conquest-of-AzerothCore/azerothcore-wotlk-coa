#include "AzzarFaireBulletRomperSession.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Player.h"
#include "WorldSession.h"
#include <string_view>

using namespace Acore::ChatCommands;

namespace
{
    Player* GmOf(ChatHandler* handler)
    {
        return handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
    }

    AzzarFaire::BulletRomper::Session* SessionFor(ChatHandler* handler)
    {
        Player* player = GmOf(handler);
        AzzarFaire::BulletRomper::Session* session =
            player ? AzzarFaire::BulletRomper::FindSession(player->GetMap()) : nullptr;
        if (!session)
            handler->SendErrorMessage("No Bullet Romper session in this instance.");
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
        if (!AzzarFaire::BulletRomper::StartGame(GmOf(handler)))
        {
            handler->SendErrorMessage("A mini-game start is already pending for you or your group.");
            return false;
        }
        handler->SendSysMessage("Bullet Romper session started; you and your group are on the way to the arena.");
        return true;
    }

    bool HandleSessionStop(ChatHandler* handler)
    {
        AzzarFaire::BulletRomper::Session* session = SessionFor(handler);
        if (!session)
            return false;
        session->Stop();
        handler->SendSysMessage("Bullet Romper session stopped; everyone goes back to the Faire.");
        return true;
    }

    bool HandleSessionInfo(ChatHandler* handler)
    {
        AzzarFaire::BulletRomper::Session* session = SessionFor(handler);
        if (!session)
            return false;
        handler->SendSysMessage(session->Describe(GmOf(handler)));
        return true;
    }

    bool HandleCountdownSkip(ChatHandler* handler)
    {
        AzzarFaire::BulletRomper::Session* session = SessionFor(handler);
        return session && Done(handler, session->SkipCountdown(), "Bullet Romper countdown skipped.",
            "The countdown can only be skipped in the lobby or during the countdown.");
    }

    bool HandleRoundTime(ChatHandler* handler, uint32 seconds)
    {
        AzzarFaire::BulletRomper::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetTimeLeft(seconds), "Bullet Romper time left set.",
            "The time can only be set while a round is played.");
    }

    bool HandleRoundHp(ChatHandler* handler, uint32 percent)
    {
        AzzarFaire::BulletRomper::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetBossPercent(percent), "Fel Reaver health set.",
            "The Fel Reaver's health can only be set while a round is played.");
    }

    bool HandleRoundKill(ChatHandler* handler)
    {
        AzzarFaire::BulletRomper::Session* session = SessionFor(handler);
        return session && Done(handler, session->KillBoss(GmOf(handler)), "The Fel Reaver was killed.",
            "The Fel Reaver can only be killed while a round is played.");
    }

    bool Spawn(ChatHandler* handler, AzzarFaire::BulletRomper::SpawnKind kind)
    {
        AzzarFaire::BulletRomper::Session* session = SessionFor(handler);
        return session && Done(handler, session->Spawn(kind, GmOf(handler)), "Bullet Romper spawn sent.",
            "Spawns can only be sent while a round is played.");
    }

    bool HandleSpawnPillar(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::BulletRomper::SpawnKind::Pillar);
    }

    bool HandleSpawnVortex(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::BulletRomper::SpawnKind::Vortex);
    }

    bool HandleSpawnFloor(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::BulletRomper::SpawnKind::Floor);
    }

    bool HandleSpawnRing(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::BulletRomper::SpawnKind::Ring);
    }

    bool HandleSpawnRain(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::BulletRomper::SpawnKind::Rain);
    }

    bool HandleSpawnSmash(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::BulletRomper::SpawnKind::Smash);
    }
}

namespace AzzarFaire::BulletRomper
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
            { "hp", HandleRoundHp, SEC_ADMINISTRATOR, Console::No },
            { "kill", HandleRoundKill, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const spawnTable =
        {
            { "pillar", HandleSpawnPillar, SEC_ADMINISTRATOR, Console::No },
            { "vortex", HandleSpawnVortex, SEC_ADMINISTRATOR, Console::No },
            { "floor", HandleSpawnFloor, SEC_ADMINISTRATOR, Console::No },
            { "ring", HandleSpawnRing, SEC_ADMINISTRATOR, Console::No },
            { "rain", HandleSpawnRain, SEC_ADMINISTRATOR, Console::No },
            { "smash", HandleSpawnSmash, SEC_ADMINISTRATOR, Console::No },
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
