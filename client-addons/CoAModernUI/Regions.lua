-- Native HUD regions keep their normal anchors until the layout edits them.
local F = CoAModernUI
local Frames, Layouts = F.Frames, F.Layouts
local floor, ceil, min, max = math.floor, math.ceil, math.min, math.max
local InCombatLockdown, GetTime, UnitAura = InCombatLockdown, GetTime, UnitAura
local Regions = {}
F.Regions = Regions

local function ratio(frame)
	return frame:GetEffectiveScale() / UIParent:GetEffectiveScale()
end

function Regions.CanChange(frame)
	if InCombatLockdown() and frame:IsProtected() then
		F.applyPending = true
		return false
	end
	return true
end

function Regions.Preview(holder, e, frame, w, h, corner)
	if InCombatLockdown() then return end
	if frame then
		local s = ratio(frame)
		local x = corner == "TOPRIGHT" and frame:GetRight() or frame:GetLeft()
		local y = frame:GetTop()
		if x and y then
			holder:SetSize(w, h)
			holder:ClearAllPoints()
			holder:SetPoint(corner or "TOPLEFT", UIParent, "BOTTOMLEFT", x * s, y * s)
			return
		end
	end
	if e then Frames.PlaceHolder(holder, e, w, h) end
end

local function customised(key, e)
	local base = Layouts.BaseOf(F.Store.DB(), F.lastName)
	return not Layouts.Same(e, Layouts.BUILTIN[base][key])
end

