--
-- Who owns the HUD: CoAModernUI.ownsHUD is set here, at load, before any add-on runs, and only when CoA Modern UI will act:
--   * the player switched CoA Modern UI off (/coaui off, for this character, next reload)        -> ownsHUD false;
--   * otherwise ownsHUD = true. At PLAYER_LOGIN, if ElvUI did load after all, CoA Modern UI stands down and sets it false.
--
-- Where work happens: event handlers only flip C-side state (frame:Show()); the work runs in our own frames' OnUpdate on the next
-- screen frame (a fresh call from the client), so no add-on code runs before ours in the same call.
local F = CoAModernUI
local Store, Layouts = F.Store, F.Layouts
local GetAddOnInfo, IsAddOnLoaded, InCombatLockdown = GetAddOnInfo, IsAddOnLoaded, InCombatLockdown
local UnitName, GetRealmName, CreateFrame, issecure = UnitName, GetRealmName, CreateFrame, issecure
local pairs, ipairs, type, tostring, pcall = pairs, ipairs, type, tostring, pcall

F.version = "1.0.0"
F.ownsHUD = false
F.active = false
F.padMode = false

local ELVUI_ENABLED, ELVUI_LOADED = "ElvUI is enabled", "ElvUI loaded"
local function elvuiEnabled()
	if type(GetAddOnInfo) ~= "function" then return false end
	local ok, _, _, _, enabled = pcall(GetAddOnInfo, "ElvUI")
	return ok and (enabled == 1 or enabled == true)
end
F.ElvUIEnabled = elvuiEnabled

local db = Store.DB()
F.standDownReason = nil
-- Decided at load from the stand-in's answers; if the character's name was not known yet at load the store is not bound and its
-- « off » switch is not read: the login run binds it and decides again (decideOff below).
if elvuiEnabled() then
	F.standDownReason = ELVUI_ENABLED
elseif db.off then
	F.standDownReason = "switched off (/coaui on to switch it back)"
else
	F.ownsHUD = true
	F.active = true
end
local function decideOff()
	if F.active and db.off then
		F.active, F.ownsHUD, F.standDownReason = false, false, "switched off (/coaui on to switch it back)"
	end
end

local function standingDownForElvUI()
	return F.standDownReason == ELVUI_ENABLED or F.standDownReason == ELVUI_LOADED
end

-- Whether CoA Modern UI can own the HUD on a login without ElvUI. An unsettled store
-- may still load a saved « off », so callers must wait for a definite answer.
function F.CanTakeOverHUD()
	if not Store.Settled() then return nil end
	local status = Store.Status()
	if db.off or (status ~= "new" and status ~= "ok") then return false end
	if F.active and F.ownsHUD and not F.standDownReason then return not F.BarsHiddenBy() end
	return standingDownForElvUI()
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Work frames. Each is hidden; Show() asks for one run on the next screen frame.
-- ---------------------------------------------------------------------------------------------------------------------------
local tasks = {}
local function worker(name, fn)
	local f = CreateFrame("Frame")
	f:Hide()
	f:SetScript("OnUpdate", function(self)
		self:Hide()
		fn()
	end)
	tasks[name] = f
	return f
end
F.tasks = tasks
function F.Ring(name) local f = tasks[name] if f then f:Show() end end

