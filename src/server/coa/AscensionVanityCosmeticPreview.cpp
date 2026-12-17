/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionClientLua.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"

namespace
{
    constexpr char Token[] = "COA_VANITY_COSMETIC_PREVIEW";
    constexpr char Lua[] = R"lua(
local SPELL_VISUAL_TYPES = {
    APPEARANCE_DISPLAY_TYPE_STATIC_SPELL_VISUAL = true,
    APPEARANCE_DISPLAY_TYPE_ANIMATED_SPELL_VISUAL = true,
}

local function GetCosmeticSpell(itemID)
    local appearanceID = tonumber(itemID) and C_Appearance.GetItemAppearanceID(tonumber(itemID))
    if not appearanceID then
        return nil
    end
    local displayType, spellID, _, _, _, visualID = C_Appearance.GetAppearanceDisplayInfo(appearanceID)
    if SPELL_VISUAL_TYPES[displayType] and spellID and GetSpellInfo(spellID) then
        return spellID, visualID or 0
    end
end

local function PreviewCosmetic(item)
    if type(item) ~= "table" or not GetCosmeticSpell(item.itemid) then
        return item
    end
    local cosmetic = {}
    for key, value in pairs(item) do
        cosmetic[key] = value
    end
    cosmetic.creaturePreview = 0
    cosmetic.contentsPreview = { item.itemid }
    return cosmetic
end

local function WrapTryOn(model)
    local tryOn = model.TryOn
    model.TryOn = function(self, item, ...)
        local spellID, visualID = GetCosmeticSpell(item)
        if spellID then
            self:SetSpellVisual(spellID, visualID)
        else
            return tryOn(self, item, ...)
        end
    end
end

local function Install()
    local store = StoreCollectionFrame
    if not store or not store.Items or not store.ModelPreview or not store.Paper or not store.Paper.ModelPreview then
        return false
    end
    if store.CoACosmeticPreview then
        return true
    end
    store.CoACosmeticPreview = true

    local items = {}
    for itemID, item in pairs(store.Items) do
        items[itemID] = PreviewCosmetic(item)
    end
    store.Items = setmetatable({}, {
        __index = items,
        __newindex = function(_, itemID, item)
            items[itemID] = PreviewCosmetic(item)
        end,
    })
    WrapTryOn(store.ModelPreview)
    WrapTryOn(store.Paper.ModelPreview)
    return true
end

if C_Appearance and not Install() then
    local loader = CreateFrame("Frame")
    loader:RegisterEvent("ADDON_LOADED")
    loader:SetScript("OnEvent", function(self)
        if Install() then
            self:UnregisterEvent("ADDON_LOADED")
        end
    end)
end
)lua";

    class VanityCosmeticPreview final : public PlayerScript
    {
    public:
        VanityCosmeticPreview() : PlayerScript("coa_vanity_cosmetic_preview", {PLAYERHOOK_ON_LOGIN}) { }

        void OnPlayerLogin(Player* player) override
        {
            AscensionClientLuaChunk chunk;
            chunk.Token = Token;
            chunk.Lua = Lua;
            RunAscensionClientLua(player, chunk);
        }
    };
}

void AddSC_AscensionVanityCosmeticPreview()
{
    new VanityCosmeticPreview();
}
