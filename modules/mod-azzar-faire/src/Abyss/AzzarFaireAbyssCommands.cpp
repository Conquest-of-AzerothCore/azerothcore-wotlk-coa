#include "AzzarFaireAbyssSession.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Creature.h"
#include "Player.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <cmath>

using namespace Acore::ChatCommands;

namespace
{
    AzzarFaire::Abyss::Session* SessionFor(ChatHandler* handler)
    {
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        AzzarFaire::Abyss::Session* session = player ? AzzarFaire::Abyss::FindSession(player->GetMap()) : nullptr;
        if (!session)
            handler->SendErrorMessage("No A.B.Y.S.S. session in this instance.");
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
        if (!AzzarFaire::Abyss::StartGame(handler->GetSession()->GetPlayer()))
        {
            handler->SendErrorMessage("An A.B.Y.S.S. start is already pending for you, or you are already in a match.");
            return false;
        }
        handler->SendSysMessage("A.B.Y.S.S. session started; you and your group are on the way to the temple.");
        return true;
    }

    bool HandleSessionStop(ChatHandler* handler)
    {
        AzzarFaire::Abyss::Session* session = SessionFor(handler);
        if (!session)
            return false;
        session->Stop();
        handler->SendSysMessage("A.B.Y.S.S. session stopped without rewards; everyone goes back to the Faire.");
        return true;
    }

    bool HandleSessionInfo(ChatHandler* handler)
    {
        AzzarFaire::Abyss::Session* session = SessionFor(handler);
        if (!session)
            return false;
        handler->SendSysMessage(session->Describe());
        return true;
    }

    bool HandleRoundSkip(ChatHandler* handler)
    {
        AzzarFaire::Abyss::Session* session = SessionFor(handler);
        return session && Done(handler, session->SkipLobby(), "A.B.Y.S.S. countdown starts now.",
            "The lobby wait can only be skipped while waiting on the temple.");
    }

    bool HandleRoundTime(ChatHandler* handler, uint32 seconds)
    {
        AzzarFaire::Abyss::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetTimeLeft(seconds), "A.B.Y.S.S. time left set.",
            "The time can only be set while a match is played.");
    }

    bool HandleRoundNext(ChatHandler* handler)
    {
        AzzarFaire::Abyss::Session* session = SessionFor(handler);
        return session && Done(handler, session->RunPhaseNow(AzzarFaire::Abyss::PhaseKind::Next),
            "The next A.B.Y.S.S. cycle starts now.", "A new cycle can only start while a match is played.");
    }

    bool HandleRoundLives(ChatHandler* handler, uint32 lives, Optional<std::string> name)
    {
        AzzarFaire::Abyss::Session* session = SessionFor(handler);
        std::string const target = name.value_or(handler->GetSession()->GetPlayer()->GetName());
        return session && Done(handler, session->SetLives(target, lives), "A.B.Y.S.S. lives set.",
            "That player is not a member of this match.");
    }

    bool HandleRoundField(ChatHandler* handler, uint32 style, uint32 pattern)
    {
        if (style > AzzarFaire::Abyss::Styles.size() || pattern > AzzarFaire::Abyss::PatternCount)
        {
            handler->SendErrorMessage("Style and pattern go from 0 (random) to 4.");
            return false;
        }
        AzzarFaire::Abyss::SetField(style, pattern);
        handler->SendSysMessage("The next A.B.Y.S.S. matches use that style and pattern (0 = random).");
        return true;
    }

    bool Spawn(ChatHandler* handler, AzzarFaire::Abyss::PhaseKind kind)
    {
        AzzarFaire::Abyss::Session* session = SessionFor(handler);
        return session && Done(handler, session->RunPhaseNow(kind), "A.B.Y.S.S. phase started.",
            "Phases can only be started while a match is played.");
    }

    bool HandleSpawnMeteor(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::Abyss::PhaseKind::Meteor);
    }

    bool HandleSpawnStarfall(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::Abyss::PhaseKind::Starfall);
    }

    bool HandleSpawnOrbs(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::Abyss::PhaseKind::Orbs);
    }

    bool HandleSpawnPursuit(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::Abyss::PhaseKind::Pursuit);
    }

    bool HandleSpawnPortals(ChatHandler* handler)
    {
        return Spawn(handler, AzzarFaire::Abyss::PhaseKind::Portals);
    }

    bool HandleSpawnFx(ChatHandler* handler, SpellInfo const* spell)
    {
        Player* player = handler->GetSession()->GetPlayer();
        float const angle = player->GetOrientation();
        Position const at(player->GetPositionX() + AzzarFaire::Abyss::FxDistance * std::cos(angle),
            player->GetPositionY() + AzzarFaire::Abyss::FxDistance * std::sin(angle),
            player->GetPositionZ() + AzzarFaire::Abyss::FxLift, angle);
        Creature* marker = player->SummonCreature(AzzarFaire::Abyss::MarkEntry, at, TEMPSUMMON_TIMED_DESPAWN,
            AzzarFaire::Abyss::FxLifeMs);
        if (!marker)
        {
            handler->SendErrorMessage("Could not spawn the marker.");
            return false;
        }
        marker->AddAura(spell->Id, marker);
        marker->CastSpell(marker, spell->Id, true);
        handler->PSendSysMessage("Spell {} on a marker in front of you for {} s.", spell->Id,
            AzzarFaire::Abyss::FxLifeMs / 1000);
        return true;
    }
}

namespace AzzarFaire::Abyss
{
    ChatCommandTable const& CommandTable()
    {
        static ChatCommandTable const sessionTable =
        {
            { "start", HandleSessionStart, SEC_ADMINISTRATOR, Console::No },
            { "stop", HandleSessionStop, SEC_ADMINISTRATOR, Console::No },
            { "info", HandleSessionInfo, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const roundTable =
        {
            { "skip", HandleRoundSkip, SEC_ADMINISTRATOR, Console::No },
            { "time", HandleRoundTime, SEC_ADMINISTRATOR, Console::No },
            { "next", HandleRoundNext, SEC_ADMINISTRATOR, Console::No },
            { "lives", HandleRoundLives, SEC_ADMINISTRATOR, Console::No },
            { "field", HandleRoundField, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const spawnTable =
        {
            { "meteor", HandleSpawnMeteor, SEC_ADMINISTRATOR, Console::No },
            { "starfall", HandleSpawnStarfall, SEC_ADMINISTRATOR, Console::No },
            { "orbs", HandleSpawnOrbs, SEC_ADMINISTRATOR, Console::No },
            { "pursuit", HandleSpawnPursuit, SEC_ADMINISTRATOR, Console::No },
            { "portals", HandleSpawnPortals, SEC_ADMINISTRATOR, Console::No },
            { "fx", HandleSpawnFx, SEC_ADMINISTRATOR, Console::No },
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
