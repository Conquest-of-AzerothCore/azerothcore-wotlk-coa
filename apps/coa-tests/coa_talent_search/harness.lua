local chunkPath = assert(arg and arg[1], "chunk path")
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

local ROWS = {
    { ID = 101, Name = "Fireball" },
    { ID = 102, Name = "Fire Blast" },
    { ID = 103, Name = "Frostbolt" },
    { ID = 104, Name = "Arcane Missiles" },
    { ID = 105, Name = "Flamestrike" },
}

local function NewFilter()
    local filter = { query = "", tokens = {}, results = {}, index = nil, calls = 0, scans = 0 }

    local function extractTokens(query)
        local tokens = {}
        local rest = query:gsub("%$(%a)(%d+)", function(kind, digits)
            table.insert(tokens, kind .. digits)
            return ""
        end)
        return (rest:gsub("^%s+", ""):gsub("%s+$", "")), tokens
    end

    local function contains(list, value)
        for _, item in ipairs(list) do
            if item == value then
                return true
            end
        end
        return false
    end

    local function tokensNarrow(old, now)
        for _, token in ipairs(old) do
            if not contains(now, token) then
                return false
            end
        end
        return true
    end

    local function matches(row, query)
        return row.Name:lower():find(query, 1, true) ~= nil
    end

    local function fullFilter(query, tokens)
        filter.results = {}
        if #tokens > 0 then
            return
        end
        for _, row in ipairs(filter.index) do
            filter.scans = filter.scans + 1
            if matches(row, query) then
                table.insert(filter.results, row)
            end
        end
    end

    local function refine(query, tokens)
        if #tokens > 0 then
            filter.results = {}
            return
        end
        local kept = {}
        for _, row in ipairs(filter.results) do
            if matches(row, query) then
                table.insert(kept, row)
            end
        end
        filter.results = kept
    end

    function filter.SetFilteredEntries(queryIn, additionalFilters)
        assert(type(queryIn) == "string" and type(additionalFilters) == "table",
            "Usage: C_CharacterAdvancement.SetFilteredEntries(query, additionalFiltersTable)")
        filter.calls = filter.calls + 1
        local lowered = queryIn:lower()
        local query, tokens = extractTokens(lowered)
        if not filter.index then
            filter.index = ROWS
        end
        local refined = false
        if query ~= "" or filter.query ~= "" then
            local previous = filter.query
            local narrower = previous == "" or (#query >= #previous and query:find(previous, 1, true) ~= nil)
            if narrower and tokensNarrow(filter.tokens, tokens) then
                refine(query, tokens)
                refined = true
            end
        end
        if not refined then
            fullFilter(query, tokens)
        end
        filter.query = lowered
        filter.tokens = tokens
    end

    function filter.IsFiltered(id)
        if filter.query == "" then
            return false
        end
        for _, row in ipairs(filter.results) do
            if row.ID == id then
                return true
            end
        end
        return false
    end

    function filter.Reset()
        filter.index = nil
        filter.results = {}
        filter.query = ""
        filter.tokens = {}
    end

    return filter
end

local SHIPPED_UPDATE_SEARCH = [[
return function(self)
    local search = self.BottomBar.Search:GetText()
    C_CharacterAdvancement.SetFilteredEntries(search, table.empty)
    self.ClassTree:MarkDirty(TalentTreeBaseMixin.DirtyReason.Search)
    self.SpecTree:MarkDirty(TalentTreeBaseMixin.DirtyReason.Search)
end
]]

local function NewClient(addonLoaded)
    local env = setmetatable({}, { __index = _G })
    env._G = env
    local filter = NewFilter()
    local listeners = {}
    local loaded = {}

    env.table = setmetatable({ empty = {} }, { __index = table })
    env.TalentTreeBaseMixin = { DirtyReason = { Search = 5 } }
    env.C_CharacterAdvancement = {
        SetFilteredEntries = function(query, filters) return filter.SetFilteredEntries(query, filters) end,
        IsFiltered = function(id) return filter.IsFiltered(id) end,
    }
    env.IsAddOnLoaded = function(name) return loaded[name] == true end
    env.CreateFrame = function()
        local frame = { events = {}, script = nil }
        function frame:RegisterEvent(event) self.events[event] = true end
        function frame:UnregisterEvent(event) self.events[event] = nil end
        function frame:SetScript(_, handler) self.script = handler end
        table.insert(listeners, frame)
        return frame
    end

    local client = { env = env, filter = filter, text = "" }

    function client.Fire(event, ...)
        for _, frame in ipairs(listeners) do
            if frame.events[event] and frame.script then
                frame.script(frame, event, ...)
            end
        end
    end

    function client.LoadAddon(name)
        if name:find("_CoATalents$") then
            local shipped = assert(loadstring(SHIPPED_UPDATE_SEARCH, "CoATreeViewMixin.lua"))
            setfenv(shipped, env)
            env.CoATreeViewMixin = { UpdateSearch = shipped() }
            local tree = { dirty = 0 }
            function tree:MarkDirty() self.dirty = self.dirty + 1 end
            local view = {
                BottomBar = { Search = { GetText = function() return client.text end } },
                ClassTree = tree,
                SpecTree = setmetatable({}, { __index = tree }),
            }
            for key, value in pairs(env.CoATreeViewMixin) do
                view[key] = value
            end
            env.CoATalentFrame = { TreeView = view }
        end
        loaded[name] = true
        client.Fire("ADDON_LOADED", name)
    end

    function client.RunChunk()
        local chunk = assert(loadstring(chunkSource, "COA_TALENT_SEARCH_FULL_FILTER"))
        setfenv(chunk, env)
        chunk()
    end

    function client.Type(text)
        client.text = text
        env.CoATalentFrame.TreeView:UpdateSearch()
    end

    function client.PatchEntry()
        filter.Reset()
        client.Fire("CHARACTER_ADVANCEMENT_ENTRY_PATCHED", true, "WARRIOR", "Class", 999)
    end

    if addonLoaded then
        client.LoadAddon("Ascension_CoATalents")
    end
    return client
end

local function TypeEach(client, ...)
    for _, text in ipairs({ ... }) do
        client.Type(text)
    end
end

do
    local client = NewClient(true)
    client.Type("fire")
    client.PatchEntry()
    TypeEach(client, "f", "fi", "fir")
    check(not client.env.C_CharacterAdvancement.IsFiltered(101),
        "the mock reproduces the report: without the patch nothing matches after an entry patch")
    client.Type("fi")
    check(client.env.C_CharacterAdvancement.IsFiltered(101),
        "the mock reproduces the report: a backspace makes Fireball match")
end

do
    local client = NewClient(true)
    client.Type("f")
    check(not client.env.C_CharacterAdvancement.IsFiltered(101),
        "the mock reproduces the report: the first search of a session matches nothing")
end

do
    local client = NewClient(false)
    client.RunChunk()
    check(client.env.C_CharacterAdvancement.CoATalentSearchFullFilter == true,
        "the search function is wrapped before any talents addon loads")
    client.LoadAddon("Descension_CoATalents")
    local CA = client.env.C_CharacterAdvancement

    client.Type("f")
    check(CA.IsFiltered(101), "the first search of a session matches Fireball, whatever the addon is called")
    check(CA.IsFiltered(105), "the first search of a session matches Flamestrike")
    check(not CA.IsFiltered(104), "the first search of a session does not match Arcane Missiles")

    client.PatchEntry()
    for _, text in ipairs({ "f", "fi", "fir", "fire" }) do
        client.Type(text)
        check(CA.IsFiltered(101), "Fireball matches '" .. text .. "' right after an entry patch")
        check(not CA.IsFiltered(103) or text == "f", "Frostbolt drops out at '" .. text .. "'")
    end
    check(CA.IsFiltered(102), "Fire Blast matches 'fire'")
    client.Type("fireb")
    check(CA.IsFiltered(101) and not CA.IsFiltered(102), "'fireb' narrows to Fireball")
    client.Type("fire")
    check(CA.IsFiltered(102), "a backspace still widens the results")
    client.Type("")
    check(not CA.IsFiltered(101) and not CA.IsFiltered(104), "clearing the box clears every marker")
end

do
    local client = NewClient(true)
    client.RunChunk()
    client.PatchEntry()
    client.Type("frost")
    check(client.env.C_CharacterAdvancement.IsFiltered(103), "an addon loaded before the chunk ran is covered too")
end

do
    local client = NewClient(true)
    client.RunChunk()
    client.RunChunk()
    local filter = client.filter

    filter.calls, filter.scans = 0, 0
    client.Type("f")
    check(filter.calls == 2, "the first search adds exactly one longer query, also after the chunk ran twice")
    check(filter.scans == #ROWS, "the longer query scans no rows; the search scans the index once")

    for _, text in ipairs({ "fi", "fir", "fire" }) do
        filter.calls, filter.scans = 0, 0
        client.Type(text)
        check(filter.calls == 1, "'" .. text .. "' makes a single native call")
        check(filter.scans == 0, "'" .. text .. "' only narrows the previous results")
    end

    client.PatchEntry()
    filter.calls, filter.scans = 0, 0
    client.Type("fires")
    check(filter.calls == 2 and filter.scans == #ROWS, "an entry patch costs one full search on the next keystroke")
    filter.calls = 0
    client.Type("firest")
    check(filter.calls == 1, "later keystrokes narrow again")
end

do
    local client = NewClient(true)
    client.Type("")
    client.RunChunk()
    local filter = client.filter
    filter.calls = 0
    client.Type("")
    check(filter.calls == 1, "an empty search adds no extra query")
end

do
    local client = NewClient(true)
    client.env.C_CharacterAdvancement.SetFilteredEntries = nil
    client.RunChunk()
    check(client.env.C_CharacterAdvancement.CoATalentSearchFullFilter == nil,
        "without the native function the chunk changes nothing")
end

if failures > 0 then
    error(failures .. " talent search check(s) failed")
end
print("talent search checks passed")
