-- CoA Modern UI: SavedVariables persistence (CoAModernUIDB).
-- Standard WoW 3.3.5a AddOn storage: zero protected file APIs, instant revert snapshot support.
CoAModernUI = CoAModernUI or {}
local F = CoAModernUI

local type, pairs, ipairs, tostring = type, pairs, ipairs, tostring
local UnitName, GetRealmName = UnitName, GetRealmName

local Store = { VERSION = 1, MAX = 65536, SCALE_MIN = 0.5, SCALE_MAX = 2 }
local stats = { writes = 0, insecure = 0, lost = 0, tooBig = 0, same = 0, skipped = 0, errors = 0, moved = 0, last = "none", lastLen = 0 }
Store.stats = stats

local function deepCopy(v)
	if type(v) ~= "table" then return v end
	local out = {}
	for k, val in pairs(v) do out[k] = deepCopy(val) end
	return out
end

local function deepEqual(a, b)
	if a == b then return true end
	if type(a) ~= "table" or type(b) ~= "table" then return false end
	for k, v in pairs(a) do if not deepEqual(v, b[k]) then return false end end
	for k in pairs(b) do if a[k] == nil then return false end end
	return true
end

local function freshDB()
	return { v = 1, off = false, default = nil, chars = {}, layouts = {} }
end

local function sanitize(t)
	if type(t) ~= "table" then return freshDB() end
	t.v = 1
	if type(t.off) ~= "boolean" then t.off = false end
	if type(t.chars) ~= "table" then t.chars = {} end
	if type(t.layouts) ~= "table" then t.layouts = {} end
	return t
end

local db = freshDB()
local saved = deepCopy(db)
local settled = false
local status = "new"
local charKey = nil
local listeners = {}
local ticket = 0

function Store.DB() return db end
function Store.Key() return charKey end
function Store.Settled() return settled end
function Store.Status() return status, false, nil end
function Store.Current() return "sv", stats.writes end
function Store.PCDefault() return nil end
function Store.OnResult(fn) if type(fn) == "function" then listeners[#listeners + 1] = fn end end

function Store.Bind()
	local raw = rawget(_G, "CoAModernUIDB")
	if type(raw) == "table" and raw.v == 1 then
		sanitize(raw)
		for k in pairs(db) do db[k] = nil end
		for k, v in pairs(raw) do db[k] = deepCopy(v) end
		status = "ok"
	else
		raw = deepCopy(db)
		_G.CoAModernUIDB = raw
		status = "new"
	end
	saved = deepCopy(db)
	local name = type(UnitName) == "function" and UnitName("player") or nil
	local realm = type(GetRealmName) == "function" and GetRealmName() or nil
	if name and name ~= "" and name ~= "Unknown" and realm and realm ~= "" then
		charKey = name .. "-" .. realm
	end
	settled = true
	return true
end

function Store.Unchanged()
	return deepEqual(db, saved)
end

function Store.ReadSaved()
	return deepCopy(saved), nil
end

local pendingNotify = {}
local loader = CreateFrame("Frame")

local function flushNotify(self)
	self:SetScript("OnUpdate", nil)
	local batch = pendingNotify
	pendingNotify = {}
	for _, item in ipairs(batch) do
		for _, fn in ipairs(listeners) do pcall(fn, item[1], item[2]) end
	end
end

function Store.RequestSave()
	ticket = ticket + 1
	local kind
	if deepEqual(db, saved) then
		stats.same = stats.same + 1
		stats.last = "unchanged"
		kind = "unchanged"
	else
		_G.CoAModernUIDB = deepCopy(db)
		saved = deepCopy(db)
		stats.writes = stats.writes + 1
		stats.last = "written"
		kind = "written"
	end
	-- Deliver save result on the next frame so callers assign waiting/opTicket before listeners run.
	pendingNotify[#pendingNotify + 1] = { kind, ticket }
	loader:SetScript("OnUpdate", flushNotify)
	return ticket
end

loader:RegisterEvent("ADDON_LOADED")
loader:SetScript("OnEvent", function(self, _, addon)
	if addon == "CoAModernUI" then
		self:UnregisterEvent("ADDON_LOADED")
		Store.Bind()
	end
end)

F.Store = Store
