/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionClientLua.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"

namespace
{
    constexpr char Token[] = "COA_TALENT_SEARCH_FULL_FILTER";
    constexpr char Lua[] = R"lua(
local api = C_CharacterAdvancement
if type(api) == "table" and type(api.SetFilteredEntries) == "function" and not api.CoATalentSearchFullFilter then
    local setFilteredEntries = api.SetFilteredEntries
    local fullSearchDue = true
    api.CoATalentSearchFullFilter = true
    api.SetFilteredEntries = function(query, filters, ...)
        if fullSearchDue and type(query) == "string" and query ~= "" then
            setFilteredEntries(query .. "\1", filters, ...)
        end
        fullSearchDue = false
        return setFilteredEntries(query, filters, ...)
    end
    local events = CreateFrame("Frame")
    events:RegisterEvent("CHARACTER_ADVANCEMENT_ENTRY_PATCHED")
    events:SetScript("OnEvent", function()
        fullSearchDue = true
    end)
end
)lua";

    class CoATalentSearch final : public PlayerScript
    {
    public:
        CoATalentSearch() : PlayerScript("coa_talent_search_full_filter", {PLAYERHOOK_ON_LOGIN}) { }

        void OnPlayerLogin(Player* player) override
        {
            AscensionClientLuaChunk chunk;
            chunk.Token = Token;
            chunk.Lua = Lua;
            RunAscensionClientLua(player, chunk);
        }
    };
}

void AddSC_AscensionCoATalentSearch()
{
    new CoATalentSearch();
}
