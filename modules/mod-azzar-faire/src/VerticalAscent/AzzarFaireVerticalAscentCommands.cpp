#include "AzzarFaireVerticalAscentSession.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "Player.h"
#include "WorldSession.h"
#include <string>

using namespace Acore::ChatCommands;

namespace
{
    AzzarFaire::VerticalAscent::Session* SessionFor(ChatHandler* handler)
    {
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        AzzarFaire::VerticalAscent::Session* session =
            player ? AzzarFaire::VerticalAscent::FindSession(player->GetMap()) : nullptr;
        if (!session)
            handler->SendErrorMessage("No Vertical Ascent session in this instance.");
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
        if (!AzzarFaire::VerticalAscent::StartGame(player))
        {
            handler->SendErrorMessage("A Vertical Ascent start is already pending for you or your group.");
            return false;
        }
        handler->SendSysMessage("Vertical Ascent session started; you and your group are on the way to the lobby.");
        return true;
    }

    bool HandleSessionStop(ChatHandler* handler)
    {
        AzzarFaire::VerticalAscent::Session* session = SessionFor(handler);
        if (!session)
            return false;
        session->Stop();
        handler->SendSysMessage("Vertical Ascent session stopped; everyone goes back to the Faire.");
        return true;
    }

    bool HandleSessionInfo(ChatHandler* handler)
    {
        AzzarFaire::VerticalAscent::Session* session = SessionFor(handler);
        if (!session)
            return false;
        handler->SendSysMessage(session->Describe());
        return true;
    }

    bool HandleRoundPick(ChatHandler* handler, std::string course)
    {
        AzzarFaire::VerticalAscent::Session* session = SessionFor(handler);
        if (!session)
            return false;

        std::optional<std::size_t> const index = AzzarFaire::VerticalAscent::CourseIndex(course);
        if (!index)
        {
            handler->SendErrorMessage("No course called '{}'. Courses: kultiran, mechagnome, titan, volcanic, emerald, "
                "naga, darkiron, zandalari, legion.", course);
            return false;
        }
        session->PickCourse(*index);
        handler->PSendSysMessage("Next Vertical Ascent pick: {}.", AzzarFaire::VerticalAscent::Courses[*index].name);
        return true;
    }

    bool HandleRoundStart(ChatHandler* handler)
    {
        AzzarFaire::VerticalAscent::Session* session = SessionFor(handler);
        return session && Done(handler, session->StartRound(), "Vertical Ascent course selection started.",
            "A round can only be started from the lobby.");
    }

    bool HandleRoundTime(ChatHandler* handler, uint32 seconds)
    {
        AzzarFaire::VerticalAscent::Session* session = SessionFor(handler);
        return session && Done(handler, session->SetTimeLeft(seconds), "Vertical Ascent time left set.",
            "The time can only be set while a round is running.");
    }

    bool HandleRoundEnd(ChatHandler* handler)
    {
        AzzarFaire::VerticalAscent::Session* session = SessionFor(handler);
        return session && Done(handler, session->EndRound(), "Vertical Ascent round ended.",
            "A round can only be ended while it is running.");
    }

    bool HandleTest(ChatHandler* handler)
    {
        AzzarFaire::VerticalAscent::Session* session = SessionFor(handler);
        if (!session)
            return false;

        bool const on = session->ToggleTestMode(handler->GetSession()->GetPlayer()->GetGUID());
        handler->SendSysMessage(on ?
            "Vertical Ascent test mode ON: checkpoints and the goal count without the suit, no falls." :
            "Vertical Ascent test mode OFF: normal play.");
        return true;
    }

    bool HandleSpawnThemes(ChatHandler* handler)
    {
        AzzarFaire::VerticalAscent::Session* session = SessionFor(handler);
        if (!session)
            return false;

        std::optional<uint32> const pieces = session->ToggleThemePreview();
        if (!pieces)
        {
            handler->SendErrorMessage("The theme preview only works in the lobby before anyone readies.");
            return false;
        }
        if (*pieces)
            handler->PSendSysMessage("Vertical Ascent theme preview ON: all 9 portals' themes are showing ({} pieces).",
                *pieces);
        else
            handler->SendSysMessage("Vertical Ascent theme preview OFF.");
        return true;
    }
}

namespace AzzarFaire::VerticalAscent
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
            { "pick", HandleRoundPick, SEC_ADMINISTRATOR, Console::No },
            { "start", HandleRoundStart, SEC_ADMINISTRATOR, Console::No },
            { "time", HandleRoundTime, SEC_ADMINISTRATOR, Console::No },
            { "end", HandleRoundEnd, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const spawnTable =
        {
            { "themes", HandleSpawnThemes, SEC_ADMINISTRATOR, Console::No },
        };
        static ChatCommandTable const table =
        {
            { "session", sessionTable },
            { "round", roundTable },
            { "test", HandleTest, SEC_ADMINISTRATOR, Console::No },
            { "spawn", spawnTable },
        };
        return table;
    }
}
