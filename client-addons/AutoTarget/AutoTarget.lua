-- AutoTarget.lua - secure buttons, override bindings, events, public API.
--
-- How it works (keyboard + mouse):
--   For every key bound to an action button (Blizzard bars, ElvUI bars, or a
--   key bound straight to one of those buttons) an override binding points
--   the key at our own hidden secure button AutoTargetKey<n>. Its secure
--   pre-click finds the real button and its current action slot, and runs
--     /click AutoTargetPick          (only if that slot holds a harmful action)
--     /click <real button>
--   so the real bar keeps cooldowns, range colours, paging and its own
--   key-down / key-up setting. Nothing of ElvUI or Blizzard is written to:
--   their buttons are only clicked.
-- 1.1.1: exactly one click per key press, on the edge the real button is
--   registered for (attributes kd / kd-bonus / kd-veh, refreshed out of combat).
-- 1.1 (aim pick): out of combat, every enemy nameplate frame the client shows
--   is remembered as a frame reference on our header (a pool, filled from
--   NAME_PLATE_UNIT_ADDED and a light sweep of the nameplateN tokens), plus a
--   reference to WorldFrame. The secure chooser (Rule.lua CHOOSE_SNIPPET)
--   reads those plates' positions and "unit" attributes at press time, in
--   combat too. The secure chooser only reads plates and never writes to them
--   (optional non-target alpha dimming in Preview.lua runs insecurely on visuals only).
-- 1.2.0 ("the enemy I am looking at wins", option "Switch to the enemy I look
--   at"): out of combat the current target's nameplate is found (UnitIsUnit
--   over the nameplateN tokens) and handed to the secure chooser as frame
--   reference "tp" + "tstate" + "tgen" (AT.SyncTarget); a target the game
--   refused right after a pick (out of range, line of sight, facing, invalid
--   target) is marked "nokeep" (out of combat at once; a refusal seen in combat
--   is applied when combat ends if the same unit is still targeted).
-- 1.3.0: header attributes "pf" / "pfw" (option "Prefer enemies that are
--   fighting me" and its weight, read by the secure chooser); the insecure copy
--   of the chooser (Mirror.lua) is set up here (AT.InitMirror) and told after
--   every press what the secure chooser now remembers (AT.OnPickClick); the
--   preview itself is Preview.lua.
-- 1.4.0: option "Heals go to the ally I look at" (header "hp", self-cast
--   fallback "sf"): helpful-only actions (slot kinds 3 / 4) are cast through
--   our own secure buttons on the ally the secure ally chooser picks, without
--   changing the target (AutoTargetHelpKey for keys, AutoTargetHelpPad<n> for
--   pointer-aimed slots). Per-ability rules (per character, AutoTargetCharDB)
--   change the slot kinds. Hold-to-lock key (Bindings.xml + an override click
--   binding to the secure button AutoTargetLock) sets header attribute "lock".
-- 1.4.1: "Prefer enemies that are fighting me" is OFF by default and is never put
--   in force where the client does not resolve "nameplateNtarget" (a first real
--   test found each plate's "target" to be the plate itself: the signal is never
--   true). AT.ProbeFightSignal decides that from the live plates; /autotarget
--   probe prints every signal for a tester.
-- 1.4.2: the probe calls a plate that "targets itself" inconclusive (a player may target himself):
--   "broken" needs a monster attacking me that targets itself, or two monsters doing it; else it looks
--   again later. The chooser changes of 1.4.2 are in Rule.lua (CHOOSE_SNIPPET).
-- All binding / attribute work happens out of combat; changes asked for in
-- combat are applied when combat ends.

local AT = AutoTarget
AT.DEFAULT_ON = false
AT.callbacks = {}

local header, pick, pickPad, screen
local keyButtons = {}        -- n -> button (reused, never destroyed)
local pending = {}           -- what to redo after combat: { bindings=true, slots={...}, all=true }
local applied = { enabled = nil, startAttack = nil, clickMode = nil, aim = nil, switch = nil, fight = nil,
                  heal = nil, selfCast = nil, lockMode = nil }   -- 1.4.0: heal, selfCast, lockMode

local function Print(msg) DEFAULT_CHAT_FRAME:AddMessage("|cff66ccffAutoTarget|r: " .. tostring(msg)) end
AT.CLICK_MODES = { auto = true, down = true, up = true, split = true, single = true }
AT.Print = Print

---------------------------------------------------------------------------
-- Saved settings
---------------------------------------------------------------------------
local function DB()
  AutoTargetDB = AutoTargetDB or {}
  local db = AutoTargetDB
  if db.enabled == nil then db.enabled = AT.DEFAULT_ON and true or false end
  if db.startAttack == nil then db.startAttack = false end
  -- 1.1.1: "auto" (one click, on the real button's own edge) replaces the
  -- 1.1.0 default "split" (which could fire a button twice); a saved
  -- "single" / "down" / "up" stays.
  if db.clickVer ~= 2 then
    db.clickVer = 2
    if db.clickMode == nil or db.clickMode == "split" then db.clickMode = "auto" end
  end
  if not AT.CLICK_MODES[db.clickMode] then db.clickMode = "auto" end
  if db.aim == nil then db.aim = true end                    -- 1.1: aim pick on by default
  if db.aimNearest == nil then db.aimNearest = true end      -- nearest if nobody is in my aim
  if db.switch == nil then db.switch = true end              -- 1.2.0: switch to the enemy I look at
  -- 1.3.0: prefer enemies that are fighting me. 1.4.1: OFF by default, and switched off once
  -- for every saved setting (it never worked on the client it was made for, see ProbeFightSignal).
  if db.fightVer ~= 141 then db.fightVer = 141; db.fight = false end
  if db.fight == nil then db.fight = false end
  local fw = tonumber(db.fightWeight)
  if not fw or fw < AT.FIGHT_WEIGHT_MIN or fw > AT.FIGHT_WEIGHT_MAX then db.fightWeight = AT.FIGHT_WEIGHT_DEFAULT end
  if db.preview == nil then db.preview = true end            -- 1.3.0: show the enemy that will be targeted
  if db.previewCombat == nil then db.previewCombat = false end   -- 1.3.0: preview in combat only
  if type(db.previewThin) ~= "boolean" then db.previewThin = false end
  if type(db.previewClassic) ~= "boolean" then db.previewClassic = false end   -- 1.5.0: glow marker by default
  if type(db.previewDim) ~= "boolean" then db.previewDim = true end            -- 1.5.2: dim non-targeted enemy nameplates
  local ps = tonumber(db.previewSize)
  if not ps or ps < AT.PREVIEW_SIZE_MIN or ps > AT.PREVIEW_SIZE_MAX then db.previewSize = 1.0 end
  local pa = tonumber(db.previewAlpha)
  if not pa or pa < AT.PREVIEW_ALPHA_MIN or pa > 1 then db.previewAlpha = AT.PREVIEW_ALPHA_DEFAULT end
  local sz = tonumber(db.aimSize)
  if not sz or sz < AT.AIM_SIZE_MIN or sz > AT.AIM_SIZE_MAX then db.aimSize = AT.AIM_SIZE_DEFAULT end
  -- 1.4.0
  if db.heal == nil then db.heal = AT.DEFAULT_ON and true or false end   -- heals go to the ally I look at
  if db.selfCast == nil then db.selfCast = true end            -- nobody in my aim: heal myself
  if db.previewAlly == nil then db.previewAlly = true end      -- show the ally that will be healed
  if db.lockMode ~= "hold" and db.lockMode ~= "toggle" then db.lockMode = "hold" end
  return db
end
AT.DB = DB

-- 1.4.0: per-character settings (the per-ability rules).
local function CharDB()
  AutoTargetCharDB = AutoTargetCharDB or {}
  local c = AutoTargetCharDB
  if type(c.rules) ~= "table" then c.rules = {} end
  for k, v in pairs(c.rules) do
    if type(k) ~= "string" or (v ~= "never" and v ~= "always") then c.rules[k] = nil end
  end
  return c
end
AT.CharDB = CharDB

-- What is in force right now (a change asked in combat waits).
function AT.IsEnabled() return applied.enabled == true end
function AT.StartsAttack() return applied.startAttack == true end
function AT.AimActive() return applied.aim == true end
function AT.SwitchActive() return applied.switch == true end
-- 1.4.0: the target's plate is handed to the secure side when the enemy
-- switch rule OR the ally chooser needs it (heal off = 1.3.0: switch only).
local function SyncWanted() return applied.switch == true or applied.heal == true end
function AT.FightActive() return applied.fight == true end   -- 1.3.0

-- 1.4.1: does this client resolve "nameplateNtarget" (a plate's own target)? The secure
-- "fighting my side" test reads nothing else. Decided once per session from the live
-- plates: "broken" when a plate's "target" token is the plate itself (rig arig1:
-- UnitName("nameplate3target") = the plate's own name for every plate), "works" when one
-- is another unit, "unknown" while no plate has a target. Insecure, cheap, any time.
-- 1.4.2: a plate whose "target" is the plate itself proves nothing alone: a player can
-- target himself (the first friendly player plate often does), and one such plate used to switch the option
-- off for the whole session. "broken" now needs what a working client never shows: a monster that is
-- attacking me (my threat situation on it is 2 or 3: it targets me) whose "target" token names itself, or
-- two different monsters whose "target" tokens name themselves in the same look. Anything less stays
-- "unknown" and the next call looks again.
AT.fightSignal = "unknown"
function AT.ProbeFightSignal()
  if AT.fightSignal ~= "unknown" or type(UnitIsUnit) ~= "function" or not AT.PLATE_TOKENS then return AT.fightSignal end
  local firstMob = nil   -- the first monster seen "targeting itself"
  for i = 1, 40 do
    local u, ut = AT.PLATE_TOKENS[i], AT.PLATE_TARGET_TOKENS[i]
    if UnitExists(u) and UnitExists(ut) then
      if not UnitIsUnit(ut, u) then
        AT.fightSignal = "works"
        break
      end
      if not (type(UnitIsPlayer) == "function" and UnitIsPlayer(u)) then   -- a player targeting himself: no evidence
        local threat = type(UnitThreatSituation) == "function" and UnitThreatSituation("player", u) or nil
        if threat and threat >= 2 then
          AT.fightSignal = "broken"   -- it attacks me, so its target is me: the token is wrong
          break
        end
        local g = (type(UnitGUID) == "function" and UnitGUID(u)) or u
        if firstMob == nil then
          firstMob = g
        elseif firstMob ~= g then
          AT.fightSignal = "broken"   -- two different monsters "target themselves": the token names the plate
          break
        end
      end
    end
  end
  if AT.fightSignal == "broken" and applied.fight then   -- take it out of force now (or after combat)
    if InCombatLockdown() then pending.all = true else AT.Apply() end
  end
  return AT.fightSignal
end
function AT.HealActive() return applied.enabled == true and applied.heal == true end   -- 1.4.0

-- The client has nameplate unit tokens (nameplateN) and a way to get a
-- token's plate frame. Stock 3.3.5a has neither: then 1.1 = 1.0.
-- UnitExists("nameplate1") cannot tell (no plates in view = false), so the
-- client function is the test.
function AT.PlatesSupported()
  return type(rawget(_G, "GetNamePlateForUnit")) == "function"
end

local function PlateForUnit(unit)
  local c = rawget(_G, "C_NamePlate")
  local f
  if type(c) == "table" and type(c.GetNamePlateForUnit) == "function" then
    local ok, r = pcall(c.GetNamePlateForUnit, unit); if ok then f = r end
  end
  if not f then
    local ok, r = pcall(GetNamePlateForUnit, unit); if ok then f = r end
  end
  if type(f) == "table" and type(f.GetObjectType) == "function" then return f end
  return nil
end
AT.PlateForUnit = PlateForUnit   -- 1.3.0 (Mirror.lua, Preview.lua)

function AT.RegisterCallback(fn)
  if type(fn) == "function" then AT.callbacks[#AT.callbacks + 1] = fn end
end
local function FireCallbacks()
  for _, fn in ipairs(AT.callbacks) do pcall(fn) end
end

---------------------------------------------------------------------------
-- Secure frames (created once, out of combat)
---------------------------------------------------------------------------
local function Setup()
  if header then return true end
  if InCombatLockdown() then return false end
  header = CreateFrame("Frame", "AutoTargetHeader", UIParent, "SecureHandlerBaseTemplate")
  header:SetAttribute("enabled", 0)
  header:SetAttribute("at-choose", AT.CHOOSE_SNIPPET)
  header:SetAttribute("at-choose11", AT.CHOOSE11_SNIPPET)   -- 1.2.0: the 1.1 rule (switch off)
  header:SetAttribute("tgen", 0)
  header:SetAttribute("nokeep", 0)
  header:SetAttribute("at-choose-help", AT.HELP_CHOOSE_SNIPPET)   -- 1.4.0
  header:SetAttribute("hp", 0)
  header:SetAttribute("sf", 1)
  header:SetAttribute("lock", 0)
  header:SetAttribute("lockmode", "hold")
  -- Our own protected full-screen frame: its rect is the screen the aim
  -- point and the "off screen" test use (WorldFrame can be stretched by the
  -- client's smooth nameplate stacking, so it is not the screen).
  screen = CreateFrame("Frame", "AutoTargetScreen", UIParent, "SecureFrameTemplate")
  screen:SetAllPoints(UIParent)
  SecureHandlerSetFrameRef(header, "screen", screen)
  if WorldFrame then SecureHandlerSetFrameRef(header, "world", WorldFrame) end
  local function MakePick(name, aimAt)
    local b = CreateFrame("Button", name, UIParent, "SecureActionButtonTemplate")
    b:RegisterForClicks("AnyUp", "AnyDown")   -- /click sends a plain (up) click
    b:SetAttribute("type", "macro")
    b:SetAttribute("macrotext", "")
    b:SetAttribute("aim-at", aimAt)
    SecureHandlerWrapScript(b, "OnClick", header, AT.PICK_SNIPPET)
    b:HookScript("OnClick", AT.OnPickClick)   -- 1.2.0: insecure after-hook, only notes the time
    return b
  end
  pick = MakePick(AT.PICK_BUTTON, "centre")
  pickPad = MakePick(AT.PICK_PAD_BUTTON, "pointer")
  -- 1.4.0: rule "always the one I look at" (the chooser's 4th argument)
  MakePick(AT.PICK_ALWAYS_BUTTON, "centre"):SetAttribute("at-always", 1)
  MakePick(AT.PICK_PAD_ALWAYS_BUTTON, "pointer"):SetAttribute("at-always", 1)
  -- 1.4.0: the keys' helpful actions are used through this button ("action"
  -- type, slot written by HELP_PICK_SNIPPET from the header at press time).
  local hk = AT.MakeHelpButton(AT.HELP_KEY_BUTTON, "centre")
  hk:SetAttribute("at-from", "key")
  hk:SetAttribute("action", 0)     -- before "type": the client's hold-to-cast check reads slot 0 = nothing
  hk:SetAttribute("type", "action")
  -- 1.4.0: hold-to-lock (both edges) and tap-to-toggle buttons
  local lk = CreateFrame("Button", AT.LOCK_BUTTON, UIParent, "SecureActionButtonTemplate")
  lk:RegisterForClicks("AnyDown", "AnyUp")
  SecureHandlerWrapScript(lk, "OnClick", header, AT.LOCK_SNIPPET)
  local lt = CreateFrame("Button", AT.LOCK_TAP_BUTTON, UIParent, "SecureActionButtonTemplate")
  lt:RegisterForClicks("AnyDown")
  SecureHandlerWrapScript(lt, "OnClick", header, AT.LOCK_TAP_SNIPPET)
  AT.header = header
  return true
end

-- 1.4.0: a secure button that casts a helpful action on the ally the ally
-- chooser picks (HELP_PICK_SNIPPET sets its "unit" at press time). Self-cast /
-- focus-cast modifiers work as on a bar button (checkselfcast, checkfocuscast).
function AT.MakeHelpButton(name, aimAt)
  local b = CreateFrame("Button", name, UIParent, "SecureActionButtonTemplate")
  b:RegisterForClicks("AnyUp", "AnyDown")   -- /click sends a plain click
  b:SetAttribute("checkselfcast", true)
  b:SetAttribute("checkfocuscast", true)
  b:SetAttribute("aim-at", aimAt)
  SecureHandlerWrapScript(b, "OnClick", header, AT.HELP_PICK_SNIPPET)
  return b
end

-- 1.4.0: the button a pointer-aimed slot of another add-on clicks for a
-- helpful spell (one per spell, mode and rule; made out of combat only;
-- nil = cannot be made now, the slot then stays as it was).
local helpPad, nHelpPad = {}, 0
AT.helpPad = helpPad
function AT.HelpPadButton(spell, mode, always)
  if type(spell) ~= "string" or spell == "" or not header then return nil end
  local key = spell .. "|" .. mode .. "|" .. (always and "1" or "0")
  if helpPad[key] then return helpPad[key] end
  if InCombatLockdown() or nHelpPad >= AT.MAX_HELP_PAD then return nil end
  nHelpPad = nHelpPad + 1
  local name = AT.HELP_PAD_PREFIX .. nHelpPad
  local b = AT.MakeHelpButton(name, "pointer")
  b:SetAttribute("at-mode", mode)
  b:SetAttribute("at-always", always and 1 or 0)
  b:SetAttribute("spell", spell)
  b:SetAttribute("type", "spell")
  helpPad[key] = name
  return name
end

local function KeyButton(n)
  local b = keyButtons[n]
  if b then return b end
  b = CreateFrame("Button", "AutoTargetKey" .. n, UIParent, "SecureActionButtonTemplate")
  b:RegisterForClicks("AnyDown", "AnyUp")       -- key down and key up are both passed on
  b:SetAttribute("type", "macro")
  b:SetAttribute("macrotext", "")
  SecureHandlerWrapScript(b, "OnClick", header, AT.KEY_SNIPPET)
  keyButtons[n] = b
  return b
end

---------------------------------------------------------------------------
-- Harmful flags per action slot (header attributes h1..h120)
---------------------------------------------------------------------------
local helpSlots = {}         -- 1.4.0: slots of kind 3 / 13 (the ally preview runs only when there is one)
AT.helpSlots = helpSlots
local function RefreshSlot(slot)
  if slot < 1 or slot > AT.MAX_SLOT then return end
  local k = AT.SlotKind(slot)
  header:SetAttribute("h" .. slot, k)   -- 0 / 1 / 2 (1.1.1: 2 = also helpful); 1.4.0: 3, 4, 11-14
  helpSlots[slot] = (k == 3 or k == 13) or nil
end
function AT.HasHelpActions()
  return next(helpSlots) ~= nil or next(helpPad) ~= nil
end
local function RefreshAllSlots()
  for s = 1, AT.MAX_SLOT do RefreshSlot(s) end
end

---------------------------------------------------------------------------
-- Click edge of each real button (1.1.1, review B1); out of combat only.
-- Hold-to-cast and ElvUI's hover switch can change a button's registration,
-- so this runs again on slot changes, right before combat and once a second.
---------------------------------------------------------------------------
local function SetIfChanged(b, k, v)
  if b:GetAttribute(k) ~= v then b:SetAttribute(k, v) end
end
local function RefreshEdge(t)
  local b = t.keyButton
  if not b then return end
  SetIfChanged(b, "kd", AT.ClickEdge(_G[t.btn]))
  if t.bonus and _G[t.bonus] then SetIfChanged(b, "kd-bonus", AT.ClickEdge(_G[t.bonus])) end
  if t.veh and _G[t.veh] then SetIfChanged(b, "kd-veh", AT.ClickEdge(_G[t.veh])) end
end
function AT.RefreshEdges()
  if not header or InCombatLockdown() then return end
  for _, t in ipairs(AT.targets) do RefreshEdge(t) end
end

---------------------------------------------------------------------------
-- Bindings
---------------------------------------------------------------------------
AT.targets = {}
local function ApplyBindings()
  ClearOverrideBindings(header)
  wipe(AT.targets)
  if not applied.enabled then return end
  local list = AT.BuildTargets()
  for n, t in ipairs(list) do
    local real = _G[t.btn]
    if real then
      local b = KeyButton(n)
      b:SetAttribute("at-kind", t.kind)
      b:SetAttribute("at-id", t.id)
      b:SetAttribute("at-page", t.page)
      SecureHandlerSetFrameRef(b, "btn", real)
      if t.bonus and _G[t.bonus] then SecureHandlerSetFrameRef(b, "bonus", _G[t.bonus]) end
      if t.veh and _G[t.veh] then
        SecureHandlerSetFrameRef(b, "veh", _G[t.veh])
        b:SetAttribute("at-hasveh", 1)
      else
        b:SetAttribute("at-hasveh", 0)
      end
      SetOverrideBindingClick(header, true, t.key, b:GetName())
      t.button = b:GetName()
      t.keyButton = b
      RefreshEdge(t)
      AT.targets[#AT.targets + 1] = t
    end
  end
  -- 1.4.0: the hold-to-lock key(s) from the game's Key Bindings screen
  -- (Bindings.xml "AUTOTARGET_LOCK") go to the secure lock button, both edges.
  wipe(AT.lockKeys)
  if type(GetBindingKey) == "function" then
    local keys = { GetBindingKey("AUTOTARGET_LOCK") }
    for i = 1, #keys do
      if type(keys[i]) == "string" and keys[i] ~= "" then
        SetOverrideBindingClick(header, true, keys[i], AT.LOCK_BUTTON)
        AT.lockKeys[#AT.lockKeys + 1] = keys[i]
      end
    end
  end
end
AT.lockKeys = {}

---------------------------------------------------------------------------
-- Apply settings (out of combat; else queued)
---------------------------------------------------------------------------
function AT.Apply()
  if not Setup() or InCombatLockdown() then pending.all = true; return false end
  local db = DB()
  applied.enabled = db.enabled == true
  applied.startAttack = db.startAttack == true
  applied.clickMode = db.clickMode
  applied.aim = db.aim == true and AT.PlatesSupported()
  header:SetAttribute("sa", applied.startAttack and 1 or 0)
  -- /targetenemy after (or instead of) a choice: always with aim off (= 1.0),
  -- else by the option "nearest if nobody is in my aim".
  header:SetAttribute("fb", ((not applied.aim) or db.aimNearest == true) and 1 or 0)
  header:SetAttribute("aim", applied.aim and 1 or 0)
  header:SetAttribute("aimsize", db.aimSize)
  header:SetAttribute("aimyw", AT.AIM_Y_WEIGHT)
  applied.switch = db.switch == true
  header:SetAttribute("sw", applied.switch and 1 or 0)         -- 1.2.0
  header:SetAttribute("stick", AT.STICK_MARGIN)
  applied.fight = db.fight == true and AT.fightSignal ~= "broken"   -- 1.3.0; 1.4.1: not where it cannot work
  header:SetAttribute("pf", applied.fight and 1 or 0)
  header:SetAttribute("pfw", db.fightWeight)
  applied.heal = db.heal == true                               -- 1.4.0
  applied.selfCast = db.selfCast == true
  AT.opts.heal = applied.heal
  AT.rules = CharDB().rules
  header:SetAttribute("hp", applied.heal and 1 or 0)
  header:SetAttribute("sf", applied.selfCast and 1 or 0)
  if applied.lockMode ~= db.lockMode then
    applied.lockMode = db.lockMode
    header:SetAttribute("lockmode", db.lockMode)
    header:SetAttribute("lock", 0)
  end
  header:SetAttribute("clickmode", applied.clickMode)
  -- 1.4.1 (review 13): switching OFF clears the secure side FIRST, so an error in the slot scan
  -- below (tooltips) can never leave the override bindings or enabled = 1 behind.
  if not applied.enabled then
    header:SetAttribute("enabled", 0)
    ClearOverrideBindings(header)
  end
  AT.LockReset()   -- 1.4.1 (review 11): a reapplication also ends a hold whose key-up was lost
  local okScan, err = pcall(RefreshAllSlots)
  if not okScan then
    Print("could not read the action bars (" .. tostring(err) .. "): keys are pressed as before until the next change.")
    header:SetAttribute("enabled", 0)
    ClearOverrideBindings(header)
    applied.enabled = false
    pending = {}
    return false, "failed"
  end
  header:SetAttribute("enabled", applied.enabled and 1 or 0)
  ApplyBindings()
  AT.FlushPlates()
  pending = {}
  AT.SyncTarget(true)   -- 1.2.0
  AT.InitMirror()       -- 1.3.0
  FireCallbacks()
  AT.CheckPlatesShown(false)
  AT.CheckFriendPlatesShown(false)   -- 1.4.0
  return true
end

-- Option changes from the panel / slash command.
function AT.Set(field, value)
  local db = DB()
  db[field] = value
  -- 1.3.0: the preview is insecure only: its options apply at once, in combat too.
  if type(field) == "string" and field:match("^preview") and AT.PreviewRefresh then
    DB()
    AT.PreviewRefresh()
    return true
  end
  local ok, reason = AT.Apply()
  if ok then return true end
  if reason == "failed" then return false, "failed" end
  Print("In combat: the change applies when combat ends.")
  return false, "combat"
end

-- 1.4.0: a per-ability rule ("auto" removes it). Saved at once; the secure side
-- gets it out of combat (in combat: when combat ends).
function AT.SetRule(name, mode)
  local k = AT.RuleKey(name)
  if not k then return false end
  if mode ~= "never" and mode ~= "always" then mode = nil end
  CharDB().rules[k] = mode
  local ok, reason = AT.Apply()
  if ok then return true end
  if reason == "failed" then return false, "failed" end
  Print("In combat: the change applies when combat ends.")
  return false, "combat"
end

---------------------------------------------------------------------------
-- Plate pool (1.1): frame references to the client's plate frames, made out
-- of combat. The client reuses its plate frames (a plate frame stays once it
-- exists; its "unit" attribute changes), so the pool is complete after the
-- first few pulls. A plate frame first made during combat is queued and
-- added when combat ends; meanwhile the chooser can still find it through
-- WorldFrame's protected children if WorldFrame is usable in combat.
---------------------------------------------------------------------------
local plates = {}           -- n -> frame
local plateIndex = {}       -- frame -> n
local queuedPlates = {}     -- frames seen in combat
AT.plates = plates

function AT.AddPlate(f)
  if not f or plateIndex[f] or not header then return false end
  if InCombatLockdown() then queuedPlates[f] = true; return false end
  if #plates >= AT.MAX_PLATES then return false end
  local n = #plates + 1
  plates[n] = f
  plateIndex[f] = n
  SecureHandlerSetFrameRef(header, "p" .. n, f)
  header:SetAttribute("np", n)
  return true
end

function AT.SweepPlates()
  if not header or InCombatLockdown() or not AT.PlatesSupported() then return end
  for i = 1, 40 do
    local u = "nameplate" .. i
    if UnitExists(u) then AT.AddPlate(PlateForUnit(u)) end
  end
end

function AT.FlushPlates()
  if InCombatLockdown() then return end
  for f in pairs(queuedPlates) do AT.AddPlate(f) end
  wipe(queuedPlates)
  AT.SweepPlates()
end

function AT.OnPlateAdded(unit)
  if not AT.PlatesSupported() or type(unit) ~= "string" then return end
  local f = PlateForUnit(unit)
  if not f then return end
  if InCombatLockdown() then queuedPlates[f] = true else AT.AddPlate(f) end
end

---------------------------------------------------------------------------
-- 1.2.0: the current target's nameplate, for the secure chooser (out of combat)
-- The chooser cannot ask "is this plate my target?" (no UnitIsUnit in the
-- restricted environment), so it is told here, out of combat, and remembers
-- its own choices in combat (Rule.lua CHOOSE_SNIPPET).
---------------------------------------------------------------------------
local sync = { state = nil, frame = nil, gen = 0 }
local function TargetPlate()
  if type(UnitIsUnit) ~= "function" then return nil end
  for i = 1, 40 do
    local u = "nameplate" .. i
    if UnitExists(u) and UnitIsUnit(u, "target") then return PlateForUnit(u) end
  end
  return nil
end
AT.TargetPlate = TargetPlate

-- force: write even if nothing changed (after combat the chooser's own memory
-- may differ from what was written last).
function AT.SyncTarget(force)
  if not header or InCombatLockdown() then return false end
  local state, f = "none", nil
  if UnitExists("target") then
    state = "noplate"
    if AT.PlatesSupported() then
      f = TargetPlate()
      if f and f.IsProtected and f:IsProtected() then
        AT.AddPlate(f)
        state = "plate"
      else
        f = nil
      end
    end
  end
  if not force and state == sync.state and f == sync.frame then return false end
  sync.state, sync.frame = state, f
  if f then SecureHandlerSetFrameRef(header, "tp", f) end
  header:SetAttribute("tstate", state)
  sync.gen = sync.gen + 1
  header:SetAttribute("tgen", sync.gen)
  return true
end

-- 1.4.3: the chooser keeps a target it took under the pointer while the pointer has not
-- moved (header "pmo" = 1, Rule.lua). Out of combat the target can be compared with the unit under the pointer:
-- a target that is not that unit (changed by hand: Tab, a click elsewhere, /target) ends the pick, and the next
-- press runs the aim rule. In combat nothing can be written: the chooser then never trusts the pick (Rule.lua).
function AT.ForgetPointerPick()
  if not header or InCombatLockdown() or header:GetAttribute("pmo") ~= 1 then return false end
  if type(UnitIsUnit) == "function" and UnitExists("target") and UnitExists("mouseover") and UnitIsUnit("target", "mouseover") then
    return false
  end
  header:SetAttribute("pmo", 0)
  return true
end

-- 1.3.0: the insecure copy of the chooser (Mirror.lua), once, out of combat.
function AT.InitMirror()
  if AT.MirrorReady() or not header or not screen then return end
  AT.MirrorInit(header, screen, PlateForUnit, function() return sync.frame end,
                function(f) return plateIndex[f] ~= nil end)
end
AT.syncInfo = sync

---------------------------------------------------------------------------
-- 1.2.0: "the game refused that target" -> the next press does not keep it.
-- The secure chooser can read only attributes, and attributes can be written
-- only out of combat: a refusal seen in combat waits for combat to end and is
-- applied then only if the same unit is still the target (by GUID).
---------------------------------------------------------------------------
AT.REFUSE_WINDOW = 1.0      -- seconds after a pick press that a refusal message counts
AT.REFUSE_MESSAGES = { "SPELL_FAILED_OUT_OF_RANGE", "ERR_OUT_OF_RANGE", "ERR_SPELL_OUT_OF_RANGE",
  "SPELL_FAILED_LINE_OF_SIGHT", "SPELL_FAILED_UNIT_NOT_INFRONT", "ERR_BADATTACKFACING", "ERR_BADATTACKPOS",
  "ERR_INVALID_ATTACK_TARGET", "SPELL_FAILED_BAD_TARGETS", "SPELL_FAILED_TARGET_FRIENDLY" }
local refuse = { pressAt = nil, guid = nil, pendingGuid = nil }
AT.refuse = refuse

function AT.OnPickClick(btn)
  refuse.pressAt = GetTime()
  -- 1.3.0: the secure chooser just chose (and maybe remembered a plate): the
  -- insecure copy takes over the same memory at once, and the preview redraws.
  AT.MirrorAdoptMemory()
  if AT.PreviewAfterPress then AT.PreviewAfterPress(btn) end
end

function AT.IsRefusal(msg)
  if type(msg) ~= "string" or msg == "" then return false end
  for _, k in ipairs(AT.REFUSE_MESSAGES) do
    local s = rawget(_G, k)
    if type(s) == "string" and s ~= "" and msg == s then return true end
  end
  return false
end

local function SetNoKeep(v)
  if header and not InCombatLockdown() and header:GetAttribute("nokeep") ~= v then header:SetAttribute("nokeep", v) end
end

function AT.OnUIError(a1, a2)
  if not applied.enabled or not applied.switch then return end
  if not refuse.pressAt or GetTime() - refuse.pressAt > AT.REFUSE_WINDOW then return end
  if not (AT.IsRefusal(a1) or AT.IsRefusal(a2)) then return end
  if not (UnitExists("target") and UnitCanAttack("player", "target") and not UnitIsDead("target")) then return end
  local guid = UnitGUID("target")
  if InCombatLockdown() then
    refuse.pendingGuid = guid
    return
  end
  refuse.guid = guid
  SetNoKeep(1)
end

-- Out of combat: drop the mark when the target is not the refused unit any more.
function AT.CheckRefusal()
  if InCombatLockdown() or not header then return end
  local cur = UnitExists("target") and UnitGUID("target") or nil
  if refuse.pendingGuid then
    -- refused in combat: mark now only if that unit is still the target
    local g = refuse.pendingGuid
    refuse.pendingGuid = nil
    if cur and g == cur then
      refuse.guid = g
      SetNoKeep(1)
      return
    end
  end
  if refuse.guid and (refuse.guid ~= cur or header:GetAttribute("nokeep") ~= 1) then
    -- another target now, or the chooser already left it (it clears "nokeep")
    refuse.guid = nil
    SetNoKeep(0)
  end
end

-- Enemy nameplates off: the aim pick sees nothing. Say so once per session,
-- never change the setting without the player asking.
local platesHinted = false
local function ElvUIEnemyCombatToggle()
  local E = type(rawget(_G, "ElvUI")) == "table" and rawget(_G, "ElvUI")[1]
  local db = type(E) == "table" and type(E.db) == "table" and E.db.nameplates
  return type(db) == "table" and db.showEnemyCombat or nil
end
function AT.PlatesShown()
  return GetCVar and tostring(GetCVar("nameplateShowEnemies")) == "1"
end
function AT.CheckPlatesShown(manual)
  if not AT.PlatesSupported() then return end
  local db = DB()
  if not (db.enabled and db.aim) then return end
  if AT.PlatesShown() then return end
  if platesHinted and not manual then return end
  platesHinted = true
  local msg = "enemy nameplates are off, so \"aim at the enemy in the middle of the screen\" finds nobody "
    .. "(the nearest enemy is used instead). Turn them on: /autotarget aim plates, or the button in "
    .. "Esc > Interface > AddOns > AutoTarget."
  if ElvUIEnemyCombatToggle() == "TOGGLE_ON" then
    msg = msg .. " (Your ElvUI profile shows enemy nameplates in combat only: the aim works in combat.)"
  end
  Print(msg)
end
function AT.TurnOnPlates()
  if InCombatLockdown() then Print("In combat: try again when combat ends."); return false end
  SetCVar("nameplateShowEnemies", "1")
  Print("Enemy nameplates: on.")
  return true
end

---------------------------------------------------------------------------
-- 1.4.0: friendly nameplates (the ally chooser sees allies through them)
---------------------------------------------------------------------------
-- Said once per session (and when asked); the setting is changed only by the
-- button or /autotarget heal plates. Without friendly plates the heal still
-- goes to an ally under the mouse (a party or raid frame too), to your
-- friendly target, or to you.
AT.FRIEND_PLATE_CVARS = { "nameplateShowFriends", "nameplateShowFriendlyPets", "nameplateShowFriendlyGuardians" }
local friendHinted = false
function AT.FriendPlatesHinted() return friendHinted end
function AT.FriendPlatesShown()
  return GetCVar and tostring(GetCVar("nameplateShowFriends")) == "1"
end
function AT.CheckFriendPlatesShown(manual)
  if not AT.PlatesSupported() then return end
  local db = DB()
  if not (db.enabled and db.heal and db.aim) then return end
  if AT.FriendPlatesShown() then return end
  if friendHinted and not manual then return end
  friendHinted = true
  Print("friendly nameplates are off, so \"heals go to the ally I look at\" sees only the ally under the mouse "
    .. "(or a party / raid frame), your friendly target, or you. Turn them on: /autotarget heal plates, or the "
    .. "button in Esc > Interface > AddOns > AutoTarget > Healing and lock.")
end
-- Turns on friendly nameplates, and those of pets and guardians (your own
-- minions) where the client has these settings. Asked by the player only.
function AT.TurnOnFriendPlates()
  if InCombatLockdown() then Print("In combat: try again when combat ends."); return false end
  local done = {}
  for _, k in ipairs(AT.FRIEND_PLATE_CVARS) do
    if GetCVar(k) ~= nil then SetCVar(k, "1"); done[#done + 1] = k end
  end
  Print("Friendly nameplates: on (" .. table.concat(done, ", ") .. ").")
  return true
end

---------------------------------------------------------------------------
-- 1.4.0: the lock
---------------------------------------------------------------------------
BINDING_HEADER_AUTOTARGET = "AutoTarget"
BINDING_NAME_AUTOTARGET_LOCK = "Keep my target (hold, or tap with the toggle option)"
-- Bindings.xml body: runs only when our override click binding is NOT on the
-- key (the add-on is off, or before its first set-up). Out of combat it drops
-- a hold lock on key up; it never locks by itself.
function AT.LockKey(keystate)
  if not header or InCombatLockdown() then return end
  if keystate == "up" and header:GetAttribute("lock") == 1 and DB().lockMode == "hold" then
    header:SetAttribute("lock", 0)
  end
end
-- Out of combat (combat end, loading screen): a hold lock whose key-up was
-- lost (window switched while held) is released.
function AT.LockReset()
  if not header or InCombatLockdown() then return end
  if header:GetAttribute("lock") == 1 and header:GetAttribute("lockmode") ~= "toggle" then
    header:SetAttribute("lock", 0)
  end
end
function AT.IsLocked() return header ~= nil and header:GetAttribute("lock") == 1 end
-- 1.4.1 (review 11): out of combat, a HOLD lock still on after AT.LOCK_STALE_S is taken for a lost
-- key-up (key held while the window was switched, released elsewhere) and released. The client
-- gives add-ons no physical state of an ordinary key, so time is the only sign; holding the lock
-- that long out of combat has no use (nothing to keep a target against). Toggle mode: untouched.
AT.LOCK_STALE_S = 10
local lockSince
function AT.LockStaleCheck(now)
  now = now or GetTime()
  if not header or InCombatLockdown() or header:GetAttribute("lockmode") == "toggle" or not AT.IsLocked() then
    lockSince = nil
    return false
  end
  if not lockSince then lockSince = now; return false end
  if now - lockSince < AT.LOCK_STALE_S then return false end
  lockSince = nil
  AT.LockReset()
  return true
end

---------------------------------------------------------------------------
-- 1.4.0: a spell's tooltip text (insecure, out of combat, cached by name):
-- used only to recognise resurrections and pet-only spells (Rule.lua).
---------------------------------------------------------------------------
local tipCache, tip = {}, nil
function AT.SpellText(name)
  if type(name) ~= "string" then return nil end
  if tipCache[name] ~= nil then return tipCache[name] or nil end
  if type(GetSpellLink) ~= "function" then return nil end
  local link = GetSpellLink(name)
  if type(link) ~= "string" then return nil end
  if not tip then
    tip = CreateFrame("GameTooltip", "AutoTargetScanTip", nil, "GameTooltipTemplate")
  end
  tip:SetOwner(WorldFrame, "ANCHOR_NONE")
  tip:ClearLines()
  tip:SetHyperlink(link)
  local parts = {}
  for i = 1, tip:NumLines() do
    local fs = _G["AutoTargetScanTipTextLeft" .. i]
    local s = fs and fs:GetText()
    if s then parts[#parts + 1] = s end
  end
  tip:Hide()
  local text = table.concat(parts, " ")
  tipCache[name] = (text ~= "") and text or false
  return tipCache[name] or nil
end

---------------------------------------------------------------------------
-- Events
---------------------------------------------------------------------------
local ev = CreateFrame("Frame")
for _, e in ipairs({ "PLAYER_LOGIN", "PLAYER_ENTERING_WORLD", "PLAYER_REGEN_ENABLED", "PLAYER_REGEN_DISABLED", "UPDATE_BINDINGS",
                     "ACTIONBAR_SLOT_CHANGED", "SPELLS_CHANGED", "LEARNED_SPELL_IN_TAB",
                     "ACTIVE_TALENT_GROUP_CHANGED", "ADDON_ACTION_BLOCKED", "ADDON_ACTION_FORBIDDEN" }) do
  ev:RegisterEvent(e)
end
-- Client events of the nameplate tokens (absent on stock 3.3.5a: guarded).
pcall(ev.RegisterEvent, ev, "NAME_PLATE_UNIT_ADDED")
pcall(ev.RegisterEvent, ev, "NAME_PLATE_UNIT_REMOVED")   -- 1.2.0
ev:RegisterEvent("PLAYER_TARGET_CHANGED")                -- 1.2.0
ev:RegisterEvent("UI_ERROR_MESSAGE")                     -- 1.2.0
ev:SetScript("OnEvent", function(_, event, arg1, arg2)
  if event == "NAME_PLATE_UNIT_ADDED" then
    if AT.fightSignal == "unknown" then AT.ProbeFightSignal() end   -- 1.4.1
    AT.OnPlateAdded(arg1)
    if SyncWanted() then AT.SyncTarget(false) end   -- 1.2.0 (out of combat only); 1.4.0 SyncWanted
    return
  end
  if event == "NAME_PLATE_UNIT_REMOVED" then          -- 1.2.0
    if SyncWanted() then AT.SyncTarget(false) end
    return
  end
  if event == "PLAYER_TARGET_CHANGED" then            -- 1.2.0
    AT.ForgetPointerPick()                            -- 1.4.3
    if SyncWanted() and not InCombatLockdown() then
      if applied.switch then AT.CheckRefusal() end
      AT.SyncTarget(true)
    end
    return
  end
  if event == "UI_ERROR_MESSAGE" then                 -- 1.2.0
    AT.OnUIError(arg1, arg2)
    return
  end
  if event == "PLAYER_REGEN_DISABLED" then   -- 1.1.1: last chance before lockdown
    AT.RefreshEdges()
    if SyncWanted() then AT.SyncTarget(false) end   -- 1.2.0
    return
  end
  if event == "PLAYER_LOGIN" then
    local db = DB()
    AT.Apply()
    if not db.hinted then
      db.hinted = true
      if not db.enabled then
        Print("installed, switched off. Turn it on with /autotarget on, or Esc > Interface > AddOns > AutoTarget.")
      end
    end
  elseif event == "ADDON_ACTION_BLOCKED" or event == "ADDON_ACTION_FORBIDDEN" then
    if arg1 == "AutoTarget" then Print(event .. ": " .. tostring(arg2)) end
  elseif not header then
    AT.Apply()
  elseif InCombatLockdown() then
    if event == "ACTIONBAR_SLOT_CHANGED" and type(arg1) == "number" then
      pending.slots = pending.slots or {}
      pending.slots[arg1] = true
      if arg1 == 0 then pending.all = true end
    elseif event == "UPDATE_BINDINGS" then
      pending.bindings = true
    else
      pending.all = true
    end
  elseif event == "PLAYER_REGEN_ENABLED" then
    if pending.all then AT.Apply()
    else
      for s in pairs(pending.slots or {}) do RefreshSlot(s) end
      if pending.bindings then ApplyBindings() end
      pending = {}
      AT.FlushPlates()
    end
    if applied.switch then AT.CheckRefusal() end   -- 1.2.0
    if SyncWanted() then AT.SyncTarget(true) end
    AT.LockReset()                                -- 1.4.0: a hold lock whose key-up was lost ends with combat
  elseif event == "ACTIONBAR_SLOT_CHANGED" then
    if type(arg1) == "number" and arg1 > 0 then RefreshSlot(arg1) else RefreshAllSlots() end
    AT.RefreshEdges()
  elseif event == "UPDATE_BINDINGS" then
    ApplyBindings()
  else  -- entering world, spells / spec changed: all slots again
    RefreshAllSlots()
    if event == "PLAYER_ENTERING_WORLD" then ApplyBindings(); AT.FlushPlates(); AT.LockReset() end
  end
end)

-- Light sweep of the nameplateN tokens, out of combat, once a second, while
-- the aim pick is in use (catches plates shown before this add-on loaded).
local sweepAcc = 0
ev:SetScript("OnUpdate", function(_, elapsed)
  sweepAcc = sweepAcc + elapsed
  if sweepAcc < 1 then return end
  sweepAcc = 0
  if AT.fightSignal == "unknown" then AT.ProbeFightSignal() end   -- 1.4.1 (in combat too: insecure reads only)
  if applied.enabled and not InCombatLockdown() then
    AT.LockStaleCheck()                                 -- 1.4.1 (review 11)
    AT.RefreshEdges()                                   -- 1.1.1
    if applied.aim then AT.FlushPlates() end
    if applied.switch then AT.CheckRefusal() end   -- 1.2.0
    if SyncWanted() then AT.SyncTarget(false) end
  end
end)

---------------------------------------------------------------------------
-- Diagnostics for testers
---------------------------------------------------------------------------
local function ActionLabel(slot)
  if not slot or not HasAction(slot) then return "empty" end
  local t, id, sub, gid = GetActionInfo(slot)
  local name = (gid and GetSpellInfo(gid)) or (t == "item" and GetItemInfo(id)) or tostring(id)
  return tostring(t) .. ":" .. tostring(name) .. (sub and ("/" .. tostring(sub)) or "")
end

-- The slot the real button would use now (insecure mirror of KEY_SNIPPET).
local function CurrentSlot(t)
  local real = _G[t.btn]
  if t.kind == "attr" then
    return real and real:GetAttribute("type") == "action" and real:GetAttribute("action") or nil, t.btn
  elseif t.kind == "fixed" then
    return t.id + (t.page - 1) * 12, t.btn
  end
  local page = GetActionBarPage()
  if t.veh and _G[t.veh] and _G[t.veh]:IsVisible() then return nil, t.veh end
  if t.bonus and _G[t.bonus] and _G[t.bonus]:IsVisible() then
    local off = GetBonusBarOffset()
    if page == 1 and off > 0 then return t.id + (5 + off) * 12, t.bonus end
  end
  return t.id + (page - 1) * 12, t.btn
end

function AT.Check()
  Print(("on=%s attack=%s clicks=%s keys=%d"):format(tostring(applied.enabled), tostring(applied.startAttack),
        tostring(applied.clickMode), #AT.targets))
  local db = DB()
  Print(("aim=%s (asked %s, client tokens %s) size=%.2f nearest=%s plates known=%d enemy plates shown=%s"):format(
        tostring(applied.aim), tostring(db.aim), tostring(AT.PlatesSupported()), db.aimSize,
        tostring(db.aimNearest), #plates, tostring(AT.PlatesShown())))
  Print(("switch to the enemy I look at=%s (margin %.2f) target plate=%s refused=%s"):format(   -- 1.2.0
        tostring(applied.switch), AT.STICK_MARGIN, tostring(sync.state),
        tostring(header and header:GetAttribute("nokeep") == 1)))
  Print(("prefer enemies fighting me=%s (asked %s, weight %.2f, plate target signal %s) preview=%s (in combat only %s, size %.1f, opacity %.1f)"):format(  -- 1.3.0; 1.4.1 signal
        tostring(applied.fight), tostring(db.fight), db.fightWeight, AT.fightSignal, tostring(db.preview), tostring(db.previewCombat), db.previewSize,
        db.previewAlpha))
  Print(("heals go to the ally I look at=%s (yourself if nobody: %s, ally marker %s, friendly plates shown=%s) lock=%s (%s, keys %s) rules=%d"):format(  -- 1.4.0
        tostring(applied.heal), tostring(applied.selfCast), tostring(db.previewAlly), tostring(AT.FriendPlatesShown()),
        tostring(AT.IsLocked()), tostring(db.lockMode), (#AT.lockKeys > 0) and table.concat(AT.lockKeys, " ") or "none",
        AT.CountRules()))
  if AT.PreviewCheckLine then Print(AT.PreviewCheckLine()) end
  if not AT.MirrorReady() then Print("preview: not available (" .. tostring(AT.mirror.err or "not set up yet") .. ")") end
  for _, t in ipairs(AT.targets) do
    local slot, name = CurrentSlot(t)
    local h = slot and slot <= AT.MAX_SLOT and header:GetAttribute("h" .. slot)
    local b = t.keyButton
    local kdn = (name == t.veh and "kd-veh") or (name == t.bonus and "kd-bonus") or "kd"
    local edge = b and b:GetAttribute(kdn) == 1 and "down" or "up"
    Print(("%s -> %s slot %s %s: %s, clicked on key %s"):format(t.key, name, tostring(slot), ActionLabel(slot),
          (h == 1 and "|cffff5555targets first|r") or (h == 2 and "|cffff5555targets first unless a friend is targeted|r")
          or ((h == 11 or h == 12) and "|cffff5555targets first, always the enemy I look at|r")       -- 1.4.0
          or (h == 3 and "|cff55ff55heals the ally I look at|r") or (h == 13 and "|cff55ff55heals the ally I look at (always)|r")
          or ((h == 4 or h == 14) and "|cff55ff55resurrects the dead ally I look at|r")
          or "pressed as before", edge))
  end
end

-- /autotarget who [label]: write down who is targeted now (measurement aid).
function AT.Who(label)
  local db = DB()
  db.log = db.log or {}
  local line = ("%s %s target=%s guid=%s mouseover=%s"):format(date("%H:%M:%S"), label or "-",
               tostring(UnitName("target")), tostring(UnitGUID("target")), tostring(UnitName("mouseover")))
  table.insert(db.log, line)
  while #db.log > 300 do table.remove(db.log, 1) end
  Print(line)
end

-- /autotarget aim who [label]: run the real secure chooser now (out of
-- combat) and print who it would pick and why. Logged like /autotarget who.
function AT.AimWho(label)
  if not header then Print("not ready yet."); return end
  if InCombatLockdown() then
    Print("aim who works out of combat only (the pick itself works in combat).")
    return
  end
  AT.FlushPlates()
  if SyncWanted() then AT.SyncTarget(true) end   -- 1.2.0: the chooser sees the target's plate as it is now
  SecureHandlerExecute(header, AT.WHO_SNIPPET)
  local tok = header:GetAttribute("who-tok")
  local why = header:GetAttribute("who-why")
  local list = header:GetAttribute("who-list")
  local unit = tok
  if tok == "keep" then unit = "target" elseif tok == "nearest" or tok == "next" or tok == "none" then unit = nil end
  local name = unit and UnitName(unit) or "-"
  local line = ("%s %s aim pick=%s (%s): %s |%s"):format(date("%H:%M:%S"), label or "-", tostring(tok),
               tostring(name), tostring(why), tostring(list or ""))
  local db = DB()
  db.log = db.log or {}
  -- 1.3.0: the insecure copy (what the preview shows) must say the same.
  local mt = AT.MirrorReady() and AT.MirrorChoose("centre") or "not ready"
  local line2 = ("   preview copy=%s (%s)"):format(tostring(mt), mt == tok and "same" or "DIFFERENT")
  -- 1.3.0: what insecure code knows about each enemy plate (for measuring the
  -- secure "fighting my side" signal against the game's own combat and threat).
  local line3 = "   fighting:" .. AT.FightReport()
  -- 1.4.0: who a heal would go to now (keys aim at the centre), secure and copy
  local line4 = "   heal: option off"
  if applied.heal then
    SecureHandlerExecute(header, AT.WHO_HELP_SNIPPET)
    local ht, hw, hl = header:GetAttribute("who-tok"), header:GetAttribute("who-why"), header:GetAttribute("who-list")
    local hu = ht
    if ht == "keep" then hu = "target" elseif ht == "self" then hu = "player" elseif ht == "none" then hu = nil end
    local hm = AT.MirrorReady() and AT.MirrorChooseHelp("centre", "help") or "not ready"
    line4 = ("   heal pick=%s (%s): %s |%s || preview copy=%s (%s)"):format(tostring(ht), tostring(hu and UnitName(hu) or "-"),
            tostring(hw), tostring(hl or ""), tostring(hm), hm == ht and "same" or "DIFFERENT")
  end
  table.insert(db.log, line .. " ||" .. line2 .. " ||" .. line3 .. " ||" .. line4)
  while #db.log > 300 do table.remove(db.log, 1) end
  Print(line)
  Print(line2)
  Print(line3)
  Print(line4)
  return tok, why, list
end

-- 1.4.0: number of per-ability rules saved for this character.
function AT.CountRules()
  local n = 0
  for _ in pairs(CharDB().rules) do n = n + 1 end
  return n
end

-- 1.4.0: the abilities on the bars that AutoTarget acts on (for the rules
-- list in the options): { name=, key=, kind=, rule= } sorted by name. Out of
-- combat (reads the bars and tooltips).
function AT.BarAbilities()
  local out, seen = {}, {}
  for s = 1, AT.MAX_SLOT do
    local name = AT.SlotSpellName(s)
    local k = name and AT.RuleKey(name)
    if k and not seen[k] then
      local base = AT.SlotBaseKind(s)
      if base ~= 0 then
        seen[k] = true
        out[#out + 1] = { name = name, key = k, kind = base, rule = AT.RuleFor(name) }
      end
    end
  end
  -- rules saved for abilities not on the bars now stay listed (so they can be removed)
  for k, v in pairs(CharDB().rules) do
    if not seen[k] then out[#out + 1] = { name = k, key = k, kind = nil, rule = v } end
  end
  table.sort(out, function(a, b) return a.key < b.key end)
  return out
end

-- 1.4.1: /autotarget probe: every signal a tester needs, printed once (any time; reads only).
-- Line 1: the plate target signal ("nameplateNtarget"); then per living enemy plate (at most 6):
-- its "target" token, whether that is the plate itself, UnitAffectingCombat, UnitThreatSituation
-- of the player and the pet (insecure only: the secure chooser cannot read these in combat);
-- the tokens with a "target" suffix that stock 3.3.5 resolves; per friendly plate (at most 6):
-- UnitCanAssist (the secure ally test is exactly this), UnitIsFriend, UnitReaction, UnitIsPlayer.
function AT.Probe()
  local short = function(v) if v == nil then return "nil" end if v == true then return "1" end if v == false then return "0" end return tostring(v) end
  local sig = AT.ProbeFightSignal()
  Print(("probe %s: plate target signal (nameplateNtarget) = %s; fight option asked %s, in force %s"):format(
        AT.VERSION, sig == "broken" and "NOT resolved (each plate's target is the plate itself)" or
        sig == "works" and "works" or "unknown (no plate has a target now: try near a monster that fights you)",
        short(DB().fight), short(applied.fight)))
  local thr = type(UnitThreatSituation) == "function" and UnitThreatSituation or function() return "n/a" end
  local ne, nf = 0, 0
  for i = 1, 40 do
    local u, ut = AT.PLATE_TOKENS[i], AT.PLATE_TARGET_TOKENS[i]
    if UnitExists(u) and not UnitIsDead(u) then
      if UnitCanAttack("player", u) and ne < 6 then
        ne = ne + 1
        Print(("  enemy %s %s: target=%s self=%s combat=%s threat me=%s pet=%s is my target=%s"):format(u, short(UnitName(u)),
              short(UnitName(ut)), short(UnitExists(ut) and UnitIsUnit(ut, u)), short(UnitAffectingCombat(u) and true or false),
              short(thr("player", u)), short(UnitExists("pet") and thr("pet", u) or nil), short(UnitIsUnit(u, "target"))))
      elseif not UnitCanAttack("player", u) and nf < 6 then
        nf = nf + 1
        Print(("  friend %s %s: can assist=%s friend=%s reaction=%s player=%s"):format(u, short(UnitName(u)),
              short(UnitCanAssist("player", u) and true or false), short(UnitIsFriend("player", u) and true or false),
              short(UnitReaction and UnitReaction("player", u)), short(UnitIsPlayer(u) and true or false)))
      end
    end
  end
  if ne == 0 and nf == 0 then Print("  no living plate shown") end
  local toks = {}
  for _, t in ipairs({ "targettarget", "pettarget", "focustarget", "mouseovertarget", "party1target" }) do
    toks[#toks + 1] = t .. "=" .. short(UnitName(t))
  end
  Print("  tokens: " .. table.concat(toks, " ") .. (UnitExists("targettarget") and UnitIsUnit("targettarget", "player")
        and " (your target is fighting you)" or ""))
end

-- 1.3.0: per enemy plate: secure signal (its target is a living unit I can
-- assist) / its target's name / UnitAffectingCombat / UnitThreatSituation of
-- the player and of the pet. Out of combat diagnostics only (makes strings).
function AT.FightReport()
  local out = ""
  for i = 1, 40 do
    local u = AT.PLATE_TOKENS[i]
    if UnitExists(u) and UnitCanAttack("player", u) and not UnitIsDead(u) then
      local ut = AT.PLATE_TARGET_TOKENS[i]
      local sig = UnitExists(ut) and UnitCanAssist("player", ut) and not UnitIsDead(ut)
      local thr = type(UnitThreatSituation) == "function" and UnitThreatSituation("player", u) or nil
      local thp = type(UnitThreatSituation) == "function" and UnitExists("pet") and UnitThreatSituation("pet", u) or nil
      out = out .. (" %s %s:%s tgt=%s combat=%s threat=%s pet=%s"):format(u, tostring(UnitName(u)),
            sig and "FIGHTING" or "bystander", tostring(UnitName(ut)), tostring(UnitAffectingCombat(u) and 1 or 0),
            tostring(thr), tostring(thp))
    end
  end
  return out == "" and " no living enemy plate" or out
end
