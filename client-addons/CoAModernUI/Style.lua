-- CoA Modern UI (build 2b): the look. Flat panels in the game's colours (dark stone, gold titles), our own small texture
-- (Interface\CoAModernUI\Media\Flat.tga, made by tools/make_media.py) and JetBrains Mono (Fonts\, SIL OFL 1.1)
-- for every font object CoA Modern UI owns. The game's frames are restyled in place: their art textures go to alpha 0 (alpha
-- survives the game's own SetTexture calls), nothing of the game's art is copied. Shared font objects are never changed:
-- CoA Modern UI makes its own (CoAModernUIFont*) and points only the texts of the frames it restyles at them.
local F = CoAModernUI
local Style = {}
F.Style = Style
local _G, pairs, ipairs, type = _G, pairs, ipairs, type
local CreateFrame, CreateFont, hooksecurefunc = CreateFrame, CreateFont, hooksecurefunc

Style.FONT = "Interface\\AddOns\\CoAModernUI\\Media\\Fonts\\JetBrainsMono-Regular.ttf"
Style.PROSE = "Interface\\AddOns\\CoAModernUI\\Media\\Fonts\\Inter-Regular.ttf"
Style.PROSE_BOLD = "Interface\\AddOns\\CoAModernUI\\Media\\Fonts\\Inter-SemiBold.ttf"
Style.FLAT = "Interface\\AddOns\\CoAModernUI\\Media\\Flat"
Style.BAR = Style.FLAT
Style.C = {
	panel = { 0.071, 0.078, 0.094, 0.94 },
	edge = { 0.212, 0.251, 0.329, 1 },
	gold = { 0.953, 0.824, 0.478 },
	text = { 0.933, 0.945, 0.965 },
	accent = { 0.133, 0.157, 0.204, 1 },
}

-- Inter for prose/Edit Mode labels; JetBrains Mono for HUD numbers, unit frames, cooldowns, and hotkeys.
Style.fonts = {}
local function font(name, size, flags, r, g, b, face)
	local f = CreateFont(name)
	f:SetFont(face or Style.FONT, size, flags or "")
	f:SetShadowColor(0, 0, 0, 0.85)
	f:SetShadowOffset(1, -1)
	if r then f:SetTextColor(r, g, b) end
	Style.fonts[name] = f
	return f
end
font("CoAModernUIFontSmall", 11, "", Style.C.text[1], Style.C.text[2], Style.C.text[3], Style.PROSE)
font("CoAModernUIFontNormal", 12, "", Style.C.text[1], Style.C.text[2], Style.C.text[3], Style.PROSE)
font("CoAModernUIFontTitle", 12, "", Style.C.gold[1], Style.C.gold[2], Style.C.gold[3], Style.PROSE_BOLD)
font("CoAModernUIFontNumber", 10, "OUTLINE", 1, 1, 1)
font("CoAModernUIFontHotKey", 10, "OUTLINE", 1, 1, 1)
font("CoAModernUIFontHotKeySmall", 8, "OUTLINE", 1, 1, 1)
font("CoAModernUIFontUnit", 10, "OUTLINE", 1, 1, 1)
font("CoAModernUIFontUnitSmall", 9, "OUTLINE", 1, 1, 1)
font("CoAModernUIFontCooldown", 14, "OUTLINE", 1, 0.92, 0.55)
font("CoAModernUIFontCooldownSmall", 10, "OUTLINE", 1, 0.92, 0.55)
font("CoAModernUIFontCast", 10, "OUTLINE", 0.84, 0.75, 0.65)
Style.DARK = { 0.08, 0.09, 0.11, 1 }

local BACKDROP = { bgFile = Style.FLAT, edgeFile = Style.FLAT, tile = false, edgeSize = 1,
	insets = { left = 1, right = 1, top = 1, bottom = 1 } }
Style.BACKDROP = BACKDROP