local function auraGrid(key)
	local direction = Layouts.Option(F.lastEntries, Layouts.GROW[key], 2, 1, #Layouts.DIRECTIONS, 1)
	local rowGap = _G.BUFF_ROW_SPACING or 15
	local perRow = _G.BUFFS_PER_ROW or 8
	local count = key == "buffs" and (_G.BUFF_MAX_DISPLAY or 32) + 6 or (_G.DEBUFF_MAX_DISPLAY or 16)
	local rows = ceil(count / perRow)
	local cross = rows * 30 + (rows - 1) * rowGap
	local along = perRow * 30 + (perRow - 1) * 5
	if direction <= 2 then return along, cross, direction, rowGap, perRow end
	return cross, perRow * 30 + (perRow - 1) * rowGap, direction, rowGap, perRow
end

local moves = {}
local visibility = {}

local function hideAura(frame, state)
	if not Regions.CanChange(frame) then return end
	state.hiding = true
	frame:Hide()
	state.hiding = nil
end

local function suppressAura(frame)
	local state = visibility[frame]
	if not state then
		state = {}
		visibility[frame] = state
		hooksecurefunc(frame, "Show", function(self)
			if state.hidden then
				state.nativeShown = true
				hideAura(self, state)
			end
		end)
		hooksecurefunc(frame, "Hide", function()
			if state.hidden and not state.hiding then state.nativeShown = false end
		end)
	end
	if not state.hidden then
		state.hidden, state.nativeShown = true, frame:IsShown()
	end
	if frame:IsShown() then hideAura(frame, state) end
end

local function releaseAura(frame)
	local state = visibility[frame]
	if not (state and state.hidden) then return end
	state.hidden = nil
	if not state.nativeShown then return end
	-- Hidden buttons miss their native countdown ticks. Resume from the live expiry.
	if frame.timeLeft and frame.unit and frame.filter and UnitAura then
		local _, _, _, _, _, duration, expires = UnitAura(frame.unit, frame:GetID(), frame.filter)
		if duration and duration > 0 and expires then
			frame.timeLeft = max(0, expires - GetTime())
		end
	end
	frame:Show()
end

local function auraShown(frame)
	local state = visibility[frame]
	if state and state.hidden then return state.nativeShown end
	return frame:IsShown()
end

local function points(frame, exclude)
	local out = {}
	for i = 1, frame:GetNumPoints() do
		local p = { frame:GetPoint(i) }
		if not exclude or p[2] ~= exclude then out[#out + 1] = p end
	end
	return out
end

local function changedFrame(frame, holder)
	local state = moves[frame]
	if not state then
		state = { points = points(frame), scale = frame:GetScale() }
		moves[frame] = state
	else
		-- FrameXML occasionally rewrites the native anchor and focus cast scale.
		local native = points(frame, holder)
		if #native > 0 then state.points = native end
		if frame:GetScale() ~= state.appliedScale then state.scale = frame:GetScale() end
	end
	return state
end

local function restore(frame, appearanceOnly)
	local state = frame and moves[frame]
	if not state then return false end
	moves[frame] = nil
	frame:SetScale(state.scale)
	if not appearanceOnly then
		frame:ClearAllPoints()
		for _, point in ipairs(state.points) do frame:SetPoint(unpack(point)) end
	end
	return true
end

local function setScale(frame, state, scale)
	local parent = frame:GetParent()
	local s = scale / (parent and ratio(parent) or 1)
	frame:SetScale(s)
	state.appliedScale, state.layoutScale = s, scale
end

local function placeBox(key, e, w, h)
	local holder = Frames.Holder(key)
	local W, H = UIParent:GetWidth(), UIParent:GetHeight()
	local scale = min(e[4], W / w, H / h)
	local pos = Frames.Clamp({ e[1], e[2], e[3], scale, e[5] }, w * scale, h * scale, W, H)
	Frames.PlaceHolder(holder, pos, w, h)
	return holder, scale
end

local function auraFrames(key, shown)
	local out = {}
	local root = _G.BuffFrame
	local function add(frame)
		if frame and (not shown or auraShown(frame)) then out[#out + 1] = frame end
	end
	if key == "buffs" then
		local enchants = _G.TemporaryEnchantFrame
		for i = 1, 3 do
			if not shown or (enchants and enchants:IsShown()) then add(_G["TempEnchant" .. i]) end
		end
		for i = 1, _G.BUFF_MAX_DISPLAY or 32 do
			local button = _G["BuffButton" .. i]
			if button and (not shown or button:GetParent() == root) then add(button) end
		end
	else
		for i = 1, _G.DEBUFF_MAX_DISPLAY or 16 do add(_G["DebuffButton" .. i]) end
	end
	return out
end

local function placeAura(button, holder, index, scale, hidden, direction, gap, perRow)
	local state = changedFrame(button, holder)
	setScale(button, state, scale)
	if hidden then suppressAura(button) else releaseAura(button) end
	local col, row = (index - 1) % perRow, floor((index - 1) / perRow)
	local point, x, y = "TOPLEFT", col * 35, -row * (30 + gap)
	if direction == 1 then point, x = "TOPRIGHT", -x
	elseif direction == 3 then x, y = row * (30 + gap), -col * (30 + gap)
	elseif direction == 4 then point, x, y = "BOTTOMLEFT", row * (30 + gap), col * (30 + gap) end
	button:ClearAllPoints()
	button:SetPoint(point, holder, point, x, y)
end

-- Leave the native bundle buttons at their stock anchors and running their
-- expiry scripts. The editable strip supplies the visible controls.
local bundles = {
	{ name = "ConsolidatedBuffs", field = "numConsolidated", flag = "consolidated",
		icon = "Interface\\Buttons\\BuffConsolidation", wide = true },
	{ name = "VanityBuffs", field = "numVanity", flag = "vanity", icon = "Interface\\Icons\\INV_Chest_Awakening" },
}

local function makeBundle(bundle, native, holder)
	local name = bundle.name
	local button = CreateFrame("Button", "CoAModernUI" .. name, holder)
	button:SetSize(30, 30)
	button:EnableMouse(true)
	local icon = button:CreateTexture(nil, "ARTWORK")
	icon:SetTexture(bundle.icon)
	if bundle.wide then
		icon:SetSize(64, 64)
		icon:SetPoint("CENTER")
		icon:SetTexCoord(0, .5, 0, 1)
	else
		icon:SetAllPoints(button)
	end
	local count = button:CreateFontString(nil, "OVERLAY", "NumberFontNormal")
	count:SetPoint("BOTTOMRIGHT", -1, 0)
	local tip = _G[name .. "Tooltip"]
	button:SetScript("OnEnter", function(self)
		local enter = _G[name .. "_OnEnter"]
		if not (enter and tip) then return end
		if InCombatLockdown() then
			local container = _G[name .. "Container"]
			if not Regions.CanChange(tip) or (container and not Regions.CanChange(container)) then return end
			for i = 1, _G.BUFF_MAX_DISPLAY or 32 do
				local buff = _G["BuffButton" .. i]
				if buff and buff[bundle.flag] and not Regions.CanChange(buff) then return end
			end
		end
		enter(self)
		native.mousedOver, tip.mousedOver = nil, nil
	end)
	button:SetScript("OnLeave", function()
		if tip and tip:IsShown() then tip.mousedOver = true end
	end)
	button:SetScript("OnHide", function()
		if tip and Regions.CanChange(tip) then tip:Hide() end
	end)
	bundle.button, bundle.count = button, count
end

local function placeBundles(holder, scale, hidden, direction, gap, perRow)
	local slots = 0
	for _, bundle in ipairs(bundles) do
		local native = _G[bundle.name]
		if native then
			if not bundle.button and not InCombatLockdown() then makeBundle(bundle, native, holder) end
			local button = bundle.button
			if button then
				if bundle.alpha == nil then
					bundle.alpha, bundle.mouse = native:GetAlpha(), native:IsMouseEnabled()
					native:SetAlpha(0)
					native:EnableMouse(false)
				end
				if native:IsShown() then
					slots = slots + 1
					if not hidden then
						local count = _G[bundle.name .. "Count"]
						bundle.count:SetText(count and count:GetText() or _G.BuffFrame[bundle.field] or "")
						placeAura(button, holder, slots, scale, false, direction, gap, perRow)
						button:Show()
					end
				end
				if hidden or not native:IsShown() then button:Hide() end
			else
				F.applyPending = true
			end
		end
	end
	return slots
end

local function restoreBundles()
	for _, bundle in ipairs(bundles) do
		if bundle.alpha ~= nil then
			bundle.button:Hide()
			local native = _G[bundle.name]
			native:SetAlpha(bundle.alpha)
			native:EnableMouse(bundle.mouse)
			bundle.alpha, bundle.mouse = nil, nil
		end
	end
end

local appliedAuras = {}
function Regions.PlaceAuras(key, e)
	if InCombatLockdown() and not appliedAuras[key] then return end
	local w, h, direction, gap, perRow = auraGrid(key)
	local holder = Frames.Holder(key)
	local root = _G.BuffFrame
	local all = auraFrames(key)
	if InCombatLockdown() then
		if not Regions.CanChange(holder) then return end
		for _, button in ipairs(all) do if not Regions.CanChange(button) then return end end
		if key == "buffs" then
			for _, bundle in ipairs(bundles) do
				local native = _G[bundle.name]
				if native and not Regions.CanChange(native) then return end
			end
		end
	end
	if not root or not (customised(key, e) or direction ~= 1) then
		if appliedAuras[key] then
			if InCombatLockdown() then F.applyPending = true return end
			appliedAuras[key] = nil
			for _, button in ipairs(all) do restore(button) releaseAura(button) end
			if key == "buffs" then
				restoreBundles()
				restore(_G.CoAModernUIWorldSpeed)
				if _G.CoAModernUIWorldSpeed then releaseAura(_G.CoAModernUIWorldSpeed) end
				if _G.CoAModernUIWorldMarkerValue then _G.CoAModernUIWorldMarkerValue:SetAlpha(1) end
				if _G.BuffFrame_UpdateAllBuffAnchors then _G.BuffFrame_UpdateAllBuffAnchors() end
			elseif _G.DebuffButton_UpdateAnchors then
				for i = 1, _G.DEBUFF_MAX_DISPLAY or 16 do
					local button = _G["DebuffButton" .. i]
					if button and button:IsShown() then _G.DebuffButton_UpdateAnchors("DebuffButton", i) end
				end
			end
		end
		local anchor = key == "buffs" and (_G.ConsolidatedBuffs or root) or _G.DebuffButton1
		Regions.Preview(holder, e, anchor, w, h, "TOPRIGHT")
		return root and "game" or "waiting"
	end
	if not InCombatLockdown() then holder, appliedAuras[key] = placeBox(key, e, w, h) end
	local hidden = e[5] == 1
	local offset = key == "buffs" and placeBundles(holder, appliedAuras[key], hidden, direction, gap, perRow) or 0
	if key == "buffs" and _G.CoAModernUIWorldMarkerValue then
		if hidden then _G.CoAModernUIWorldMarkerValue:Hide() end
	end
	local list, inGrid = auraFrames(key, true), {}
	for i, button in ipairs(list) do
		inGrid[button] = true
		placeAura(button, holder, i + offset, appliedAuras[key], hidden, direction, gap, perRow)
	end
	-- A helpful aura can be transferred into the client's tooltip container.
	for _, button in ipairs(all) do
		if not inGrid[button] then
			local movedToTooltip = button:GetParent() ~= root and (button.consolidated or button.vanity)
			restore(button, movedToTooltip)
			releaseAura(button)
		end
	end
	if key == "buffs" and _G.CoAModernUIWorldSpeed and _G.CoAModernUIWorldSpeed:IsShown() then
		Regions.PlaceReward(_G.CoAModernUIWorldSpeed)
	end
	return true
end

function Regions.BuffsHidden()
	return appliedAuras.buffs and F.lastEntries.buffs[5] == 1
end

function Regions.PlaceReward(button)
	if not appliedAuras.buffs then return false end
	local _, _, direction, gap, perRow = auraGrid("buffs")
	local slots = #auraFrames("buffs", true)
	for _, bundle in ipairs(bundles) do
		local native = _G[bundle.name]
		if native and native:IsShown() then slots = slots + 1 end
	end
	placeAura(button, Frames.Holder("buffs"), slots + 1, appliedAuras.buffs,
		Regions.BuffsHidden(), direction, gap, perRow)
	return true
end

local function regionFrame(key, spec)
	return key == "targetbuffs" and _G.TargetFrameBuff1 or _G[spec.frame or ""]
end

function Regions.BaseSize(key, spec)
	if spec.kind == "auras" then
		local w, h = auraGrid(key)
		return w, h
	end
	if key == "tracker" then
		local tracker = _G.WatchFrame
		return tracker and tracker:GetWidth() or spec.w, Frames.trackerHeight or spec.h
	end
	local frame = regionFrame(key, spec)
	if frame and key ~= "targetbuffs" then return frame:GetWidth(), frame:GetHeight() end
	return spec.w, spec.h
end

local targetDisplays, targetScale = {}, nil

local function makeTargetDisplays(target)
	for i = 1, _G.MAX_TARGET_BUFFS or 32 do
		local display = CreateFrame("Button", "CoAModernUITargetBuff" .. i, target, "TargetBuffFrameTemplate")
		display:Hide()
		display:SetID(i)
		targetDisplays[i] = display
	end
end

local function updateTargetIcon(display, source, index)
	local native, name = source:GetName(), display:GetName()
	local icon, nativeIcon = _G[name .. "Icon"], _G[native .. "Icon"]
	if icon and nativeIcon then icon:SetTexture(nativeIcon:GetTexture()) end
	local count, nativeCount = _G[name .. "Count"], _G[native .. "Count"]
	if count and nativeCount then
		count:SetText(nativeCount:GetText())
		if nativeCount:IsShown() then count:Show() else count:Hide() end
	end
	local stealable, nativeStealable = _G[name .. "Stealable"], _G[native .. "Stealable"]
	if stealable and nativeStealable then
		if nativeStealable:IsShown() then stealable:Show() else stealable:Hide() end
	end
	local cooldown = _G[name .. "Cooldown"]
	if cooldown and _G.UnitBuff and _G.CooldownFrame_SetTimer then
		local _, _, _, _, _, duration, expires = _G.UnitBuff(display.unit, index)
		if duration and duration > 0 and expires then
			cooldown:Show()
			_G.CooldownFrame_SetTimer(cooldown, expires - duration, duration, 1)
		else
			cooldown:Hide()
		end
	end
end

local function placeTargetBuffs(e, spec, first)
	local holder, target = Frames.Holder("targetbuffs"), _G.TargetFrame
	if not target or not customised("targetbuffs", e) then
		if targetScale then
			for i, display in ipairs(targetDisplays) do
				local source = _G["TargetFrameBuff" .. i]
				if source and Regions.CanChange(source) then releaseAura(source) end
				display:Hide()
			end
			targetScale = nil
		end
		Regions.Preview(holder, e, first, spec.w, spec.h)
		return first and "game" or "waiting"
	end
	local combat = InCombatLockdown()
	if not targetDisplays[1] then
		if combat then F.applyPending = true return end
		makeTargetDisplays(target)
	end
	if not combat then holder, targetScale = placeBox("targetbuffs", e, spec.w, spec.h) end
	if not targetScale then return end
	local nativeScale = ratio(target)
	local left = first and first:GetLeft()
	local top = first and first:GetTop()
	for i, display in ipairs(targetDisplays) do
		local source = _G["TargetFrameBuff" .. i]
		local x, y
		if source and auraShown(source) and left and top then x, y = source:GetLeft(), source:GetTop() end
		if source and Regions.CanChange(source) then suppressAura(source) end
		if x and y and e[5] ~= 1 then
			local s = targetScale / nativeScale
			display.unit = source.unit or target.unit
			display:SetScale(s)
			display:SetSize(source:GetWidth(), source:GetHeight())
			display:ClearAllPoints()
			display:SetPoint("TOPLEFT", holder, "TOPLEFT", x - left, y - top)
			updateTargetIcon(display, source, i)
			display:Show()
		else
			display:Hide()
		end
	end
	return true
end

-- The frame manager anchors durability, boss and arena warnings to
-- MinimapCluster. Keep that root stationary and bind its visible contents
-- to a surface owned by this mover.
local mapSurface, mapMouse
local function replaceAnchor(object, from, to)
	for i = 1, object:GetNumPoints() do
		local point, relative, relativePoint, x, y = object:GetPoint(i)
		if relative == from then object:SetPoint(point, to, relativePoint, x, y) end
	end
end

local function transferMinimap(frame, from, to, reparent)
	for _, region in ipairs({ frame:GetRegions() }) do
		replaceAnchor(region, from, to)
		if reparent then region:SetParent(to) end
	end
	for _, child in ipairs({ frame:GetChildren() }) do
		if child ~= mapSurface then
			replaceAnchor(child, from, to)
			if reparent then child:SetParent(to) end
			transferMinimap(child, from, to, false)
		end
	end
end

local function placeMinimap(frame, e, w, h)
	if InCombatLockdown() then F.applyPending = true return end
	if not customised("minimap", e) then
		if mapMouse ~= nil then
			transferMinimap(mapSurface, mapSurface, frame, true)
			mapSurface:Hide()
			frame:EnableMouse(mapMouse)
			mapMouse = nil
		end
		local scale = ratio(frame)
		Regions.Preview(Frames.Holder("minimap"), e, frame, w * scale, h * scale)
		return "game"
	end
	if not mapSurface then
		mapSurface = CreateFrame("Frame", "CoAModernUIMinimapSurface", frame)
		mapSurface:Hide()
	end
	if mapMouse == nil then
		mapMouse = frame:IsMouseEnabled()
		frame:EnableMouse(false)
	end
	transferMinimap(frame, frame, mapSurface, true)
	transferMinimap(mapSurface, frame, mapSurface, false)
	local holder, scale = placeBox("minimap", e, w, h)
	mapSurface:SetScale(scale / ratio(frame))
	mapSurface:SetSize(w, h)
	mapSurface:ClearAllPoints()
	mapSurface:SetPoint("TOPLEFT", holder, "TOPLEFT", 0, 0)
	if e[5] == 1 then mapSurface:Hide() else mapSurface:Show() end
	return true
end

function Regions.PlaceRegion(key, e, spec)
	local frame = regionFrame(key, spec)
	local w, h = Regions.BaseSize(key, spec)
	if key == "targetbuffs" then return placeTargetBuffs(e, spec, frame) end
	if key == "minimap" and frame then return placeMinimap(frame, e, w, h) end
	local combat, custom = InCombatLockdown(), frame and customised(key, e)
	local scale
	local holder = Frames.holders[key]
	if combat then
		local state = frame and moves[frame]
		if custom and holder and state and Regions.CanChange(frame) then
			scale = state.layoutScale
		else
			if custom or state then F.applyPending = true end
			return
		end
	end
	if not custom then
		restore(frame)
		if frame then releaseAura(frame) end
		if key == "targetcast" or key == "focuscast" then
			-- Normalize a native point observed during the last cast update.
			if frame and F.Units then F.Units.Below(frame:GetParent(), frame) end
		end
		local scale = frame and ratio(frame) or 1
		Regions.Preview(Frames.Holder(key), e, frame, w * scale, h * scale)
		return frame and "game" or "waiting"
	end
	if not combat then holder, scale = placeBox(key, e, w, h) end
	local state = changedFrame(frame, holder)
	setScale(frame, state, scale)
	if e[5] == 1 then suppressAura(frame) else releaseAura(frame) end
	frame:ClearAllPoints()
	frame:SetPoint("TOPLEFT", holder, "TOPLEFT", 0, 0)
	return true
end

-- The stock updates ring this worker. Protected reflows replay after combat.
local update = CreateFrame("Frame")
update:Hide()
local show = update.Show
local function ring()
	show(update)
end
update:SetScript("OnUpdate", function(self)
	self:Hide()
	local entries = F.lastEntries
	if not (F.active and entries) then return end
	for _, key in ipairs({ "buffs", "debuffs", "targetbuffs", "targetcast", "focuscast" }) do
		local spec = Frames.SPECS[key]
		local mover = F.Edit and F.Edit.movers[key]
		if not (mover and mover.moving) then
			if spec.kind == "auras" then Regions.PlaceAuras(key, entries[key])
			else Regions.PlaceRegion(key, entries[key], spec) end
		end
	end
end)

Regions.GLOBALS = { "BuffFrame_Update", "BuffFrame_UpdateAllBuffAnchors", "DebuffButton_UpdateAnchors",
	"ConsolidatedBuffs", "ConsolidatedBuffsCount", "ConsolidatedBuffsContainer", "ConsolidatedBuffsTooltip",
	"ConsolidatedBuffs_OnEnter",
	"VanityBuffs", "TemporaryEnchantFrame", "TempEnchant1", "TempEnchant2", "TempEnchant3" }

function Regions.InstallHooks()
	for _, name in ipairs({ "BuffFrame_Update", "BuffFrame_UpdateAllBuffAnchors", "DebuffButton_UpdateAnchors",
		"TargetFrame_UpdateAuras", "Target_Spellbar_AdjustPosition" }) do
		if type(_G[name]) == "function" then hooksecurefunc(name, ring) end
	end
end