-- The character key: « Name-Realm » (Ascension's own form, as MysticEnchantManagerUtil), nil until the store knows who this is.
function F.CharKey() return Store.Key() end

-- Without a choice: the character's choice, then the account default (/coaui default), then this PC's default (the file the
function F.ActiveLayoutName()
	local key = F.CharKey()
	local c = key and db.chars[key]
	local name
	if F.padMode then name = (c and c.pad) or Layouts.PAD_DEFAULT
	else
		name = c and c.layout
		if not (name and Layouts.Exists(db, name)) then name = db.default end
		if not (name and Layouts.Exists(db, name)) then name = Store.PCDefault() end
	end
	if not (name and Layouts.Exists(db, name)) then name = Layouts.DEFAULT end
	return name
end

-- Returns true and the save ticket.
function F.SetCharLayout(name)
	local key = F.CharKey()
	if not key or not Layouts.Exists(db, name) then return false end
	db.chars[key] = db.chars[key] or {}
	if F.padMode then db.chars[key].pad = name else db.chars[key].layout = name end
	return true, Store.RequestSave()
end

-- Entries now in force (Edit Mode swaps in its working copy while open).
F.override = nil
-- Build 2d: a built-in layout wider than the screen is not applied: F.AppliedName gives the one that is (Layouts.Applied), and
-- F.appliedFor the saved name it stands in for (nil when none). The saved choice (ActiveLayoutName) is never changed by it.
function F.AppliedName()
	local name, from = Layouts.Applied(db, F.ActiveLayoutName(), UIParent and UIParent:GetWidth())
	return name, from
end
function F.CurrentEntries()
	if F.override then return F.override.entries, F.override.name, F.override.bars end
	local name, from = F.AppliedName()
	F.appliedFor = from
	if from then return Layouts.Resolve(nil, name) end
	return Layouts.Resolve(db, name)
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Apply: placed by Frames.lua (F.ApplyAll). Out of combat for everything protected; a request in combat waits for the end of it.
-- ---------------------------------------------------------------------------------------------------------------------------
F.applyPending = false
F.applyCount = 0
F.applyBurst = { second = -1, n = 0, capped = 0 }
local GetTime = GetTime
worker("apply", function()
	if not F.active then return end
	-- The first apply waits for the store to be settled: a character's saved « off » is only known once its file is read (the login
	-- run binds it, decides again and asks for the apply itself).
	if not Store.Settled() then F.applyPending = true return end
	-- chat) follow the layout that will be applied at once, in the regions worker's own run (two C calls, as every ring)
	if InCombatLockdown() and F.Frames and F.Frames.ringRegions then F.Frames.ringRegions() end
	if InCombatLockdown() then F.applyPending = true return end
	-- A guard against a ping-pong with the game's own code: at most 10 full applies in one second.
	local b, now = F.applyBurst, math.floor(GetTime())
	if b.second ~= now then b.second, b.n = now, 0 end
	b.n = b.n + 1
	if b.n > 10 then b.capped = b.capped + 1 return end
	F.applyPending = false
	F.applyCount = F.applyCount + 1
	if F.ApplyAll then F.ApplyAll() end
end)
function F.RequestApply() F.Ring("apply") end

-- Commands from slash lines and the Escape menu arrive as an attribute on this frame plus a Show(); the run reads the attribute
-- back (a value the client returns) and does the work here. A typed line never runs CoA Modern UI's work itself.
local bell = CreateFrame("Frame")
bell:Hide()
F.bell = bell
F.commands = {}
-- The ONLY function a typed line (or a menu click) runs of ours: two C calls on captured functions, no Lua value read or written
-- (suite `hermetic` proves it from the bytecode), so a tainted caller leaves nothing of CoA Modern UI tainted.
local BellSet, BellShow = bell.SetAttribute, bell.Show
local function ringLine(line)
	BellSet(bell, "coamodernui-cmd", line)
	BellShow(bell)
end
-- « Close Edit Mode and keep what was moved » has a slot of its own (build 1d): the bell holds one line, so a typed line or a menu
-- click in the same screen frame as Escape or the start of a fight used to replace the close, which then never ran.
local function ringClose()
	BellSet(bell, "coamodernui-close", "1")
	BellShow(bell)
end
bell:SetScript("OnUpdate", function(self)
	self:Hide()
	local closing = self:GetAttribute("coamodernui-close")
	self:SetAttribute("coamodernui-close", nil)
	if closing and F.commands.editclose then F.commands.editclose("") end
	local cmd = self:GetAttribute("coamodernui-cmd")
	self:SetAttribute("coamodernui-cmd", nil)
	if type(cmd) ~= "string" then return end
	local verb, rest = cmd:match("^%s*(%S*)%s*(.-)%s*$")
	local fn = F.commands[verb and verb:lower() or ""] or F.commands.help
	if fn then fn(rest or "") end
end)
F.Command = ringLine
F.CommandClose = ringClose

