-- CoA Modern UI (build 2h): the unit frames. Player, target, target-of-target, focus, pet, party 1-4 and boss 1-4 stay the GAME'S OWN frames
-- (their secure templates, their events, their clicks and menus, Ascension's hooks), and the game's own bars inside them keep the game's
-- anchors: the game re-points and re-sizes them itself, in a fight too (TargetFrame_CheckClassification at a target change, TargetFrame.lua
-- :319-322; PlayerFrame_ToVehicleArt / _ToPlayerArt, PlayerFrame.lua:351-360 / :418-421), so nothing of ours is ever put on them.
-- rebuilt from its numbers in our own code, nothing of ElvUI's code, media or name):
--   * ONE BLOCK per frame, ours, drawn on the game's frame: the health bar box and the power bar box under it, each with a 1-unit black
--     border (the boxes share their border line and the player and target fills touch), the player's second power bar (Ascension's mana strip of a class whose main
--     270 x 54 with a 10-high power box; pet and target of target 130 x 36 with a 7-high one; party 128 x 36 inside the game's party frame.
--     The block's bars are OUR status bars (flat texture, one flat colour: « no degradé ever »): they show the values the game puts in its own
--     bars (mirrored at every game update of a health bar and 10 times a second), and the game's bars are drawn at alpha 0 under them.
--     alpha). The player and target use a centred name and level on the health bar. The other shown names use the unit's class /
--     reaction colour too, with the level in the game's difficulty colour where shown.
--     tapped mob grey-blue; its track the bar's colour x 0.35; the power bar in its power's colour (mana 0.31 0.45 0.63, rage, focus,
--     energy, runic power), its track x 0.35.
--     coloured by value (green at full); the player's power text at the right of the power strip: the alternate mana value, then « - » and the main power's value when
--     it is above 0. The power values are white and outlined for contrast against the fill and the track. An
--     empty power shows nothing (2g). Dead / Ghost / Offline in the health text's place.
-- Everything that CREATES something or touches a protected frame runs in the apply worker, out of combat (Style.All -> Units.All); the size
-- and click area of the game's frames are set by the layout (Frames.lua, apply.unit). What runs in combat is look only, on frames of OURS:
-- values, colours, texts, and the place of our boxes (the mana strip comes and goes).
local F = CoAModernUI
local Style = F.Style
local Units = {}
F.Units = Units
local _G, pairs, ipairs, type, floor, format, min, max = _G, pairs, ipairs, type, math.floor, string.format, math.min, math.max
local CreateFrame, InCombatLockdown, hooksecurefunc = CreateFrame, InCombatLockdown, hooksecurefunc
-- 2g: the game's level colours (UIParent.lua GetQuestDifficultyColor), captured HERE at load like the class colours below (a later read
local GetQuestDifficultyColor = _G.GetQuestDifficultyColor
local UnitAffectingCombat, IsResting = _G.UnitAffectingCombat, _G.IsResting
local GetTime = _G.GetTime
-- 2h: the power type of the unit a power bar shows (its colour), captured at load as above
local UnitPowerType = _G.UnitPowerType

-- 36, power 7). `alt`: the player's mana strip on top. Party: inside the game's party frame (128 wide; the game stacks those frames itself).
Units.SHAPES = {
	big = { w = 270, h = 56, power = 13, alt = 10 },
	small = { w = 130, h = 36, power = 7 },
	party = { w = 128, h = 36, power = 7 },
}
Units.BORDER = { 0, 0, 0, 1 }
Units.EDGE = { edgeFile = "Interface\\AddOns\\CoAModernUI\\Media\\Flat", edgeSize = 1 }
Units.TRACK_MULT = 0.22
Units.HEALTH = { 0.30, 0.33, 0.38 }
Units.HEALTH_STOPS = { { 1, 0, 0 }, { 1, 1, 0 }, Units.HEALTH }
-- the health TEXT by value: 0.69 0.31 0.31 at 0, 0.65 0.63 0.35 at half, 0.33 0.59 0.33 at full (his « 2.4K » read 549654 at full)
Units.TEXT_STOPS = { { 0.69, 0.31, 0.31 }, { 0.65, 0.63, 0.35 }, { 0.33, 0.59, 0.33 } }
Units.TAPPED = { 0.55, 0.57, 0.61 }
Units.POWER = { [0] = { 0.31, 0.45, 0.63 }, [1] = { 0.78, 0.25, 0.25 }, [2] = { 0.71, 0.43, 0.27 }, [3] = { 0.65, 0.63, 0.35 },
	[6] = { 0, 0.82, 1 } }
Units.MANA = Units.POWER[0]
-- free on each side for the health value. A name that does not fit the centred area first gets the WIDER area (2g3's rule: from the bar's
-- left to the value, left-justified); only a name that still does not fit at 10 is shortened (« .. »), the full name its tooltip.
Units.NAME_SIZES = { 11, 10 }
Units.NAME_SIDE = 44
Units.TEXT_INSET = 3

