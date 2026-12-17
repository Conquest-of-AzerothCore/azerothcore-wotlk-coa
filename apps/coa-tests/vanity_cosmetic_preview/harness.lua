local chunkPath = assert(arg[1], "chunk path")
local handle = assert(io.open(chunkPath, "r"))
local chunkSource = handle:read("*a")
handle:close()

local failures = 0

local function check(condition, message)
    if not condition then
        failures = failures + 1
        io.stderr:write("FAIL: " .. message .. "\n")
    end
end

local POUCH, WINGS, NO_SPELL, SHOULDERS, MOUNT = 911423, 341310, 262673, 135522, 5000
local APPEARANCES = {
    [42965] = { "APPEARANCE_DISPLAY_TYPE_STATIC_SPELL_VISUAL", 935566 },
    [1451] = { "APPEARANCE_DISPLAY_TYPE_ANIMATED_SPELL_VISUAL", 286487 },
    [2992] = { "APPEARANCE_DISPLAY_TYPE_STATIC_SPELL_VISUAL", 84387 },
    [77] = { "APPEARANCE_DISPLAY_TYPE_ITEM", SHOULDERS },
}
local ITEM_APPEARANCES = { [POUCH] = 42965, [WINGS] = 1451, [NO_SPELL] = 2992, [SHOULDERS] = 77 }
local SPELLS = { [935566] = "Scribe's Noble Parchment Pouch", [286487] = "Wings", [SHOULDERS] = "Unrelated" }

local function newModel()
    local model = { calls = {} }
    function model:TryOn(item) table.insert(self.calls, "item " .. item) end
    function model:SetSpellVisual(spell, visual) table.insert(self.calls, "spell " .. spell .. " " .. visual) end
    return model
end

local function newClient()
    local env = setmetatable({}, { __index = _G })
    env._G = env
    env.C_Appearance = {
        GetItemAppearanceID = function(itemID) return ITEM_APPEARANCES[itemID] end,
        GetAppearanceDisplayInfo = function(appearanceID)
            local row = APPEARANCES[appearanceID]
            if row then
                return row[1], row[2], 0, "name", 0
            end
        end,
    }
    env.GetSpellInfo = function(spellID) return SPELLS[spellID] end
    local client = { env = env, frames = {} }
    env.CreateFrame = function()
        local frame = { events = {} }
        function frame:RegisterEvent(event) self.events[event] = true end
        function frame:UnregisterEvent(event) self.events[event] = nil end
        function frame:SetScript(_, handler) self.handler = handler end
        table.insert(client.frames, frame)
        return frame
    end

    function client.Fire(event)
        for _, frame in ipairs(client.frames) do
            if frame.events[event] then
                frame.handler(frame, event)
            end
        end
    end

    function client.LoadVanityTab()
        client.store = { Items = {}, ModelPreview = newModel(), Paper = { ModelPreview = newModel() } }
        env.StoreCollectionFrame = client.store
    end

    function client.RunChunk()
        local chunk = assert(loadstring(chunkSource, "COA_VANITY_COSMETIC_PREVIEW"))
        setfenv(chunk, env)
        chunk()
    end

    function client.Cache(item)
        client.store.Items[item.itemid] = item
        return client.store.Items[item.itemid]
    end

    return client
end

local function vanityItem(itemID, creature, contents)
    return { itemid = itemID, name = "item" .. itemID, creaturePreview = creature, contentsPreview = contents or {} }
end

do
    local client = newClient()
    client.LoadVanityTab()
    local early = vanityItem(WINGS, 0)
    client.store.Items[WINGS] = early
    client.RunChunk()

    check(client.store.Items[WINGS].contentsPreview[1] == WINGS, "an item cached before the patch previews itself")

    local source = vanityItem(POUCH, 273763)
    for _ = 1, 2 do
        local pouch = client.Cache(source)
        check(pouch.creaturePreview == 0, "the pouch no longer asks for a creature that does not exist")
        check(#pouch.contentsPreview == 1 and pouch.contentsPreview[1] == POUCH, "the pouch previews itself")
        check(pouch.name == source.name, "the pouch keeps its other fields")
    end
    check(source.creaturePreview == 273763 and #source.contentsPreview == 0, "the client's own item table is untouched")
    client.store.Items[POUCH].known = true
    check(client.store.Items[POUCH].known, "the tab can still flag a cached item")

    local mount = vanityItem(MOUNT, 2143)
    check(client.Cache(mount) == mount, "an item without an appearance is left alone")
    local gear = vanityItem(SHOULDERS, 0, { SHOULDERS })
    check(client.Cache(gear) == gear, "a gear item is left alone")
    local broken = vanityItem(NO_SPELL, 0)
    check(client.Cache(broken) == broken, "a cosmetic without a spell record is left alone")
    check(client.store.Items[1] == nil, "an unknown item stays unknown")

    for name, model in pairs({ sheet = client.store.Paper.ModelPreview, large = client.store.ModelPreview }) do
        model:TryOn(POUCH)
        model:TryOn(SHOULDERS)
        check(model.calls[1] == "spell 935566 0", "the " .. name .. " preview draws the cosmetic's spell")
        check(model.calls[2] == "item " .. SHOULDERS, "the " .. name .. " preview still tries gear on")
        check(#model.calls == 2, "the " .. name .. " preview draws each item once")
    end

    client.RunChunk()
    client.store.ModelPreview:TryOn(SHOULDERS)
    check(#client.store.ModelPreview.calls == 3, "running the patch again at the next login does not wrap twice")
end

do
    local client = newClient()
    client.RunChunk()
    client.Fire("ADDON_LOADED")
    client.LoadVanityTab()
    client.Fire("ADDON_LOADED")
    check(client.Cache(vanityItem(POUCH, 273763)).creaturePreview == 0, "a Vanity tab loaded later is patched")
    check(not client.frames[1].events.ADDON_LOADED, "the patch stops listening once installed")
end

if failures > 0 then
    os.exit(1)
end
print("vanity cosmetic preview: ok")