-- Messages: always the LAST thing a run does (an add-on may have replaced AddMessage; nothing secure follows it here).
function F.Say(msg)
	local cf = DEFAULT_CHAT_FRAME
	if cf then cf:AddMessage("|cffd8b25aCoA Modern UI|r " .. tostring(msg)) end
end
-- From a run that still has work after the message (the store's result run, the login run): queue it, print it in its own run.
local sayQueue = {}
worker("say", function()
	local q = sayQueue
	sayQueue = {}
	for i = 1, #q do F.Say(q[i]) end
end)
function F.SayLater(msg)
	sayQueue[#sayQueue + 1] = msg
	F.Ring("say")
end

-- What a failed save means for the player (Edit Mode's panel and the chat use the same words).
local FAIL = {
	["too big"] = "the layout file would be over 7 900 characters (too many own layouts): delete one, then save again.",
	insecure = "another add-on touched CoA Modern UI's data in that run, so CoA Modern UI will not write it; the edit stays on screen, try Save and close again.",
	lost = "the file did not read back the same; try again.",
	moved = "the layout file for this character changed on disk since this session started (another game window?); nothing more is saved this session.",
	unreadable = "the layout file could not be read just before saving; try again.",
	encode = "the layout data could not be written as text.",
}
-- `short`: for the chat after the login notice already gave the reason.
function F.SaveFailText(kind, short)
	if kind == "read-only" then
		local _, _, msg = Store.Status()
		if short or not msg then return "the layout file is read only this session (the reason is in /coaui status)." end
		return msg
	end
	return FAIL[kind] or ("not saved (" .. tostring(kind) .. ").")
end
function F.SaveOK(kind) return kind == "written" or kind == "unchanged" end

-- Typed commands that change saved data say so when the save did not happen (Edit Mode reports its own saves).
F.reportTicket = nil
Store.OnResult(function(kind, upTo)
	local t = F.reportTicket
	if t and upTo >= t then
		F.reportTicket = nil
		if not F.SaveOK(kind) then F.SayLater("not saved: " .. F.SaveFailText(kind, true)) end
	end
end)
local function reportSave(ticket) if ticket then F.reportTicket = ticket end end

-- ---------------------------------------------------------------------------------------------------------------------------
-- ---------------------------------------------------------------------------------------------------------------------------
F.blocked = { count = 0, list = {} }
local rec = CreateFrame("Frame")
rec:RegisterEvent("ADDON_ACTION_BLOCKED")
rec:RegisterEvent("ADDON_ACTION_FORBIDDEN")
rec:SetScript("OnEvent", function(_, event, who, what)
	local b = F.blocked
	b.count = b.count + 1
	if #b.list < 10 then b.list[#b.list + 1] = tostring(event) .. " " .. tostring(who) .. " " .. tostring(what) end
end)

-- ---------------------------------------------------------------------------------------------------------------------------
-- Events.
-- ---------------------------------------------------------------------------------------------------------------------------
F.pew = 0
local ev = CreateFrame("Frame")
F.eventFrame = ev
for _, e in ipairs({ "PLAYER_LOGIN", "PLAYER_ENTERING_WORLD", "PLAYER_REGEN_ENABLED", "PLAYER_REGEN_DISABLED",
	"UI_SCALE_CHANGED", "DISPLAY_SIZE_CHANGED", "UNIT_EXITED_VEHICLE", "UPDATE_BONUS_ACTIONBAR", "UPDATE_SHAPESHIFT_FORMS" }) do ev:RegisterEvent(e) end
ev:SetScript("OnEvent", function(_, event)
	if event == "PLAYER_LOGIN" then
		if F.active and IsAddOnLoaded("ElvUI") then
			F.active, F.ownsHUD, F.standDownReason = false, false, ELVUI_LOADED
		end
		F.Ring("login")
	elseif event == "PLAYER_REGEN_DISABLED" then
		if F.OnCombatStart then F.OnCombatStart() end
	elseif event == "PLAYER_ENTERING_WORLD" then
		F.pew = F.pew + 1
		F.RequestApply()
		F.Ring("late")
	elseif event == "PLAYER_REGEN_ENABLED" then
		if F.applyPending then F.RequestApply() end
	else
		F.RequestApply()
	end
end)

-- Login work: the Escape menu entry (secure here, so it lands in the Options section) and the first apply.
-- Once the store is settled (its files read, or given up on): the character's saved « off », the first apply, and the notice.
local function afterBind()
	decideOff()
	-- CoA Modern UI in charge (both runs that call this are fresh client calls on our own frames, like the login run before).
	if F.active and F.AddEscapeEntry then F.AddEscapeEntry() end
	F.RequestApply()
	-- The store could not be read (or is from a newer build, or damaged): said once per session, in its own run, and only while
	-- CoA Modern UI owns the HUD; /coaui status always gives the reason.
	local _, ro, msg = Store.Status()
	if F.active and ro and msg and not F.roSaid then F.roSaid = true F.SayLater(msg) end
end
worker("login", function()
	-- First thing, in a fresh run: the store learns which character this is (a name unknown at load) and reads its files. Build 1d
	-- (item 4): a name that is still missing is NOT given up on here: the store opens only when the name exists (no file is ever
	-- named for an empty or unknown character); the late passes below try again at 1, 3 and 6 seconds and give up at the last.
	local settled = Store.Bind(false)
	if settled then afterBind() end
	if F.active and F.InstallHooks then F.InstallHooks() end
	if not settled then F.RequestApply() end   -- (the apply waits for the store; it asks again when the store is settled)
end)

function F.BarsHiddenBy()
	local m = _G.MainMenuBar
	local p = m and m.GetParent and m:GetParent()
	if p and p ~= _G.UIParent and p.IsVisible and not p:IsVisible() then return (p.GetName and p:GetName()) or "a hidden frame" end
	return nil
end
worker("barscheck", function()
	local by = F.active and F.BarsHiddenBy()
	if by and not F.barsSaid then
		F.barsSaid = true
		F.Say("the game's action bars are hidden by another add-on (" .. by .. "), so CoA Modern UI's bars cannot show. " ..
			"another add-on hid the default action bars.")
	end
end)

do
	local f = CreateFrame("Frame")
	f:Hide()
	local t, marks, i = 0, { 1, 3, 6 }, 1
	f:SetScript("OnShow", function() t, i = 0, 1 end)
	f:SetScript("OnUpdate", function(self, elapsed)
		t = t + elapsed
		if t >= marks[i] then
			i = i + 1
			if not Store.Settled() and Store.Bind(i > #marks) then afterBind() end   -- the name came late, or the last try
			F.RequestApply()
			if i > #marks then self:Hide() F.Ring("barscheck") end
		end
	end)
	tasks.late = f
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Slash commands: /coaui (edit | status | rects | layout <name> | default <name> | off | on | pad on|off | corners | check)
-- ---------------------------------------------------------------------------------------------------------------------------
SLASH_COAMODERNUI1 = "/coaui"
SLASH_COAMODERNUI2 = "/cmui"
SlashCmdList.COAMODERNUI = function(msg) ringLine(msg) end

-- the saved data runs: the bind replaces the data with the file's, which would silently drop it.
F.LOADING = "CoA Modern UI is loading your layout... try again in a moment."
local function loading()
	if Store.Settled() then return false end
	F.Say(F.LOADING)
	return true
end
F.Loading = loading

F.commands.help = function()
	F.Say("/coaui edit | status | rects | layout <name> | default <name> | off | on | pad on|off | corners | check")
end
F.commands.status = function()
	local s = Store.stats
	local st, ro, msg = Store.Status()
	local cur, n = Store.Current()
	local key = F.CharKey() or "?"
	local applied, from = F.AppliedName()
	F.Say(("%s | active %s | ownsHUD %s%s | layout %s%s | char %s | PC default %s"):format(F.version, tostring(F.active),
		tostring(F.ownsHUD), F.standDownReason and (" (" .. F.standDownReason .. ")") or "", F.ActiveLayoutName(),
		from and (" (applied " .. applied .. ": the screen is narrower than " .. from .. " needs)") or "", key,
		tostring(Store.PCDefault() or "-")))
	F.Say(("files %s (bound at %s): %s / %s, current %s (n%d) | load %s (%d chars)%s | saves %d, insecure %d, lost %d, too big %d | last: %s (%d chars)")
		:format(tostring(key), tostring(s.boundAt), tostring(s.slot1), tostring(s.slot2), tostring(cur), n or 0, tostring(st), s.loadLen or 0,
		ro and " READ ONLY" or "", s.writes, s.insecure, s.lost, s.tooBig, s.last, s.lastLen or 0))
	if ro and msg then F.Say(msg) end
	local by = F.BarsHiddenBy()
	-- 2g: a bar strip CoA Modern UI took back from another add-on's hidden frame (Frames.Reclaim) is named here
	local back = {}
	for name, from in pairs(F.Frames and F.Frames.reclaimed or {}) do back[#back + 1] = name .. " from " .. tostring(from) end
	table.sort(back)
	F.Say(("blocked/forbidden events: %d %s | applies %d | pending %s%s%s"):format(F.blocked.count, F.blocked.list[1] or "",
		F.applyCount, tostring(F.applyPending), by and (" | bars hidden by " .. by) or "",
		#back > 0 and (" | taken back: " .. table.concat(back, ", ")) or ""))
end
F.commands.layout = function(rest)
	if loading() then return end
	if rest == "" or not Layouts.Exists(db, rest) then F.Say("layouts: " .. table.concat(Layouts.Names(db), ", ")) return end
	local ok, ticket = F.SetCharLayout(rest)
	if ok then reportSave(ticket) F.RequestApply() F.Say("layout for this character: " .. rest) end
end
F.commands.default = function(rest)
	if loading() then return end
	if not Layouts.Exists(db, rest) then F.Say("layouts: " .. table.concat(Layouts.Names(db), ", ")) return end
	db.default = rest
	reportSave(Store.RequestSave())
	F.RequestApply()
	F.Say("default layout for this account when a character has no choice: " .. rest)
end
-- Switching CoA Modern UI off or on takes effect after /reload (the client lays out its stock HUD at load).
F.commands.off = function()
	if loading() then return end
	if F.Edit and F.Edit.active then F.Edit.Close(true) end
	local was = db.off
	db.off = true
	reportSave(Store.RequestSave())
	if not F.active then
		F.Say(was and "already off for this account." or "switched off for this account (it was not active: nothing to reload).")
	else
		F.Say("switched off for this account: type /reload to apply.")
	end
end
F.commands.on = function()
	if loading() then return end
	db.off = nil
	reportSave(Store.RequestSave())
	if F.active then F.Say("already on for this account (nothing to reload).") return end
	if F.ElvUIEnabled() or IsAddOnLoaded("ElvUI") then
		F.Say("switched on for this account; it stays off while ElvUI is enabled.")
		return
	end
	F.Say("switched on for this account: type /reload to apply.")
end
F.commands.pad = function(rest)
	local on = rest == "on"
	if on ~= F.padMode then
		F.padMode = on
		if not (F.EditModeActive and F.EditModeActive()) then F.RequestApply() end
	end
	F.Say("pad layout " .. (F.padMode and "on" or "off") .. " (" .. F.ActiveLayoutName() .. ")")
end
F.commands.check = function()
	local missing = F.MissingGlobals and F.MissingGlobals() or {}
	F.Say(#missing == 0 and "every frame CoA Modern UI touches exists" or ("missing: " .. table.concat(missing, ", ")))
end

-- (attribute + Show); the switch itself runs in the bell's own run, like a typed « /coaui pad on ».
function F.SetPadMode(on)
	F.Command(on and "pad on" or "pad off")
end