-- Class colours: the client's own table, copied ONCE here, at load (this file runs as part of the game's interface, before any add-on).
-- Later reads of RAID_CLASS_COLORS would read a table add-ons write into (ElvUI, Details...), and a read of a variable an add-on
Units.CLASSCOLORS = {}
if type(_G.RAID_CLASS_COLORS) == "table" then
	for class, c in pairs(_G.RAID_CLASS_COLORS) do
		if type(c) == "table" and type(c.r) == "number" then Units.CLASSCOLORS[class] = { c.r, c.g, c.b } end
	end
end
-- « Deathguard Salt » and « Wolf » read 49ad49)
local REACT = { hostile = { 0.78, 0.25, 0.25 }, unfriendly = { 0.78, 0.25, 0.25 }, neutral = { 0.85, 0.77, 0.36 },
	friendly = { 0.29, 0.68, 0.30 }, tapped = Units.TAPPED }
Units.REACT = REACT

-- ---------------------------------------------------------------------------------------------------------------------------
-- What each frame is made of (the names are the client's own: PlayerFrame.xml, TargetFrame.xml, PetFrame.xml, PartyFrameTemplates.xml).
-- shape: Units.SHAPES. layout: where the texts go (« player »: name centred, health left, power right; « target »: name centred, health right;
-- « pet »: name centred only; « party »: name left, health right). text « none »: no number.
-- ---------------------------------------------------------------------------------------------------------------------------
Units.DEFS = {}
Units.ORDER = {}
local function def(key, d)
	d.key = key
	Units.DEFS[key] = d
	Units.ORDER[#Units.ORDER + 1] = key
end
local function framed(prefix)       -- the target-like frames: the texts live in $parentTextureFrame
	local t = prefix .. "TextureFrame"
	return { frame = prefix, portrait = prefix .. "Portrait", hp = prefix .. "HealthBar", mp = prefix .. "ManaBar",
		hpText = t .. "HealthBarText", mpText = t .. "ManaBarText", name = t .. "Name", level = t .. "LevelText", dead = t .. "DeadText",
		art = { t .. "Texture", prefix .. "Flash", prefix .. "Background", prefix .. "NameBackground", t .. "HighLevelTexture" },
		-- TargetFrame_CheckFaction (its 4-value SetVertexColor(UnitSelectionColor(unit)) sets its alpha to 1): it loses its picture
		gone = { prefix .. "NameBackground" },
		shape = "big", layout = "target", text = "full" }
end
def("player", { frame = "PlayerFrame", unit = "player", portrait = "PlayerPortrait", hp = "PlayerFrameHealthBar",
	mp = "PlayerFrameManaBar", hpText = "PlayerFrameHealthBarText", mpText = "PlayerFrameManaBarText", name = "PlayerName",
	level = "PlayerLevelText", text = "full", extraBar1 = "PlayerFrameEnergyBar", extraBar2 = "PlayerFrameRageBar",
	alt = "PlayerFrameAlternateManaBar",   -- 2g (AlternatePowerBar.xml): its parts are $parentBorder / Background / Text
	shape = "big", layout = "player",
	art = { "PlayerFrameTexture", "PlayerFrameVehicleTexture", "PlayerStatusTexture", "PlayerFrameFlash", "PlayerAttackBackground",
		"PlayerFrameBackground" },
	-- 2g2: the resting / combat glow over the frame (UI-Player-Status): PlayerFrame_UpdateStatus gives it alpha 1 (a 4-value
	-- SetVertexColor) and PlayerFrame_OnUpdate pulses its alpha (PlayerFrame.lua:469 / :507 / :516): it loses its picture
	gone = { "PlayerStatusTexture" },
	-- 2g3 / 2g4: the state icon's glows and the stock « zzz » / crossed-swords icons (UI-StateIcon, shaded) lose their pictures; a flat
	stateCue = true,
	cueGone = { "PlayerRestGlow", "PlayerAttackGlow", "PlayerRestIcon", "PlayerAttackIcon" } })
do
	local d = framed("TargetFrame") d.unit = "target" def("target", d)
	d = framed("TargetFrameToT") d.unit = "targettarget" d.text = "none" d.level = nil d.shape = "small" d.layout = "pet"
	d.portrait = "TargetFrameToTPortrait" d.art = { "TargetFrameToTTextureFrameTexture", "TargetFrameToTBackground" }
	d.gone = { "TargetFrameToTBackground" }   -- 2g2: TargetofTarget_CheckDead sets its alpha back (TargetFrame.lua:817 / :820): a dark slab
	d.hpText, d.mpText = nil, nil
	def("tot", d)
	d = framed("FocusFrame") d.unit = "focus" def("focus", d)
	d = framed("FocusFrameToT") d.unit = "focus-target" d.text = "none" d.level = nil d.shape = "small" d.layout = "pet"
	d.portrait = "FocusFrameToTPortrait" d.art = { "FocusFrameToTTextureFrameTexture", "FocusFrameToTBackground" }
	d.gone = { "FocusFrameToTBackground" }   -- 2g2: as the target's
	d.hpText, d.mpText = nil, nil
	def("fot", d)
end
def("pet", { frame = "PetFrame", unit = "pet", portrait = "PetPortrait", hp = "PetFrameHealthBar", mp = "PetFrameManaBar",
	hpText = "PetFrameHealthBarText", mpText = "PetFrameManaBarText", name = "PetName", text = "none", shape = "small", layout = "pet",
	art = { "PetFrameTexture", "PetFrameFlash" },
	-- 2g2: the pet's attack-mode glow (UI-Player-AttackStatus, PetFrame.xml:131), shown with a 4-value SetVertexColor (PetFrame.lua:95 / :124)
	gone = { "PetAttackModeTexture" },
	cues = { { "PetAttackModeTexture", { 1.0, 0.0, 0.0 } } } })
for i = 1, 4 do
	local p = "PartyMemberFrame" .. i
	def("party" .. i, { frame = p, unit = "party" .. i, portrait = p .. "Portrait", hp = p .. "HealthBar", mp = p .. "ManaBar",
		hpText = p .. "HealthBarText", mpText = p .. "ManaBarText", name = p .. "Name", text = "full", shape = "party", layout = "party",
		art = { p .. "Texture", p .. "Flash", p .. "VehicleTexture", p .. "Background" } })
	local b = framed("Boss" .. i .. "TargetFrame")
	b.unit = "boss" .. i
	def("boss" .. i, b)
end
Units.FRAMES = {}
for key, d in pairs(Units.DEFS) do Units.FRAMES[key] = d.frame end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Pure helpers (the suites drive these directly).
-- ---------------------------------------------------------------------------------------------------------------------------
function Units.Short(n)
	n = n or 0
	if n >= 1000000 then return format("%.1fM", n / 1000000) end
	if n >= 1000 then return format("%.1fK", n / 1000) end
	return format("%d", n)
end
Units.Abbr = Units.Short

-- The text on a health bar. Nothing is guessed: a unit that is not there gives "".
function Units.HealthText(style, cur, maxv, dead, ghost, offline)
	if style == "none" then return "" end
	if offline then return "Offline" end
	if ghost then return "Ghost" end
	if dead then return "Dead" end
	if not maxv or maxv <= 0 then return "" end
	return Units.Short(cur)
end

-- 2g (lead, #10 / #11 / #15): an empty or zero power bar says nothing (no « 0 »).
function Units.PowerText(style, cur, maxv)
	if style ~= "full" or not maxv or maxv <= 0 or not cur or cur <= 0 then return "" end
	return Units.Short(cur)
end

-- 2h: a colour « by value »: three stops at 0, half and full; one flat colour for the share v (0..1)
function Units.ByValue(stops, v)
	if type(v) ~= "number" or v ~= v then v = 0 end
	if v < 0 then v = 0 elseif v > 1 then v = 1 end
	local a, b, t
	if v <= 0.5 then a, b, t = stops[1], stops[2], v * 2 else a, b, t = stops[2], stops[3], (v - 0.5) * 2 end
	return a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t, a[3] + (b[3] - a[3]) * t
end
local function hex(r, g, b) return format("%02x%02x%02x", floor(r * 255 + 0.5), floor(g * 255 + 0.5), floor(b * 255 + 0.5)) end
function Units.Coloured(text, r, g, b)
	if text == "" then return "" end
	return "|cff" .. hex(r, g, b) .. text .. "|r"
end

-- 2g: the level as plain text (no badge): « 19 » in the game's difficulty colour, « ?? » in red for a skull, « + » for an elite.
function Units.LevelColour(level)
	if not level or level <= 0 then return 1, 0.1, 0.1 end
	local c = type(GetQuestDifficultyColor) == "function" and GetQuestDifficultyColor(level)
	if type(c) == "table" and type(c.r) == "number" then return c.r, c.g, c.b end
	return 1, 0.82, 0
end
function Units.LevelText(unit)
	local level = _G.UnitLevel and _G.UnitLevel(unit)
	if type(level) ~= "number" then return "" end
	local cl = _G.UnitClassification and _G.UnitClassification(unit)
	local s = level > 0 and tostring(level) or "??"
	if level > 0 and (cl == "elite" or cl == "rareelite" or cl == "worldboss") then s = s .. "+" end
	return Units.Coloured(s, Units.LevelColour(level))
end

-- 2g: the largest of Units.NAME_SIZES at which « Name level » fits `width`; only when it does not fit at the smallest does the name get
-- shorter (whole characters, « .. » after it; the level stays whole). Returns the size and the name shown. Look only (our own font string).
function Units.FitName(fs, name, level, width)
	local sep = (level ~= "" and " " or "")
	local size
	for _, s in ipairs(Units.NAME_SIZES) do
		size = s + (Style.textOffset or 0)
		fs:SetFont(Style.FONT, size, "OUTLINE")
		fs:SetText(name .. sep .. level)
		if (fs:GetStringWidth() or 0) <= width then return size, name end
	end
	local n = #name
	while n > 1 do
		n = n - 1
		local nb = name:byte(n + 1)
		while n > 1 and nb and nb >= 0x80 and nb < 0xC0 do n = n - 1 nb = name:byte(n + 1) end   -- never inside a UTF-8 character
		local short = name:sub(1, n) .. ".."
		fs:SetText(short .. sep .. level)
		if (fs:GetStringWidth() or 0) <= width then return size, short end
	end
	return size, name
end

-- The NAME's colour: class colour for a player, reaction colour for anything else; nil when the unit is not there.
function Units.ColourFor(unit)
	if not unit or not _G.UnitExists or not _G.UnitExists(unit) then return nil end
	if _G.UnitIsPlayer and _G.UnitIsPlayer(unit) then
		local _, class = _G.UnitClass(unit)
		local c = class and Units.CLASSCOLORS[class]
		if c then return c[1], c[2], c[3] end
	end
	if _G.UnitIsTapped and _G.UnitIsTapped(unit) and not (_G.UnitIsTappedByPlayer and _G.UnitIsTappedByPlayer(unit)) then
		local t = REACT.tapped return t[1], t[2], t[3]
	end
	local r = _G.UnitReaction and _G.UnitReaction(unit, "player")
	local c
	if not r then c = REACT.neutral
	elseif r <= 2 then c = REACT.hostile elseif r == 3 then c = REACT.unfriendly elseif r == 4 then c = REACT.neutral else c = REACT.friendly end
	return c[1], c[2], c[3]
end

-- 2h: the health BAR's colour: by value (Units.HEALTH_STOPS); a mob another player tapped: Units.TAPPED.
function Units.HealthColour(unit, cur, maxv)
	if unit and _G.UnitIsTapped and _G.UnitIsTapped(unit) and not (_G.UnitIsTappedByPlayer and _G.UnitIsTappedByPlayer(unit)) then
		return Units.TAPPED[1], Units.TAPPED[2], Units.TAPPED[3]
	end
	return Units.ByValue(Units.HEALTH_STOPS, (maxv and maxv > 0) and (cur or 0) / maxv or 0)
end
function Units.PowerColour(unit)
	local t = unit and type(UnitPowerType) == "function" and UnitPowerType(unit)
	local c = Units.POWER[t or 0] or Units.MANA
	return c[1], c[2], c[3]
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Building (apply worker only: it creates frames and fonts of ours on the game's frames).
-- ---------------------------------------------------------------------------------------------------------------------------
Units.state = {}          -- key -> { frame, d, shape, hp / mp / alt (the game's bars), block, boxes, bars, texts, cue }
Units.byBar = {}          -- the game's health bar -> its state (the game's update hook finds it here)

local function G(n) return n and _G[n] end

-- One box: our frame with the 1-unit black border, our status bar inside it (flat), its track (the bar's colour x 0.35) under the fill.
local function makeBox(parent, level, topInset)
	local box = CreateFrame("Frame", nil, parent)
	box:SetBackdrop(Units.EDGE)
	box:SetBackdropBorderColor(Units.BORDER[1], Units.BORDER[2], Units.BORDER[3], Units.BORDER[4])
	box:EnableMouse(false)
	box:SetFrameLevel(level)
	local bar = CreateFrame("StatusBar", nil, box)
	bar:SetStatusBarTexture(Style.BAR)
	bar:SetPoint("TOPLEFT", box, "TOPLEFT", 1, -(topInset or 1))
	bar:SetPoint("BOTTOMRIGHT", box, "BOTTOMRIGHT", -1, 1)
	bar:EnableMouse(false)
	bar:SetFrameLevel(level + 1)
	local track = bar:CreateTexture(nil, "BACKGROUND")
	track:SetTexture(Style.FLAT)
	track:SetAllPoints(bar)
	box.bar, box.track = bar, track
	bar:SetMinMaxValues(0, 1) bar:SetValue(0)
	return box
end

local function build(key, d, frame)
	local hp = G(d.hp)
	if not hp then return nil end
	local shape = Units.SHAPES[d.shape] or Units.SHAPES.small
	local st = { frame = frame, d = d, shape = shape, hp = hp, mp = G(d.mp), alt = d.alt and G(d.alt) }
	-- the game's own bars take the mouse (TextStatusBar's OnMouseUp clicks their frame, PlayerFrame.xml:421 / :447; the pet's OnEnter): at
	-- alpha 0 under our block they would still answer where they hang (the stock power bar runs 10 units under the 54-unit block, over the
	-- target's aura row). The block's frame takes the clicks; the stock bars' mouse goes off (out of combat: the apply builds this)
	for _, n in ipairs({ d.hp, d.mp, d.extraBar1, d.extraBar2, d.alt }) do
		local b = G(n)
		if b and b.EnableMouse then b:EnableMouse(false) end
	end
	local level = (frame:GetFrameLevel() or 1) + 2
	st.hBox = makeBox(frame, level)
	-- The health box overlaps the power box by one unit. Extend the power fill to
	-- the top of its box so it covers the shared edge, keeping the outside border.
	local flushPower = (key == "player" or key == "target") and 0 or 1
	st.pBox = makeBox(frame, level, flushPower)
	if st.alt and shape.alt then st.aBox = makeBox(frame, level) end
	st.bar, st.pbar, st.abar = st.hBox.bar, st.pBox.bar, st.aBox and st.aBox.bar
	-- the texts: on our health bar (a frame of ours over the game's frame, on its strata)
	local host = st.bar
	local function text(obj, parent)
		local fs = (parent or host):CreateFontString(nil, "OVERLAY")
		fs:SetFontObject(obj)
		return fs
	end
	local L = d.layout
	if d.text ~= "none" then
		st.hpT = text(Style.fonts.CoAModernUIFontUnit)
		if L == "player" then
			st.hpT:SetPoint("LEFT", host, "LEFT", Units.TEXT_INSET, 0) st.hpT:SetJustifyH("LEFT")
			st.pwT = text(Style.fonts.CoAModernUIFontUnitSmall, st.pbar)
			st.pwT:SetPoint("RIGHT", st.pbar, "RIGHT", -Units.TEXT_INSET, 0) st.pwT:SetJustifyH("RIGHT")
		else
			st.hpT:SetPoint("RIGHT", host, "RIGHT", -Units.TEXT_INSET, 0) st.hpT:SetJustifyH("RIGHT")
		end
	end
	-- Name and tooltip on the health bar for every unit block.
	do
		st.nameT = text(Style.fonts.CoAModernUIFontUnit)
		st.nameT:SetPoint("CENTER", host, "CENTER", 0, 0)
		-- Show full-name tooltip via the secure unit frame's hover hooks so clicks are never intercepted.
		if frame and frame.HookScript then
			frame:HookScript("OnEnter", function(self)
				if GameTooltip and st.nameFull and st.nameShown and st.nameShown ~= st.nameFull then
					if GameTooltip:IsOwned(self) then
						GameTooltip:AddLine(st.nameFull, 1, 0.88, 0.35)
						GameTooltip:Show()
					else
						GameTooltip:SetOwner(self, "ANCHOR_TOP")
						GameTooltip:SetText(st.nameFull)
						GameTooltip:Show()
					end
				end
			end)
			frame:HookScript("OnLeave", function(self)
				if GameTooltip and GameTooltip:IsOwned(self) then GameTooltip:Hide() end
			end)
		end
	end
	-- 2g3: the flat state cue (a small square at the health bar's top right; shown by Units.Cue)
	if d.cues or d.stateCue then
		local cue = st.bar:CreateTexture(nil, "OVERLAY")
		cue:SetTexture(Style.FLAT)
		cue:SetSize(6, 6)
		cue:SetPoint("TOPRIGHT", st.bar, "TOPRIGHT", -2, -2)
		cue:Hide()
		st.cue = cue
	end
	Units.state[key] = st
	Units.Layout(st)
	Units.byBar[hp] = st
	return st
end

-- 2h: the boxes' places in the block (the block = the frame's top-left corner, the shape's width): the mana strip on top when the game
-- shows the player's second power bar, the health box, the power box at the bottom; neighbours share their border line. Our own frames
-- only: also in a fight (the strip comes and goes with the player's power type).
function Units.Layout(st)
	local sh = st.shape
	local withAlt = st.aBox and st.alt and st.alt:IsShown() and true or false
	if st.laidAlt == withAlt and st.laid then return end
	st.laid, st.laidAlt = true, withAlt
	local W, H = sh.w, sh.h
	local top = 0
	if st.aBox then
		if withAlt then
			st.aBox:ClearAllPoints()
			st.aBox:SetPoint("TOPLEFT", st.frame, "TOPLEFT", 0, 0)
			st.aBox:SetSize(W, sh.alt)
			st.aBox:Show()
			top = sh.alt - 1
		else
			st.aBox:Hide()
		end
	end
	st.hBox:ClearAllPoints()
	st.hBox:SetPoint("TOPLEFT", st.frame, "TOPLEFT", 0, -top)
	st.hBox:SetSize(W, H - top - sh.power + 1)
	st.pBox:ClearAllPoints()
	st.pBox:SetPoint("TOPLEFT", st.frame, "TOPLEFT", 0, -(H - sh.power))
	st.pBox:SetSize(W, sh.power)
	st.nameKey = nil   -- the health bar changed size: the name is fitted again
end

-- (built by the apply worker, out of combat, once the store is settled and CoA Modern UI is on): before that the frame stays the game's.
function Units.Look(key)
	local d = Units.DEFS[key]
	local frame = G(d.frame)
	local st = Units.state[key]
	if not (frame and st) then return false end
	for _, n in ipairs(d.art) do Style.Hide(n) end
	for _, n in ipairs(d.gone or {}) do Style.Gone(n) end   -- 2g2: art the game paints back by alpha loses its picture
	for _, n in ipairs(d.cueGone or {}) do Style.Gone(n) end   -- 2g3: the state glows and icons
	-- 2h: no portrait (the game only sets its picture and alpha, never shows a hidden one)
	local P = G(d.portrait)
	if P and P.Hide then P:Hide() end
	-- 2h: the game's own bars at alpha 0 under our block (they keep their anchors, values and events: ours mirror them)
	for _, n in ipairs({ d.hp, d.mp, d.extraBar1, d.extraBar2, d.alt }) do
		local b = G(n)
		if b and b.SetAlpha then b:SetAlpha(0) end
		if b and b.SetStatusBarTexture then b:SetStatusBarTexture(Style.BAR) end
	end
	-- the game's own name, level and numbers go (the texts stay in the game's table, so its code keeps working); ours say it all
	Style.Hide(d.name) Style.Hide(d.level) Style.Hide(d.hpText) Style.Hide(d.dead) Style.Hide(d.mpText)
	if d.alt then Style.Hide(d.alt .. "Border") Style.Hide(d.alt .. "Background") Style.Hide(d.alt .. "Text") end
	-- 2h: the target's / focus's auras and spell bar under the block from the start (the game's next update does it again: InstallHooks)
	if Units.AURA_HOSTS[d.frame] then Units.Below(frame) end
	return true
end

-- Style one frame; the first call (out of combat) also builds the block, then the look goes on.
function Units.Style(key)
	local d = Units.DEFS[key]
	if not d then return false end
	local frame = G(d.frame)
	if not frame then return false end
	if not Units.state[key] then
		if InCombatLockdown() then F.applyPending = true return true end   -- built after the fight (the apply worker runs again); nothing touched
		if not build(key, d, frame) then return false end
	end
	if not Units.Look(key) then return false end
	Style.done[key] = true
	return true
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Values, colours and numbers (look only, on frames of ours: runs in combat).
-- ---------------------------------------------------------------------------------------------------------------------------
local function unitOf(st) return (st.hp and st.hp.unit) or st.frame.unit or st.d.unit end
local function mirror(ours, game)
	if not (ours and game) then return 0, 0 end
	local lo, hi = game:GetMinMaxValues()
	local v = game:GetValue() or 0
	ours:SetMinMaxValues(lo or 0, hi or 0)
	ours:SetValue(v)
	return v, hi or 0
end
-- The values the game put in its bars, into ours (the game updates its own at every health / power event).
function Units.Values(st)
	mirror(st.bar, st.hp)
	if st.mp then mirror(st.pbar, st.mp) end
	if st.abar and st.alt then mirror(st.abar, st.alt) end
end

local function paint(box, r, g, b)
	box.bar:SetStatusBarColor(r, g, b)
	local k = Units.TRACK_MULT
	box.track:SetVertexColor(r * k, g * k, b * k, 1)
end
function Units.Colour(key)
	local st = Units.state[key]
	if not st then return end
	local unit = unitOf(st)
	local lo, hi = st.hp:GetMinMaxValues()
	local r, g, b = Units.HealthColour(unit, st.hp:GetValue() or 0, hi or 0)
	local preset = F.Layouts.Option(F.lastEntries, "healthpreset", 2, 1, #F.Layouts.COLOURS, 1)
	if preset == 2 and unit and _G.UnitIsPlayer and _G.UnitIsPlayer(unit) then
		local _, class = _G.UnitClass(unit)
		local colour = class and Units.CLASSCOLORS[class]
		if colour then r, g, b = colour[1], colour[2], colour[3] end
	elseif preset == 3 then
		r, g, b = 0.18, 0.18, 0.18
	end
	paint(st.hBox, r, g, b)
	paint(st.pBox, Units.PowerColour((st.mp and st.mp.unit) or unit))
	if st.aBox then paint(st.aBox, Units.MANA[1], Units.MANA[2], Units.MANA[3]) end
end

function Units.Numbers(key)
	local st = Units.state[key]
	if not st or not st.hpT then return end
	local unit = unitOf(st)
	if not (_G.UnitExists and _G.UnitExists(unit)) then st.hpT:SetText("") if st.pwT then st.pwT:SetText("") end return end
	local dead = _G.UnitIsDead and _G.UnitIsDead(unit)
	local ghost = _G.UnitIsGhost and _G.UnitIsGhost(unit)
	local off = _G.UnitIsConnected and not _G.UnitIsConnected(unit)
	local cur, top = _G.UnitHealth(unit), _G.UnitHealthMax(unit)
	local text = Units.HealthText(st.d.text, cur, top, dead, ghost, off)
	local r, g, b = Units.ByValue(Units.TEXT_STOPS, (top and top > 0) and (cur or 0) / top or 0)
	st.hpT:SetText(Units.Coloured(text, r, g, b))
	if st.pwT then
		-- White outlined digits stay legible over the colored power fill and its dark track.
		local main = Units.PowerText("full", _G.UnitPower and _G.UnitPower(unit) or 0, _G.UnitPowerMax and _G.UnitPowerMax(unit) or 0)
		local strip = ""
		if st.alt and st.alt:IsShown() then
			local _, hi = st.alt:GetMinMaxValues()
			strip = Units.PowerText("full", floor((st.alt:GetValue() or 0) + 0.5), hi or 0)
		end
		st.pwT:SetText((strip ~= "" and main ~= "") and (strip .. " - " .. main) or (strip .. main))
	end
end

-- The name line « Name 19 » (look only; refitted only when the name, the level or the width changed). 2h: on the health bar: centred in
-- the room between the two value sides; a name too long for it takes the wider room (from the bar's left to the value); then shortened.
function Units.NameLine(key)
	local st = Units.state[key]
	if not (st and st.nameT) then return end
	local unit = unitOf(st)
	if not (_G.UnitExists and _G.UnitExists(unit)) then
		if st.nameKey ~= "" then st.nameKey = "" st.nameT:SetText("") end
		return
	end
	local name = (_G.UnitName and _G.UnitName(unit)) or ""
	local level = st.d.level and Units.LevelText(unit) or ""
	local inner = (st.shape.w or 0) - 2
	local nr, ng, nb = Units.ColourFor(unit)
	local k = name .. "\1" .. level .. "\1" .. inner .. "\1" .. tostring(nr) .. tostring(ng) .. tostring(nb) .. "\1" .. (Style.textOffset or 0)
	if st.nameKey == k then return end
	st.nameKey = k
	local L, fs = st.d.layout, st.nameT
	local size, shown, area, where
	local wideSide = L == "player" and "RIGHT" or "LEFT"
	local bigName = L == "target" or L == "player"
	if bigName or L == "pet" then
		area = inner - (bigName and 2 * Units.NAME_SIDE or 8)
		size, shown = Units.FitName(fs, name, level, area)
		where = "CENTER"
		if shown ~= name and bigName then
			area = inner - Units.NAME_SIDE - Units.TEXT_INSET
			size, shown = Units.FitName(fs, name, level, area)
			where = wideSide
		end
	else
		area = inner - Units.NAME_SIDE - Units.TEXT_INSET
		size, shown = Units.FitName(fs, name, level, area)
		where = "LEFT"
	end
	fs:ClearAllPoints()
	local inset = where == "RIGHT" and -Units.TEXT_INSET
		or (where == "LEFT" and Units.TEXT_INSET or 0)
	fs:SetPoint(where, st.bar, where, inset, 0)
	fs:SetWidth(area)
	fs:SetJustifyH(where)
	local sep = level ~= "" and " " or ""
	fs:SetText((nr and Units.Coloured(shown, nr, ng, nb) or shown) .. sep .. level)
	st.nameSize, st.nameShown, st.nameArea, st.nameFull = size, shown, area, name
end

Units.STATE_COMBAT = { 1.0, 0.0, 0.0 }
Units.STATE_REST = { 1.0, 0.88, 0.25 }
-- IsResting() = 1 and puts it right with PLAYER_UPDATE_RESTING (rest nil) 1-2 s later, while the add-on's frames may stall for 3-6 s. So
-- after each loading screen the rest answer is trusted only once the game has told PLAYER_UPDATE_RESTING, or Units.REST_SETTLE seconds
-- after it (a login IN an inn, where the answer was right and nothing changes, may get no such event): the gold dot then comes late, never
-- wrong. Combat is read at once. The two moments are C-side marks on the state worker, set by its event handler (Units.STATE_EVENTS below):
-- « coamodernui-pew » = GetTime() at the loading screen's end (and the rest mark cleared), « coamodernui-rest » = the game's rest event since.
Units.REST_SETTLE = 10
local stateWork = CreateFrame("Frame")
stateWork:Hide()
local StateGet, StateSet = stateWork.GetAttribute, stateWork.SetAttribute
function Units.RestSettled()
	local pew = StateGet(stateWork, "coamodernui-pew")
	if not pew or StateGet(stateWork, "coamodernui-rest") then return true end
	return (GetTime() - pew) >= Units.REST_SETTLE
end
-- list, a fight without auto-attack too), else gold while resting (IsResting: an inn, a city), else none. Combat comes first.
function Units.PlayerState()
	if UnitAffectingCombat and UnitAffectingCombat("player") then return Units.STATE_COMBAT end
	if IsResting and IsResting() and Units.RestSettled() then return Units.STATE_REST end
	return nil
end

-- 2g3: the state cue follows the game's own shown state of the glow it replaces (the pet's PetAttackModeTexture); 2g4: the player's
-- follows its state.
function Units.Cue(st)
	local cue = st.cue
	if not cue then return end
	local colour
	if st.d.stateCue then
		colour = Units.PlayerState()
	else
		for _, c in ipairs(st.d.cues) do
			local g = _G[c[1]]
			if g and g.IsShown and g:IsShown() then colour = c[2] break end
		end
	end
	if colour then
		cue:SetVertexColor(colour[1], colour[2], colour[3], 1)
		if not cue:IsShown() then cue:Show() end
	elseif cue:IsShown() then
		cue:Hide()
	end
end

function Units.Tick()
	for _, key in ipairs(Units.ORDER) do
		local st = Units.state[key]
		if st and st.frame:IsVisible() then
			Units.Layout(st)
			Units.Values(st)
			Units.Colour(key)
			Units.Numbers(key)
			Units.NameLine(key)
			Units.Cue(st)
		end
	end
	if Style.CastTick then Style.CastTick() end
end

-- The updater: one frame of ours, hidden until the first apply built something.
local updater = CreateFrame("Frame")
updater:Hide()
local acc = 0
updater:SetScript("OnUpdate", function(_, elapsed)
	acc = acc + elapsed
	if acc < 0.1 then return end
	acc = 0
	if F.active then Units.Tick() end
end)
Units.updater = updater

-- resting starts or ends (PLAYER_UPDATE_RESTING), a login, reload or loading screen (PLAYER_ENTERING_WORLD), a zone change. The handler only
-- marks C-side state and shows our worker (Core.lua's rule); the worker reads the state on the next screen frame.
Units.STATE_EVENTS = { "PLAYER_REGEN_DISABLED", "PLAYER_REGEN_ENABLED", "PLAYER_UPDATE_RESTING", "PLAYER_ENTERING_WORLD",
	"ZONE_CHANGED_NEW_AREA", "ZONE_CHANGED", "ZONE_CHANGED_INDOORS" }
stateWork:SetScript("OnUpdate", function(self)
	self:Hide()
	local st = Units.state.player
	if F.active and st then Units.Cue(st) end
end)
local StateShow = stateWork.Show
local stateEvents = CreateFrame("Frame")
for _, e in ipairs(Units.STATE_EVENTS) do stateEvents:RegisterEvent(e) end
-- 2h: C-side marks only (attributes on the worker: Core.lua's rule for event handlers), then the worker's ring
stateEvents:SetScript("OnEvent", function(_, event)
	if event == "PLAYER_ENTERING_WORLD" then
		StateSet(stateWork, "coamodernui-pew", GetTime())
		StateSet(stateWork, "coamodernui-rest", nil)
	elseif event == "PLAYER_UPDATE_RESTING" then
		StateSet(stateWork, "coamodernui-rest", 1)
	end
	StateShow(stateWork)
end)
Units.stateWork, Units.stateEvents = stateWork, stateEvents

-- The game updates a health bar on every health event; the hook copies its value and paints ours right after it (no 0.1 s lag).
function Units.InstallHooks()
	if Units.hooked then return end
	Units.hooked = true
	if type(_G.UnitFrameHealthBar_Update) == "function" then
		hooksecurefunc("UnitFrameHealthBar_Update", function(bar)
			local st = bar and Units.byBar[bar]
			if F.active and st then Units.Values(st) Units.Colour(st.d.key) end
		end)
	end
	-- 2h: the target's and the focus's auras and spell bar, which the game hangs off its frame's bottom-left corner with offsets made for its
	-- 100-unit frame (the first aura 32 up, TargetFrame.lua:592 / :624 AURA_START_Y; the spell bar 7, -5 or -21, :955-969), go under the
	-- 54-unit block instead: each anchor of the game's own (only those offsets) is set Units.AURA_DROP lower, after every one of its updates.
	-- Not protected (the auras are plain buttons, the spell bar a status bar): also in a fight.
	if type(_G.TargetFrame_UpdateAuras) == "function" then
		hooksecurefunc("TargetFrame_UpdateAuras", function(self) if F.active then Units.Below(self) end end)
	end
	if type(_G.Target_Spellbar_AdjustPosition) == "function" then
		hooksecurefunc("Target_Spellbar_AdjustPosition", function(bar)
			if F.active and bar and bar.GetParent then Units.Below(bar:GetParent(), bar) end
		end)
	end
	if type(_G.TargetFrame_CheckFaction) == "function" then
		hooksecurefunc("TargetFrame_CheckFaction", function(self)
			if not (F.active and self) then return end
			for _, key in ipairs(Units.ORDER) do
				local st = Units.state[key]
				if st and st.frame == self then Units.Colour(key) st.nameKey = nil end
			end
		end)
	end
end

Units.AURA_DROP = 35
Units.GAME_Y = { [32] = true, [7] = true, [-5] = true, [-21] = true }   -- the game's own offsets (above); ours never equal one of them
Units.AURA_HOSTS = { TargetFrame = "target", FocusFrame = "focus" }
function Units.Below(frame, only)
	local fname = frame and frame.GetName and frame:GetName()
	local key = fname and Units.AURA_HOSTS[fname]
	if not (key and Units.state[key]) then return 0 end
	local list = only and { only } or { _G[fname .. "Buff1"], _G[fname .. "Debuff1"], frame.spellbar }
	local n = 0
	for _, r in ipairs(list) do
		if r and r.GetNumPoints and F.Regions.CanChange(r) then
			for i = 1, r:GetNumPoints() do
				local p, rel, rp, x, y = r:GetPoint(i)
				if rel == frame and p == "TOPLEFT" and rp == "BOTTOMLEFT" and Units.GAME_Y[y or 0] then
					r:SetPoint(p, rel, rp, x, y - Units.AURA_DROP)
					n = n + 1
				end
			end
		end
	end
	return n
end

function Units.All(refresh)
	for _, key in ipairs(Units.ORDER) do
		if Units.Style(key) and refresh then
			Units.Colour(key)
			Units.NameLine(key)
		end
	end
	if next(Units.state) then updater:Show() end
end
