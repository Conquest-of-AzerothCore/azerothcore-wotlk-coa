-- CoA Modern UI (build 2b): cooldown numbers on CoA Modern UI's action buttons. This client draws none (Cooldown.lua only calls SetCooldown / Clear),
-- so each button's cooldown frame gets one text of ours (JetBrains Mono, CoAModernUIFontCooldown) and the game's two cooldown functions are
-- hooked to learn the start and the length. Look only: the text is a region of ours; nothing protected is touched, in combat or out.
-- Texts are made in the apply worker (out of combat); a cooldown frame without one is skipped, never made in a fight.
local F = CoAModernUI
local Style = F.Style
local Cooldowns = {}
F.Cooldowns = Cooldowns
local _G, pairs, ipairs, type, floor, format = _G, pairs, ipairs, type, math.floor, string.format
local InCombatLockdown, hooksecurefunc, GetTime = InCombatLockdown, hooksecurefunc, GetTime
-- Build 2b: the game's cooldown answers, captured HERE, at load (this file runs as part of the game's interface, before any add-on):
local GetActionCooldown, GetActionCharges = _G.GetActionCooldown, _G.GetActionCharges
local GetShapeshiftFormCooldown, GetPetActionCooldown = _G.GetShapeshiftFormCooldown, _G.GetPetActionCooldown

Cooldowns.MIN = 2.0          -- from 2 s up (2b: >=, an exact 2.0 shows); the global cooldown (1.5 s) and shorter ones show no number
Cooldowns.SETS = { { "ActionButton", 12 }, { "BonusActionButton", 12 }, { "MultiBarBottomLeftButton", 12 }, { "MultiBarRightButton", 12 },
	{ "ShapeshiftButton", 10 }, { "PossessButton", 2 }, { "PetActionButton", 10 } }

local state = setmetatable({}, { __mode = "k" })   -- cooldown frame -> { fs, start, dur }
local running = {}                                  -- cooldown frame -> true while a number shows
-- texts are made after the fight); replayed when the text is made, if the game cannot be asked directly (Cooldowns.Current).
local seen = setmetatable({}, { __mode = "k" })    -- cooldown frame -> { start, duration, enable } or false (cleared)
Cooldowns.state, Cooldowns.running, Cooldowns.seen = state, running, seen

-- « 1h » / « 12m » / « 45 » / « 4.2 »: what the number says.
function Cooldowns.Format(left)
	if left >= 3600 then return format("%dh", floor(left / 3600 + 0.5)) end
	if left >= 60 then return format("%dm", floor(left / 60 + 0.5)) end
	if left >= 10 then return format("%d", floor(left + 0.5)) end
	return format("%.1f", left)
end

local function note(cd, start, duration, enable)
	local st = state[cd]
	if not st then if cd then seen[cd] = { start, duration, enable } end return end
	if enable == nil or type(enable) == "boolean" then enable = enable and 1 or 0 end
	if enable ~= 0 and type(start) == "number" and type(duration) == "number" and start > 0 and duration >= Cooldowns.MIN
		and start + duration > GetTime() then   -- (2b: a replayed timer may have ended already)
		st.start, st.dur = start, duration
		running[cd] = true
		st.fs:SetText(Cooldowns.Format(start + duration - GetTime()))
	else
		st.start, st.dur = nil, nil
		running[cd] = nil
		st.fs:SetText("")
	end
end
Cooldowns.Note = note

local function clear(cd)
	local st = state[cd]
	if st then st.start, st.dur = nil, nil running[cd] = nil st.fs:SetText("")
	elseif cd then seen[cd] = false end
end

-- The cooldown running on a button now, asked the way the game's own updaters ask (ActionButton.lua:390-407 with the spell charges,
-- BonusActionBarFrame.lua:202, PetActionBarFrame.lua:176). Read only: no protected call. false when the game cannot be asked (the
-- possess buttons: the game hides their cooldown; a button with no action).
function Cooldowns.Current(set, i, b)
	if set == "ShapeshiftButton" then
		if type(GetShapeshiftFormCooldown) == "function" then return true, GetShapeshiftFormCooldown(i) end
	elseif set == "PetActionButton" then
		if type(GetPetActionCooldown) == "function" then return true, GetPetActionCooldown(i) end
	elseif set ~= "PossessButton" then
		local action = b and b.action
		if action and type(GetActionCooldown) == "function" then
			local start, duration, enable = GetActionCooldown(action)
			if type(GetActionCharges) == "function" then
				local charges, maxCharges, cStart, cDuration = GetActionCharges(action)
				if charges and maxCharges and maxCharges > 0 and charges < maxCharges then
					start, duration = cStart, cDuration
					enable = (cStart or 0) > 0 and 1 or 0
				end
			end
			return true, start, duration, enable
		end
	end
	return false
end

-- The numbers tick from one frame of ours.
local ticker = CreateFrame("Frame")
ticker:Hide()
local acc = 0
ticker:SetScript("OnUpdate", function(_, elapsed)
	acc = acc + elapsed
	if acc < 0.1 then return end
	acc = 0
	local now = GetTime()
	for cd in pairs(running) do
		local st = state[cd]
		local left = st and st.start and (st.start + st.dur - now)
		if left and left > 0 then st.fs:SetText(Cooldowns.Format(left)) else clear(cd) end
	end
end)
Cooldowns.ticker = ticker

function Cooldowns.All()
	if InCombatLockdown() then F.applyPending = true return end
	for _, set in ipairs(Cooldowns.SETS) do
		for i = 1, set[2] do
			local b = _G[set[1] .. i]
			local cd = _G[set[1] .. i .. "Cooldown"]
			if b and cd and not state[cd] then
				local fs = cd:CreateFontString(nil, "OVERLAY")
				fs:SetFontObject(Style.fonts.CoAModernUIFontCooldown)
				fs:SetPoint("CENTER", b, "CENTER", 0, 0)
				fs:SetText("")
				state[cd] = { fs = fs }
				if cd.SetHideCountdownNumbers then cd:SetHideCountdownNumbers(true) end   -- the client's own numbers, where it has any
				-- Build 2b: seeded from the cooldown already running (a 5-minute one still at 299 s after an in-combat reload shows
				-- « 5m », not nothing): the game's answer now, else the last timer the hooks saw before this text existed.
				local ok, s, d, en = Cooldowns.Current(set[1], i, b)
				if not ok and seen[cd] then ok, s, d, en = true, seen[cd][1], seen[cd][2], seen[cd][3] end
				seen[cd] = nil
				if ok then note(cd, s, d, en) end
			end
		end
	end
	ticker:Show()
end

function Cooldowns.InstallHooks()
	if Cooldowns.hooked then return end
	Cooldowns.hooked = true
	for _, fn in ipairs({ "CooldownFrame_SetTimer", "CooldownFrame_Set" }) do
		if type(_G[fn]) == "function" then
			hooksecurefunc(fn, function(cd, start, duration, enable) if F.active then note(cd, start, duration, enable) end end)
		end
	end
	if type(_G.CooldownFrame_Clear) == "function" then
		hooksecurefunc("CooldownFrame_Clear", function(cd) if F.active then clear(cd) end end)
	end
end
