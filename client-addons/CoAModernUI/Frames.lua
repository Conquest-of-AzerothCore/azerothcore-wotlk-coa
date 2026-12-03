-- CoA Modern UI (build 2g3): placing the game's frames.
-- Each layout key has a holder: a plain frame of ours, a child of UIParent, placed by the layout entry. The game's frame (or its
-- buttons) is anchored to the holder with a zero offset, so moving or scaling the holder in Edit Mode moves the real thing.
-- Protected frames are only touched out of combat (Core's apply worker waits for the end of a fight).
-- The frame manager (UIParent_ManageFramePositions) is kept off the frames we place by their ignoreFramePositionManager flag,
-- the switch this client's UIParent.lua (line 1910) reads; DragonUI's editor does the same (modules/editor_mode.lua, MIT).
local F = CoAModernUI
local Layouts, Style = F.Layouts, F.Style
local Frames = {}
F.Frames = Frames
local _G, pairs, ipairs, type, floor, ceil, max, min = _G, pairs, ipairs, type, math.floor, math.ceil, math.max, math.min
local GetNumShapeshiftForms = _G.GetNumShapeshiftForms
local CreateFrame, InCombatLockdown, hooksecurefunc = CreateFrame, InCombatLockdown, hooksecurefunc
-- 2f: the game's own chat restore (FloatingChatFrame.lua:1127, base client), captured at load like the other game functions
local ChatRestore = _G.FCF_RestorePositionAndDimensions
-- 2g2: the game's own rested-tick update (MainMenuBar.lua:372, the OnEvent of ExhaustionTick, MainMenuBar.xml:377), captured at load: it
-- places the tick and the rested fill from MainMenuExpBar:GetWidth() (MainMenuBar.lua:389-403)
local TickUpdate = _G.ExhaustionTick_OnEvent
-- client's own answers, captured here at load like the functions above (a later read of a global an add-on replaced taints the run)
local XPNow, XPMax, XPRested = _G.UnitXP, _G.UnitXPMax, _G.GetXPExhaustion

-- ---------------------------------------------------------------------------------------------------------------------------
-- Geometry (pure: the suites drive these directly).
-- ---------------------------------------------------------------------------------------------------------------------------
local PX = { TOPLEFT = 0, LEFT = 0, BOTTOMLEFT = 0, TOP = 0.5, CENTER = 0.5, BOTTOM = 0.5, TOPRIGHT = 1, RIGHT = 1, BOTTOMRIGHT = 1 }
local PY = { TOPLEFT = 1, TOP = 1, TOPRIGHT = 1, LEFT = 0.5, CENTER = 0.5, RIGHT = 0.5, BOTTOMLEFT = 0, BOTTOM = 0, BOTTOMRIGHT = 0 }
Frames.PX, Frames.PY = PX, PY

-- Bottom-left corner of a holder of size w x h placed by entry e on a screen of W x H.
-- e[6] (build 2c, only ever set by ShownEntry): the point of UIParent the entry's point is anchored to (the entry's own point when absent).
function Frames.RectOf(e, w, h, W, H)
	local p, r = e[1], e[6] or e[1]
	local left = PX[r] * W + e[2] - PX[p] * w
	local bottom = PY[r] * H + e[3] - PY[p] * h
	return left, bottom
end

-- The entry for a holder whose bottom-left is (left, bottom): the point is picked by the screen third the holder's centre is in.
function Frames.EntryFromRect(left, bottom, w, h, W, H, scale, hidden)
	local cx, cy = left + w / 2, bottom + h / 2
	local col = cx < W / 3 and "LEFT" or (cx > 2 * W / 3 and "RIGHT" or "")
	local row = cy < H / 3 and "BOTTOM" or (cy > 2 * H / 3 and "TOP" or "")
	local p = row .. col
	if p == "" then p = "CENTER" end
	local x = left + PX[p] * w - PX[p] * W
	local y = bottom + PY[p] * h - PY[p] * H
	return { p, floor(x * 10 + 0.5) / 10, floor(y * 10 + 0.5) / 10, scale or 1, hidden or 0 }
end

