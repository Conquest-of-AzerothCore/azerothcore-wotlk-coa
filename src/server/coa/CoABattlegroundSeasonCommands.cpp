#include "BattlegroundMgr.h"
#include "BattlegroundSeasonData.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "CommandScript.h"
#include "DatabaseEnv.h"
#include "GameEventMgr.h"
#include <string>
#include <vector>

using namespace Acore::ChatCommands;

namespace
{
    std::string TypeName(BattlegroundTypeId typeId)
    {
        Battleground* bg = sBattlegroundMgr->GetBattlegroundTemplate(typeId);
        return bg ? std::string(bg->GetName()) : std::to_string(uint32(typeId));
    }

    std::vector<BattlegroundSeason::Season> Matching(std::string const& which)
    {
        std::vector<BattlegroundSeason::Season> seasons;
        for (BattlegroundSeason::Season const& season : BattlegroundSeason::All())
            if (which == "all" || (which == "ab" && season.ReplacesTypeId == BATTLEGROUND_AB)
                || (which == "wsg" && season.ReplacesTypeId == BATTLEGROUND_WS)
                || which == std::to_string(uint32(season.TypeId)))
                seasons.push_back(season);

        return seasons;
    }

    class CoABattlegroundSeasonCommands final : public CommandScript
    {
    public:
        CoABattlegroundSeasonCommands() : CommandScript("CoABattlegroundSeasonCommands") { }

        ChatCommandTable GetCommands() const override
        {
            static ChatCommandTable randomTable =
            {
                { "on", HandleRandomOn, SEC_ADMINISTRATOR, Console::Yes },
                { "off", HandleRandomOff, SEC_ADMINISTRATOR, Console::Yes },
            };
            static ChatCommandTable seasonTable =
            {
                { "on", HandleOn, SEC_ADMINISTRATOR, Console::Yes },
                { "off", HandleOff, SEC_ADMINISTRATOR, Console::Yes },
                { "list", HandleList, SEC_ADMINISTRATOR, Console::Yes },
                { "random", randomTable },
            };
            static ChatCommandTable commandTable =
            {
                { "bgseason", seasonTable },
            };
            return commandTable;
        }

        static bool HandleOn(ChatHandler* handler, std::string which)
        {
            return Switch(handler, which, true);
        }

        static bool HandleOff(ChatHandler* handler, std::string which)
        {
            return Switch(handler, which, false);
        }

        static bool HandleRandomOn(ChatHandler* handler, std::string which)
        {
            return SwitchRandom(handler, which, true);
        }

        static bool HandleRandomOff(ChatHandler* handler, std::string which)
        {
            return SwitchRandom(handler, which, false);
        }

        static bool HandleList(ChatHandler* handler)
        {
            std::vector<BattlegroundSeason::Season> const seasons = BattlegroundSeason::All();
            if (seasons.empty())
            {
                handler->SendSysMessage("No battleground seasons are loaded.");
                return true;
            }

            for (BattlegroundSeason::Season const& season : seasons)
                handler->PSendSysMessage("{} ({}) -> {} ({}): {}, game event {} {}, Random all year: {}.",
                    TypeName(season.ReplacesTypeId), uint32(season.ReplacesTypeId), TypeName(season.TypeId),
                    uint32(season.TypeId), season.Enabled ? "on" : "off", season.GameEventId,
                    sGameEventMgr->IsActiveEvent(season.GameEventId) ? "running" : "not running",
                    season.InRandom ? "on" : "off");

            return true;
        }

    private:
        static bool Switch(ChatHandler* handler, std::string const& which, bool enabled)
        {
            std::vector<BattlegroundSeason::Season> const seasons = Matching(which);
            if (seasons.empty())
            {
                handler->SendErrorMessage("Unknown battleground season '{}'. Use ab, wsg, all or a season type id.",
                    which);
                return false;
            }

            for (BattlegroundSeason::Season const& season : seasons)
            {
                BattlegroundSeason::SetEnabled(season.TypeId, enabled);
                WorldDatabase.DirectExecute("UPDATE `coa_battleground_season` SET `Enabled` = {} WHERE `TypeId` = {}",
                    enabled ? 1 : 0, uint32(season.TypeId));
                handler->PSendSysMessage("{} queues start {} from the next game while game event {} runs.",
                    TypeName(season.ReplacesTypeId), enabled ? TypeName(season.TypeId) : "the normal map",
                    season.GameEventId);
            }

            return true;
        }

        static bool SwitchRandom(ChatHandler* handler, std::string const& which, bool inRandom)
        {
            std::vector<BattlegroundSeason::Season> const seasons = Matching(which);
            if (seasons.empty())
            {
                handler->SendErrorMessage("Unknown battleground season '{}'. Use ab, wsg, all or a season type id.",
                    which);
                return false;
            }

            for (BattlegroundSeason::Season const& season : seasons)
            {
                BattlegroundSeason::SetInRandom(season.TypeId, inRandom);
                WorldDatabase.DirectExecute("UPDATE `coa_battleground_season` SET `InRandom` = {} WHERE `TypeId` = {}",
                    inRandom ? 1 : 0, uint32(season.TypeId));
                if (inRandom)
                    handler->PSendSysMessage("Random Battleground also picks {} all year.", TypeName(season.TypeId));
                else
                    handler->PSendSysMessage("Random Battleground picks {} only while game event {} runs.",
                        TypeName(season.TypeId), season.GameEventId);
            }

            return true;
        }
    };
}

void AddSC_CoABattlegroundSeasonCommands()
{
    new CoABattlegroundSeasonCommands();
}
