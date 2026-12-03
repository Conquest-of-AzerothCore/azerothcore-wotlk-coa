-- CoA Modern UI (build 2g): the frames CoA Modern UI places and the built-in layouts.
-- An entry is { point, x, y, scale, hidden }: the frame's own « point » sits at UIParent's same point, moved by x, y in UI units
local F = CoAModernUI
local Layouts = {}
F.Layouts = Layouts

-- Bars: n = buttons shown, w = buttons per row (the default; 2h: the layout's « <key>grid » entry decides, Layouts.GRID), size = button
-- size in UI units (the game's button is 36), gap = the space between two buttons.
Layouts.BARS = {
	bar1 = { n = 12, w = 6, size = 50, gap = 2 },
	bar2 = { n = 10, w = 10, size = 32, gap = 2 },
	bar3 = { n = 10, w = 10, size = 32, gap = 2 },
	stance = { n = 5, w = 10, size = 32, gap = 2 },  -- 2h: his stance bar (3 of 32, spacing 2)
	petbar = { n = 10, w = 10, size = 32, gap = 2 },
}
Layouts.COMPACT_BARS = {
	bar1 = { n = 12, w = 12, size = 60, gap = 4 },
	bar2 = { n = 12, w = 12, size = 60, gap = 4 },
	bar3 = { n = 12, w = 12, size = 50, gap = 2 },
	stance = { n = 5, w = 10, size = 32, gap = 2 },
	petbar = { n = 10, w = 10, size = 32, gap = 2 }, -- build 2: a row above the unit frames
}

-- The remaining stock action bars use their original button size and spacing.
local stockBar = { n = 12, w = 12, size = 36, gap = 6 }
Layouts.BARS.bar4, Layouts.BARS.bar5 = stockBar, stockBar
Layouts.COMPACT_BARS.bar4, Layouts.COMPACT_BARS.bar5 = stockBar, stockBar

-- Order = the order Edit Mode lists them and applies them.
-- Build 2e adds chat (the game's chat block: ChatFrame1 with its tabs, edit box and buttons; Edit Mode moves it like any other key).
-- 2g adds xp and rep (the game's XP and reputation bars: moved AND resized in Edit Mode; their size is the « <key>size » entry, below).
Layouts.KEYS = { "player", "target", "tot", "focus", "pet", "party", "boss", "cast", "bar1", "bar2", "bar3", "bar4", "bar5", "stance", "petbar", "micro",
	"bags", "chat", "xp", "rep", "buffs", "debuffs", "minimap", "tracker", "targetbuffs", "targetcast", "focuscast" }
-- 2g: a key whose box is resized (width, height) instead of scaled -> the entry that holds its size: { "CENTER", width, height, 1, 0 }
-- leaves keys it does not know as they are). Width and height are UI units at scale 1, kept within SIZE_MIN .. SIZE_MAX.
Layouts.SIZED = { xp = "xpsize", rep = "repsize" }
Layouts.SIZE_MIN, Layouts.SIZE_MAX = { 64, 4 }, { 2000, 40 }
-- fifth number (1 = vertical: the bar fills from the bottom; its width is then its thickness, its height its length), and each bar box
-- (Layouts.GRID) has a « <key>grid » entry { "CENTER", buttons per row (1..12), 0, 1, vertical (0 / 1) } (vertical: the buttons go down
-- a column of that many, then the next column). Both are ordinary entries to the store (five numbers, a key of up to 24 characters), so a
Layouts.GRID = { bar1 = "bar1grid", bar2 = "bar2grid", bar3 = "bar3grid", bar4 = "bar4grid", bar5 = "bar5grid", stance = "stancegrid", petbar = "petbargrid" }
Layouts.PER_ROW_MIN, Layouts.PER_ROW_MAX = 1, 12

-- Companion entries use the same five fields as v1 frame positions.
-- Button options: spacing (-1 = built-in), count (0 = built-in).
-- Aura options: grow direction index. Tracker height: 0 = automatic.
-- Text step: -1, 0, 1. Health preset: 1, 2, 3.
Layouts.BUTTONS = {}
for key in pairs(Layouts.GRID) do Layouts.BUTTONS[key] = key .. "buttons" end
Layouts.GROW = { buffs = "buffsgrow", debuffs = "debuffsgrow" }
Layouts.DIRECTIONS = { "Left", "Right", "Down", "Up" }
Layouts.TEXT = { [-1] = "Small", [0] = "Normal", [1] = "Large" }
Layouts.COLOURS = { "Modern default", "Class colour", "Dark" }
Layouts.TRACKER_MIN, Layouts.TRACKER_MAX = 84, 2000
Layouts.COMPANIONS = { Layouts.SIZED, Layouts.GRID, Layouts.BUTTONS, Layouts.GROW, { tracker = "trackerheight" } }

function Layouts.Option(entries, key, field, low, high, default)
	local e = entries and entries[key]
	return e and math.max(low, math.min(high, math.floor(e[field] + 0.5))) or default
end

function Layouts.Same(a, b)
	return a and b and a[1] == b[1] and a[2] == b[2] and a[3] == b[3] and a[4] == b[4] and a[5] == b[5]
end
-- the size limits of a sized bar: { width, height } for a horizontal bar, swapped for a vertical one
function Layouts.SizeLimits(vertical)
	if vertical then return { Layouts.SIZE_MIN[2], Layouts.SIZE_MIN[1] }, { Layouts.SIZE_MAX[2], Layouts.SIZE_MAX[1] } end
	return Layouts.SIZE_MIN, Layouts.SIZE_MAX
end
Layouts.KNOWN = {}
for _, k in ipairs(Layouts.KEYS) do Layouts.KNOWN[k] = true end
for _, map in ipairs(Layouts.COMPANIONS) do
	for _, k in pairs(map) do Layouts.KNOWN[k] = true end
end
Layouts.KNOWN.textstep, Layouts.KNOWN.healthpreset = true, true
Layouts.LABELS = { player = "Player", target = "Target", tot = "Target's target", focus = "Focus", pet = "Pet", party = "Party",
	boss = "Boss frames", cast = "Cast bar", bar1 = "Action bar 1", bar2 = "Action bar 2", bar3 = "Action bar 3", stance = "Stance bar",
	bar4 = "Action bar 4", bar5 = "Action bar 5", petbar = "Pet bar", micro = "Game menu", bags = "Bags", chat = "Chat", xp = "XP bar",
	rep = "Reputation bar", buffs = "Player buffs", debuffs = "Player debuffs", minimap = "Minimap", tracker = "Objective tracker",
	targetbuffs = "Target buffs", targetcast = "Target cast bar", focuscast = "Focus cast bar" }

-- Build 1d (lead ruling): every number of his stays exactly his, unless the frame overlaps another AT HIS OWN WIDTH (2158 UI units;
-- 189) and the focus frame at ElvUI's install default 342,59 (which he never set; it sits on the game menu's left buttons: the
-- game's focus frame is 232 x 100) each overlap at 2158 (`fit` 7 proves both), so bar 5 stays 157 and the focus frame stays above
-- the target (build 1b). Not set by him (ElvUI defaults or our pick): the focus frame, the cast bar under his player frame (ElvUI
-- keeps the player cast bar under the player frame), the bags just above the game menu (ElvUI has a one-bag window instead).
local WIDE = {
	player = { "BOTTOM", -354, 282, 1, 0 },        -- ElvUF_PlayerMover
	target = { "BOTTOM", 357, 279, 1, 0 },         -- ElvUF_TargetMover
	tot = { "BOTTOM", 561, 279, 1, 0 },            -- his target-of-target is OFF in his profile (and in the game's own option SHOW_TARGET_OF_TARGET, which
	focus = { "BOTTOM", 357, 386, 1, 0 },          -- above the target (build 1b). ElvUI's default 342,59 overlaps the game menu at 2158;
	                                               -- 342,64 is the first clear place near it (suite fit 7), offered to the lead, not shipped
	pet = { "BOTTOM", -232, 225, 1, 0 },           -- ElvUF_PetMover is -280,225; 2c: +48 so a 4th / 5th stance form (his ShiftAB, kept at 590) no longer
	                                               -- covers it AT HIS OWN 2158 (2d: tried at -280 again, fit 8 / round2d: forms 4 and 5 overlap it at 2158, so it stays)
	party = { "BOTTOMLEFT", 538, 403, 1, 0 },      -- ElvUF_PartyMover
	boss = { "TOPRIGHT", -210, -302, 0.75, 0 },    -- BossHeaderMover "TOPRIGHT,ElvUIParent,TOPRIGHT,-201,-267"; the game's boss frames are 75 % size.
	                                               -- 2e: -201,-267 overlaps AT 2158 the game's buff / debuff block (32 + 16 at most, BuffFrame.lua:
	                                               -- down to 298 from the top) and his quest tracker (WatchFrameMover -4: 7 units): moved 9 left, 35 down
	cast = { "BOTTOM", -354, 205, 1, 0 },          -- 2h2: below the class-resource strip, stance buttons and pet frame
	bar1 = { "BOTTOM", 0, 235, 1, 0 },             -- ElvAB_1
	bar2 = { "BOTTOM", 0, 189, 1, 0 },             -- ElvAB_3
	bar3 = { "BOTTOM", 0, 157, 1, 0 },             -- ElvAB_5 (158 in his profile: 158 + 32 runs one unit into bar 3's row at 189)
	stance = { "BOTTOMLEFT", 590, 228, 1, 0 },     -- ShiftAB "TOPLEFT,ElvUIParent,BOTTOMLEFT,590,260": his TOP is 260 up; 2h: his 32-high buttons, so the bottom is 228
	                                               -- (2b: drawn at 590 on his 2158 only; 2c: it is anchored to the screen centre, see CENTRE_KEYS below)
	petbar = { "BOTTOMRIGHT", -419, 110, 1, 0 },   -- ElvBar_Pet "BOTTOMRIGHT,ElvUIParent,BOTTOMRIGHT,-419,110"
	micro = { "BOTTOMRIGHT", -419, 23, 1, 0 },     -- MicrobarMover
	bags = { "BOTTOMRIGHT", -419, 64, 1, 0 },      -- our pick: above the game menu
	chat = { "BOTTOMLEFT", 4, 24, 1, 0 },          -- 2e: LeftChatMover "BOTTOMLEFT,ElvUIParent,BOTTOMLEFT,4,24", his left chat panel 412 x 250 (Layouts.CHAT)
	-- 2 clear of our chat block (it ends at 416: ElvUI laid the bar over the panel's border, ours keeps them apart). His reputation bar is OFF
	-- (ElvUI's default); ours shows when the game shows it (a watched faction): the same vertical bar on the right, left of the game menu /
	-- bags / pet bar column's right edge (W - 419) and of Home, clear of each at 2158.
	xp = { "BOTTOMLEFT", 418, 59, 1, 0 }, xpsize = { "CENTER", 10, 180, 1, 1 },
	rep = { "BOTTOMRIGHT", -406, 59, 1, 0 }, repsize = { "CENTER", 10, 180, 1, 1 },
	bar1grid = { "CENTER", 6, 0, 1, 0 }, bar2grid = { "CENTER", 10, 0, 1, 0 }, bar3grid = { "CENTER", 10, 0, 1, 0 },
	stancegrid = { "CENTER", 10, 0, 1, 0 }, petbargrid = { "CENTER", 10, 0, 1, 0 },
}
-- from a 4:3 1024 x 768 UI to his 2158 x 903 (suite `fit`); the two rows are 764 units wide, the narrowest UI is 1024.
-- Bottom to top in the centre: bar 1 (20-80), bar 2 (84-144), the CoA / Necromancer bar docked on it, the cast bar, the unit
-- frames (240-355). Party at the top-left, clear of the player frame on a 4:3 UI.
local COMPACT = {
	player = { "BOTTOM", -200, 240, 1.15, 0 },
	target = { "BOTTOM", 200, 240, 1.15, 0 },      -- ElvUF_TargetMover
	tot = { "BOTTOM", 0, 308, 1, 0 },
	                                               -- 270-wide player and target frames: above them, centred, under the pet bar's row (362)
	focus = { "BOTTOM", 342, 59, 1, 1 },
	pet = { "BOTTOMLEFT", 6, 150, 1, 0 },          -- left column above the bar rows, under the player frame
	party = { "TOPLEFT", 4, -200, 1.15, 0 },
	                                               -- 2h: 20 -> 4 (the chat's edge), clear of the 310-wide player frame (his 270 at 115 %) at 1024
	boss = { "TOPRIGHT", -2, -172, 0.65, 0 },      -- 2h: 65 % (his 270-wide frames: 175 wide, as the game's 232 at 75 %: clear of the buffs at 1205);
	                                               -- 2e: right under the minimap's clickable part where the game puts them (UIParent.lua:2596, + 20 into
	                                               -- the cluster's 30-unit bottom inset), left of nothing: -6,-100 was ON the minimap (MinimapCluster
	                                               -- 192 x 192 at the top right, Minimap.xml:29-38); -2 clears the target frame's right edge at 1024
	cast = { "BOTTOM", -200, 214, 1, 0 },          -- under the player frame (2h: his 270 x 18 cast bar at 100 %: at 115 % it ran into a 5th stance form at 1024)
	bar1 = { "BOTTOM", 0, 20, 1, 0 },              -- ElvAB_1
	bar2 = { "BOTTOM", 0, 84, 1, 0 },              -- ElvAB_2, right on top of bar 1 (gap 4, as between its buttons)
	bar3 = { "BOTTOM", 0, 152, 1, 1 },
	micro = { "BOTTOMRIGHT", -6, 150, 1, 0 },      -- above the rows' height, right edge
	bags = { "BOTTOMRIGHT", -6, 196, 1, 0 },       -- above the game menu
	                                               -- minimap end at 270)
	stance = { "BOTTOMLEFT", 6, 204, 1, 0 },       -- left column, under the player frame (2b: 208 -> 204, a 5th form ran 1 unit into the player frame on a 1024-wide UI)
	petbar = { "BOTTOM", 0, 362, 1, 0 },           -- one row of 10 above the two unit frames (the left column is full)
	chat = { "TOPLEFT", 4, -4, 1, 0 },             -- 2e: the top-left corner (the bottom-left is the bars' and the left column's from 1024 to 1900)
	xp = { "BOTTOM", 0, 6, 1, 0 }, xpsize = { "CENTER", 764, 6, 1, 0 },
	rep = { "BOTTOM", 0, 14, 1, 0 }, repsize = { "CENTER", 764, 6, 1, 0 },
	-- 2h (item 9): one row each (horizontal)
	bar1grid = { "CENTER", 12, 0, 1, 0 }, bar2grid = { "CENTER", 12, 0, 1, 0 }, bar3grid = { "CENTER", 12, 0, 1, 0 },
	stancegrid = { "CENTER", 10, 0, 1, 0 }, petbargrid = { "CENTER", 10, 0, 1, 0 },
}
-- draws these keys' built-in entries (never one the player moved) hung off UIParent's centre line (BOTTOM centre; TOP centre for a
-- frame on the top): the entry's numbers are read as measured on a screen REF units wide and turned into an offset from its centre, so a resize (in combat too, when
-- nothing can be re-applied) moves them all together and no overlap can appear between two applies. Display only: the numbers
-- (party, boss, game menu, bags) keep their edge: the class grid lists what that leaves on narrow screens (suites grid_*).
Layouts.CENTRE_KEYS = { Wide = { stance = true, bar1 = true, bar2 = true, bar3 = true, pet = true },
	Compact = { stance = true, pet = true }, Pad = { stance = true, pet = true } }
Layouts.REF = { Wide = 2158, Compact = 1024, Pad = 1024 }
-- Build 2d (lead ruling 2026-11-20): a built-in layout is only APPLIED on a screen at least as wide as the width it was designed for
-- to fall back to, so below 1024 they stay as they are). It decides what is APPLIED only: the character's saved choice, the account
-- default, the file and Edit Mode's copy are untouched, so the choice shows again as soon as the screen is wide enough. A layout the
-- player edited (a built-in name with stored deltas, or any layout of his own) is his and is applied as saved.
Layouts.TOLERANCE = 1
Layouts.FALLBACK = { Wide = "Compact" }
-- Returns the name to apply for the saved name `name` on a UI `W` units wide, and the name it stands in for (nil when none).
function Layouts.Applied(db, name, W)
	local fb = Layouts.FALLBACK[name]
	if not (fb and Layouts.BUILTIN[name] and Layouts.REF[name] and type(W) == "number" and W > 0) then return name end
	local l = db and db.layouts and db.layouts[name]
	if l and ((type(l.frames) == "table" and next(l.frames) ~= nil) or l.base ~= nil) then return name end   -- his own copy
	if W < Layouts.REF[name] - Layouts.TOLERANCE then return fb, name end
	return name
end
-- would collide with; a chat the player moved by hand this session is his and is left alone (Frames.lua says how that is told). The
-- other regions (minimap, buffs, the game menu and bag buttons) stay where the game or the layout puts them and the layout's numbers
-- clear them (the class grid asserts every pair, every layout, every width it is applied at).
-- The chat block = the region the layout gives the game's chat window and everything drawn around it (read from FloatingChatFrame.xml /
-- .lua): its button column on the left (ChatFrame1ButtonFrame 29 wide at -4, its 32-wide buttons, FriendsMicroButton 4 + 32 above it),
-- the tab strip on top (GeneralDockManager 26 high at +6, the tabs 32 high at +3), the edit box under it (-2, 32 high, 5 wider each side).
-- the same width, 190 high (the chat window at the game's own minimum height 120, FloatingChatFrameTemplate minResize 296 x 120).
Layouts.CHAT = { Wide = { 412, 250 }, Compact = { 412, 190 }, Pad = { 412, 190 } }
Layouts.CHAT_INSET = { left = 35, right = 5, bottom = 34, top = 36 }   -- the window inside its block (see above)
-- The quest tracker (WatchFrame): the game hangs its top under the minimap (pushed down by shown boss frames) and its bottom at
-- CONTAINER_OFFSET_Y over the bottom-right corner, at every run of its frame manager (UIParent.lua:2619-2632, also in a fight). A
-- layout sets `bottom` (the tracker ends above the layout's own controls under it) and, optionally, `top` = its own TOPRIGHT place.
Layouts.TRACKER = { Wide = { top = { "TOPRIGHT", -4, -302 }, bottom = 303 }, Compact = { bottom = 361 }, Pad = { bottom = 361 } }
-- screen): the compact slot { x from the left, top from the top, bottom }: TOPLEFT 252,-198 / BOTTOMLEFT 252,398, 204 wide (the game's
-- WATCHFRAME_EXPANDEDWIDTH). Right of the party (it ends at 170), left of the widest buff block the game draws (464 at 1024: 560 from the
-- right), 4 under the chat block (it ends 194 from the top), 4 over the pet bar row (362 + 32) and so over the unit frames; at 720 high
-- 124 tall, at 768 172: a quest and its item button fit (Frames.TRACKER_QUEST). Clear of the boss stack on the right edge.
Layouts.TRACKER_COMPACT = { 252, -198, 398 }
Layouts.TRACKER.Compact.compact, Layouts.TRACKER.Pad.compact = Layouts.TRACKER_COMPACT, Layouts.TRACKER_COMPACT

-- Stock bars 4/5 stay subject to the game's action-bar visibility settings.
for _, layout in ipairs({ WIDE, COMPACT }) do
	layout.bar4 = { "BOTTOMRIGHT", -7, 57, 1, 0 }
	layout.bar5 = { "BOTTOMRIGHT", -56, 110, 1, 0 }
	layout.bar4grid = { "CENTER", 12, 0, 1, 0 }
	layout.bar5grid = { "CENTER", 12, 0, 1, 1 }
end
-- These are starting rectangles for movers. An untouched box follows the game's live position.
for _, layout in ipairs({ WIDE, COMPACT }) do
	layout.buffs = { "TOPRIGHT", -180, -13, 1, 0 }
	layout.debuffs = { "TOPRIGHT", -180, -103, 1, 0 }
	layout.minimap = { "TOPRIGHT", 0, 0, 1, 0 }
	layout.tracker = { "TOPRIGHT", -4, -302, 1, 0 }
	layout.targetbuffs = { "BOTTOM", 230, 180, 1, 0 }
	layout.targetcast = { "BOTTOM", 230, 145, 1, 0 }
	layout.focuscast = { "BOTTOM", 280, 335, 1, 0 }
	for _, k in pairs(Layouts.BUTTONS) do layout[k] = { "CENTER", -1, 0, 1, 0 } end
	for _, k in pairs(Layouts.GROW) do layout[k] = { "CENTER", 1, 0, 1, 0 } end
	layout.trackerheight = { "CENTER", 0, 0, 1, 0 }
	layout.textstep = { "CENTER", 0, 0, 1, 0 }
	layout.healthpreset = { "CENTER", 1, 0, 1, 0 }
end

COMPACT.bar4 = { "BOTTOM", -102, 148, 1, 0 }
COMPACT.targetbuffs = { "BOTTOM", 215, 304, 1, 0 }
COMPACT.targetcast = { "BOTTOM", 200, 214, 1, 0 }
COMPACT.focuscast = { "BOTTOM", 280, 434, 1, 0 }

Layouts.BUILTIN = { Wide = WIDE, Compact = COMPACT, Pad = COMPACT }
Layouts.BUILTIN_ORDER = { "Wide", "Compact", "Pad" }
Layouts.BUILTIN_BARS = { Wide = Layouts.BARS, Compact = Layouts.COMPACT_BARS, Pad = Layouts.COMPACT_BARS }
Layouts.DEFAULT = "Wide"
Layouts.PAD_DEFAULT = "Pad"

local function copy(e) return { e[1], e[2], e[3], e[4], e[5] } end
Layouts.Copy = copy

function Layouts.IsBuiltin(name) return Layouts.BUILTIN[name] ~= nil end

-- The base built-in of a layout name (a custom layout names its base; an unknown base falls back to the default).
function Layouts.BaseOf(db, name)
	if Layouts.BUILTIN[name] then return name end
	local l = db and db.layouts and db.layouts[name]
	if l and l.base and Layouts.BUILTIN[l.base] then return l.base end
	return Layouts.DEFAULT
end

function Layouts.Exists(db, name)
	return Layouts.BUILTIN[name] ~= nil or (db and db.layouts and db.layouts[name] ~= nil) or false
end

local WIDE_STATUS_LEGACY = {
	xp = { "BOTTOM", 0, 120, 1, 0 }, xpsize = { "CENTER", 640, 10, 1, 0 },
	rep = { "BOTTOM", 0, 96, 1, 0 }, repsize = { "CENTER", 640, 8, 1, 0 },
}
-- The third value records the original stance strip geometry until its grid is edited.
local STANCE_2G4 = { "CENTER", 10, 1, 1, 0 }
Layouts.WIDE_STANCE_LEGACY = { "BOTTOMLEFT", 590, 224, 1, 0 }
-- The grid's unused scale field carries the legacy anchor, independently of its geometry.
Layouts.STANCE_CENTRE_LEGACY = 2
Layouts.STANCE_MOVED_2G4 = .5

-- The full table of entries for a layout: built-in defaults overlaid by the stored deltas.
function Layouts.Resolve(db, name)
	if not Layouts.Exists(db, name) then name = Layouts.DEFAULT end
	local base = Layouts.BaseOf(db, name)
	local out = {}
	for key, e in pairs(Layouts.BUILTIN[base]) do out[key] = copy(e) end
	local stored = db and db.layouts and db.layouts[name]
	if stored and stored.frames then
		local frames = stored.frames
		for key, e in pairs(frames) do
			if out[key] then out[key] = copy(e) end
		end
		if base == "Wide" then
			for key, sk in pairs(Layouts.SIZED) do
				if frames[key] and not frames[sk] then out[sk] = copy(WIDE_STATUS_LEGACY[sk]) end
				if not frames[key] and frames[sk] and frames[sk][5] ~= 1 then out[key] = copy(WIDE_STATUS_LEGACY[key]) end
			end
		end
		if frames.stance and not frames.stancegrid then out.stancegrid = copy(STANCE_2G4) end
		local stance, legacy = frames.stance, Layouts.WIDE_STANCE_LEGACY
		if base == "Wide" and stance and out.stancegrid[3] == 1 and out.stancegrid[4] == 1
			and stance[1] == legacy[1] and stance[2] == legacy[2] and stance[3] == legacy[3] then
			out.stancegrid[4] = Layouts.STANCE_CENTRE_LEGACY
		end
	end
	return out, name, Layouts.BUILTIN_BARS[base]
end

-- Every layout name, built-ins first, then the player's own sorted.
function Layouts.Names(db)
	local names = {}
	for _, n in ipairs(Layouts.BUILTIN_ORDER) do names[#names + 1] = n end
	local own = {}
	if db and db.layouts then
		for n in pairs(db.layouts) do if not Layouts.BUILTIN[n] then own[#own + 1] = n end end
	end
	table.sort(own)
	for _, n in ipairs(own) do names[#names + 1] = n end
	return names
end

-- The deltas worth storing for a layout: the entries that differ from its base built-in.
function Layouts.Deltas(db, name, entries)
	local base = Layouts.BUILTIN[Layouts.BaseOf(db, name)]
	local out = {}
	for key, e in pairs(entries) do
		local b = base[key]
		if not b or b[1] ~= e[1] or b[2] ~= e[2] or b[3] ~= e[3] or b[4] ~= e[4] or b[5] ~= e[5] then out[key] = copy(e) end
	end
	for _, companions in ipairs({ Layouts.SIZED, Layouts.GRID }) do
		for key, companion in pairs(companions) do
			if out[key] or out[companion] then
				out[key], out[companion] = copy(entries[key]), copy(entries[companion])
			end
		end
	end
	return out
end
