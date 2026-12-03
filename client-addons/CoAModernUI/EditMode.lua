-- CoA Modern UI (build 1e): Edit Mode. Escape -> « Edit Mode » (or /coaui edit): every frame CoA Modern UI places shows a labelled box.
-- Left-drag moves it (snapped to the grid; hold Shift for a free move), the mouse wheel scales it, a right-click hides or shows it.
-- resets the layout to its built-in places, reverts to the last save, and saves and closes. Out of combat only: a fight that starts
-- while it is open closes it and keeps what was moved.
-- Build 1b: « Save and close » closes only once the file is written and read back; a save that did not happen says why on the
-- panel and the panel stays (press it again). Escape and a fight close at once; if that save fails, the chat says so and the
-- changes stay for the session (the next Save and close tries again). Saving merges the edited frames into the stored layout
-- (a later build's frames are kept). Reset asks twice for the same layout. The panel is drawn above the boxes.
--
-- save was refused [build 1e: replaced, see below]; editing is locked while Save and close waits for its result; the main bar's page controls keep their room
-- (the bar's scale is capped with it and the controls dock to a free edge). Escape's OnHide only rings the bell (it runs in the
-- game's loop over UISpecialFrames, which an add-on may have written): the closing runs in the bell's own run.
--
-- Build 1d (every exit x every save state, suite `exits`): a change always leaves a standing « not saved yet » line on the panel
-- (a reload or a quit cannot save, so the player is told before); a layout switch, a copy and a delete tell the player when their
-- save was refused (they were silent); closing Edit Mode has a bell slot of its own; /coaui off keeps the open edit first.
--
-- in-memory « verified » snapshots are gone); the « not saved » warning is a line of its own that no action prompt replaces, shown
-- while the data differs from what the store last confirmed on disk; Edit Mode opens only once the store is settled.
--
-- the wheel changes their width, Shift + wheel their height (Edit.Resize); Save and close keeps the size with the place (Edit.Commit).
--
-- panel's third row works on it: Size - / + (every box, 50 to 200 %, 5 % a step: the wheel's scale, also for the XP and reputation bars,
-- whose wheel sets their length), Per row - / + (the bar boxes: action bars 1-3, the stance bar, the pet bar: 1 to 12 buttons in a row) and
-- Rotate (the bar boxes: horizontal / vertical; the XP and reputation bars: across / upright, their two sides swapped). Saved per layout
-- with the place (the « <key>grid » and « <key>size » entries, Layouts.GRID / SIZED). Out of combat only, as all of Edit Mode.
--
-- Borrowed: the grid (symmetric lines from the centre, a red centre cross), the « click on the world deselects » watcher and the
-- close-on-combat rule are adapted from DragonUI's modules/editor_mode.lua, and the mover box (drag on the box, the real frame follows)
-- from DragonUI's core/api.lua CreateUIFrame. Copyright (c) 2026 NeticSoul and DragonUI contributors, MIT License; DragonUI's
-- api.lua carries portions from RetailUI (Copyright (c) 2024 Dmitriy, MIT) and DragonflightUI (Copyright (c) 2022
-- Karl-HeinzSchneider, MIT). The licence texts are in Interface\CoAModernUI\NOTICES.txt.
local F = CoAModernUI
local Store, Layouts, Frames, Style = F.Store, F.Layouts, F.Frames, F.Style
local _G, pairs, ipairs, type, next, floor, min, max = _G, pairs, ipairs, type, next, math.floor, math.min, math.max
local CreateFrame, InCombatLockdown, IsShiftKeyDown, GetMouseFocus = CreateFrame, InCombatLockdown, IsShiftKeyDown, GetMouseFocus
local IsMouseButtonDown, GetCursorPosition, GetTime = IsMouseButtonDown, GetCursorPosition, GetTime

local ringLine = F.Command     -- Core's two-C-call bell ring: the only thing a run we do not own ever runs of ours (see Core.lua)
local ringClose = F.CommandClose   -- the same for « close Edit Mode » (a bell slot of its own)
local Edit = { active = false, gridOn = true, GRID = 32, SNAP = 8, SCALE_STEP = 0.05 }
F.Edit = Edit
local db = Store.DB()

function F.EditModeActive() return Edit.active end

-- Escape closes the panel through the game's UISpecialFrames loop. The panel's name goes into that table HERE, while FrameXML
-- entry tainting the run that read it in build 1 (EditMode.lua:370), and every save of that session was then skipped.
do
	local list = _G.UISpecialFrames
	if type(list) == "table" then list[#list + 1] = "CoAModernUIEditPanel" end
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Working copy.
-- ---------------------------------------------------------------------------------------------------------------------------
local function copyEntries(t)
	local out = {}
	for k, e in pairs(t) do out[k] = Layouts.Copy(e) end
	return out
end

local function copyLayout(l)
	local out = { frames = {} }
	if l.base ~= nil then out.base = l.base end
	if type(l.frames) == "table" then
		for k, e in pairs(l.frames) do out.frames[k] = type(e) == "table" and Layouts.Copy(e) or e end
	end
	return out
end

local function loadWorking(name)
	local entries, resolved, bars = Layouts.Resolve(db, name)
	Edit.name, Edit.bars = resolved, bars
	Edit.working = copyEntries(entries)
	Edit.resetArm = nil
	Edit.dirty = false
	F.override = { entries = Edit.working, name = resolved, bars = bars }
end

-- Store the working copy as the layout's deltas (data only; the saver writes the file on the next screen frame). MERGED into the
-- build's) stays as it is. Returns the store's ticket for this data.
function Edit.Commit()
	if not Edit.working then return nil end
	local name = Edit.name
	local deltas = Layouts.Deltas(db, name, Edit.working)
	local l = db.layouts[name]
	if type(l) ~= "table" then
		l = { frames = {} }
		if not Layouts.IsBuiltin(name) then l.base = Layouts.BaseOf(db, name) end
	end
	if type(l.frames) ~= "table" then l.frames = {} end
	for key in pairs(Layouts.KNOWN) do l.frames[key] = deltas[key] end
	if Layouts.IsBuiltin(name) and next(l.frames) == nil and l.base == nil then db.layouts[name] = nil else db.layouts[name] = l end
	Edit.dirty = false
	Edit.lastCommit = Store.RequestSave()
	return Edit.lastCommit
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Moving, scaling, hiding one key (pure on the working copy; then the key is re-applied).
-- ---------------------------------------------------------------------------------------------------------------------------
local function screen()
	return UIParent:GetWidth(), UIParent:GetHeight()
end

Edit.NOT_SAVED = "Not saved yet: Save and close keeps your changes (a reload or quit loses them)."
Edit.NOT_SAVED_RO = "Not saved: nothing is saved this session; a reload or quit loses these changes."
local function canEdit(key)
	if InCombatLockdown() or not Edit.active or not Edit.working[key] then return false end
	if Edit.waiting then Edit.Status("Saving... wait for the result before changing anything.") return false end
	return true
end

local function setWorking(key, e)
	Edit.working[key] = e
	F.ApplyOne(key)
	Edit.dirty = true
	Edit.Status("Changed " .. (Layouts.LABELS[key] or key) .. ".")   -- the standing line says it is not saved (build 1e)
	return true
end

local function moveStanceAnchor(key)
	if key == "stance" and Edit.working.stancegrid[4] == Layouts.STANCE_CENTRE_LEGACY then
		Edit.working.stancegrid[4] = Layouts.STANCE_MOVED_2G4
	end
end

function Edit.SetEntry(key, e)
	if not canEdit(key) then return false end
	local w, h = Frames.BaseSize(key, Edit.bars)
	local W, H = screen()
	local reserve = key == "bar1" and Frames.PAGE_W or 0
	local s = min(Frames.ClampScale(e[4]), Frames.MaxScale(w, h, W, H, reserve))
	e = Frames.Clamp({ e[1], e[2], e[3], s, e[5] == 1 and 1 or 0 }, w * s, h * s, W, H, reserve)
	moveStanceAnchor(key)
	return setWorking(key, e)
end

-- After a drag: the holder's new rectangle -> an entry (nearest screen third), snapped unless Shift is held, kept on screen.
function Edit.DropAt(key, left, bottom, free)
	if not canEdit(key) or not (left and bottom) then return false end
	local e = Edit.working[key]
	local holder = Frames.holders[key]
	if not holder then return false end
	local w, h = holder:GetWidth(), holder:GetHeight()
	local W, H = screen()
	local ne = Frames.EntryFromRect(left, bottom, w, h, W, H, e[4], e[5])
	if Edit.gridOn and not free then ne = Frames.Snap(ne, Edit.SNAP) end
	local reserve = key == "bar1" and Frames.PAGE_W or 0
	moveStanceAnchor(key)
	return setWorking(key, Frames.Clamp(ne, w, h, W, H, reserve))
end

local function placedEntry(key, e)
	local spec = Frames.SPECS[key]
	local h = Frames.holders[key]
	local base = Layouts.BUILTIN[Layouts.BaseOf(db, Edit.name)]
	if (spec.kind == "region" or spec.kind == "auras") and h and Layouts.Same(e, base[key]) then
		local x, y = h:GetLeft(), h:GetBottom()
		if x and y then
			local W, H = screen()
			return Frames.EntryFromRect(x, y, h:GetWidth(), h:GetHeight(), W, H, e[4], e[5])
		end
	end
	return e
end

function Edit.Scale(key, delta)
	if key == "tracker" then return Edit.TrackerHeight(delta < 0 and -Edit.WIDTH_STEP or Edit.WIDTH_STEP) end
	if not canEdit(key) then return false end
	local e = placedEntry(key, Edit.working[key])
	local w, h = Frames.BaseSize(key, Edit.bars)
	local W, H = screen()
	local reserve = key == "bar1" and Frames.PAGE_W or 0
	local cap = max(e[4], Frames.MaxScale(w, h, W, H, reserve))
	return setWorking(key, { e[1], e[2], e[3], min(Frames.ClampScale(e[4] + delta), cap), e[5] })
end

-- 2g: resize a sized box (Layouts.SIZED): width by dw, height by dh, kept within the layout's limits and the screen; the box keeps its
-- place (kept on screen at its new size). Out of combat, like every Edit Mode change.
Edit.WIDTH_STEP = 16
-- 2h: a vertical bar (its size entry's fifth number 1) has its limits swapped (Layouts.SizeLimits) and its length is its height (capped by
-- the screen's height); a horizontal one is as in 2g.
function Edit.Resize(key, dw, dh)
	local sk = Layouts.SIZED[key]
	if not sk or InCombatLockdown() or not Edit.active or not (Edit.working[key] and Edit.working[sk]) then return false end
	if Edit.waiting then Edit.Status("Saving... wait for the result before changing anything.") return false end
	local s, e = Edit.working[sk], Edit.working[key]
	local W, H = screen()
	local vertical = s[5] == 1
	local lo, hi = Layouts.SizeLimits(vertical)
	local maxW = max(s[2], vertical and hi[1] or floor(W / e[4]))
	local maxH = max(s[3], vertical and floor(H / e[4]) or hi[2])
	local w = max(lo[1], min(hi[1], maxW, s[2] + dw))
	local h = max(lo[2], min(hi[2], maxH, s[3] + dh))
	Edit.working[sk] = { s[1], w, h, s[4], s[5] }
	F.ApplyOne(key)
	Edit.dirty = true
	Edit.Status("Changed " .. (Layouts.LABELS[key] or key) .. ": " .. w .. " x " .. h ..
		(vertical and " (wheel: length, Shift + wheel: thickness)." or " (wheel: width, Shift + wheel: height)."))
	return true
end

-- 2h (item 9): buttons per row of a bar box (1..12), and its orientation; for the XP and reputation bars the orientation swaps their two
-- sides (kept within the new orientation's limits). The box keeps its place, kept on screen at its new size (Edit.SetEntry).
function Edit.PerRow(key, delta)
	local gk = Layouts.GRID[key]
	if not gk or InCombatLockdown() or not Edit.active or not (Edit.working[key] and Edit.working[gk]) then return false end
	if Edit.waiting then Edit.Status("Saving... wait for the result before changing anything.") return false end
	local g = Edit.working[gk]
	local n = max(Layouts.PER_ROW_MIN, min(Layouts.PER_ROW_MAX, floor((g[2] or 1) + 0.5) + delta))
	if n == g[2] then return false end
	Edit.working[gk] = { g[1], n, 0, g[4], g[5] }
	setWorking(key, Edit.working[key])
	Edit.Status("Changed " .. (Layouts.LABELS[key] or key) .. ": " .. n .. (g[5] == 1 and " per column." or " per row."))
	return true
end
function Edit.Orient(key)
	local gk, sk = Layouts.GRID[key], Layouts.SIZED[key]
	if not (gk or sk) or InCombatLockdown() or not Edit.active or not Edit.working[key] then return false end
	if Edit.waiting then Edit.Status("Saving... wait for the result before changing anything.") return false end
	local vertical
	if gk and Edit.working[gk] then
		local g = Edit.working[gk]
		vertical = g[5] ~= 1
		Edit.working[gk] = { g[1], g[2], 0, g[4], vertical and 1 or 0 }
	elseif sk and Edit.working[sk] then
		local s = Edit.working[sk]
		vertical = s[5] ~= 1
		local lo, hi = Layouts.SizeLimits(vertical)
		Edit.working[sk] = { s[1], max(lo[1], min(hi[1], s[3])), max(lo[2], min(hi[2], s[2])), s[4], vertical and 1 or 0 }
	else
		return false
	end
	setWorking(key, Edit.working[key])
	Edit.Status("Changed " .. (Layouts.LABELS[key] or key) .. ": " .. (vertical and "vertical." or "horizontal."))
	return true
end
function Edit.SelectedKey() return Edit.selected and Edit.selected.key end

function Edit.Spacing(key, delta)
	local option = Layouts.BUTTONS[key]
	if not option or not canEdit(key) then return false end
	local cfg = Edit.working[option]
	local gap = Frames.BarSpec(key, Edit.bars).gap or Edit.bars[key].gap
	local n = max(0, min(10, gap + delta))
	if n == gap then return false end
	Edit.working[option] = { "CENTER", n, cfg[3], 1, 0 }
	return setWorking(key, Edit.working[key])
end

function Edit.ButtonCount(key, delta)
	local option = Layouts.BUTTONS[key]
	if not option or not canEdit(key) then return false end
	local cfg = Edit.working[option]
	local count = Frames.BarSpec(key, Edit.bars).n
	local n = max(1, min(Frames.SPECS[key].count or 12, count + delta))
	if n == count then return false end
	Edit.working[option] = { "CENTER", cfg[2], n, 1, 0 }
	return setWorking(key, Edit.working[key])
end

function Edit.TrackerHeight(delta)
	if not canEdit("tracker") then return false end
	local height = Frames.trackerHeight or Frames.SPECS.tracker.h
	local n = max(Layouts.TRACKER_MIN, min(Layouts.TRACKER_MAX, UIParent:GetHeight(), floor(height + delta + 0.5)))
	if n == height then return false end
	Edit.working.trackerheight = { "CENTER", n, 0, 1, 0 }
	return setWorking("tracker", Edit.working.tracker)
end

function Edit.Grow(key)
	local option = Layouts.GROW[key]
	if not option or not canEdit(key) then return false end
	local e = placedEntry(key, Edit.working[key])
	local step = Layouts.Option(Edit.working, option, 2, 1, #Layouts.DIRECTIONS, 1)
	Edit.working[option] = { "CENTER", step % #Layouts.DIRECTIONS + 1, 0, 1, 0 }
	return setWorking(key, e)
end

local function setLayoutOption(key, value)
	Edit.working[key] = { "CENTER", value, 0, 1, 0 }
	Edit.dirty = true
	F.ApplyAll()
	return true
end

function Edit.FontStep(delta)
	if not canEdit("textstep") then return false end
	local step = Layouts.Option(Edit.working, "textstep", 2, -1, 1, 0)
	local n = max(-1, min(1, step + delta))
	return n ~= step and setLayoutOption("textstep", n)
end

function Edit.ColourPreset()
	if not canEdit("healthpreset") then return false end
	local preset = Layouts.Option(Edit.working, "healthpreset", 2, 1, #Layouts.COLOURS, 1)
	return setLayoutOption("healthpreset", preset % #Layouts.COLOURS + 1)
end

function Edit.ResetBox(key)
	if not Layouts.LABELS[key] or not canEdit(key) then return false end
	local base = Layouts.BUILTIN[Layouts.BaseOf(db, Edit.name)]
	for _, map in ipairs(Layouts.COMPANIONS) do
		local companion = map[key]
		if companion then Edit.working[companion] = Layouts.Copy(base[companion]) end
	end
	return setWorking(key, Layouts.Copy(base[key]))
end

-- and position clamp belong to the screen the player is on: on a narrow one they overwrote his saved place and scale.
function Edit.ToggleHidden(key)
	local e = Edit.working and Edit.working[key]
	if not e then return false end
	if InCombatLockdown() or not Edit.active then return false end
	if Edit.waiting then Edit.Status("Saving... wait for the result before changing anything.") return false end
	e = placedEntry(key, e)
	Edit.working[key] = { e[1], e[2], e[3], e[4], e[5] == 1 and 0 or 1, e[6] }
	F.ApplyOne(key)
	Edit.dirty = true
	Edit.Status("Changed " .. (Layouts.LABELS[key] or key) .. ".")
	return true
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- The grid (adapted from DragonUI createGridOverlay, MIT).
-- ---------------------------------------------------------------------------------------------------------------------------
local grid
local function makeGrid()
	if grid then return grid end
	grid = CreateFrame("Frame", "CoAModernUIEditGrid", UIParent)
	grid:SetAllPoints(UIParent)
	grid:SetFrameStrata("BACKGROUND")
	grid:SetFrameLevel(0)
	local bg = grid:CreateTexture(nil, "BACKGROUND")
	bg:SetAllPoints(grid)
	bg:SetTexture(0, 0, 0, 0.3)
	local W, H = screen()
	local halfX, halfY = floor(W / 2 / Edit.GRID), floor(H / 2 / Edit.GRID)
	local cw, ch = W / (halfX * 2), H / (halfY * 2)
	for i = 0, halfX * 2 do
		local line = grid:CreateTexture(nil, "BACKGROUND")
		if i == halfX then line:SetTexture(1, 0, 0, 0.8) else line:SetTexture(1, 1, 1, 0.18) end
		line:SetPoint("TOPLEFT", grid, "TOPLEFT", i * cw - 0.5, 0)
		line:SetPoint("BOTTOMRIGHT", grid, "BOTTOMLEFT", i * cw + 0.5, 0)
	end
	for i = 0, halfY * 2 do
		local line = grid:CreateTexture(nil, "BACKGROUND")
		if i == halfY then line:SetTexture(1, 0, 0, 0.8) else line:SetTexture(1, 1, 1, 0.18) end
		line:SetPoint("TOPLEFT", grid, "TOPLEFT", 0, -i * ch + 0.5)
		line:SetPoint("BOTTOMRIGHT", grid, "TOPRIGHT", 0, -i * ch - 0.5)
	end
	grid:Hide()
	return grid
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Movers (adapted from DragonUI CreateUIFrame, MIT): a box over each holder; drag the box, the holder (and the frame) follow.
-- ---------------------------------------------------------------------------------------------------------------------------
Edit.movers = {}
local function selectMover(m)
	if Edit.selected and Edit.selected ~= m then
		Edit.selected:SetFrameLevel(100)
		Edit.selected:SetBackdropBorderColor(Style.C.gold[1], Style.C.gold[2], 0, 0.7)
	end
	Edit.selected = m
	if m then
		m:SetFrameLevel(102)
		m:SetBackdropBorderColor(0.3, 1, 0.3, 1)
	end
	if Edit.Controls then Edit.Controls() end   -- 2h: the panel's third row works on the selected box
end

local function moverLook(m)
	local e = Edit.working and Edit.working[m.key]
	local hidden = e and e[5] == 1
	m:SetBackdropColor(hidden and 0.16 or 0.08, hidden and 0.12 or 0.10, hidden and 0.14 or 0.14, hidden and 0.30 or 0.62)
	m:SetAlpha(hidden and 0.60 or 1.0)
	local sk = Layouts.SIZED[m.key]
	local s = sk and Edit.working and Edit.working[sk]
	local gk = Layouts.GRID[m.key]
	local g = gk and Edit.working and Edit.working[gk]
	m.label:SetText((Layouts.LABELS[m.key] or m.key) .. (hidden and " (hidden)" or "") ..
		((e and e[4] ~= 1) and (" " .. floor(e[4] * 100 + 0.5) .. "%") or "") .. (s and (" " .. s[2] .. "x" .. s[3]) or "") ..
		(g and (" " .. g[2] .. (g[5] == 1 and "/col" or "/row")) or ""))
	local horiz = (m:GetWidth() or 0) > (m:GetHeight() or 0)
	m.label:ClearAllPoints()
	if m.key == "xp" and horiz then
		m.label:SetPoint("CENTER", m, "CENTER", -140, 0)
	elseif m.key == "rep" and horiz then
		m.label:SetPoint("CENTER", m, "CENTER", 140, 0)
	elseif m.key == "bar5" then
		m.label:SetPoint("RIGHT", m, "LEFT", -6, 0)
	else
		m.label:SetPoint("CENTER", m, "CENTER", 0, 0)
	end
end

local function makeMover(key)
	local holder = Frames.Holder(key)
	local m = CreateFrame("Button", "CoAModernUIMover_" .. key, holder)
	m.key, m.holder = key, holder
	m:SetAllPoints(holder)
	m:SetFrameStrata("FULLSCREEN")
	m:SetFrameLevel(100)
	m:SetBackdrop(Style.BACKDROP)
	m:SetBackdropBorderColor(Style.C.gold[1], Style.C.gold[2], 0, 0.7)
	m:RegisterForDrag("LeftButton")
	m:RegisterForClicks("LeftButtonUp", "RightButtonUp")
	m:EnableMouseWheel(true)
	m.label = m:CreateFontString(nil, "OVERLAY", "CoAModernUIFontTitle")
	m.label:SetPoint("CENTER")
	m:SetScript("OnDragStart", function(self)
		if InCombatLockdown() or Edit.waiting then return end
		selectMover(self)
		self.from = { self.holder:GetLeft(), self.holder:GetBottom() }
		self.holder:StartMoving()
		self.moving = true
	end)
	m:SetScript("OnDragStop", function(self)
		if not self.moving then return end
		self.moving = nil
		self.holder:StopMovingOrSizing()
		if self.holder.SetUserPlaced then self.holder:SetUserPlaced(false) end
		local l, b = self.holder:GetLeft(), self.holder:GetBottom()
		-- A click with a twitch of the mouse is no move (DragonUI's rule).
		if l and self.from and self.from[1] and math.abs(l - self.from[1]) <= 1 and math.abs(b - self.from[2]) <= 1 then
			F.ApplyOne(self.key)
			return
		end
		Edit.DropAt(self.key, l, b, IsShiftKeyDown())
		moverLook(self)
		Edit.Status("Moved " .. (Layouts.LABELS[self.key] or self.key) .. ".")   -- the standing line says it is not saved (build 1e)
	end)
	m:SetScript("OnClick", function(self, button)
		selectMover(self)
		if button == "RightButton" then Edit.ToggleHidden(self.key) moverLook(self) end
	end)
	m:SetScript("OnMouseWheel", function(self, delta)
		selectMover(self)
		local sk = Layouts.SIZED[self.key]
		if sk then
			local up = delta > 0 and 1 or -1
			-- 2h: the wheel sets the length (a vertical bar's height), Shift + wheel the thickness
			local vertical = Edit.working and Edit.working[sk] and Edit.working[sk][5] == 1
			if vertical then
				if IsShiftKeyDown() then Edit.Resize(self.key, up, 0) else Edit.Resize(self.key, 0, up * Edit.WIDTH_STEP) end
			elseif IsShiftKeyDown() then Edit.Resize(self.key, 0, up) else Edit.Resize(self.key, up * Edit.WIDTH_STEP, 0) end
		else
			Edit.Scale(self.key, delta > 0 and Edit.SCALE_STEP or -Edit.SCALE_STEP)
		end
		moverLook(self)
		Edit.Controls()
	end)
	m:Hide()
	Edit.movers[key] = m
	return m
end

-- Polled, not a WorldFrame hook (DragonUI's way): a click on the world (not a drag) deselects.
local watcher = CreateFrame("Frame")
watcher:Hide()
do
	local origin, sx, sy
	watcher:SetScript("OnUpdate", function()
		if IsMouseButtonDown("LeftButton") then
			if not origin then
				local focus = GetMouseFocus()
				origin = (focus == nil or focus == _G.WorldFrame) and "world" or "ui"
				sx, sy = GetCursorPosition()
			end
		elseif origin then
			local was = origin
			origin = nil
			if was == "world" and Edit.selected then
				local x, y = GetCursorPosition()
				if (x - sx) ^ 2 + (y - sy) ^ 2 <= 64 then selectMover(nil) end
			end
		end
	end)
	watcher:SetScript("OnHide", function() origin = nil end)
end

-- ---------------------------------------------------------------------------------------------------------------------------
-- The panel.
-- ---------------------------------------------------------------------------------------------------------------------------
local panel
local function button(parent, text, w, onClick)
	local b = CreateFrame("Button", nil, parent)
	b:SetSize(w, 22)
	b:SetBackdrop(Style.BACKDROP)
	b:SetBackdropColor(Style.C.accent[1], Style.C.accent[2], Style.C.accent[3], 0.9)
	b:SetBackdropBorderColor(Style.C.edge[1], Style.C.edge[2], Style.C.edge[3], 1)
	local t = b:CreateFontString(nil, "OVERLAY", "CoAModernUIFontNormal")
	t:SetPoint("CENTER")
	t:SetText(text)
	b.text = t
	local hl = b:CreateTexture(nil, "HIGHLIGHT")
	hl:SetTexture(Style.FLAT)
	hl:SetVertexColor(1, 0.82, 0, 0.15)
	hl:SetAllPoints()
	b:SetScript("OnClick", onClick)
	return b
end

-- ran): shown while the working copy has a change not yet put in the data, or the data is not what the store last confirmed on
-- disk (pending, refused, or after an uncertain read-back). Only a confirmed save or a Revert to the disk clears it.
local function standing()
	if not (panel and panel.unsaved) then return end
	local text = ""
	if Edit.active and (Edit.dirty or not Store.Unchanged()) then
		local _, ro = Store.Status()
		text = ro and Edit.NOT_SAVED_RO or Edit.NOT_SAVED
	end
	panel.unsaved:SetText(text)
end
Edit.Standing = standing

function Edit.Status(text)
	if panel then panel.status:SetText(text or "") end
	standing()
end

local function layoutIndex(name)
	local names = Layouts.Names(db)
	for i, n in ipairs(names) do if n == name then return i, names end end
	return 1, names
end

local function locked()
	if Edit.waiting then Edit.Status("Saving... wait for the result before changing anything.") return true end
	return false
end

function Edit.SwitchTo(name)
	if locked() or not Layouts.Exists(db, name) then return false end
	Edit.Commit()
	local _, ticket = F.SetCharLayout(name)
	Edit.opTicket = ticket             -- a refused save of the switch is told (the result listener below)
	loadWorking(name)                  -- clears a pending Reset confirmation: it belonged to the layout left
	F.ApplyAll()
	Edit.Refresh()
	return true
end

function Edit.Cycle(step)
	local i, names = layoutIndex(Edit.name)
	i = (i - 1 + step) % #names + 1
	Edit.SwitchTo(names[i])
end

function Edit.CopyLayout()
	if locked() then return false end
	local n, name = 1, nil
	repeat name = "Own " .. n n = n + 1 until not Layouts.Exists(db, name)
	-- The copy starts from what is on screen now; the layout copied from keeps its last saved state.
	local from = db.layouts[Edit.name]
	db.layouts[name] = { base = Layouts.BaseOf(db, Edit.name), frames = {} }
	local frames = Layouts.Deltas(db, name, Edit.working)
	-- A later build's frames in the layout copied from go along (never lose a layout).
	if type(from) == "table" and type(from.frames) == "table" then
		for k, e in pairs(from.frames) do if not Layouts.KNOWN[k] then frames[k] = Layouts.Copy(e) end end
	end
	db.layouts[name].frames = frames
	Edit.resetArm = nil
	Edit.dirty = false
	Edit.name = name
	F.override.name = name
	F.SetCharLayout(name)
	Edit.opTicket = Store.RequestSave()
	Edit.Refresh()
	Edit.Status("Copied to « " .. name .. " », now in use for this character.")
	return name
end

function Edit.DeleteLayout()
	if locked() then return false end
	if Layouts.IsBuiltin(Edit.name) then Edit.Status("Built-in layouts cannot be deleted (Reset puts them back).") return false end
	local base = Layouts.BaseOf(db, Edit.name)
	db.layouts[Edit.name] = nil
	for _, c in pairs(db.chars) do
		if c.layout == Edit.name then c.layout = base end
		if c.pad == Edit.name then c.pad = nil end
	end
	if db.default == Edit.name then db.default = nil end
	local gone = Edit.name
	Edit.opTicket = Store.RequestSave()
	loadWorking(base)
	F.SetCharLayout(base)
	F.ApplyAll()
	Edit.Refresh()
	Edit.Status("Deleted « " .. gone .. " »; now « " .. Edit.name .. " ».")
	return true
end

-- Reset asks for a second click within 4 seconds ON THE SAME LAYOUT (no popup: nothing to taint). The confirmation is cleared
function Edit.Reset()
	if locked() then return false end
	local now = GetTime()
	local arm = Edit.resetArm
	if not (arm and arm.name == Edit.name and now - arm.at <= 4) then
		Edit.resetArm = { name = Edit.name, at = now }
		Edit.Status("Click Reset again to put every frame of « " .. Edit.name .. " » back in its built-in place.")
		return false
	end
	Edit.resetArm = nil
	local base = Layouts.BaseOf(db, Edit.name)
	Edit.working = copyEntries(Layouts.BUILTIN[base])
	F.override.entries = Edit.working
	Edit.dirty = true                  -- build 1e: a reset is a change like a drag (the standing line shows it)
	F.ApplyAll()
	Edit.Refresh()
	Edit.Status("Reset to the built-in places; Revert undoes it.")
	return true
end

-- holds on disk NOW, read again (the disk is the truth: after a write whose read-back failed it may hold the very move, and Revert
-- then shows it, as a reload would). Only this layout is taken from the disk; an own layout that is not on disk yet is kept as it
-- is (never lose a layout). A read that fails reverts nothing and says so. The read is display only (Store.ReadSaved).
function Edit.Revert()
	if locked() then return false end
	local name = Edit.name
	local disk, why = Store.ReadSaved()
	if not disk then
		Edit.Status("Could not read the saved layout just now (" .. tostring(why) .. "); nothing was reverted. Try again.")
		return false
	end
	local l = disk.layouts[name]
	local kept = false
	if type(l) == "table" then db.layouts[name] = copyLayout(l)
	elseif Layouts.IsBuiltin(name) then db.layouts[name] = nil
	else kept = true end
	loadWorking(name)
	F.ApplyAll()
	Edit.Refresh()
	local _, ro = Store.Status()
	if kept then Edit.Status("« " .. name .. " » is not on disk yet: nothing to go back to (Save and close keeps it).")
	elseif ro then Edit.Status("Back to the last kept places (nothing is saved this session).")
	elseif Store.Unchanged() then Edit.unsaved = nil Edit.Status("Back to the last save.")
	else Edit.Status("Back to the saved places (an earlier change is still not on disk: Save and close writes it).") end
	return true
end

function Edit.SetGrid(on)
	Edit.gridOn = on and true or false
	if grid then if Edit.gridOn and Edit.active then grid:Show() else grid:Hide() end end
	if panel then panel.grid.text:SetText(Edit.gridOn and "Grid: on" or "Grid: off") end
end

-- 2h (item 9): the panel's third row: the selected box's name, Size - / + (its scale), Per row - / + and Rotate (bar boxes; Rotate also for
-- the XP and reputation bars). Shown for the box that is selected; the controls a box does not have are hidden.
function Edit.Controls()
	if not (panel and panel.sel) then return end
	local key = Edit.active and Edit.SelectedKey()
	local e = key and Edit.working and Edit.working[key]
	local all = { panel.sizeDown, panel.sizeUp, panel.sizeText, panel.rowsDown, panel.rowsUp, panel.rowsText, panel.rotate,
		panel.resetBox, panel.grow }
	for _, c in ipairs(panel.barOptions) do c:Hide() end
	local step = Layouts.Option(Edit.working, "textstep", 2, -1, 1, 0)
	local preset = Layouts.Option(Edit.working, "healthpreset", 2, 1, #Layouts.COLOURS, 1)
	panel.fontText:SetText("Text " .. Layouts.TEXT[step])
	panel.health.text:SetText("Health " .. Layouts.COLOURS[preset])
	if not e then
		panel.sel:SetText("Select a box")
		for _, c in ipairs(all) do c:Hide() end
		return
	end
	panel.sel:SetText(Layouts.LABELS[key] or key)
	panel.sizeDown:Show() panel.sizeUp:Show() panel.sizeText:Show()
	panel.sizeText:SetText(key == "tracker" and (floor(Frames.trackerHeight or 140) .. " px") or
		("Size " .. floor((e[4] or 1) * 100 + 0.5) .. "%"))
	panel.resetBox:Show()
	if Layouts.GROW[key] then
		local direction = Layouts.Option(Edit.working, Layouts.GROW[key], 2, 1, #Layouts.DIRECTIONS, 1)
		panel.grow.text:SetText("Grow " .. Layouts.DIRECTIONS[direction]:lower())
		panel.grow:Show()
	else
		panel.grow:Hide()
	end
	local gk, sk = Layouts.GRID[key], Layouts.SIZED[key]
	local g = gk and Edit.working[gk]
	if g then
		panel.rowsDown:Show() panel.rowsUp:Show() panel.rowsText:Show()
		panel.rowsText:SetText(g[2] .. (g[5] == 1 and " a column" or " a row"))
		local bar = Frames.BarSpec(key, Edit.bars)
		panel.spacingText:SetText("Gap " .. (bar.gap or Edit.bars[key].gap) .. " px")
		panel.countText:SetText("Buttons " .. bar.n)
		for _, c in ipairs(panel.barOptions) do c:Show() end
	else
		panel.rowsDown:Hide() panel.rowsUp:Hide() panel.rowsText:Hide()
	end
	local s = sk and Edit.working[sk]
	if g or s then
		panel.rotate:Show()
		-- the box's orientation now (a click turns it): 10 characters at most, inside the 116-unit button
		panel.rotate.text:SetText(((g and g[5] == 1) or (s and s[5] == 1)) and "Vertical" or "Horizontal")
	else
		panel.rotate:Hide()
	end
end
local function onSelected(fn)
	return function()
		local key = Edit.SelectedKey()
		if key then fn(key) end
		if Edit.selected then moverLook(Edit.selected) end
		Edit.Controls()
	end
end

local function cycleBox(delta)
	local current = Edit.SelectedKey()
	for i, key in ipairs(Layouts.KEYS) do
		if key == current then
			selectMover(Edit.movers[Layouts.KEYS[(i - 1 + delta) % #Layouts.KEYS + 1]])
			return
		end
	end
	selectMover(Edit.movers[Layouts.KEYS[delta > 0 and 1 or #Layouts.KEYS]])
end

local function optionStep(panel, x, y, width, down, up)
	local minus = button(panel, "-", 22, down)
	minus:SetPoint("TOPLEFT", x, y)
	local text = panel:CreateFontString(nil, "OVERLAY", "CoAModernUIFontSmall")
	text:SetPoint("LEFT", minus, "RIGHT", 4, 0)
	text:SetWidth(width)
	local plus = button(panel, "+", 22, up)
	plus:SetPoint("LEFT", text, "RIGHT", 4, 0)
	return text, minus, plus
end

local function makePanel()
	if panel then return panel end
	panel = CreateFrame("Frame", "CoAModernUIEditPanel", UIParent)
	panel:SetSize(568, 214)
	panel:SetPoint("TOP", UIParent, "TOP", 0, -142)
	panel:SetFrameStrata("FULLSCREEN_DIALOG")
	panel:SetBackdrop(Style.BACKDROP)
	panel:SetBackdropColor(Style.C.panel[1], Style.C.panel[2], Style.C.panel[3], 0.96)
	panel:SetBackdropBorderColor(Style.C.edge[1], Style.C.edge[2], Style.C.edge[3], 1)
	panel:EnableMouse(true)
	local title = panel:CreateFontString(nil, "OVERLAY", "CoAModernUIFontTitle")
	title:SetPoint("TOPLEFT", 12, -10)
	title:SetText("Edit Mode")
	local prev = button(panel, "<", 24, function() Edit.Cycle(-1) end)
	prev:SetPoint("TOPLEFT", 120, -6)
	panel.name = panel:CreateFontString(nil, "OVERLAY", "CoAModernUIFontTitle")
	panel.name:SetPoint("LEFT", prev, "RIGHT", 8, 0)
	panel.name:SetWidth(160)
	local nxt = button(panel, ">", 24, function() Edit.Cycle(1) end)
	nxt:SetPoint("LEFT", prev, "RIGHT", 176, 0)
	button(panel, "Copy", 60, function() Edit.CopyLayout() end):SetPoint("LEFT", nxt, "RIGHT", 8, 0)
	panel.delete = button(panel, "Delete", 66, function() Edit.DeleteLayout() end)
	panel.delete:SetPoint("LEFT", nxt, "RIGHT", 74, 0)
	panel.grid = button(panel, "Grid: on", 96, function() Edit.SetGrid(not Edit.gridOn) end)
	panel.grid:SetPoint("TOPLEFT", 12, -36)
	button(panel, "Reset", 80, function() Edit.Reset() end):SetPoint("LEFT", panel.grid, "RIGHT", 8, 0)
	button(panel, "Revert", 80, function() Edit.Revert() end):SetPoint("LEFT", panel.grid, "RIGHT", 96, 0)
	panel.save = button(panel, "Save and close", 140, function() Edit.SaveAndClose() end)
	panel.save:SetPoint("LEFT", panel.grid, "RIGHT", 184, 0)
	panel.save:SetBackdropBorderColor(Style.C.gold[1], Style.C.gold[2], Style.C.gold[3], 1)
	panel.save.text:SetTextColor(Style.C.gold[1], Style.C.gold[2], Style.C.gold[3], 1)
	panel.status = panel:CreateFontString(nil, "OVERLAY", "CoAModernUIFontSmall")
	panel.status:SetPoint("BOTTOMLEFT", 12, 10)
	panel.status:SetWidth(544)
	panel.status:SetJustifyH("LEFT")
	panel.help = panel:CreateFontString(nil, "OVERLAY", "CoAModernUIFontSmall")
	panel.help:SetPoint("BOTTOMLEFT", 12, 26)
	-- Build 1e: the standing line (its own font string: an action prompt on the status line never replaces it).
	panel.unsaved = panel:CreateFontString(nil, "OVERLAY", "CoAModernUIFontSmall")
	panel.unsaved:SetPoint("BOTTOMLEFT", 12, 42)
	panel.unsaved:SetWidth(544)
	panel.unsaved:SetJustifyH("LEFT")
	panel.unsaved:SetTextColor(1, 0.55, 0.25)
	panel.help:SetText("Drag to move. Wheel to resize. Right-click to hide. Click to select.")
	-- 2h (item 9): the third row (see Edit.Controls)
	panel.sel = panel:CreateFontString(nil, "OVERLAY", "CoAModernUIFontSmall")
	panel.sel:SetPoint("TOPLEFT", 37, -70)
	panel.sel:SetWidth(136)
	panel.sel:SetJustifyH("LEFT")
	panel.sizeDown = button(panel, "-", 22, onSelected(function(k) Edit.Scale(k, -Edit.SCALE_STEP) end))
	panel.sizeDown:SetPoint("TOPLEFT", 200, -66)
	panel.sizeText = panel:CreateFontString(nil, "OVERLAY", "CoAModernUIFontSmall")
	panel.sizeText:SetPoint("TOPLEFT", 226, -70)
	panel.sizeText:SetWidth(64)
	panel.sizeUp = button(panel, "+", 22, onSelected(function(k) Edit.Scale(k, Edit.SCALE_STEP) end))
	panel.sizeUp:SetPoint("TOPLEFT", 292, -66)
	panel.rowsDown = button(panel, "-", 22, onSelected(function(k) Edit.PerRow(k, -1) end))
	panel.rowsDown:SetPoint("TOPLEFT", 324, -66)
	panel.rowsText = panel:CreateFontString(nil, "OVERLAY", "CoAModernUIFontSmall")
	panel.rowsText:SetPoint("TOPLEFT", 350, -70)
	panel.rowsText:SetWidth(70)
	panel.rowsUp = button(panel, "+", 22, onSelected(function(k) Edit.PerRow(k, 1) end))
	panel.rowsUp:SetPoint("TOPLEFT", 422, -66)
	panel.rotate = button(panel, "Horizontal", 104, onSelected(function(k) Edit.Orient(k) end))
	panel.rotate:SetPoint("TOPLEFT", 452, -66)
	button(panel, "<", 20, function() cycleBox(-1) end):SetPoint("TOPLEFT", 12, -66)
	button(panel, ">", 20, function() cycleBox(1) end):SetPoint("TOPLEFT", 174, -66)
	panel.resetBox = button(panel, "Reset this box", 116, onSelected(Edit.ResetBox))
	panel.resetBox:SetPoint("TOPLEFT", 12, -94)
	panel.grow = button(panel, "Grow left", 112, onSelected(Edit.Grow))
	panel.grow:SetPoint("TOPLEFT", 144, -94)
	local spacing, gapDown, gapUp = optionStep(panel, 144, -94, 82,
		onSelected(function(k) Edit.Spacing(k, -1) end), onSelected(function(k) Edit.Spacing(k, 1) end))
	local count, countDown, countUp = optionStep(panel, 292, -94, 92,
		onSelected(function(k) Edit.ButtonCount(k, -1) end), onSelected(function(k) Edit.ButtonCount(k, 1) end))
	panel.spacingText, panel.countText = spacing, count
	panel.barOptions = { spacing, gapDown, gapUp, count, countDown, countUp }
	panel.fontText = optionStep(panel, 12, -122, 100, function() Edit.FontStep(-1) end, function() Edit.FontStep(1) end)
	panel.health = button(panel, "Health Modern default", 176, Edit.ColourPreset)
	panel.health:SetPoint("TOPLEFT", 172, -122)
	panel:Hide()
	-- Escape hides the panel through the game's UISpecialFrames loop, which runs tainted when an add-on wrote that table: the
	-- handler above reads and writes no Lua value (two C calls); the closing itself runs in the command bell's own run.
	panel:SetScript("OnHide", function() ringClose() end)
	-- (Its name went into UISpecialFrames at load, above; nothing here reads that table.)
	return panel
end

function Edit.Refresh()
	if not panel then return end
	panel.name:SetText(Edit.name or "")
	if Layouts.IsBuiltin(Edit.name) then panel.delete:Hide() else panel.delete:Show() end
	for key, m in pairs(Edit.movers) do moverLook(m) end
	Edit.Controls()
end
function F.EditModeRefresh() if Edit.active then Edit.Refresh() end end

-- ---------------------------------------------------------------------------------------------------------------------------
-- Open / close.
-- ---------------------------------------------------------------------------------------------------------------------------
function Edit.Open()
	if Edit.active then return true end
	if not Store.Settled() then F.Say(F.LOADING) return false end
	if not F.active then F.Say("CoA Modern UI is not in charge of the screen (" .. tostring(F.standDownReason) .. ").") return false end
	if InCombatLockdown() then F.Say("Edit Mode opens out of combat.") return false end
	loadWorking(F.ActiveLayoutName())
	Edit.active = true
	makeGrid()
	makePanel()
	for _, key in ipairs(Layouts.KEYS) do
		local m = Edit.movers[key] or makeMover(key)
		m:Show()
	end
	F.ApplyAll()
	Edit.SetGrid(Edit.gridOn)
	panel:Show()
	watcher:Show()
	Edit.Refresh()
	local _, ro, msg = Store.Status()
	if ro then Edit.Status("Changes last until you reload: " .. tostring(msg))
	elseif Edit.unsaved then Edit.Status("Not saved yet: " .. Edit.unsaved .. " Save and close tries again.")
	else Edit.Status("Layout « " .. Edit.name .. " » for this character.") end
	return true
end

-- C calls only (no Lua state is written): stop any drag, hide the boxes, the grid and the panel. Safe from a run we do not own.
function Edit.StopNow()
	for _, m in pairs(Edit.movers) do
		m.holder:StopMovingOrSizing()
		m:Hide()
	end
	if grid then grid:Hide() end
	watcher:Hide()
	if panel and panel:IsShown() then panel:Hide() end
end

-- « Save and close »: the edit stays on screen and pending until the store reports this data written and read back (or
-- unchanged on disk); then Edit Mode closes. A save that did not happen leaves the panel open with the reason.
function Edit.SaveAndClose()
	if not Edit.active or Edit.waiting then return false end
	Edit.resetArm = nil
	Edit.waiting = Edit.Commit()
	Edit.Status("Saving... not saved yet: wait for the result.")
	return true
end

Store.OnResult(function(kind, upTo)
	-- Any confirmed result that covers the last commit (a layout switch saves too): the earlier refusal is no longer pending.
	if F.SaveOK(kind) and Edit.lastCommit and upTo >= Edit.lastCommit then Edit.unsaved = nil end
	-- A layout switch, a copy or a delete saves too: if that save did not happen the player is told (it used to be silent). The
	-- close paths below speak for themselves when they cover the same result.
	local op = Edit.opTicket
	if op and upTo >= op then
		Edit.opTicket = nil
		if not F.SaveOK(kind) and not (Edit.waiting and upTo >= Edit.waiting) and not (Edit.closedTicket and upTo >= Edit.closedTicket) then
			Edit.unsaved = F.SaveFailText(kind)
			if Edit.active then
				Edit.Status("Not saved: " .. Edit.unsaved .. " Your changes stay on screen; Save and close tries again.")
			else
				F.SayLater("Edit Mode changes NOT saved: " .. F.SaveFailText(kind, true) .. " They stay until you reload; open Edit Mode and press Save and close to try again.")
			end
		end
	end
	if F.SaveOK(kind) and Edit.active and not Edit.waiting and not Edit.dirty and Edit.lastCommit and upTo >= Edit.lastCommit then
		Edit.Status("Saved.")
	end
	if Edit.waiting and upTo >= Edit.waiting then
		Edit.waiting = nil
		if F.SaveOK(kind) then
			Edit.unsaved = nil
			if Edit.active then Edit.Close(true) end      -- re-commits: unchanged unless something moved meanwhile
		else
			Edit.unsaved = F.SaveFailText(kind)
			Edit.Status("Not saved: " .. Edit.unsaved .. " Your changes stay on screen; press Save and close to try again.")
		end
	end
	if Edit.closedTicket and upTo >= Edit.closedTicket then
		Edit.closedTicket = nil
		if F.SaveOK(kind) then Edit.unsaved = nil
		else
			Edit.unsaved = F.SaveFailText(kind)
			F.SayLater("Edit Mode changes NOT saved: " .. F.SaveFailText(kind, true) .. " They stay until you reload; open Edit Mode and press Save and close to try again.")
		end
	end
	if Edit.active then standing() end
end)

function Edit.Close(save)
	if not Edit.active then return end
	Edit.active = false
	Edit.resetArm = nil
	Edit.waiting = nil
	for _, m in pairs(Edit.movers) do
		if m.moving then m.moving = nil m.holder:StopMovingOrSizing() end
		m.holder:SetUserPlaced(false)
		m:Hide()
	end
	selectMover(nil)
	watcher:Hide()
	if grid then grid:Hide() end
	if save then Edit.closedTicket = Edit.Commit() end
	F.override = nil
	Edit.working = nil
	if panel and panel:IsShown() then panel:Hide() end
	F.RequestApply()
end

function F.EditModeToggle()
	if Edit.active then Edit.SaveAndClose() else Edit.Open() end
end

-- Combat: the last moment before the lockdown (PLAYER_REGEN_DISABLED). The event handler only makes C calls (stop the drags, hide
-- the boxes); the bell's run, a moment later, keeps what was moved (data only; the frames are re-applied after the fight).
function F.OnCombatStart()
	if Edit.active then Edit.StopNow() ringClose() end
end

F.commands.edit = function() F.EditModeToggle() end
F.commands.editclose = function() if Edit.active then Edit.Close(true) end end

-- The Escape menu entry (added at login from Core's login worker, a secure run: it lands in the Options section).
function F.AddEscapeEntry()
	local menu = _G.EscapeMenu
	local sections = _G.EscapeMenuSection
	if not (menu and menu.AddButton and sections and sections.Options) or Edit.escapeButton then return false end
	Edit.escapeButton = menu:AddButton("Edit Mode", sections.Options, function() ringLine("edit") end, nil, true)
	return true
end