-- A flat panel frame (ours) under `anchorTop` / `anchorBottom` regions of a game frame.
function Style.Panel(parent, name)
	local p = CreateFrame("Frame", name, parent)
	p:SetBackdrop(BACKDROP)
	p:SetBackdropColor(Style.C.panel[1], Style.C.panel[2], Style.C.panel[3], Style.C.panel[4])
	p:SetBackdropBorderColor(Style.C.edge[1], Style.C.edge[2], Style.C.edge[3], Style.C.edge[4])
	p:EnableMouse(false)
	return p
end

function Style.Hide(name)
	local t = type(name) == "string" and _G[name] or name
	if t and t.SetAlpha then t:SetAlpha(0) end
	return t
end

-- TargetFrame_CheckFaction's UnitSelectionColor, PlayerFrame_OnUpdate's pulse, TargetofTarget_CheckDead's SetAlpha) cannot stay hidden at
-- alpha 0: it loses its picture instead (SetTexture(nil), as the cast bar's flash since build 2b). The game never sets those pictures again
-- (read in its FrameXML: only their colour, alpha and show state change). Look only: no position, no protected call.
function Style.Gone(name)
	local t = type(name) == "string" and _G[name] or name
	if t and t.SetTexture then t:SetTexture(nil) end
	if t and t.SetAlpha then t:SetAlpha(0) end
	return t
end

function Style.SetFont(name, obj)
	local fs = type(name) == "string" and _G[name] or name
	if fs and fs.SetFontObject then fs:SetFontObject(obj) end
end

local function bar(name)
	local b = _G[name]
	if b and b.SetStatusBarTexture then b:SetStatusBarTexture(Style.BAR) end
	return b
end

-- Unit frames (build 2): Units.lua owns them (player, target, target-of-target, focus, pet, party 1-4, boss 1-4); this is the entry the
-- hooks below and the suites call.
Style.done = {}
function Style.Unit(key)
	if F.Units and F.Units.DEFS[key] then return F.Units.Style(key) end
	return false
end

local styledHotkeys = setmetatable({}, { __mode = "k" })
local rangeIndicator = _G.RANGE_INDICATOR

local function whiteShortcut(fs)
	if not fs or (rangeIndicator and fs:GetText() == rangeIndicator) then return end
	local r, g, b, a = fs:GetTextColor()
	if math.abs(r - 0.6) < 0.001 and math.abs(g - 0.6) < 0.001 and math.abs(b - 0.6) < 0.001 then
		fs:SetTextColor(1, 1, 1, a)
	end
end

local function hotkey(b)
	local name = b and b:GetName()
	return name and _G[name .. "HotKey"]
end

local textSizes = setmetatable({}, { __mode = "k" })
local step = 0

local function sizeText(region, nativeSize)
	if not (region and region.GetFont and region.SetFont) then return end
	local path, size, flags = region:GetFont()
	if not (path and size and size > 0) then return end
	local old = textSizes[region]
	if nativeSize and old and old.nativeSize and old.step == step
		and (old.nativeChoice or nativeSize ~= old.nativeSize or (size == nativeSize and size ~= old.applied)) then
		-- A native menu choice takes effect immediately and survives routine
		-- refreshes. The next preset uses it as the new baseline.
		old.nativeChoice = true
		return
	end
	local base = nativeSize or (old and size == old.applied and path == old.path and old.base) or size
	local wanted = math.max(6, math.floor(base + step * 2 + 0.5))
	if size ~= wanted then region:SetFont(path, wanted, flags or "") end
	if not old then
		old = {}
		textSizes[region] = old
	end
	old.base, old.applied, old.path = base, wanted, path
	old.step, old.nativeSize, old.nativeChoice = step, nativeSize, nil
end

function Style.LayoutText(entries)
	local oldStep = step
	step = F.Layouts.Option(entries, "textstep", 2, -1, 1, 0)
	Style.textOffset = step * 2
	for _, name in ipairs({ "CoAModernUIFontUnit", "CoAModernUIFontUnitSmall" }) do sizeText(Style.fonts[name]) end
	for i = 1, _G.NUM_CHAT_WINDOWS or 1 do
		-- The native menu saves its choice even when it matches our displayed size.
		local saved = _G.GetChatWindowInfo and select(2, _G.GetChatWindowInfo(i))
		sizeText(_G["ChatFrame" .. i], type(saved) == "number" and saved > 0 and saved or nil)
	end
	return oldStep ~= step
end

local function stockShortcut(fs)
	if not fs then return end
	styledHotkeys[fs] = true
	whiteShortcut(fs)
end

local function poolShortcuts(buttons)
	for _, b in pairs(buttons or {}) do stockShortcut(b.HotKey) end
end

-- Action buttons: no square art, a 1-pixel edge, the icon trimmed, white outlined labels.
-- The icon is a texture of the button (ActionButtonTemplate's, anchored by its XML only: the game sets its picture, never its place).
local function button(b)
	if not b or b.CoAModernUIEdge then return end
	local name = b:GetName()
	local nt = b.GetNormalTexture and b:GetNormalTexture()
	if nt then nt:SetAlpha(0) end
	local icon = _G[name .. "Icon"]
	if icon then
		icon:SetTexCoord(0.08, 0.92, 0.08, 0.92)
		icon:ClearAllPoints()
		icon:SetPoint("TOPLEFT", b, "TOPLEFT", 1, -1)
		icon:SetPoint("BOTTOMRIGHT", b, "BOTTOMRIGHT", -1, 1)
	end
	Style.Gone(name .. "Border")
	Style.Hide(name .. "FloatingBG")
	local edge = CreateFrame("Frame", nil, b)
	edge:SetAllPoints(b)
	edge:SetFrameLevel(math.max(0, b:GetFrameLevel() - 1))
	edge:SetBackdrop(BACKDROP)
	edge:SetBackdropColor(Style.DARK[1], Style.DARK[2], Style.DARK[3], Style.DARK[4])
	edge:SetBackdropBorderColor(0, 0, 0, 1)
	b.CoAModernUIEdge = edge
	local key = hotkey(b)
	if key then
		local r, g, blue, a = key:GetTextColor()
		local small = name and (name:find("^ShapeshiftButton") or name:find("^PetActionButton") or name:find("^PossessButton"))
		key:SetFontObject(small and Style.fonts.CoAModernUIFontHotKeySmall or Style.fonts.CoAModernUIFontHotKey)
		if small then
			key:ClearAllPoints()
			key:SetPoint("TOPRIGHT", b, "TOPRIGHT", -1, -2)
			key:SetWidth(28)
			key:SetJustifyH("RIGHT")
		end
		key:SetTextColor(r, g, blue, a)
		stockShortcut(key)
	end
	Style.SetFont(name .. "Count", Style.fonts.CoAModernUIFontNumber)
	Style.SetFont(name .. "Name", Style.fonts.CoAModernUIFontHotKey)
end
Style.Button = button

-- Build 2: the stance, possess and pet buttons get the same flat look.
Style.BUTTON_SETS = { "ActionButton", "BonusActionButton", "MultiBarBottomLeftButton", "MultiBarRightButton", "ShapeshiftButton",
	"PossessButton", "PetActionButton" }
function Style.Buttons()
	for _, set in ipairs(Style.BUTTON_SETS) do
		for i = 1, 12 do button(_G[set .. i]) end
	end
	-- These buttons already use an outlined stock hotkey and a shadowed white macro name.
	for _, set in ipairs({ "MultiBarBottomRightButton", "MultiBarLeftButton" }) do
		for i = 1, 12 do stockShortcut(_G[set .. i .. "HotKey"]) end
	end
	-- Vehicle buttons inherit the stock action-button range timer and keep their stock style.
	for i = 1, (_G.VEHICLE_MAX_ACTIONBUTTONS or 6) do
		stockShortcut(_G["VehicleMenuBarActionButton" .. i .. "HotKey"])
	end
	local class, extra = _G.CoAMultiCastActionBarFrame, _G.ExtraActionBar
	if class then poolShortcuts(class.Buttons) end
	if extra then poolShortcuts(extra.ButtonsByID) end
	for fs in pairs(styledHotkeys) do sizeText(fs) end
end

-- The main bar's art (gryphons, the long strip, the XP and reputation bar frames); the bars themselves are flat. The page number
-- and the page arrows stay (build 1b): Frames.MainBar docks them beside bar 1.
Style.BAR_ART = { "MainMenuBarLeftEndCap", "MainMenuBarRightEndCap", "MainMenuBarTexture0", "MainMenuBarTexture1",
	"MainMenuBarTexture2", "MainMenuBarTexture3", "MainMenuXPBarTexture0", "MainMenuXPBarTexture1",
	"MainMenuXPBarTexture2", "MainMenuXPBarTexture3", "MainMenuMaxLevelBar0", "MainMenuMaxLevelBar1", "MainMenuMaxLevelBar2",
	"MainMenuMaxLevelBar3", "BonusActionBarTexture0", "BonusActionBarTexture1", "ReputationWatchBarTexture0",
	"ReputationWatchBarTexture1", "ReputationWatchBarTexture2", "ReputationWatchBarTexture3", "ReputationXPBarTexture0",
	"ReputationXPBarTexture1", "ReputationXPBarTexture2", "ReputationXPBarTexture3" }
-- build 2: the stance, possess and pet bar strips (Frames.STRIP_ART lists the same names for /coaui check)
for _, n in ipairs({ "ShapeshiftBarLeft", "ShapeshiftBarMiddle", "ShapeshiftBarRight", "PossessBackground1", "PossessBackground2",
	"SlidingActionBarTexture0", "SlidingActionBarTexture1" }) do Style.BAR_ART[#Style.BAR_ART + 1] = n end
function Style.MainBarArt()
	for _, n in ipairs(Style.BAR_ART) do Style.Hide(n) end
	bar("MainMenuExpBar")
	if ReputationWatchStatusBar then bar("ReputationWatchStatusBar") end
end

-- The cast bars (player, target, focus, pet): no border, shield, flash or spark art, a flat panel, our bar texture and font. A shield
-- the game shows (a cast that cannot be interrupted) turns the panel's edge red in Style.CastShield (the game's art is not shown).
-- 1-unit black border on his dark backdrop, the bar 0.31 grey (0.78 0.25 0.25 for a cast that cannot be interrupted), the spell's name on
-- the left and the time left on the right, 0.84 0.75 0.65 size 10): the panel is that border (all four bars); the player's bar gets the
-- icon's square and the two texts (ours; the game's centred text goes). Placed by the layout (Frames.SPECS.cast: the bar in its box).
Style.CAST_BARS = { "CastingBarFrame", "TargetFrameSpellBar", "FocusFrameSpellBar", "PetCastingBarFrame" }
Style.CAST_COLOUR = { 0.31, 0.31, 0.31 }
Style.CAST_LOCKED = { 0.78, 0.25, 0.25 }
function Style.Cast(name)
	name = name or "CastingBarFrame"
	local c = _G[name]
	if not c then return false end
	Style.Hide(name .. "Border")
	Style.Hide(name .. "BorderShield")
	Style.Hide(name .. "Spark")
	local flash = _G[name .. "Flash"]
	if flash and flash.SetTexture then flash:SetTexture(nil) end
	c:SetStatusBarTexture(Style.BAR)
	Style.SetFont(name .. "Text", name == "CastingBarFrame" and Style.fonts.CoAModernUIFontNormal or Style.fonts.CoAModernUIFontSmall)
	if not c.CoAModernUIPanel then
		local p = CreateFrame("Frame", nil, c)
		p:SetBackdrop(BACKDROP)
		p:SetBackdropColor(Style.DARK[1], Style.DARK[2], Style.DARK[3], Style.DARK[4])
		p:SetBackdropBorderColor(0, 0, 0, 1)
		p:EnableMouse(false)
		p:SetFrameLevel(math.max(0, c:GetFrameLevel() - 1))
		p:SetPoint("TOPLEFT", c, "TOPLEFT", -1, 1)
		p:SetPoint("BOTTOMRIGHT", c, "BOTTOMRIGHT", 1, -1)
		c.CoAModernUIPanel = p
	end
	if name == "CastingBarFrame" and not c.CoAModernUIIcon then
		local box = CreateFrame("Frame", "CoAModernUICastIcon", c)   -- named: the overlap checks read it as part of the cast bar
		box:SetBackdrop(BACKDROP)
		box:SetBackdropColor(Style.DARK[1], Style.DARK[2], Style.DARK[3], Style.DARK[4])
		box:SetBackdropBorderColor(0, 0, 0, 1)
		box:EnableMouse(false)
		box:SetSize(18, 18)
		box:SetPoint("TOPRIGHT", c, "TOPLEFT", -2, 1)
		local icon = box:CreateTexture(nil, "ARTWORK")
		icon:SetTexCoord(0.08, 0.92, 0.08, 0.92)
		icon:SetPoint("TOPLEFT", box, "TOPLEFT", 1, -1)
		icon:SetPoint("BOTTOMRIGHT", box, "BOTTOMRIGHT", -1, 1)
		local nameT = c:CreateFontString(nil, "OVERLAY")
		nameT:SetFontObject(Style.fonts.CoAModernUIFontCast)
		nameT:SetPoint("LEFT", c, "LEFT", 4, 0)
		nameT:SetJustifyH("LEFT")
		local timeT = c:CreateFontString(nil, "OVERLAY")
		timeT:SetFontObject(Style.fonts.CoAModernUIFontCast)
		timeT:SetPoint("RIGHT", c, "RIGHT", -4, 0)
		timeT:SetJustifyH("RIGHT")
		c.CoAModernUIIcon, c.CoAModernUIIconBox, c.CoAModernUIName, c.CoAModernUITime = icon, box, nameT, timeT
	end
	if c.CoAModernUIName then Style.Hide(name .. "Text") end
	return true