-- Keep the whole holder on screen; `reserve` units on its right stay free (bar 1's page controls).
function Frames.Clamp(e, w, h, W, H, reserve)
	local left, bottom = Frames.RectOf(e, w, h, W, H)
	local nl = max(0, min(left, W - w - (reserve or 0)))
	local nb = max(0, min(bottom, H - h))
	if nl == left and nb == bottom then return e end
	return { e[1], e[2] + (nl - left), e[3] + (nb - bottom), e[4], e[5], e[6] }
end

-- Snap the holder's point to a grid of `step` UI units.
function Frames.Snap(e, step)
	if not step or step <= 0 then return e end
	return { e[1], floor(e[2] / step + 0.5) * step, floor(e[3] / step + 0.5) * step, e[4], e[5] }
end

function Frames.ClampScale(s)
	return max(F.Store.SCALE_MIN, min(F.Store.SCALE_MAX, floor(s * 100 + 0.5) / 100))
end

-- a 1 528-unit row on a 1 280-unit UI). Never under the store's minimum.
function Frames.MaxScale(w, h, W, H, reserve)
	local m = F.Store.SCALE_MAX
	if w and w > 0 then m = min(m, (W - (reserve or 0)) / w) end
	if h and h > 0 then m = min(m, H / h) end
	return max(F.Store.SCALE_MIN, floor(m * 100) / 100)
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- What each key places.
Frames.CHILDREN = { player = "pet", target = "tot" }
-- ---------------------------------------------------------------------------------------------------------------------------
-- the game's frame itself is given that size and that click area (`size` = { width, height, click inset at the bottom }; out of combat: the
-- apply), and the unit block (Units.lua) fills it. The boss frames keep 16 units under the block: the game hangs each one 10 units into
-- the one above it (TargetFrame.xml), so 70 leaves 6 between two blocks. The cast bar: `inset` = where the bar sits in its 270 x 18 box
-- (the spell's icon in the 18 x 18 square on its left, Style.Cast).
Frames.SPECS = {
	player = { kind = "unit", frame = "PlayerFrame", w = 270, h = 56, size = { 270, 56, 0 } },
	target = { kind = "unit", frame = "TargetFrame", w = 270, h = 56, size = { 270, 56, 0 } },
	focus = { kind = "unit", frame = "FocusFrame", w = 270, h = 56, size = { 270, 56, 0 } },
	-- Build 2. Pet frame and target-of-target are CHILDREN of the player / target frame (their scale multiplies the parent's, so the
	-- scale is divided by it) and are hidden by alpha: the game's own code reads their parent (TargetofTarget_Update, _OnHide).
	tot = { kind = "unit", frame = "TargetFrameToT", w = 130, h = 36, fade = true, scaleParent = "TargetFrame", size = { 130, 36, 0 } },
	pet = { kind = "unit", frame = "PetFrame", w = 130, h = 36, fade = true, scaleParent = "PlayerFrame", size = { 130, 36, 0 } },
	party = { kind = "party", frame = "PartyMemberFrame1", w = 130, h = 250 },
	-- Boss 1 is placed; boss 2-4 hang off it by the game's own anchors (they only get the scale and the size; the game loads them at 0.75).
	boss = { kind = "stack", frame = "Boss1TargetFrame", w = 270, h = 250, size = { 270, 70, 16 },
		frames = { "Boss1TargetFrame", "Boss2TargetFrame", "Boss3TargetFrame", "Boss4TargetFrame" } },
	cast = { kind = "unit", frame = "CastingBarFrame", w = 270, h = 18, managed = true, inset = { 20, -1, 249, 16 } },
	bar1 = { kind = "bar", prefix = "ActionButton", bonus = "BonusActionButton" },
	bar2 = { kind = "bar", prefix = "MultiBarBottomLeftButton", bar = "MultiBarBottomLeft" },
	bar3 = { kind = "bar", prefix = "MultiBarRightButton", bar = "MultiBarRight" },
	bar4 = { kind = "bar", prefix = "MultiBarBottomRightButton", bar = "MultiBarBottomRight", stock = true },
	bar5 = { kind = "bar", prefix = "MultiBarLeftButton", bar = "MultiBarLeft", stock = true },
	-- for a lone form, to the strip's BOTTOMLEFT 12,3, XML 10,3); the possess bar shares its place. Pet bar: the game slides
	-- PetActionBarFrame, nothing re-points the buttons, so the buttons are placed.
	-- 2h (item 8 / 9): a bar box like the others (Layouts.BARS.stance: his 32-unit buttons 2 apart; buttons per row and orientation from
	-- the layout's « stancegrid »): the strip is placed so its button 1 lands on the box's top-left corner (the game's own 10,3 offset
	-- allowed for), and buttons 2-10, which the game never re-points (XML only: each LEFT of the one before), are placed on the grid from
	-- button 1. Out of combat (the buttons are protected), as every apply.
	stance = { kind = "stance", frame = "ShapeshiftBarFrame", prefix = "ShapeshiftButton", count = 10, base = 30, managed = true,
		possess = { frame = "PossessBarFrame", prefix = "PossessButton", count = 2 } },
	petbar = { kind = "bar", prefix = "PetActionButton", count = 10, base = 30, strip = "PetActionBarFrame" },
	micro = { kind = "chain", first = "CharacterMicroButton", point = "BOTTOMLEFT", h = 40 },
	bags = { kind = "chain", first = "MainMenuBarBackpackButton", point = "BOTTOMRIGHT", h = 40,
		members = { "MainMenuBarBackpackButton", "CharacterBag0Slot", "CharacterBag1Slot", "CharacterBag2Slot", "CharacterBag3Slot",
			"KeyRingButton" } },
	-- Build 2e: the game's chat block (Layouts.CHAT: its size depends on the layout; the window sits inside with Layouts.CHAT_INSET).
	chat = { kind = "chat", frame = "ChatFrame1" },
	-- reputation bar (ReputationFrame.xml:782, base client: 1024 x 11 over MainMenuBar, its status bar inside), placed AND sized by the
	-- layout: the size is the layout's « <key>size » entry (Layouts.SIZED). Neither is protected (plain status bars): also placed in a fight.
	-- MainMenuBar.xml:96-105: NOT a child of the XP bar) goes and comes back with the bar; the rested tick is placed again after each size
	-- 2h: `sizeKey` (was `size`: the unit frames' `size` is now their frame size); `bar` = the status bar that fills (its orientation)
	xp = { kind = "status", frame = "MainMenuExpBar", sizeKey = "xpsize", also = { "ExhaustionTick" }, fill = "ExhaustionLevelFillBar",
		texts = { "MainMenuBarExpText" }, tick = "ExhaustionTick", colour = { 0, 0.4, 1 }, rested = { 0.5, 0, 0.5, 0.8 } },
	rep = { kind = "status", frame = "ReputationWatchBar", inner = "ReputationWatchStatusBar", sizeKey = "repsize",
		texts = { "ReputationWatchStatusBarText" } },
	buffs = { kind = "auras", frame = "BuffFrame", w = 275, h = 175 },
	debuffs = { kind = "auras", frame = "BuffFrame", w = 275, h = 85 },
	minimap = { kind = "region", frame = "MinimapCluster", w = 192, h = 192 },
	tracker = { kind = "tracker", frame = "WatchFrame", w = 204, h = 140 },
	targetbuffs = { kind = "region", w = 265, h = 120 },
	targetcast = { kind = "region", frame = "TargetFrameSpellBar", w = 150, h = 16 },
	focuscast = { kind = "region", frame = "FocusFrameSpellBar", w = 150, h = 16 },
}
Frames.MICRO = { "CharacterMicroButton", "SpellbookMicroButton", "TalentMicroButton", "AchievementMicroButton", "QuestLogMicroButton",
	"SocialsMicroButton", "PVPMicroButton", "LFDMicroButton", "PathToAscensionMicroButton", "ChallengesMicroButton",
	"DraftModeMicroButton", "MainMenuMicroButton", "HelpMicroButton" }
-- Ascension frames that hang off the main bar (default anchors in Ascension_CoAResources.lua): docked on top of our bars.
Frames.COA_DOCK = { "CoAMultiCastActionBarFrame", "CoAResourceOrb", "CoAResourceBar", "CoAResourceSegmentBar" }

-- Build 2: the other frames the look and the docking touch (Units.lua / Bars.lua read the same list).
Frames.EXTRA_GLOBALS = { "ExtraActionBar", "CoAMultiCastActionBarFrame", "CastingBarFrame", "TargetFrameSpellBar", "FocusFrameSpellBar",
	"PetCastingBarFrame", "FocusFrameToT", "ShapeshiftButton1", "PossessButton1", "PetActionButton1", "CooldownFrame_SetTimer", "CooldownFrame_Set",
	"UnitFrameHealthBar_Update", "TargetFrame_CheckFaction", "PetActionBar_Update", "ShapeshiftBar_UpdateState",
	-- build 2b: the game's cooldown answers the cooldown numbers are seeded from (Cooldowns.Current)
	"GetActionCooldown", "GetActionCharges", "GetShapeshiftFormCooldown", "GetPetActionCooldown",
	-- build 2e: the chat block and the quest tracker the layouts place, the two chat functions hooked (FloatingChatFrame.lua)
	"WatchFrame", "WatchFrame_Update", "FCF_SavePositionAndDimensions", "FCF_RestorePositionAndDimensions",
	-- 2g: the XP / reputation bars' parts and the reputation bar's own update (hooked), the frames set on the HUD strata
	"ExhaustionTick", "ExhaustionLevelFillBar", "MainMenuBarOverlayFrame", "ReputationWatchBarOverlayFrame", "ReputationWatchBar_Update",
	"DraftModeMicroButton",
	-- 2g2: the XP text faded with the bar, the game's rested-tick update run after a size
	"MainMenuBarExpText", "ExhaustionTick_OnEvent",
	-- 2h: the possess strip placed with the stance bar (SPECS.stance.possess), the game's aura and spell-bar placers hooked (Units.Below)
	"PossessBarFrame", "TargetFrame_UpdateAuras", "Target_Spellbar_AdjustPosition", "FocusFrame_SetSmallSize", "GetNumShapeshiftForms" }

-- Every global CoA Modern UI touches (the in-game « /coaui check » and the offline suite `globals` read this list).
function Frames.Globals()
	local out = { "UIParent", "MainMenuBar", "MainMenuBarArtFrame", "BonusActionBarFrame", "UIParent_ManageFramePositions",
		"UIPARENT_MANAGED_FRAME_POSITIONS", "MultiActionBar_Update", "PlayerFrame_SequenceFinished", "VehicleMenuBar_MoveMicroButtons",
		"EscapeMenu" }
	for key, s in pairs(Frames.SPECS) do
		if s.kind then
			if s.frame then out[#out + 1] = s.frame end
			if s.bar then out[#out + 1] = s.bar end
			if s.prefix then for i = 1, s.count or 12 do out[#out + 1] = s.prefix .. i end end
			if s.bonus then for i = 1, 12 do out[#out + 1] = s.bonus .. i end end
			for _, n in ipairs(s.frames or {}) do out[#out + 1] = n end
			for _, n in ipairs(s.also or {}) do out[#out + 1] = n end
			if s.inner then out[#out + 1] = s.inner end
		end
	end
	for _, n in ipairs(Frames.EXTRA_GLOBALS) do out[#out + 1] = n end
	for _, n in ipairs(F.Regions.GLOBALS) do out[#out + 1] = n end
	for _, n in ipairs(Frames.SPECS.bags.members) do out[#out + 1] = n end
	out[#out + 1] = "CharacterMicroButton"
	for _, n in pairs(Frames.PAGE) do out[#out + 1] = n end
	return out
end
-- Build 2: the names of the regions and parts the look touches (the unit frames' portraits, bars and texts, the cast bars' border / shield /
-- flash / spark / text, the strips' art, the cooldown frames). Most are built from « $parent » by the client, so the suite `globals`
-- checks each suffix against the client's own XML and `/coaui check` checks the real names on the real client.
Frames.CAST_PARTS = { "", "Border", "BorderShield", "Flash", "Spark", "Text" }
Frames.STRIP_ART = { "ShapeshiftBarLeft", "ShapeshiftBarMiddle", "ShapeshiftBarRight", "PossessBackground1", "PossessBackground2",
	"SlidingActionBarTexture0", "SlidingActionBarTexture1" }
function Frames.RegionGlobals()
	local out = {}
	local function add(n) if n then out[#out + 1] = n end end
	if F.Units then
		for _, key in ipairs(F.Units.ORDER) do
			local d = F.Units.DEFS[key]
			for _, f in ipairs({ "portrait", "hp", "mp", "hpText", "mpText", "name", "level", "dead", "extraBar1", "extraBar2", "alt" }) do add(d[f]) end
			for _, n in ipairs(d.art) do add(n) end
		end
	end
	if Style.CAST_BARS then
		for _, c in ipairs(Style.CAST_BARS) do for _, part in ipairs(Frames.CAST_PARTS) do add(c .. part) end end
	end
	for _, n in ipairs(Frames.STRIP_ART) do add(n) end
	if F.Cooldowns then
		for _, set in ipairs(F.Cooldowns.SETS) do for i = 1, set[2] do add(set[1] .. i .. "Cooldown") end end
	end
	return out
end
function F.MissingGlobals()
	local miss = {}
	for _, list in ipairs({ Frames.Globals(), Frames.RegionGlobals() }) do
		for _, n in ipairs(list) do if _G[n] == nil then miss[#miss + 1] = n end end
	end
	return miss
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Holders and the hider.
-- ---------------------------------------------------------------------------------------------------------------------------
local hider = CreateFrame("Frame", "CoAModernUIHider", UIParent)
hider:Hide()
Frames.hider = hider
Frames.holders = {}

function Frames.Holder(key)
	local h = Frames.holders[key]
	if h then return h end
	h = CreateFrame("Frame", "CoAModernUIHolder_" .. key, UIParent)
	h:SetSize(10, 10)
	h:SetClampedToScreen(true)
	h:SetMovable(true)
	h.key = key
	Frames.holders[key] = h
	return h
end

local function hide(f)
	if not f then return end
	if f:GetParent() ~= hider then
		f.CoAModernUIParent = f:GetParent()
		f:SetParent(hider)
	end
end
local function unhide(f)
	if f and f:GetParent() == hider then f:SetParent(f.CoAModernUIParent or UIParent) end
end
Frames.HideFrame, Frames.UnhideFrame = hide, unhide

local function stopManager(f)
	local name = f and f.GetName and f:GetName()
	local managed = _G.UIPARENT_MANAGED_FRAME_POSITIONS
	if name and managed and managed[name] then f.ignoreFramePositionManager = true end
end
Frames.StopManager = stopManager

-- Protect ») hidden that way, shown by /wp blizz. These strips are CoA Modern UI's (Edit Mode keys since build 2): while the layout shows them,
-- their parent is the game's own again (MainMenuBar, as their XML has it: BonusActionBarFrame.xml:200, PetActionBarFrame.xml:76); the game
-- (and CoA Modern UI's own « hidden », its hider) decides whether they show. Out of combat (the apply). Each one taken back is named in status.
Frames.NATIVE_PARENT = { ShapeshiftBarFrame = "MainMenuBar", PossessBarFrame = "MainMenuBar", PetActionBarFrame = "MainMenuBar" }
Frames.reclaimed = {}
function Frames.Reclaim(f)
	local name = f and f.GetName and f:GetName()
	local native = name and Frames.NATIVE_PARENT[name] and _G[Frames.NATIVE_PARENT[name]]
	if not native then return false end
	local p = f:GetParent()
	if p == native or p == hider or InCombatLockdown() then return false end
	Frames.reclaimed[name] = (p and p.GetName and p:GetName()) or "a frame of another add-on"
	f:SetParent(native)
	return true
end

-- places sits on the game's own HUD strata, LOW: the strata the game gives its target, party, pet, buff, chat-tab, CoA and extra-action
-- frames (TargetFrame.xml:178, PartyFrameTemplates.xml:237, PetFrame.xml:4, BuffFrame.xml:102, FloatingChatFrame.xml:275,
-- Ascension_CoAResources.xml:30, ExtraActionBar.xml:119). So every window draws over them (the game's bags, character sheet and spell book
-- are MEDIUM, its quest log HIGH, its map higher; the Hub and the Reagent Bank DIALOG) and they draw over the world's name plates. The game
-- gives some of them another one: its action bars MEDIUM (UIParent's: MainMenuBar, MultiBarBottomLeft / Right), the pet buttons MEDIUM
-- (PetActionBarFrame.xml:4), the stance-page bar HIGH (BonusActionBarFrame.xml:55), the draft-mode micro button, the rested tick and the
-- XP / reputation text frames DIALOG (MainMenuBarMicroButtons.xml:224, MainMenuBar.xml:364 / :96, ReputationFrame.xml:893 base client),
-- the player frame BACKGROUND (PlayerFrame.xml:7). Set on every one of them by name (a child that names none follows its parent's),
-- out of combat (the apply; SetFrameStrata on a protected frame is protected). The Edit Mode boxes and panel stay above (FULLSCREEN*).
Frames.HUD_STRATA = "LOW"
function Frames.StrataList()
	if Frames.strataList then return Frames.strataList end
	local out = { "PlayerFrame", "TargetFrame", "TargetFrameToT", "FocusFrame", "FocusFrameToT", "PetFrame", "CastingBarFrame",
		"TargetFrameSpellBar", "FocusFrameSpellBar", "PetCastingBarFrame", "PlayerFrameAlternateManaBar", "MainMenuBar", "MainMenuBarArtFrame",
		"BonusActionBarFrame", "MultiBarBottomLeft", "MultiBarRight", "MultiBarBottomRight", "MultiBarLeft", "ShapeshiftBarFrame", "PossessBarFrame", "PetActionBarFrame",
		"MainMenuExpBar", "ExhaustionTick", "MainMenuBarOverlayFrame", "ReputationWatchBar", "ReputationWatchBarOverlayFrame" }
	for i = 1, 4 do out[#out + 1] = "PartyMemberFrame" .. i out[#out + 1] = "Boss" .. i .. "TargetFrame" end
	for _, set in ipairs({ { "ActionButton", 12 }, { "BonusActionButton", 12 }, { "MultiBarBottomLeftButton", 12 }, { "MultiBarRightButton", 12 },
		{ "MultiBarBottomRightButton", 12 }, { "MultiBarLeftButton", 12 },
		{ "ShapeshiftButton", 10 }, { "PossessButton", 2 }, { "PetActionButton", 10 } }) do
		for i = 1, set[2] do out[#out + 1] = set[1] .. i end
	end
	for _, n in ipairs(Frames.MICRO) do out[#out + 1] = n end
	for _, n in ipairs(Frames.SPECS.bags.members) do out[#out + 1] = n end
	for _, n in pairs(Frames.PAGE) do out[#out + 1] = n end
	Frames.strataList = out
	return out
end
function Frames.HudStrata()
	local n = 0
	local function low(f)
		if f and f.SetFrameStrata and f.GetFrameStrata and f:GetFrameStrata() ~= Frames.HUD_STRATA
			and not (InCombatLockdown() and f.IsProtected and f:IsProtected()) then
			f:SetFrameStrata(Frames.HUD_STRATA)
			n = n + 1
		end
	end
	for _, name in ipairs(Frames.StrataList()) do low(_G[name]) end
	-- the game's frames CoA Modern UI docked on its bars (one the player moved is his: not docked, not touched)
	for _, name in ipairs(Frames.COA_DOCK) do local f = _G[name] if f and f.CoAModernUIDocked then low(f) end end
	if _G.ExtraActionBar and _G.ExtraActionBar.CoAModernUIDocked then low(_G.ExtraActionBar) end
	Frames.strataSet = (Frames.strataSet or 0) + n
	return n
end

local function placeHolder(h, e, w, ht)
	h:SetSize(w * e[4], ht * e[4])
	h:ClearAllPoints()
	h:SetPoint(e[1], UIParent, e[6] or e[1], e[2], e[3])
end

-- Anchor `f` by `point` to the holder's same point with no offset, at scale s.
Frames.PlaceHolder = placeHolder

local function attach(f, h, point, s)
	f:SetScale(s)
	f:ClearAllPoints()
	f:SetPoint(point, h, point, 0, 0)
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Kinds.
-- ---------------------------------------------------------------------------------------------------------------------------
local apply = {}
apply.region = function(key, e, spec) return F.Regions.PlaceRegion(key, e, spec) end
apply.auras = function(key, e, spec) return F.Regions.PlaceAuras(key, e, spec) end
apply.tracker = function() return Frames.PlaceTracker() or "game" end

-- Hidden by alpha (a frame the game's own code reads the parent of): no re-parent; mouse off with it. Out of combat only (the apply
-- worker), EnableMouse being a protected call on a protected frame.
local function fade(f, on)
	if not f then return end
	f:SetAlpha(on and 0 or 1)
	if f.EnableMouse then f:EnableMouse(not on) end
end
Frames.Fade = fade

apply.unit = function(key, e, spec)
	local f = _G[spec.frame]
	if not f then return false end
	local h = Frames.Holder(key)
	placeHolder(h, e, spec.w, spec.h)
	local all = { f }
	for _, n in ipairs(spec.also or {}) do if _G[n] then all[#all + 1] = _G[n] end end
	local pf = spec.scaleParent and _G[spec.scaleParent]
	local s = e[4] / ((pf and pf.GetScale and pf:GetScale()) or 1)
	for _, m in ipairs(all) do
		if spec.managed then stopManager(m) end
		if spec.fade then
			fade(m, e[5] == 1)
			if e[5] ~= 1 then attach(m, h, spec.point or "TOPLEFT", s) end
		elseif e[5] == 1 then hide(m)
		else
			unhide(m)
			Frames.Reclaim(m)
			attach(m, h, spec.point or "TOPLEFT", s)
		end
	end
	if e[5] ~= 1 then
		-- 2h: the game's frame at his size, its click area the block (out of combat: the apply)
		if spec.size and f.SetSize then
			f:SetSize(spec.size[1], spec.size[2])
			if f.SetHitRectInsets then f:SetHitRectInsets(0, 0, 0, spec.size[3] or 0) end
		end
		-- 2h: the cast bar inside its box, the icon's square on its left (offsets in the bar's own scale)
		if spec.inset then
			f:ClearAllPoints()
			f:SetPoint("TOPLEFT", h, "TOPLEFT", spec.inset[1], spec.inset[2])
			f:SetSize(spec.inset[3], spec.inset[4])
		end
	end
	-- The focus target stays a child of the secure focus button.
	local child = key == "focus" and _G.FocusFrameToT
	if child and e[5] ~= 1 then
		local size = Frames.SPECS.tot.size
		local ratio = f:GetEffectiveScale() / UIParent:GetEffectiveScale()
		local width, height, gap = size[1] * ratio, size[2] * ratio, 4 * ratio
		local W, H = UIParent:GetWidth(), UIParent:GetHeight()
		local left, right = (f:GetLeft() or 0) * ratio, (f:GetRight() or 0) * ratio
		local below = (f:GetBottom() or 0) * ratio
		local above = H - (f:GetTop() or 0) * ratio
		child:SetScale(1)
		child:SetSize(size[1], size[2])
		if child.SetHitRectInsets then child:SetHitRectInsets(0, 0, 0, 0) end
		child:ClearAllPoints()
		if right + gap + width <= W then
			child:SetPoint("BOTTOMLEFT", f, "BOTTOMRIGHT", 4, 0)
		elseif left >= width + gap then
			child:SetPoint("BOTTOMRIGHT", f, "BOTTOMLEFT", -4, 0)
		elseif above >= gap + height then
			child:SetPoint("BOTTOM", f, "TOP", 0, 4)
		elseif f.spellbar and max(left, W - right) > gap then
			-- A live cast can be anchored directly below focus or below its aura rows.
			-- Reserve that band while idle too, so the secure child needs no combat move.
			local space = max(left, W - right)
			child:SetScale(min(1, (space - gap) / width))
			if left >= W - right then child:SetPoint("BOTTOMRIGHT", f, "BOTTOMLEFT", -4, 0)
			else child:SetPoint("BOTTOMLEFT", f, "BOTTOMRIGHT", 4, 0) end
		elseif below >= gap + height then
			child:SetPoint("TOP", f, "BOTTOM", 0, -4)
		else
			-- On a very short viewport, use the larger remaining vertical gap.
			local scale = min(max(above, below) / (height + gap), W / width)
			if scale > 0 then child:SetScale(scale) end
			if above >= below then child:SetPoint("BOTTOM", f, "TOP", 0, 4)
			else child:SetPoint("TOP", f, "BOTTOM", 0, -4) end
		end
	end
	return true
end

apply.stack = function(key, e, spec)
	local first = _G[spec.frame]
	if not first then return false end
	local h = Frames.Holder(key)
	placeHolder(h, e, spec.w, spec.h)
	for _, n in ipairs(spec.frames) do
		local m = _G[n]
		if m then
			if e[5] == 1 then hide(m) else
				unhide(m) m:SetScale(e[4])
				-- 2h: his frame size, the click area the block (the game's 10-unit overlap of the stack is in the 16 under it)
				if spec.size and m.SetSize then
					m:SetSize(spec.size[1], spec.size[2])
					if m.SetHitRectInsets then m:SetHitRectInsets(0, 0, 0, spec.size[3] or 0) end
				end
			end
		end
	end
	if e[5] ~= 1 then
		first:ClearAllPoints()
		first:SetPoint("TOPLEFT", h, "TOPLEFT", 0, 0)
	end
	return true
end

apply.party = function(key, e, spec)
	local f = _G[spec.frame]
	if not f then return false end
	local h = Frames.Holder(key)
	placeHolder(h, e, spec.w, spec.h)
	for i = 1, 4 do
		local m = _G["PartyMemberFrame" .. i]
		if m then
			if e[5] == 1 then hide(m) else unhide(m) m:SetScale(e[4]) end
		end
	end
	if e[5] ~= 1 then
		f:ClearAllPoints()
		f:SetPoint("TOPLEFT", h, "TOPLEFT", 0, 0)
	end
	return true
end

-- SHOW_MULTI_ACTIONBAR_* values (the Interface options send all four to the server when the player changes any bar box), so the
-- player's own « bottom left / right » options stay exactly as he set them, with CoA Modern UI on or off. A layout that shows bar 2 or 3
-- shows the game's bar frame itself (out of combat, only while the main bar is in its « player » state, as the game does); the game
-- hiding it again (MultiActionBar_Update, a vehicle) rings a re-apply through the hook below. A bar CoA Modern UI showed and a layout
-- now hides goes back to hidden; a bar the player's own option shows is left to the game.
Frames.shownByUs = {}
local function mainIsPlayer()
	local m = _G.MainMenuBar
	return not m or m.state == nil or m.state == "player"
end
function Frames.SessionBar(barFrame, show)
	if not barFrame then return false end
	if show then
		if not barFrame:IsShown() and mainIsPlayer() then
			barFrame:Show()
			Frames.shownByUs[barFrame] = true
			return true
		end
	elseif Frames.shownByUs[barFrame] then
		Frames.shownByUs[barFrame] = nil
		barFrame:Hide()
	end
	return false
end

-- 2h (item 9): a bar box's grid = its built-in buttons (n, size, gap) with the layout's buttons per row and orientation (the « <key>grid »
-- entry of the entries in force: Edit Mode's working copy while it is open). Horizontal: rows of `w` buttons, down; vertical: columns of
-- `w` buttons, then to the right.
function Frames.BarSpec(key, bars, entries)
	local b = bars and bars[key]
	if not b then return nil end
	entries = entries or (F.override and F.override.entries) or F.lastEntries
	local gk = Layouts.GRID[key]
	local g = gk and entries and entries[gk]
	local per = floor(((g and g[2]) or b.w) + 0.5)
	per = max(Layouts.PER_ROW_MIN, min(Layouts.PER_ROW_MAX, per))
	local n = b.n
	local option = Layouts.BUTTONS[key]
	local gap = Layouts.Option(entries, option, 2, -1, 10, -1)
	local count = Layouts.Option(entries, option, 3, 0, Frames.SPECS[key].count or 12, 0)
	if key == "stance" then
		n = max(n, min(Frames.SPECS.stance.count, GetNumShapeshiftForms and GetNumShapeshiftForms() or 0))
		if g and g[3] == 1 and gap < 0 and count == 0 then return { n = n, w = n, size = 30, legacy = true } end
	end
	return { n = count > 0 and count or n, w = per, size = b.size, gap = gap >= 0 and gap or b.gap,
		vertical = (g and g[5] == 1) or false, limited = count > 0 }
end
function Frames.BarSize(b, s)
	if b.legacy then return (37 * b.n + 4) * s, 36 * s end
	local cols = min(b.n, b.w)
	local rows = ceil(b.n / b.w)
	if b.vertical then cols, rows = rows, cols end
	return (cols * b.size + (cols - 1) * b.gap) * s, (rows * b.size + (rows - 1) * b.gap) * s
end
-- Column and row of button i (1-based) on a bar grid.
function Frames.Cell(b, i)
	local major, minor = (i - 1) % b.w, floor((i - 1) / b.w)
	if b.vertical then return minor, major end
	return major, minor
end

-- Fit the drawn grid at the current resolution. Bar 1 also reserves room for paging on either edge.
local function fitGrid(key, e, w, h)
	local W, H = UIParent:GetWidth(), UIParent:GetHeight()
	local reserve = key == "bar1" and Frames.PAGE_W or 0
	local s = min(e[4], Frames.MaxScale(w, h, W, H, reserve), (W - reserve) / w, H / h)
	local shown = Frames.Clamp({ e[1], e[2], e[3], s, e[5], e[6] }, w * s, h * s, W, H)
	local left = Frames.RectOf(shown, w * s, h * s, W, H)
	if left < reserve and left + w * s + reserve > W then
		shown = Frames.Clamp(shown, w * s, h * s, W, H, reserve)
	end
	return shown
end

apply.bar = function(key, e, spec, bars)
	local b = Frames.BarSpec(key, bars)
	local h = Frames.Holder(key)
	local w, ht = Frames.BarSize(b, 1)
	e = fitGrid(key, e, w, ht)
	local s = e[4]
	placeHolder(h, e, w, ht)
	if spec.bar and not spec.stock then
		local barFrame = _G[spec.bar]
		stopManager(barFrame)
		Frames.SessionBar(barFrame, e[5] ~= 1)
	end
	if spec.strip and e[5] ~= 1 then Frames.Reclaim(_G[spec.strip]) end   -- 2g: the pet buttons' own strip (see Frames.Reclaim)
	local uiScale = UIParent:GetEffectiveScale()
	for i = 1, spec.count or 12 do
		local btn = _G[spec.prefix .. i]
		local bonus = spec.bonus and _G[spec.bonus .. i]
		if btn then
			if e[5] == 1 or i > b.n then
				hide(btn)
				if bonus then hide(bonus) end
			else
				unhide(btn)
				local k = b.size / (spec.base or 36) * s
				btn:SetScale(k)
				local col, row = Frames.Cell(b, i)
				local ratio = btn:GetEffectiveScale() / uiScale
				btn:ClearAllPoints()
				btn:SetPoint("TOPLEFT", h, "TOPLEFT", col * (b.size + b.gap) * s / ratio, -row * (b.size + b.gap) * s / ratio)
				if bonus then
					unhide(bonus)
					bonus:SetScale(k)
					bonus:ClearAllPoints()
					bonus:SetPoint("CENTER", btn, "CENTER", 0, 0)
				end
			end
		end
	end
	return true
end

-- 2h (item 8 / 9): the stance bar as a bar box (see SPECS.stance). The strip at the box with the strip's own button-1 offset taken out; the
-- buttons at size / 30; buttons 2-10 on the grid from button 1 (their offsets in their own scale). The possess strip and its two buttons the
-- same way (they share the place). Hidden: the strips go to CoA Modern UI's hider (as before).
local function placeStrip(strip, btnPrefix, count, h, b, s, uiScale, base)
	if not strip then return end
	local k = b.size / base
	strip:SetScale(s)
	strip:ClearAllPoints()
	-- button 1's BOTTOMLEFT is the strip's + (10, 3) in the button's own scale (s x k): the strip goes that far left and down of the box's
	-- top-left corner, less one button height (offsets in the strip's scale, s)
	if b.legacy then strip:SetPoint("BOTTOMLEFT", h, "BOTTOMLEFT", 0, 0)
	else
		strip:SetPoint("BOTTOMLEFT", h, "TOPLEFT", -10 * k, -b.size - 3 * k)
	end
	local first = _G[btnPrefix .. 1]
	for i = 1, count do
		-- Restore the strip parent before measuring the button's effective scale.
		local member = _G[btnPrefix .. i]
		if member then unhide(member) end
		local btn = _G[btnPrefix .. i]
		if btn then
			btn:SetScale(k)
			if i > 1 and first then
				btn:ClearAllPoints()
				if b.legacy then
					btn:SetPoint("LEFT", _G[btnPrefix .. (i - 1)], "RIGHT", i == 2 and 8 or 7, 0)
				else
					local col, row = Frames.Cell(b, i)
					local ratio = btn:GetEffectiveScale() / uiScale
					btn:SetPoint("TOPLEFT", first, "TOPLEFT", col * (b.size + b.gap) * s / ratio, -row * (b.size + b.gap) * s / ratio)
				end
			end
			if b.limited and i > b.n then hide(btn) else unhide(btn) end
		end
	end
end

local function stanceSize(b, possess)
	local w, h = Frames.BarSize(b, 1)
	if possess then
		local pw, ph = Frames.BarSize(possess, 1)
		return max(w, pw), max(h, ph)
	end
	return w, h
end

local function possessionGrid(spec, b)
	local possess = spec.possess
	if possess and _G[possess.frame] then
		return { n = possess.count, w = b.w, size = b.size, gap = b.gap, legacy = b.legacy, vertical = b.vertical }
	end
end

apply.stance = function(key, e, spec, bars)
	local f = _G[spec.frame]
	if not f then return false end
	local b = Frames.BarSpec(key, bars)
	local possess = possessionGrid(spec, b)
	local pf = possess and _G[spec.possess.frame]
	local h = Frames.Holder(key)
	local w, ht = stanceSize(b, possess)
	e = fitGrid(key, e, w, ht)
	placeHolder(h, e, w, ht)
	for _, m in ipairs({ f, pf }) do
		stopManager(m)
		if e[5] == 1 then hide(m) else unhide(m) Frames.Reclaim(m) end
	end
	if e[5] == 1 then return true end
	local s, uiScale = e[4], UIParent:GetEffectiveScale()
	placeStrip(f, spec.prefix, spec.count, h, b, s, uiScale, spec.base)
	if pf then
		placeStrip(pf, spec.possess.prefix, spec.possess.count, h, possess, s, uiScale, spec.base)
	end
	return true
end

local function chainMembers(spec)
	if spec.members then return spec.members end
	return Frames.MICRO
end

function Frames.ChainWidth(spec)
	local width = 0
	for _, n in ipairs(chainMembers(spec)) do
		local m = _G[n]
		if m and m:IsShown() then width = width + max(0, (m:GetWidth() or 0) - 2) end
	end
	return width
end

apply.chain = function(key, e, spec)
	local first = _G[spec.first]
	if not first then return false end
	local h = Frames.Holder(key)
	local width = Frames.ChainWidth(spec)
	placeHolder(h, e, max(width, 40), spec.h)
	for _, n in ipairs(chainMembers(spec)) do
		local m = _G[n]
		if m then
			if e[5] == 1 then hide(m) else unhide(m) m:SetScale(e[4]) end
		end
	end
	if e[5] ~= 1 then
		first:ClearAllPoints()
		first:SetPoint(spec.point, h, spec.point, 0, 0)
	end
	return true
end

-- 2g: the XP and reputation bars (spec.kind « status »): the holder at the entry, the bar on it at the layout's size (Layouts.SIZED: the
-- « <key>size » entry holds width, height in its x, y). Hidden in Edit Mode = faded (alpha 0, no mouse): the game shows and hides them
-- itself (a level, a watched faction). The game re-points the reputation bar at every update (ReputationFrame.lua:350-373, base client):
-- a hook rings the regions worker, which places it again on the next screen frame (also in a fight: neither bar is protected).
function Frames.SizeOf(key, entries)
	local spec = Frames.SPECS[key]
	local src = entries or (F.override and F.override.entries) or F.lastEntries
	local e = spec and spec.sizeKey and src and src[spec.sizeKey]
	if not e then
		local b = Layouts.BUILTIN[Layouts.BaseOf(F.Store.DB(), Frames.applyingName or F.lastName)]
		e = b and spec and spec.sizeKey and b[spec.sizeKey]
	end
	if not e then return 400, 10, false end
	return e[2], e[3], e[5] == 1
end
-- layout size cut to the screen at scale s (display only: the layout, Edit Mode's working copy and the file keep the player's numbers).
function Frames.ShownSize(key, s, entries)
	local w, ht = Frames.SizeOf(key, entries)
	local W, H = UIParent:GetWidth(), UIParent:GetHeight()
	s = s or 1
	if W and W > 0 and w * s > W then w = W / s end
	if H and H > 0 and ht * s > H then ht = H / s end
	return w, ht
end
-- APPLIED never covers another box. e, w, h = the entry and the size (drawn units) after the screen clamp (the caller asks only when the
-- clamp changed the box: a layout the screen does not touch is the player's own); others = {l, b, r, t} of the other boxes. The box is
-- cut to the widest free span at its own height (never under 64 x its scale), or, when no span is wide enough, moved to the nearest free
-- height, its width kept. Display only: the layout, Edit Mode's working copy and the file keep the player's numbers. Returns the entry and
-- the drawn width (the same entry when nothing is in the way).
local function hit(al, ab, ar, at, o) return al < o[3] and o[1] < ar and ab < o[4] and o[2] < at end
function Frames.AvoidOverlap(e, w, h, W, H, others)
	local l, b = Frames.RectOf(e, w, h, W, H)
	local r, t = l + w, b + h
	local mine = others or {}
	local blocked
	for _, o in ipairs(mine) do if hit(l, b, r, t, o) then blocked = true end end
	if not blocked then return e, w end
	local band = {}
	for _, o in ipairs(mine) do if o[2] < t and b < o[4] then band[#band + 1] = o end end
	table.sort(band, function(x, y) return x[1] < y[1] end)
	local spans, at = {}, 0
	for _, o in ipairs(band) do
		if o[1] > at then spans[#spans + 1] = { at, min(o[1], W) } end
		at = max(at, o[3])
	end
	if at < W then spans[#spans + 1] = { at, W } end
	local best
	for _, sp in ipairs(spans) do
		local len = sp[2] - sp[1]
		if len >= 64 * (e[4] or 1) and (not best or len > best[2] - best[1] + 1e-9 or
			(math.abs(len - (best[2] - best[1])) <= 1e-9 and math.abs(sp[1] - l) < math.abs(best[1] - l))) then best = sp end
	end
	if best then
		local nw = min(w, best[2] - best[1])
		local nl = max(best[1], min(l, best[2] - nw))
		return Frames.EntryFromRect(nl, b, nw, h, W, H, e[4], e[5]), nw
	end
	local cands = { 0, H - h }
	for _, o in ipairs(band) do cands[#cands + 1] = o[4] cands[#cands + 1] = o[2] - h end
	local pick, dist
	for _, c in ipairs(cands) do
		if c >= -1e-6 and c + h <= H + 1e-6 then
			local free = true
			for _, o in ipairs(mine) do if hit(l, c, r, c + h, o) then free = false break end end
			if free and (not dist or math.abs(c - b) < dist) then pick, dist = c, math.abs(c - b) end
		end
	end
	if not pick then return e, w end
	return Frames.EntryFromRect(l, pick, w, h, W, H, e[4], e[5]), w
end
-- holder, and laid it over the incoming one): the XP and reputation bars are resolved as a PAIR from the entries being applied, never from
-- where a holder still is. Each bar: its size cut to the screen, then its place kept on it (2g2); a bar the screen changed then keeps clear
-- of the other bar's resolved rectangle (2g3's AvoidOverlap): the XP bar of the reputation bar's clamped one, the reputation bar of the XP
-- bar's final one. Every path uses this one calculation for both bars (the apply, Edit Mode's one-key apply, the regions worker).
-- 2h (SF3: an unwatched reputation bar took the XP bar's room): a bar the game does not show (no watched faction; the XP bar at the top
-- level) is no obstacle. Pure on the entries, the screen and the game's shown state; display only (the layout keeps the player's numbers).
Frames.STATUS_KEYS = { "xp", "rep" }
function Frames.StatusShown(key)
	local spec = Frames.SPECS[key]
	local f = spec and _G[spec.frame]
	return (f and f.IsShown and f:IsShown()) and true or false
end
function Frames.StatusPlan(entries, key, e)
	entries = entries or (F.override and F.override.entries) or F.lastEntries or {}
	local W, H = UIParent:GetWidth(), UIParent:GetHeight()
	local fits = W and H and W > 0 and H > 0
	local plan = {}
	for _, k in ipairs(Frames.STATUS_KEYS) do
		local ke = (k == key and e) or entries[k]
		if ke then
			local s = ke[4] or 1
			local w, ht = Frames.ShownSize(k, s, entries)
			local sw, sh = Frames.SizeOf(k, entries)
			local ce = fits and Frames.Clamp(ke, w * s, ht * s, W, H) or ke
			plan[k] = { e = ce, w = w, h = ht, s = s, moved = ce ~= ke or w ~= sw or ht ~= sh }
		end
	end
	for _, k in ipairs(Frames.STATUS_KEYS) do
		local p, ok = plan[k], k == "xp" and "rep" or "xp"
		local o = plan[ok]
		if fits and p and p.moved and o and o.e[5] ~= 1 and Frames.StatusShown(ok) then
			local ol, ob = Frames.RectOf(o.e, o.w * o.s, o.h * o.s, W, H)
			local ne, nw = Frames.AvoidOverlap(p.e, p.w * p.s, p.h * p.s, W, H, { { ol, ob, ol + o.w * o.s, ob + o.h * o.s } })
			if ne ~= p.e then p.e, p.w = ne, nw / p.s end
		end
	end
	return plan
end
apply.status = function(key, e, spec)
	local f = _G[spec.frame]
	if not f then return false end
	local h = Frames.Holder(key)
	-- (Edit Mode's working copy, the file) keeps the player's numbers. 2g3: never over the other bar. 2h: both as a pair (Frames.StatusPlan).
	local p = Frames.StatusPlan(nil, key, e)[key]
	local w, ht
	e, w, ht = p.e, p.w, p.h
	placeHolder(h, e, w, ht)
	local parts = { f }
	for _, n in ipairs(spec.also or {}) do if _G[n] then parts[#parts + 1] = _G[n] end end
	for _, n in ipairs(spec.texts or {}) do if _G[n] then parts[#parts + 1] = _G[n] end end   -- 2g2: the XP text, hidden with its bar
	if e[5] == 1 then
		for _, m in ipairs(parts) do m:SetAlpha(0) if m.EnableMouse then m:EnableMouse(false) end end
		f.CoAModernUIFaded = true
		return "hidden"
	end
	if f.CoAModernUIFaded then
		for _, m in ipairs(parts) do m:SetAlpha(1) if m.EnableMouse then m:EnableMouse(true) end end
		f.CoAModernUIFaded = nil
	end
	f:SetScale(e[4])
	f:ClearAllPoints()
	f:SetPoint("TOPLEFT", h, "TOPLEFT", 0, 0)
	f:SetSize(w, ht)
	local inner = spec.inner and _G[spec.inner]
	if inner then inner:ClearAllPoints() inner:SetAllPoints(f) end
	local fill = spec.fill and _G[spec.fill]
	if fill and fill.SetHeight then fill:SetHeight(ht) end
	-- 2h (item 9): the orientation (the size entry's fifth number) on the bar that fills; a vertical bar's text (drawn across, wider than
	local _, _, vertical = Frames.SizeOf(key)
	f.CoAModernUIVertical = vertical
	local filler = inner or f
	if filler.SetOrientation then filler:SetOrientation(vertical and "VERTICAL" or "HORIZONTAL") end
	for _, n in ipairs(spec.texts or {}) do local t = _G[n] if t and t.SetAlpha then t:SetAlpha(vertical and 0 or 1) end end
	Frames.StatusLook(spec)
	-- rested tick and fill with the bar's width at ITS last update (1 024 at login, before this placing; Edit Mode's wheel calls none):
	-- its own update runs again now that the bar has its size, so both follow the bar (also in a fight: neither is protected)
	local tick = spec.tick and _G[spec.tick]
	if tick and type(TickUpdate) == "function" then TickUpdate(tick, "PLAYER_XP_UPDATE") end
	Frames.FixTick(spec)
	Frames.StatusLook(spec)
	if tick and tick.HookScript and not tick.CoAModernUITickHook then
		tick.CoAModernUITickHook = true
		tick:HookScript("OnEvent", function() if F.active then Frames.FixTick(spec) Frames.StatusLook(spec) end end)
	end
	f.CoAModernUIPlaced = true
	return true
end
-- track and a border of ours on each status bar (made once, out of combat: the apply), the colours set again after each of the game's
-- own colour calls (look only; also in a fight). The reputation bar keeps the game's standing colour.
Frames.STATUS_TRACK = { 0.059, 0.059, 0.059, 0.8 }
function Frames.StatusLook(spec)
	local f = spec and _G[spec.frame]
	if not f then return end
	if not f.CoAModernUIBox and not InCombatLockdown() and f.CreateTexture then
		local t = f:CreateTexture(nil, "BACKGROUND")
		t:SetTexture(Style.FLAT)
		t:SetVertexColor(Frames.STATUS_TRACK[1], Frames.STATUS_TRACK[2], Frames.STATUS_TRACK[3], Frames.STATUS_TRACK[4])
		t:SetAllPoints(f)
		local box = CreateFrame("Frame", nil, f)
		box:SetBackdrop({ edgeFile = Style.FLAT, edgeSize = 1 })
		box:SetBackdropBorderColor(0, 0, 0, 1)
		box:SetPoint("TOPLEFT", f, "TOPLEFT", -1, 1)
		box:SetPoint("BOTTOMRIGHT", f, "BOTTOMRIGHT", 1, -1)
		box:EnableMouse(false)
		f.CoAModernUITrack, f.CoAModernUIBox = t, box
	end
	if spec.colour and f.SetStatusBarColor then f:SetStatusBarColor(spec.colour[1], spec.colour[2], spec.colour[3]) end
	local fill = spec.fill and _G[spec.fill]
	if spec.rested and fill and fill.SetVertexColor then fill:SetVertexColor(spec.rested[1], spec.rested[2], spec.rested[3], spec.rested[4]) end
end
-- rested fill hang on the XP bar but live in the main bar's scale, and the game measures the offset in the bar's own width.
-- game's can equal it): the place is COMPUTED every time from the client's answers, never from the offset found on the tick: the rested
-- share (XP + rested XP) / the level's XP, times the bar's drawn width, brought into the tick's own scale (the bar's effective scale over
-- the tick's). The fill (a texture of the bar, in its scale) ends there. Past the bar's end, or with no rested XP, the game has hidden both:
-- nothing to place. 2h (item 9): on a VERTICAL bar the fill rises from the bottom to the share and the tick (a 32-unit marker made for a
-- horizontal bar) is not drawn.
function Frames.FixTick(spec)
	local bar = spec.frame and _G[spec.frame]
	if not (bar and bar.GetEffectiveScale) or bar.CoAModernUIFaded then return end
	local tick, fill = spec.tick and _G[spec.tick], spec.fill and _G[spec.fill]
	local cur, top, rested = XPNow and XPNow("player"), XPMax and XPMax("player"), XPRested and XPRested()
	local vertical = bar.CoAModernUIVertical
	if tick and tick.SetAlpha then
		tick:SetAlpha(vertical and 0 or 1)
		if tick.EnableMouse then tick:EnableMouse(not vertical) end
	end
	if type(cur) ~= "number" or type(top) ~= "number" or top <= 0 or type(rested) ~= "number" then return end
	local share = (cur + rested) / top
	if share > 1 then return end
	if fill and fill.ClearAllPoints then
		fill:ClearAllPoints()
		if vertical then
			fill:SetPoint("BOTTOMLEFT", bar, "BOTTOMLEFT", 0, 0)
			fill:SetPoint("BOTTOMRIGHT", bar, "BOTTOMRIGHT", 0, 0)
			fill:SetHeight(max(share * (bar:GetHeight() or 0), 0.001))
		else
			fill:SetPoint("TOPLEFT", bar, "TOPLEFT", 0, 0)
			fill:SetPoint("TOPRIGHT", bar, "TOPLEFT", share * (bar:GetWidth() or 0), 0)
			fill:SetHeight(bar:GetHeight() or 13)
		end
	end
	if tick and tick.GetEffectiveScale and not vertical then
		local k = bar:GetEffectiveScale() / tick:GetEffectiveScale()
		tick:ClearAllPoints()
		tick:SetPoint("CENTER", bar, "LEFT", share * (bar:GetWidth() or 0) * k, 0)
	end
end
-- The regions worker's part: both bars again where the layout on screen has them (after the game's reputation update).
function Frames.PlaceStatus()
	if not (F.active and F.lastEntries) then return 0 end
	local n = 0
	for _, key in ipairs({ "xp", "rep" }) do
		local e = F.lastEntries[key]
		if e then
			local ok, res = pcall(apply.status, key, e, Frames.SPECS[key])
			Frames.results[key] = ok and res or ("error: " .. tostring(res))
			if ok and res then n = n + 1 end
		end
	end
	return n
end

-- Ascension's default encounter controls follow the highest shown grid. Leave manual anchors alone.
local DOCK_BARS = { "bar1", "bar2", "bar3", "bar4", "bar5" }
local dock
local dockScales = {}
local GRID_KEYS = { "bar1", "bar2", "bar3", "bar4", "bar5", "stance", "petbar" }

local function frameBox(f, insets)
	if not f then return end
	local l, r, b, t = f:GetLeft(), f:GetRight(), f:GetBottom(), f:GetTop()
	if not (l and r and b and t) then return end
	-- The page number is a FontString and inherits its parent's scale in 3.3.5a.
	local scaleOwner = f.GetEffectiveScale and f or f:GetParent()
	local scale = scaleOwner:GetEffectiveScale() / UIParent:GetEffectiveScale()
	local il, ir, it, ib = 0, 0, 0, 0
	if insets and f.GetHitRectInsets then il, ir, it, ib = f:GetHitRectInsets() end
	return { (l + (il or 0)) * scale, (r - (ir or 0)) * scale,
		(b + (ib or 0)) * scale, (t - (it or 0)) * scale }
end

local function freeBox(x, y, w, h, W, H, boxes)
	local eps = 1e-6
	if x < -eps or x + w > W + eps or y < -eps or y + h > H + eps then return false end
	for _, box in ipairs(boxes) do
		if x + eps < box[2] and box[1] + eps < x + w and y + eps < box[4] and box[3] + eps < y + h then return false end
	end
	return true
end

-- Fixed HUD boxes used by the action grids and the dock. Cast space is occupied
-- even between casts, since the secure controls cannot be rearranged on a pull.
local function hudBoxes(entries)
	local boxes = {}
	local function add(f)
		boxes[#boxes + 1] = frameBox(f, true)
	end
	local function shown(name)
		local f = _G[name]
		if f and f:IsVisible() and (not f.GetAlpha or f:GetAlpha() > 0) then add(f) end
	end
	for _, key in ipairs({ "player", "target", "tot", "focus", "pet" }) do
		if entries[key] and entries[key][5] ~= 1 then shown(Frames.SPECS[key].frame) end
	end
	if entries.cast and entries.cast[5] ~= 1 then add(Frames.holders.cast) end
	for _, key in ipairs({ "target", "focus", "pet" }) do
		local unit = _G[Frames.SPECS[key].frame]
		if entries[key] and entries[key][5] ~= 1 and unit and unit:IsVisible() then
			local cast = entries[key .. "cast"]
			if not (cast and cast[5] == 1) then add(unit.spellbar or (key == "pet" and _G.PetCastingBarFrame)) end
		end
	end
	for _, name in ipairs({ "FocusFrameToT", "WatchFrame", "WatchFrameHeader", "MinimapCluster",
		"MainMenuExpBar", "ReputationWatchBar" }) do shown(name) end
	for i = 1, 4 do
		shown("PartyMemberFrame" .. i)
		shown("Boss" .. i .. "TargetFrame")
	end
	for _, name in ipairs(Frames.MICRO) do shown(name) end
	for _, name in ipairs(Frames.SPECS.bags.members) do shown(name) end
	add(Frames.holders.chat)
	local W, H = UIParent:GetWidth(), UIParent:GetHeight()
	-- Maximum stock buff/debuff block beside the minimap (see the tracker layout).
	local base = Layouts.BUILTIN[Layouts.BaseOf(F.Store.DB(), F.lastName)]
	local stockAuras = false
	for _, key in ipairs({ "buffs", "debuffs", "targetbuffs" }) do
		local e = entries[key]
		local grow = Layouts.GROW[key]
		if e and (not Layouts.Same(e, base[key]) or Layouts.Option(entries, grow, 2, 1, 4, 1) ~= 1) then
			if e[5] ~= 1 then add(Frames.holders[key]) end
		elseif grow then stockAuras = true end
	end
	if stockAuras then boxes[#boxes + 1] = { W - 560, W - 180, H - 298, H - 13 } end
	return boxes
end

local function gridShown(key, entries)
	local e, spec = entries[key], Frames.SPECS[key]
	local bar = spec.bar and _G[spec.bar]
	return e and e[5] ~= 1 and (not bar or bar:IsVisible())
end

local function nearestSlot(l, b, w, h, W, H, boxes)
	if freeBox(l, b, w, h, W, H, boxes) then return l, b end
	if w > W or h > H then return end
	local xs, ys = { l, 0, W - w }, { b, 0, H - h }
	for _, box in ipairs(boxes) do
		xs[#xs + 1], xs[#xs + 2] = box[2], box[1] - w
		ys[#ys + 1], ys[#ys + 2] = box[4], box[3] - h
	end
	table.sort(xs, function(a, c) return math.abs(a - l) < math.abs(c - l) end)
	table.sort(ys, function(a, c) return math.abs(a - b) < math.abs(c - b) end)
	local x, y, best
	for _, cy in ipairs(ys) do
		local dy = cy - b
		if best and dy * dy >= best then break end
		if cy >= 0 and cy <= H - h then
			for _, cx in ipairs(xs) do
				local dx = cx - l
				local distance = dx * dx + dy * dy
				if best and distance >= best then break end
				if freeBox(cx, cy, w, h, W, H, boxes) then x, y, best = cx, cy, distance end
			end
		end
	end
	return x, y
end

-- Keep explicit moves where the player put them. Place stock defaults after the
-- primary grids, and a rotated default after its unchanged neighbours.
local function placeDefaultGrids(entries, name, bars)
	local W, H = UIParent:GetWidth(), UIParent:GetHeight()
	local base = Layouts.BUILTIN[Layouts.BaseOf(F.Store.DB(), name)]
	local fixed, stock, rotated = {}, {}, {}
	local boxes = hudBoxes(entries)
	local function addGrid(l, b, w, h)
		boxes[#boxes + 1] = { l, l + w, b, b + h }
	end
	local function reservePage(key, l, r, b, t)
		if key ~= "bar1" then return end
		local y = (b + t) / 2
		if r + Frames.PAGE_W <= W then addGrid(r, y - 32, Frames.PAGE_W, 64)
		elseif l >= Frames.PAGE_W then addGrid(l - Frames.PAGE_W, y - 32, Frames.PAGE_W, 64) end
	end
	for _, key in ipairs(GRID_KEYS) do
		local holder, e, original = Frames.holders[key], entries[key], base[key]
		if holder and gridShown(key, entries) then
			local gk = Layouts.GRID[key]
			local atDefault = e[1] == original[1] and e[2] == original[2] and e[3] == original[3]
			if atDefault and entries[gk][5] ~= base[gk][5] then
				rotated[#rotated + 1] = key
			elseif atDefault and (Frames.SPECS[key].stock or key == "bar3" and original[5] == 1) then
				stock[#stock + 1] = key
			else
				fixed[#fixed + 1] = key
			end
		end
	end
	for _, key in ipairs(fixed) do
		local box = frameBox(Frames.holders[key])
		if box then
			boxes[#boxes + 1] = box
			reservePage(key, unpack(box))
		end
	end
	for _, keys in ipairs({ stock, rotated }) do
		for _, key in ipairs(keys) do
			local holder = Frames.holders[key]
			local w, h = Frames.BarSize(Frames.BarSpec(key, bars, entries), 1)
			local requested = Frames.ShownEntry(key, entries[key], name, bars)
			local reserve = key == "bar1" and Frames.PAGE_W or 0
			local function placeAtScale(scale)
				local e = fitGrid(key, { requested[1], requested[2], requested[3], scale, requested[5], requested[6] }, w, h)
				local width, height = w * e[4], h * e[4]
				local l, b = Frames.RectOf(e, width, height, W, H)
				local x, y = nearestSlot(l, b, width + reserve, height, W, H, boxes)
				if not x then return end
				e[2], e[3] = e[2] + x - l, e[3] + y - b
				return e
			end
			local e = placeAtScale(requested[4])
			if not e then
				-- Keep the largest scale that fits. The saved size is untouched.
				local low, high = min(.25, requested[4]), requested[4]
				e = placeAtScale(low)
				if e then
					while high - low >= .01 do
						local mid = (low + high) / 2
						local trial = placeAtScale(mid)
						if trial then low, e = mid, trial else high = mid end
					end
				else
					e = fitGrid(key, requested, w, h)
				end
			end
			local width, height = w * e[4], h * e[4]
			if math.abs(holder:GetWidth() - width) > 1e-6 then
				local spec = Frames.SPECS[key]
				apply[spec.kind](key, e, spec, bars)
			else
				placeHolder(holder, e, w, h)
			end
			local box = frameBox(holder)
			boxes[#boxes + 1] = box
			reservePage(key, unpack(box))
		end
	end
end

-- A protected control follows its existing anchor in combat. Check the whole
-- supported shrink interval before choosing that anchor: clamp motion is linear
-- between the viewport sizes where a holder first touches either edge.
local function holderAxis(holder, index)
	local point, _, relative, x, y = holder:GetPoint(1)
	local p, offset, size = PX, x, holder:GetWidth()
	if index == 2 then p, offset, size = PY, y, holder:GetHeight() end
	return p[relative], (offset or 0) - p[point] * size, size
end

local function resizeBand(top, bar, dockSize, start, size, W, H, axis)
	local ap, ax, aw = holderAxis(top, axis)
	local bp, bx, bw = holderAxis(bar, axis)
	local minW, minH = min(W, 1024), min(H, 720)
	local low, high = axis == 1 and minW or minH, axis == 1 and W or H
	local rawTop = top:GetWidth() > minW or top:GetHeight() > minH
	local rawBar = bar:GetWidth() > minW or bar:GetHeight() > minH
	local lines = { { ap, ax }, { bp, bx }, { 0, 0 }, { 1, -aw }, { 1, -bw } }
	local lower, upper = math.huge, -math.huge
	local function sample(screen)
		local topRaw, barRaw = ap * screen + ax, bp * screen + bx
		local topEdge = max(0, min(screen - aw, topRaw))
		local barEdge = max(0, min(screen - bw, barRaw))
		-- Include the unclamped motion of a holder that can exceed the viewport.
		local l = (rawBar and min(barEdge, barRaw) or barEdge) - start - size
		local r = (rawBar and max(barEdge, barRaw) or barEdge) + bw - start
		lower = l < -1e-6 and -math.huge or min(lower, l - (rawTop and max(topEdge, topRaw) or topEdge))
		upper = r > screen - dockSize + 1e-6 and math.huge or max(upper, r - (rawTop and min(topEdge, topRaw) or topEdge))
	end
	sample(low)
	sample(high)
	for i, a in ipairs(lines) do
		for j = i + 1, #lines do
			local b = lines[j]
			if a[1] ~= b[1] then
				local cross = (b[2] - a[2]) / (a[1] - b[1])
				if cross > low and cross < high then sample(cross) end
			end
		end
	end
	return lower, upper
end

local function dockPosition(top, boxes, hud, stock, width, height, parts, W, H)
	local l, r, b, t = top:GetLeft(), top:GetRight(), top:GetBottom(), top:GetTop()
	local center = (l + r) / 2
	local x = max(width / 2, min(center, W - width / 2))
	local y = max(0, min(t - height, H - height))
	local full = { { width, 0, height } }
	local function find(gridParts)
		local forbidden = {}
		local xs, ys, seenX, seenY = {}, {}, {}, {}
		local function addX(cx)
			if cx >= width / 2 and cx <= W - width / 2 and not seenX[cx] then
				xs[#xs + 1], seenX[cx] = cx, true
			end
		end
		local function addY(cy)
			if cy >= 0 and cy <= H - height and not seenY[cy] then
				ys[#ys + 1], seenY[cy] = cy, true
			end
		end
		addX(x) addX(width / 2) addX(W - width / 2)
		addY(y) addY(0) addY(H - height)
		local function block(xl, xr, yb, yt)
			forbidden[#forbidden + 1] = { xl, xr, yb, yt }
			addX(xr + 4) addX(xl - 4) addX(xr) addX(xl)
			addY(yt) addY(yb)
		end
		local function obstacles(list, shapes)
			for _, box in ipairs(list) do
				for _, part in ipairs(shapes) do
					block(box[1] - part[1] / 2, box[2] + part[1] / 2,
						box[3] - part[2] - part[3], box[4] - part[2])
				end
			end
		end
		obstacles(boxes, gridParts)
		obstacles(hud, parts)
		for _, bar in ipairs(stock) do
			for _, part in ipairs(gridParts) do
				local xl, xr = resizeBand(top, bar, width, (width - part[1]) / 2, part[1], W, H, 1)
				local yb, yt = resizeBand(top, bar, height, part[2], part[3], W, H, 2)
				block(l + width / 2 + xl, l + width / 2 + xr, b + yb, b + yt)
			end
		end
		local function band(cy)
			local spans = {}
			for _, box in ipairs(forbidden) do
				if cy > box[3] + 1e-6 and cy < box[4] - 1e-6 then spans[#spans + 1] = box end
			end
			return spans
		end
		local function clear(cx, cy, spans)
			if cx < width / 2 or cx > W - width / 2 or cy < 0 or cy > H - height then return false end
			for _, span in ipairs(spans or band(cy)) do
				if cx > span[1] + 1e-6 and cx < span[2] - 1e-6 then return false end
			end
			return true
		end
		if clear(x, t + 4) then return x, t + 4 end
		-- Keep the same horizontal anchor when only the preferred gap is occupied.
		if clear(x, t) then return x, t end
		local right, left = r + 4 + width / 2, l - 4 - width / 2
		local beside = band(y)
		if clear(right, y, beside) then return right, y end
		if clear(left, y, beside) then return left, y end
		if clear(x, b - 4 - height) then return x, b - 4 - height end

		-- Include the empty container margins in the viewport bounds, and use
		-- the visible controls' edges when checking space around the HUD.
		for _, cy in ipairs(ys) do
			local spans = band(cy)
			for _, cx in ipairs(xs) do
				if clear(cx, cy, spans) then return cx, cy end
			end
		end
	end
	local sx, sy = find(full)
	if not sx then sx, sy = find(parts) end
	return sx, sy, x, y
end

function Frames.DockCoA()
	if InCombatLockdown() then return 0 end
	local top, topY
	local ui = UIParent:GetEffectiveScale()
	local entries = F.lastEntries
	if not entries then return 0 end
	local boxes, hud, stockBars = {}, hudBoxes(entries), {}
	local function addBox(f)
		boxes[#boxes + 1] = frameBox(f)
	end
	for _, key in ipairs(DOCK_BARS) do
		local h = Frames.holders[key]
		local spec = Frames.SPECS[key]
		local e = F.lastEntries and F.lastEntries[key]
		local stock = spec.stock and _G[spec.bar]
		if h and e and e[5] ~= 1 and (not spec.stock or (stock and stock:IsVisible())) then
			local t = h:GetTop()
			if t then
				addBox(h)
				if spec.bar and _G[spec.bar] and _G[spec.bar]:IsVisible() then stockBars[#stockBars + 1] = h end
				if not topY or t > topY then top, topY = h, t end
			end
		end
	end
	if not top then return 0 end
	if F.lastEntries.bar1 and F.lastEntries.bar1[5] ~= 1 then
		for _, name in pairs(Frames.PAGE) do
			local f = _G[name]
			if f and f:IsVisible() then addBox(f) end
		end
	end

	for _, key in ipairs({ "stance", "petbar" }) do
		local spec = Frames.SPECS[key]
		local f = _G[spec.frame or spec.strip]
		if f and f:IsVisible() and entries[key][5] ~= 1 then hud[#hud + 1] = frameBox(Frames.holders[key]) end
	end

	local function dockable(f)
		return f and f.GetPoint and f:GetNumPoints() >= 1
	end
	local function originalScale(f)
		local now, previous = f:GetScale(), dockScales[f]
		if previous and now == previous.shown then return previous.base end
		return now
	end
	local function scaled(f, base, factor)
		local shown = base * factor
		if f:GetScale() ~= shown then f:SetScale(shown) end
		dockScales[f] = { base = base, shown = shown }
	end
	local docked = {}
	for _, name in ipairs(Frames.COA_DOCK) do
		local f = _G[name]
		if dockable(f) then
			local _, rel = f:GetPoint(1)
			local isOurs = rel and rel.key and Frames.holders[rel.key] == rel
			if rel == _G.MainMenuBar or (dock and rel == dock) or isOurs then
				local base = originalScale(f)
				local ratio = f:GetEffectiveScale() / ui * base / f:GetScale()
				docked[#docked + 1] = { frame = f, base = base,
					w = f:GetWidth() * ratio, h = f:GetHeight() * ratio, class = name == "CoAMultiCastActionBarFrame" }
			end
		end
	end

	-- Reserve the class bar's height even while hidden. An encounter button can appear in combat.
	local ex = _G.ExtraActionBar
	local extraBase, extraRatio, buttonW, buttonH, moveExtra
	if dockable(ex) then
		local point, rel, at, x, y = ex:GetPoint(1)
		local mine = ex.CoAModernUIPlaced
		local ours = rel == dock and point == "BOTTOM" and at == "BOTTOM" and mine
			and math.abs(x or 0) < 0.01 and math.abs((y or 0) - mine) < 0.01
		local own = rel == UIParent and point == "BOTTOM" and math.abs(x or 0) < 0.01 and math.abs((y or 0) - 240) < 0.01
		local old = rel and ((rel.key and Frames.holders[rel.key] == rel) or rel == _G.CoAMultiCastActionBarFrame)
		if ours or own or old then
			moveExtra = true
			extraBase = originalScale(ex)
			extraRatio = ex:GetEffectiveScale() / ui * extraBase / ex:GetScale()
			local button = _G.ExtraActionButton1
			buttonW, buttonH = 52 * extraRatio, 52 * extraRatio
			if button then
				local ratio = button:GetEffectiveScale() / ui * extraBase / ex:GetScale()
				buttonW, buttonH = button:GetWidth() * ratio, button:GetHeight() * ratio
			end
		end
	end
	if #docked == 0 and not moveExtra then return 0 end
	local W, H = UIParent:GetWidth(), UIParent:GetHeight()
	local function fit(factor)
		local parts, width, height, extraOffset = {}, 0, 0, 0
		for _, control in ipairs(docked) do
			local w, h = control.w * factor, control.h * factor
			parts[#parts + 1] = { w, 0, h }
			width, height = max(width, w), max(height, h)
			if control.class then extraOffset = h + 4 end
		end
		if moveExtra then
			parts[#parts + 1] = { buttonW * factor, extraOffset, buttonH * factor }
			width = max(width, ex:GetWidth() * extraRatio * factor)
			height = max(height, extraOffset + ex:GetHeight() * extraRatio * factor)
		end
		local x, y, fallbackX, fallbackY = dockPosition(top, boxes, hud, stockBars, width, height, parts, W, H)
		return { x = x, y = y, w = width, h = height, offset = extraOffset, scale = factor,
			fallbackX = fallbackX, fallbackY = fallbackY }
	end
	local slot = fit(1)
	if not slot.x then
		-- Keep a common scale when the shown controls exhaust all full-size slots.
		local low, high = .5, 1
		local compact = fit(low)
		if compact.x then
			slot = compact
			while high - low >= .025 do
				local mid = (low + high) / 2
				local trial = fit(mid)
				if trial.x then low, slot = mid, trial else high = mid end
			end
		else
			-- A custom layout can exhaust the viewport. Keep both controls reachable.
			slot.x, slot.y = slot.fallbackX, slot.fallbackY
		end
	end
	local center = (top:GetLeft() + top:GetRight()) / 2
	if not dock then
		dock = CreateFrame("Frame", nil, UIParent)
		dock:SetFrameStrata(Frames.HUD_STRATA)
		dock:SetClampedToScreen(true)
	end
	-- The shared bounds follow the grid and clamp as a unit even while secure controls are locked.
	dock:SetSize(slot.w, slot.h)
	dock:ClearAllPoints()
	dock:SetPoint("BOTTOM", top, "TOP", slot.x - center, slot.y - topY)
	for _, control in ipairs(docked) do
		local f = control.frame
		scaled(f, control.base, slot.scale)
		f:ClearAllPoints()
		f:SetPoint("BOTTOM", dock, "BOTTOM", 0, 0)
		f.CoAModernUIDocked = true
	end
	if moveExtra then
		local ny = slot.offset / (extraRatio * slot.scale)
		scaled(ex, extraBase, slot.scale)
		ex:ClearAllPoints()
		ex:SetPoint("BOTTOM", dock, "BOTTOM", 0, ny)
		ex.CoAModernUIPlaced = ny
		ex.CoAModernUIDocked = true
	end
	return #docked + (moveExtra and 1 or 0)
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- The chat window (ChatFrame1, a ScrollingMessageFrame: not protected) goes inside the layout's block (Layouts.CHAT, CHAT_INSET) and
-- the game's frame manager is kept off it by its own flag (ChatFrame1 is in UIPARENT_MANAGED_FRAME_POSITIONS, UIParent.lua:1868).
-- HOW A CHAT MOVED BY HAND IS TOLD: the game saves the chat window's place (FCF_SavePositionAndDimensions) only when the player drags
-- it by its tab (FCF_StopDragging, FloatingChatFrame.lua:1144-1159) or lets go of its resize grip (FloatingChatFrame.xml:539-567). A hook
-- on that save marks the chat as his for the session: no apply moves it again (Edit Mode still can, when he moves its box). A place
-- the game RESTORES from its saved file at login (FCF_RestorePositionAndDimensions, also SetUserPlaced) is NOT taken as his: ElvUI
-- ran ElvUI, so it cannot be told from his own. To keep his own place across sessions he moves the chat in Edit Mode (his layout).
-- The game puts the chat back from that file at UPDATE_CHAT_WINDOWS; a hook on the restore puts it back in the layout's block on
-- the next screen frame (not protected, so also in a fight).
-- ---------------------------------------------------------------------------------------------------------------------------
Frames.CHAT_MIN_W, Frames.CHAT_MIN_H = 296, 120   -- FloatingChatFrameTemplate <minResize> (FloatingChatFrame.xml:517-519)
function Frames.ChatBlock(name)
	local c = Layouts.CHAT[Layouts.BaseOf(F.Store.DB(), name)] or Layouts.CHAT.Compact
	return c[1], c[2]
end
apply.chat = function(key, e, spec)
	local f = _G[spec.frame]
	if not f then return false end
	local h = Frames.Holder(key)
	local I = Layouts.CHAT_INSET
	-- FIRST, so no path that re-places the chat (an apply, the regions worker, Edit Mode) can put his drag back before it is told
	Frames.TakeChatSave(f)
	if f.CoAModernUIHis then
		-- his: the box shows where his window is; nothing of the window is touched
		local l, b, w, ht = f:GetLeft(), f:GetBottom(), f:GetWidth(), f:GetHeight()
		if l and b then
			h:SetSize(w + I.left + I.right, ht + I.bottom + I.top)
			h:ClearAllPoints()
			h:SetPoint("BOTTOMLEFT", UIParent, "BOTTOMLEFT", l - I.left, b - I.bottom)
		end
		Frames.ChatPanel(f, true)
		return "his"
	end
	if e[5] == 1 then
		-- « hidden » in Edit Mode = CoA Modern UI does not place the chat: the game's own manager does again (nothing is hidden)
		if f.CoAModernUIPlaced then f.ignoreFramePositionManager = nil f.CoAModernUIPlaced = nil end
		Frames.ReleaseChat(f)
		Frames.ChatPanel(f, false)   -- 2h: the game's chat, the game's look
		return "game"
	end
	local bw, bh = Frames.ChatBlock(Frames.applyingName or F.lastName)
	local cw = max(Frames.CHAT_MIN_W, bw * e[4] - I.left - I.right)
	local ch = max(Frames.CHAT_MIN_H, bh * e[4] - I.bottom - I.top)
	placeHolder(h, { e[1], e[2], e[3], 1, e[5], e[6] }, cw + I.left + I.right, ch + I.bottom + I.top)
	if not f.CoAModernUINative then   -- 2f: the game's place and size before CoA Modern UI first places it (given back by ReleaseChat)
		local pts = {}
		for i = 1, f:GetNumPoints() do pts[i] = { f:GetPoint(i) } end
		f.CoAModernUINative = { w = f:GetWidth(), h = f:GetHeight(), points = pts }
	end
	f.ignoreFramePositionManager = true
	f:ClearAllPoints()
	f:SetSize(cw, ch)
	f:SetPoint("BOTTOMLEFT", h, "BOTTOMLEFT", I.left, I.bottom)
	f.CoAModernUIPlaced, f.CoAModernUISize = true, { cw, ch }
	Frames.ChatPanel(f, true)
	return true
end
-- box): a panel of ours around the chat window, as large as the layout's chat block (the window inside it by Layouts.CHAT_INSET), a child
-- of the window (it follows his own drag too, and keeps the chat's strata, under its text). Made once, out of combat (the apply); shown
-- while CoA Modern UI places the chat or the chat is his, hidden when Edit Mode gives the chat back to the game. Never takes the mouse.
Frames.CHAT_PANEL = { 0.059, 0.059, 0.059, 0.8 }
function Frames.ChatPanel(cf, show)
	local p = cf and cf.CoAModernUIPanel
	if not p and show and cf and not InCombatLockdown() then
		local I = Layouts.CHAT_INSET
		p = CreateFrame("Frame", nil, cf)
		p:SetBackdrop(Style.BACKDROP)
		p:SetBackdropColor(Frames.CHAT_PANEL[1], Frames.CHAT_PANEL[2], Frames.CHAT_PANEL[3], Frames.CHAT_PANEL[4])
		p:SetBackdropBorderColor(0, 0, 0, 1)
		p:SetPoint("TOPLEFT", cf, "TOPLEFT", -I.left, I.top)
		p:SetPoint("BOTTOMRIGHT", cf, "BOTTOMRIGHT", I.right, -I.bottom)
		p:SetFrameLevel(max(0, (cf:GetFrameLevel() or 1) - 1))
		p:EnableMouse(false)
		cf.CoAModernUIPanel = p
	end
	if p then if show then p:Show() else p:Hide() end end
	return p
end
-- The window is no longer as CoA Modern UI left it: off its block's holder, or another size (a drag by its tab re-anchors it to the screen,
-- its resize grip changes its size).
function Frames.ChatOffBlock(cf)
	local _, rel = cf:GetPoint(1)
	if rel ~= Frames.holders.chat then return true end
	local s = cf.CoAModernUISize
	return s and (math.abs((cf:GetWidth() or 0) - s[1]) > 0.5 or math.abs((cf:GetHeight() or 0) - s[2]) > 0.5) or false
end
-- before CoA Modern UI first placed it, then the game's own restore from its chat file (its saved place and size, and its user-placed flag,
-- as at login: a place the player saved is his again, none = the game's frame manager places it). The manager flag is cleared by apply.chat.
function Frames.ReleaseChat(f)
	local n = f.CoAModernUINative
	if not n then return false end
	f.CoAModernUINative, f.CoAModernUISize = nil, nil
	f:ClearAllPoints()
	f:SetSize(n.w, n.h)
	for _, p in ipairs(n.points) do f:SetPoint(p[1], p[2], p[3], p[4], p[5]) end
	if type(ChatRestore) == "function" then ChatRestore(f) end
	return true
end
-- The chat window again in the layout's block (after the game's restore from its saved file).
-- is not the one on screen (a resize, the end of an Edit Mode preview, a switch: in a fight the protected frames wait for its end), the
-- chat, which is not protected, goes at once to the block of the layout that will be applied: the deferred swap's unprotected part.
function Frames.PlaceChat()
	if not (F.active and F.lastEntries) then return false end
	local e, name = F.lastEntries.chat, F.lastName
	local now, from = F.AppliedName()
	if not F.override and now ~= name then
		local entries = from and Layouts.Resolve(nil, now) or Layouts.Resolve(F.Store.DB(), now)
		e, name = entries.chat, now
	end
	if not e then return false end
	local was = Frames.applyingName
	Frames.applyingName = name
	local ok, res = pcall(apply.chat, "chat", e, Frames.SPECS.chat)
	Frames.applyingName = was
	Frames.results.chat = ok and res or ("error: " .. tostring(res))
	return ok and res
end
-- The player dragged / resized the chat window (the game's save of its place): his for this session.
function Frames.ChatMoved(cf)
	if not (F.active and cf and cf == _G.ChatFrame1) or cf.CoAModernUIHis then return end
	cf.CoAModernUIHis = true
	cf.ignoreFramePositionManager = true
	F.SayLater("the chat stays where you put it this session; to keep it there, move it in Edit Mode (/coaui edit).")
end
-- apply and on the screen frame after every run of the game's frame manager (which puts both anchors back, in a fight too: a boss
-- pull runs it, TargetFrame.lua:174). Stock WatchFrame is unprotected. One the player moved (IsUserPlaced) is his and left alone.
-- hidden until there is room again (its header would land on the target frame; ElvUI hides it in boss fights too).
Frames.TRACKER_ROOM = 24   -- its header: 16 high, 6 under its top (WatchFrame.xml:272-280), and 2 of air
local function anchorY(f, point)
	for i = 1, f:GetNumPoints() do
		local p, rel, rp, _, py = f:GetPoint(i)
		if p == point and rel and rel.GetBottom then
			local b, h = rel:GetBottom(), rel:GetHeight()
			if b and h then return b + PY[rp or p] * h + (py or 0) end
		end
	end
end
local function topPoint(f)
	for i = 1, f:GetNumPoints() do
		local p, rel, rp, x, y = f:GetPoint(i)
		if p == "TOPRIGHT" or p == "TOPLEFT" then return p, rel, rp, x, y end
	end
end
local function ownTracker(wf, point, x, top, bpoint, bottom)
	wf:ClearAllPoints()
	wf:SetPoint(point, UIParent, point, x, top)
	wf:SetPoint(bpoint, UIParent, bpoint, x, bottom)
	wf.CoAModernUITopAt, wf.CoAModernUITop = { point, x, top }, true
end
-- clear of the boss stack, the unit frames and the regions, tall enough for one quest with its item button (Frames.TRACKER_QUEST).
Frames.TRACKER_QUEST = 84   -- its lines start 42 under its top (WatchFrame.xml:316-322), +10 (WATCHFRAME_INITIAL_OFFSET), a title and one
                            -- objective of 16 (WATCHFRAME_LINEHEIGHT); a quest that does not fit is not shown (WatchFrame.lua:1005-1008)
function Frames.CompactTracker(wf, t)
	local c = t.compact
	if not c then return false end
	local top = UIParent:GetHeight() + c[2]
	if top - c[3] < Frames.TRACKER_QUEST then return false end
	ownTracker(wf, "TOPLEFT", c[1], c[2], "BOTTOMLEFT", c[3])
	return true
end
local function canChangeTracker(wf, holder)
	local canChange = F.Regions.CanChange
	return canChange(wf) and (not holder or canChange(holder))
end

function Frames.PlaceTracker()
	local wf, name = _G.WatchFrame, F.lastName
	local mover = F.Edit and F.Edit.movers.tracker
	if not (F.active and wf and name and wf.GetNumPoints) or (mover and mover.moving) then return false end
	local base = Layouts.BaseOf(F.Store.DB(), name)
	local t = Layouts.TRACKER[base]
	if not t then return false end
	local entries = F.lastEntries
	local e = entries and entries.tracker
	local custom = e and not Layouts.Same(e, Layouts.BUILTIN[base].tracker)
	local height = Layouts.Option(entries, "trackerheight", 2, 0, Layouts.TRACKER_MAX, 0)
	local holder = Frames.holders.tracker
	if not canChangeTracker(wf, holder) then return false end
	holder = holder or Frames.Holder("tracker")
	local wasCustom = wf.CoAModernUICustom
	local oldHeight = Frames.trackerHeight
	local p, rel, rp, px, py = topPoint(wf)
	local at = wf.CoAModernUITopAt
	local ours = p and at and rel == UIParent and p == at[1] and math.abs((px or 0) - at[2]) < 0.01 and math.abs((py or 0) - at[3]) < 0.01
	if p and not ours and rel ~= holder then wf.CoAModernUIGameTop = { p, rel, rp, px or 0, py or 0 } end
	local g = wf.CoAModernUIGameTop
	if wf.CoAModernUICustom then
		wf:ClearAllPoints()
		if g then wf:SetPoint(unpack(g)) end
		p, rel = topPoint(wf)
		wf.CoAModernUICustom = nil
	end
	if wf.IsUserPlaced and wf:IsUserPlaced() and not custom and height == 0 then
		F.Regions.Preview(holder, e, wf, wf:GetWidth(), wf:GetHeight())
		return false
	end
	local x = 0
	for i = 1, wf:GetNumPoints() do
		local bp, _, _, bx = wf:GetPoint(i)
		if bp == "BOTTOMRIGHT" or (bp == "TOPRIGHT" and x == 0) then x = bx or 0 end
	end
	if ours and g and g[1] == "TOPRIGHT" then x = g[4] end   -- the game's x (-CONTAINER_OFFSET_X), as its bottom anchor has it
	if t.top then
		ownTracker(wf, t.top[1], t.top[2], t.top[3], "BOTTOMRIGHT", t.bottom)
	else
		if ours and g then
			wf:ClearAllPoints()
			wf:SetPoint(g[1], g[2], g[3], g[4], g[5])
		end
		wf.CoAModernUITopAt, wf.CoAModernUITop = nil, nil
		wf:SetPoint("BOTTOMRIGHT", UIParent, "BOTTOMRIGHT", x, t.bottom)
	end
	wf.CoAModernUIPlaced = true
	local top = anchorY(wf, "TOPRIGHT")
	if top and top - t.bottom < Frames.TRACKER_ROOM then
		-- the compact slot first; hidden only when it has no room either (2e hid it here)
		if Frames.CompactTracker(wf, t) then
			if wf.CoAModernUIHidden then wf.CoAModernUIHidden = nil wf:Show() end
		elseif wf:IsShown() then wf:Hide() wf.CoAModernUIHidden = true end
	elseif wf.CoAModernUIHidden then
		wf.CoAModernUIHidden = nil
		wf:Show()
	end
	local width = wf:GetWidth()
	local nativeHeight = (wf:GetTop() or 0) - (wf:GetBottom() or 0)
	if nativeHeight < Frames.TRACKER_ROOM then nativeHeight = Frames.SPECS.tracker.h end
	Frames.trackerHeight = height > 0 and max(Layouts.TRACKER_MIN, height) or nativeHeight
	if custom or height > 0 then
		local W, H = UIParent:GetWidth(), UIParent:GetHeight()
		local h = min(Frames.trackerHeight, H)
		local scale = wf:GetEffectiveScale() / UIParent:GetEffectiveScale()
		local span = width * scale
		local pos = e
		if not custom then
			local right, upper = wf:GetRight(), wf:GetTop()
			if right and upper then pos = { "TOPRIGHT", right - W, upper - H, 1, e[5] } end
		end
		pos = Frames.Clamp({ pos[1], pos[2], pos[3], 1, pos[5] }, span, h, W, H)
		-- WatchFrameLines has a zero left inset. Both QuestPOI templates
		-- are 32 wide and put their right edge at the quest title's left.
		local left = Frames.RectOf(pos, span, h, W, H)
		pos[2] = pos[2] + max(0, min(32 * scale, W - span) - left)
		placeHolder(holder, pos, span, h)
		wf:ClearAllPoints()
		wf:SetPoint("TOPRIGHT", holder, "TOPRIGHT", 0, 0)
		wf:SetPoint("BOTTOMRIGHT", holder, "BOTTOMRIGHT", 0, 0)
		wf.CoAModernUICustom = true
		if wf.CoAModernUIHidden and pos[5] ~= 1 then wf.CoAModernUIHidden = nil wf:Show() end
		if pos[5] == 1 and wf:IsShown() then wf:Hide() wf.CoAModernUIHidden = true end
	else
		F.Regions.Preview(holder, e, wf, width, nativeHeight)
	end
	if (wf.CoAModernUICustom or wasCustom) and (Frames.trackerHeight ~= oldHeight or wf.CoAModernUICustom ~= wasCustom)
		and wf:IsShown() and type(_G.WatchFrame_Update) == "function" and not InCombatLockdown() then
		_G.WatchFrame_Update(wf)
	end
	return true
end
-- The hooks on the game's own functions run inside runs we do not own (an add-on may call the manager; the chat restore runs in an event
-- proves them from their bytecode, as the slash line's ring); the work runs in the worker's own run on the next screen frame, also in a
-- fight (neither the chat nor the tracker is protected). The chat-save hook leaves a C-side mark: the run then tells his drag.
local regionsTask = CreateFrame("Frame")
regionsTask:Hide()
Frames.regionsTask = regionsTask
local RegSet, RegShow = regionsTask.SetAttribute, regionsTask.Show
local function ringRegions()
	RegShow(regionsTask)
end
local function ringChatSaved()
	RegSet(regionsTask, "coamodernui-chatsaved", 1)
	RegShow(regionsTask)
end
Frames.ringRegions, Frames.ringChatSaved = ringRegions, ringChatSaved
-- an apply or Edit Mode in the same screen frame), so his drag is told before anything puts the window back. `drop`: Edit Mode moved
-- the chat's box (his explicit choice wins over the drag).
function Frames.TakeChatSave(cf, drop)
	if not regionsTask:GetAttribute("coamodernui-chatsaved") then return false end
	regionsTask:SetAttribute("coamodernui-chatsaved", nil)
	if not drop and cf and cf.CoAModernUIPlaced and not cf.CoAModernUIHis and Frames.ChatOffBlock(cf) then Frames.ChatMoved(cf) return true end
	return false
end
regionsTask:SetScript("OnUpdate", function(self)
	self:Hide()
	if not F.active then self:SetAttribute("coamodernui-chatsaved", nil) return end
	local cf = _G.ChatFrame1
	Frames.TakeChatSave(cf)
	Frames.PlaceTracker()
	if cf and not cf.CoAModernUIHis and F.lastEntries then Frames.PlaceChat() end
	Frames.PlaceStatus()   -- 2g: the XP / reputation bars after the game's reputation update
end)

-- Barber exit shows WatchFrame directly. Check visibility in a fresh run without reflowing the tracker.
local trackerTask = CreateFrame("Frame")
trackerTask:Hide()
local TrackerShow = trackerTask.Show
local function ringTrackerShown()
	TrackerShow(trackerTask)
end
trackerTask:SetScript("OnUpdate", function(self)
	self:Hide()
	local entry = F.active and F.lastEntries and F.lastEntries.tracker
	local wf = _G.WatchFrame
	if entry and entry[5] == 1 and wf and wf:IsShown() and canChangeTracker(wf, Frames.holders.tracker) then
		wf:Hide()
		wf.CoAModernUIHidden = true
	end
end)

-- The main bar strip stays where the game keeps it (the vehicle and possess code shows and hides it), but invisible and click-through.
-- in every layout and in Edit Mode; hidden with bar 1. They are plain buttons (ActionBar_PageUp / Down), not protected.
Frames.PAGE = { up = "ActionBarUpButton", down = "ActionBarDownButton", number = "MainMenuBarPageNumber" }
-- The room they need beside the bar: the arrows start 2 units off the bar and are 32 wide, the number sits 36 off (about 14 wide).
Frames.PAGE_W = 52
Frames.PAGE_NUMBER_OFFSET = 36
function Frames.MainBar(entries)
	local m = _G.MainMenuBar
	if m and m.EnableMouse then m:EnableMouse(false) end
	local h = Frames.holders.bar1
	local e = entries and entries.bar1
	local up, down, num = _G[Frames.PAGE.up], _G[Frames.PAGE.down], _G[Frames.PAGE.number]
	if not (h and e) or e[5] == 1 then
		hide(up) hide(down)
		if num and num.SetAlpha then num:SetAlpha(0) end
		return
	end
	local right = true
	local l, r, W = h:GetLeft(), h:GetRight(), UIParent:GetWidth()
	if l and r and W and r + Frames.PAGE_W > W and l >= Frames.PAGE_W then right = false end
	local o = Frames.PAGE_NUMBER_OFFSET
	if up then unhide(up) up:ClearAllPoints() if right then up:SetPoint("BOTTOMLEFT", h, "RIGHT", 2, 0) else up:SetPoint("BOTTOMRIGHT", h, "LEFT", -2, 0) end end
	if down then unhide(down) down:ClearAllPoints() if right then down:SetPoint("TOPLEFT", h, "RIGHT", 2, 0) else down:SetPoint("TOPRIGHT", h, "LEFT", -2, 0) end end
	if num then
		if num.SetAlpha then num:SetAlpha(1) end
		if num.SetFontObject and Style.fonts.CoAModernUIFontNumber then num:SetFontObject(Style.fonts.CoAModernUIFontNumber) end
		num:SetTextColor(1, 1, 1, 1)
		num:ClearAllPoints()
		if right then num:SetPoint("LEFT", h, "RIGHT", o, 0) else num:SetPoint("RIGHT", h, "LEFT", -o, 0) end
	end
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- at 590 on his 2158-unit UI); it is drawn hung off UIParent's centre line (BOTTOM centre, TOP centre for a frame on the top), at the
-- offset from the centre it has on that screen. They all hang off the same point, so a resize, in combat too (nothing can be
-- re-applied there), moves them together and no overlap can appear before the next apply. On the measured width the holder lands
-- Display only: the layout entry, Edit Mode's working copy and the file keep the numbers (nothing is saved for it, Deltas sees no
-- change). An entry the player moved (any other point / x / y) is his and is placed as it is.
-- ---------------------------------------------------------------------------------------------------------------------------
function Frames.ShownEntry(key, e, name, bars)
	if not (e and e[5] ~= 1) then return e end
	local base = Layouts.BaseOf(F.Store.DB(), name)
	local dw = Layouts.CENTRE_KEYS[base] and Layouts.CENTRE_KEYS[base][key] and Layouts.REF[base]
	local b = Layouts.BUILTIN[base] and Layouts.BUILTIN[base][key]
	local grid = key == "stance" and F.lastEntries and F.lastEntries.stancegrid
	if base == "Wide" and grid and grid[4] == Layouts.STANCE_CENTRE_LEGACY then b = Layouts.WIDE_STANCE_LEGACY end
	if not (dw and b and e[1] == b[1] and e[2] == b[2] and e[3] == b[3]) then return e end
	local W, H = UIParent:GetWidth(), UIParent:GetHeight()
	if not (W and W > 0 and PX[e[1]] and not e[6]) then return e end
	-- the entry's point stays the holder's own; it hangs off the centre line of the screen at the distance it has from it on a
	-- screen dw wide: x + (px - 1/2) dw (bottom-left corner: its left edge is that far left of the centre, whatever the width)
	local rel = PY[e[1]] == 1 and "TOP" or (PY[e[1]] == 0 and "BOTTOM" or "CENTER")
	local ne = { e[1], e[2] + (PX[e[1]] - 0.5) * dw, e[3], e[4], e[5], rel }
	local spec = Frames.SPECS[key]
	if spec.kind == "stance" and grid and grid[4] == Layouts.STANCE_CENTRE_LEGACY then
		local stance = Frames.BarSpec(key, bars)
		if not stance.legacy then
			local _, height = Frames.BarSize(stance, 1)
			-- Keep the first form on its old strip offset when switching to grid geometry.
			ne[2] = ne[2] + 10 * e[4]
			ne[3] = ne[3] + (3 + stance.size - height) * e[4]
		end
	end
	if spec.kind == "bar" or spec.kind == "stance" then return ne end -- fit once, after choosing the scale
	local w, h
	if spec and spec.kind == "chain" then w, h = max(Frames.ChainWidth(spec), 40), spec.h else w, h = Frames.BaseSize(key, bars) end
	return Frames.Clamp(ne, w * e[4], h * e[4], W, H)
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Apply all (called by Core's apply worker, out of combat).
-- ---------------------------------------------------------------------------------------------------------------------------
Frames.results = {}
-- The game's stance, possess and pet strips stay (their art is hidden, the buttons are placed apart): their frames must not eat clicks.
Frames.STRIPS = { "ShapeshiftBarFrame", "PossessBarFrame", "PetActionBarFrame" }
function Frames.ClearStrips()
	for _, n in ipairs(Frames.STRIPS) do
		local f = _G[n]
		if f and f.EnableMouse then f:EnableMouse(false) end
	end
end
-- (opening, the arrows, deleting back to the base) sets its working copy and then calls this apply, so it is checked here once: a gated
-- these are the fields its loadWorking sets (EditMode.lua:69-76).
function Frames.GateEdit()
	local o, Edit = F.override, F.Edit
	if not (o and Edit and Edit.active and not Edit.dirty and o.name == Edit.name) then return false end
	local now, from = Layouts.Applied(F.Store.DB(), o.name, UIParent:GetWidth())
	if not from then return false end
	local entries, resolved, bars = Layouts.Resolve(F.Store.DB(), now)
	local working = {}
	for k, e in pairs(entries) do working[k] = Layouts.Copy(e) end
	Edit.name, Edit.bars, Edit.working, Edit.resetArm, Edit.dirty = resolved, bars, working, nil, false
	F.override = { entries = working, name = resolved, bars = bars }
	F.SayLater(from .. " needs a wider screen; using " .. resolved .. " (Edit Mode edits " .. resolved .. ")")
	return true
end
function F.ApplyAll()
	if InCombatLockdown() then F.applyPending = true return end
	Frames.GateEdit()
	local entries, name, bars = F.CurrentEntries()
	F.lastEntries, F.lastName, F.lastBars = entries, name, bars
	Frames.applyingName = name
	local preset = Layouts.Option(entries, "healthpreset", 2, 1, #Layouts.COLOURS, 1)
	local refreshUnits = Style.LayoutText(entries) or preset ~= Frames.healthPreset
	Frames.healthPreset = preset
	Style.All(refreshUnits)
	Frames.ClearStrips()
	for _, key in ipairs(Layouts.KEYS) do
		local spec, e = Frames.SPECS[key], entries[key]
		if spec and e and true then
			local fn = apply[spec.kind]
			local ok, res = pcall(fn, key, Frames.ShownEntry(key, e, name, bars), spec, bars)
			if ok then
				Frames.results[key] = res
			else
				Frames.results[key] = "error: " .. tostring(res)
			end
		end
	end
	placeDefaultGrids(entries, name, bars)
	Frames.MainBar(entries)
	Frames.DockCoA()
	Frames.HudStrata()   -- 2g: every frame placed above sits on the HUD strata (after the placing: a re-parent may change a strata)
	if F.EditModeRefresh then F.EditModeRefresh() end
	-- Build 2d: said once each time the apply swaps a built-in layout for the clean one (not at every apply while it stays so);
	-- the player's saved choice is untouched and comes back by itself on a wide enough screen.
	if not F.override then
		if not F.appliedFor then F.saidFor = nil
		elseif F.saidFor ~= F.appliedFor then
			F.saidFor = F.appliedFor
		end
	end
end

-- One key only (Edit Mode: a drag, a scale step, a hide toggle).
function F.ApplyOne(key)
	local entries, name, bars = F.CurrentEntries()
	local spec, e = Frames.SPECS[key], entries[key]
	if not (spec and e) or InCombatLockdown() then return false end
	F.lastEntries = entries          -- before the placement reads the game's state (as ApplyAll does)
	Frames.applyingName = name
	-- 2e: moving the chat's box in Edit Mode is his explicit choice: it is placed again (it may have been his by a drag)
	if key == "chat" and _G.ChatFrame1 then Frames.TakeChatSave(_G.ChatFrame1, true) end   -- 2f: a pending drag mark goes with it
	if key == "chat" and _G.ChatFrame1 then _G.ChatFrame1.CoAModernUIHis = nil end
	local ok, res = pcall(apply[spec.kind], key, Frames.ShownEntry(key, e, name, bars), spec, bars)
	Frames.results[key] = ok and res or ("error: " .. tostring(res))
	-- the pet frame and the target of target are children of the player / target frame: their scale is divided by the parent's, so a
	-- new parent scale (Edit Mode's wheel) is followed by their own placement
	local child = Frames.CHILDREN[key]
	local ce, cs = child and entries[child], child and Frames.SPECS[child]
	if ce and cs then
		local cok, cres = pcall(apply[cs.kind], child, Frames.ShownEntry(child, ce, name, bars), cs, bars)
		Frames.results[child] = cok and cres or ("error: " .. tostring(cres))
	end
	-- the other one again from the same entries (Frames.StatusPlan), so a bar the other had stepped around follows it
	if spec.kind == "status" then
		for _, other in ipairs(Frames.STATUS_KEYS) do
			local oe = other ~= key and entries[other]
			if oe then
				local sok, sres = pcall(apply.status, other, oe, Frames.SPECS[other])
				Frames.results[other] = sok and sres or ("error: " .. tostring(sres))
			end
		end
	end
	if key == "minimap" then Frames.PlaceTracker() end
	if key == "target" or key == "focus" then
		local cast = key .. "cast"
		apply.region(cast, entries[cast], Frames.SPECS[cast])
		if key == "target" then apply.region("targetbuffs", entries.targetbuffs, Frames.SPECS.targetbuffs) end
	end
	placeDefaultGrids(entries, name, bars)
	Frames.MainBar(entries)
	Frames.DockCoA()
	return ok and res
end

-- Size of a key's holder in UI units at scale 1 (Edit Mode uses it for bounds).
function Frames.BaseSize(key, bars)
	local spec = Frames.SPECS[key]
	if spec.kind == "bar" then return Frames.BarSize(Frames.BarSpec(key, bars), 1) end
	if spec.kind == "stance" then
		local b = Frames.BarSpec(key, bars)
		return stanceSize(b, possessionGrid(spec, b))
	end
	if spec.kind == "chat" then return Frames.ChatBlock(Frames.applyingName or F.lastName) end
	if spec.kind == "auras" or spec.kind == "region" or spec.kind == "tracker" then
		return F.Regions.BaseSize(key, spec)
	end
	if spec.kind == "status" then
		local w, h = Frames.SizeOf(key)
		return w, h
	end
	local h = Frames.holders[key]
	if spec.kind == "chain" and h then
		local e = F.lastEntries and F.lastEntries[key]
		local s = e and e[4] or 1
		return h:GetWidth() / s, h:GetHeight() / s
	end
	return spec.w or 40, spec.h or 40
end

-- /coaui rects: for each key, the layout entry and where its holder really is (its point measured from UIParent's same point,
F.commands.rects = function()
	local entries, name = F.CurrentEntries()
	local W, H = UIParent:GetWidth(), UIParent:GetHeight()
	local out = { ("layout %s, UIParent %.0f x %.0f, scale %.3f"):format(name, W, H, UIParent:GetEffectiveScale()) }
	for _, key in ipairs(Layouts.KEYS) do
		local e, h = entries[key], Frames.holders[key]
		local l, b = h and h:GetLeft(), h and h:GetBottom()
		if e and l then
			local w, ht = h:GetWidth(), h:GetHeight()
			local x = l + PX[e[1]] * w - PX[e[1]] * W
			local y = b + PY[e[1]] * ht - PY[e[1]] * H
			out[#out + 1] = ("%s %s %g,%g s%g h%d | now %.1f,%.1f size %.0fx%.0f | %s"):format(key, e[1], e[2], e[3], e[4], e[5], x, y,
				w, ht, tostring(Frames.results[key] or "-"))
		else
			out[#out + 1] = key .. " not placed"
		end
	end
	for _, line in ipairs(out) do F.Say(line) end
end

-- Re-apply after the game puts things back (the frame manager, the bar toggles, a vehicle, the player frame's seat animation).
-- The hooks only ring the apply worker: the work runs on the next screen frame, out of combat.
function F.InstallHooks()
	if Frames.hooked then return end
	Frames.hooked = true
	-- Build 2e: these hooks run inside runs we do not own too (an add-on may call any of these game functions): they only ring the
	-- apply worker (two C calls proven pure by the suite `taint`); the worker itself checks that CoA Modern UI is active.
	local applyTask = F.tasks.apply
	local ApShow = applyTask.Show
	local function ringApply()
		ApShow(applyTask)
	end
	for _, fn in ipairs({ "UIParent_ManageFramePositions", "MultiActionBar_Update", "PlayerFrame_SequenceFinished",
		"VehicleMenuBar_MoveMicroButtons", "FocusFrame_SetSmallSize" }) do
		if type(_G[fn]) == "function" then hooksecurefunc(fn, ringApply) end
	end
	-- Build 2e: after the game's manager (which puts the tracker's anchors back) and its chat restore, the regions worker (next screen
	-- frame, also in a fight); after the game saves a chat's place (the player's drag / resize), the same with the mark. Rings only.
	if type(_G.UIParent_ManageFramePositions) == "function" then hooksecurefunc("UIParent_ManageFramePositions", ringRegions) end
	if _G.WatchFrame then hooksecurefunc(_G.WatchFrame, "Show", ringTrackerShown) end
	if type(_G.FCF_RestorePositionAndDimensions) == "function" then hooksecurefunc("FCF_RestorePositionAndDimensions", ringRegions) end
	if type(_G.FCF_SavePositionAndDimensions) == "function" then hooksecurefunc("FCF_SavePositionAndDimensions", ringChatSaved) end
	-- 2g: the game re-points the reputation bar at each of its updates: the regions worker places it again (a ring only)
	if type(_G.ReputationWatchBar_Update) == "function" then hooksecurefunc("ReputationWatchBar_Update", ringRegions) end
	-- screen frame, out of combat (Frames.Reclaim); CoA Modern UI's own re-parents (its hider, the take-back) ring it too: that apply finds
	-- nothing more to do. A ring only (the same two C calls as every hook here).
	for _, n in ipairs(Frames.STRIPS) do
		local strip = _G[n]
		if strip and type(strip.SetParent) == "function" then hooksecurefunc(strip, "SetParent", ringApply) end
	end
	Style.InstallHooks()
	F.Regions.InstallHooks()
end