end
function Style.CastShield()
	for _, name in ipairs(Style.CAST_BARS) do
		local c, sh = _G[name], _G[name .. "BorderShield"]
		if c and c.CoAModernUIPanel and sh and sh.IsShown then
			local red = sh:IsShown()
			c.CoAModernUIPanel:SetBackdropBorderColor(red and 0.85 or 0, red and 0.2 or 0, red and 0.2 or 0, 1)
		end
	end
end
-- 2h: the player's cast bar: the spell's name (the game's own text), the time left, the spell's icon (the picture the game puts in its
-- own hidden icon), his grey while casting (red-brown when it cannot be interrupted). Look only, on our regions and the bar's colour: runs
-- in a fight (the updater, 10 times a second, and after each of the game's cast events).
function Style.CastTick()
	local c = _G.CastingBarFrame
	if not (c and c.CoAModernUIName) then return end
	if not c:IsVisible() then return end
	local gt = _G.CastingBarFrameText
	c.CoAModernUIName:SetText((gt and gt.GetText and gt:GetText()) or "")
	local lo, hi = c:GetMinMaxValues()
	local v = c:GetValue() or 0
	local left
	if c.casting then left = (hi or 0) - v elseif c.channeling then left = v - (lo or 0) end
	c.CoAModernUITime:SetText((left and left > 0) and string.format("%.1f", left) or "")
	local gi = _G.CastingBarFrameIcon
	local tex = gi and gi.GetTexture and gi:GetTexture()
	if tex ~= c.CoAModernUIIconTex then c.CoAModernUIIconTex = tex c.CoAModernUIIcon:SetTexture(tex) end
	if c.casting or c.channeling then
		local sh = _G.CastingBarFrameBorderShield
		local col = (sh and sh.IsShown and sh:IsShown()) and Style.CAST_LOCKED or Style.CAST_COLOUR
		c:SetStatusBarColor(col[1], col[2], col[3])
	end
end

-- Re-hide art the game swaps back in (vehicle art, elite dragons, cast-bar looks). Cosmetic only: no position, no protected call.
-- done from a hook (it may fire in a fight after an in-combat reload, or before the character's saved « off » is read): it only
-- asks for the apply, which waits for the store, for the end of the fight and for CoA Modern UI being on.
local function builtFrame(self)
	if not (self and F.Units) then return false end
	for _, st in pairs(F.Units.state) do if st.frame == self then return true end end
	return false
end
function Style.InstallHooks()
	if Style.hooked then return end
	Style.hooked = true
	local function again(key)
		return function()
			if not F.active then return end
			if F.Units and F.Units.state[key] then Style.Unit(key) else F.RequestApply() end
		end
	end
	if type(_G.PlayerFrame_ToPlayerArt) == "function" then hooksecurefunc("PlayerFrame_ToPlayerArt", again("player")) end
	if type(_G.PlayerFrame_ToVehicleArt) == "function" then hooksecurefunc("PlayerFrame_ToVehicleArt", again("player")) end
	if type(_G.TargetFrame_CheckClassification) == "function" then
		hooksecurefunc("TargetFrame_CheckClassification", function(self)
			if F.active and builtFrame(self) then Style.Hide((self:GetName() or "") .. "TextureFrameTexture") end
		end)
	end
	if type(_G.CastingBarFrame_SetLook) == "function" then
		hooksecurefunc("CastingBarFrame_SetLook", function()
			if not F.active then return end
			if _G.CastingBarFrame and _G.CastingBarFrame.CoAModernUIPanel then Style.Cast() else F.RequestApply() end   -- the panel is made by the apply
		end)
	end
	local function shortcutColour(b)
		local fs = F.active and hotkey(b)
		if fs and styledHotkeys[fs] then whiteShortcut(fs) end
	end
	if type(_G.ActionButton_Update) == "function" then
		hooksecurefunc("ActionButton_Update", function(self)
			if F.active and self and self.CoAModernUIEdge then
				local nt = self:GetNormalTexture()
				if nt then nt:SetAlpha(0) end
			end
			shortcutColour(self)
		end)
	end
	-- After the stock range timer, replace its neutral grey and keep its red warning.
	if type(_G.ActionButton_OnUpdate) == "function" then
		hooksecurefunc("ActionButton_OnUpdate", shortcutColour)
	end
	local class, extra = _G.CoAMultiCastActionBarFrame, _G.ExtraActionBar
	if class and type(class.Update) == "function" then
		hooksecurefunc(class, "Update", function(bar)
			if F.active then poolShortcuts(bar.Buttons) end
		end)
	end
	if extra and type(extra.GetAvailableActionSlot) == "function" then
		hooksecurefunc(extra, "GetAvailableActionSlot", function(bar)
			if F.active then poolShortcuts(bar.ButtonsByID) end
		end)
	end
	-- Build 2: the pet and stance buttons get a new normal texture whenever the game updates them; our alpha goes back on.
	local function renormal(set, n)
		return function()
			if not F.active then return end
			for i = 1, n do
				local b = _G[set .. i]
				local nt = b and b.CoAModernUIEdge and b:GetNormalTexture()
				if nt then nt:SetAlpha(0) end
			end
		end
	end
	if type(_G.PetActionBar_Update) == "function" then hooksecurefunc("PetActionBar_Update", renormal("PetActionButton", 10)) end
	if type(_G.ShapeshiftBar_UpdateState) == "function" then hooksecurefunc("ShapeshiftBar_UpdateState", renormal("ShapeshiftButton", 10)) end
	-- a cast bar's shield (a cast that cannot be interrupted) shows on the panel's edge, ours (build 2)
	if type(_G.CastingBarFrame_OnEvent) == "function" then
		hooksecurefunc("CastingBarFrame_OnEvent", function() if F.active then Style.CastShield() Style.CastTick() end end)
	end
	if F.Units then F.Units.InstallHooks() end
	if F.Cooldowns then F.Cooldowns.InstallHooks() end
end

function Style.All(refreshUnits)
	if F.Units then F.Units.All(refreshUnits) end
	Style.Buttons()
	Style.MainBarArt()
	for _, name in ipairs(Style.CAST_BARS) do Style.Cast(name) end
	if F.Cooldowns then F.Cooldowns.All() end
end
