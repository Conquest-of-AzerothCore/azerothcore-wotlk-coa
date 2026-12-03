-- Pure-Lua Login & Character-Select Controller Overlay + On-Screen Keyboard for CoA GlueXML.
-- Detects a paired controller bridge's sub-pixel cursor nudge within NUDGE_BACK_S without moving/clicking anything.
-- Lua 5.1. Every part is guarded: an error here never stops a key reaching the screen.
CoAGluePad = CoAGluePad or {}
do
local P = CoAGluePad
P.version = 6   -- character switching uses a single vertical D-pad glyph

local ART = "Interface\\AddOns\\WowPad\\Textures\\"
-- 768 / (screen height) units: 0.53 at 1440 lines, 0.71 at 1080, 1.07 at 720. NUDGE_MAX covers one pixel
-- down to about 310 lines and stays under MOUSE_MOVE (a nudge never counts as mouse use).
local NUDGE_MAX = 2.5         -- the largest step (|dx| + |dy|) that can be the DLL's nudge
local NUDGE_BACK_S = 1.2      -- the pointer must be back on the same spot within this (the DLL holds ~0.4 s)
local SIGNAL_TIMEOUT = 60     -- seconds without a signal: markers off (the DLL nudges on pad use, not on a timer)
local MOUSE_MOVE = 3          -- cursor travel between two checks that counts as mouse use
local TICK = 0.1              -- marker refresh period
local REALM_RETRY = 8         -- seconds after the realm list opens during which focus is retried
local GLYPH = 28
local ARROW = 22

P.NUDGE_MAX, P.NUDGE_BACK_S, P.SIGNAL_TIMEOUT = NUDGE_MAX, NUDGE_BACK_S, SIGNAL_TIMEOUT
P.signalAt = nil      -- GetTime() of the last signal key
P.suppressed = false  -- the mouse or the keyboard was used since: wait for a pad press
P.active = false      -- markers wanted
P.screen = "none"     -- what the last refresh found (tests, debugging)

local function Now() return GetTime() end

local function Log(msg)
  if C_Logger and C_Logger.LUA then pcall(C_Logger.LUA, "CoAGluePad: " .. tostring(msg)) end
end

-- ---------------------------------------------------------------- pad detection
function P.Signal()     -- the pad was used (the DLL's nudge): markers on, even after mouse use
  P.signalAt = Now()
  P.suppressed = false
  P.active = true
end

-- step away from there (outAt) that comes back to exactly restX / restY within NUDGE_BACK_S = the signal.
-- Anything else (a bigger move, a second step elsewhere, no return in time) just becomes the new rest spot.
local restX, restY, outAt
function P.PollSignal()   -- every frame
  local x, y = GetCursorPosition()
  if not x or not y then return end
  local t = Now()
  if not restX then restX, restY = x, y; return end
  if outAt then
    if x == restX and y == restY then          -- back on the same spot: the DLL's nudge
      outAt = nil
      P.Signal()
      return
    end
    if t - outAt <= NUDGE_BACK_S and x == P.outX and y == P.outY then return end   -- still out: wait
    outAt = nil                                 -- moved on, or never came back: a real (tiny) move
    restX, restY = x, y
    return
  end
  if x == restX and y == restY then return end
  if math.abs(x - restX) + math.abs(y - restY) <= NUDGE_MAX then
    outAt, P.outX, P.outY = t, x, y
  else
    restX, restY = x, y
  end
end

function P.UserInput()  -- mouse moved or a character typed
  P.active = false
  P.suppressed = true
end

local lastX, lastY
local function MouseMoved()
  local x, y = GetCursorPosition()
  if not x or not y then return false end
  local moved = lastX ~= nil and (math.abs(x - lastX) + math.abs(y - lastY)) > MOUSE_MOVE
  lastX, lastY = x, y
  return moved
end

-- ---------------------------------------------------------------- helpers
-- the client's ChangedOptionsDialog (AccountLogin.xml, no hidden="true", inside the hidden AccountLogin) hides itself
-- only in its OnShow, which runs when the login screen shows. After a /logout the glue loads straight into the
-- character screen, the login screen never shows, the dialog's flag stays on, and every marker there was blocked
-- ("blocked:ChangedOptionsDialog") although each nudge was seen. Back to the login screen ran its OnShow: markers again.
local function Shown(name)
  local f = _G[name]
  if type(f) == "table" and f.IsVisible and f:IsVisible() then return f end
end

local function Visible(f)
  return type(f) == "table" and f.IsVisible and f:IsVisible() and true or false
end

local function Enabled(b)
  if not b or not b.IsEnabled then return false end
  local e = b:IsEnabled()
  return e == 1 or e == true
end

-- ---------------------------------------------------------------- realm card
local function CardUsable(card)
  local info = card and card.info
  return info and info.online and info.tab and info.realm and Visible(card) and true or false
end

local function CardAutoOk(card)
  return CardUsable(card) and not card.info.purchaseRequired
     and card.SelectButton and Enabled(card.SelectButton) and true or false
end

local function EachCard(list, fn)
  local content = list.Scroll and list.Scroll.Content
  if not content then return end
  for page = 1, 3 do
    local section = content["Page" .. page]
    if section then
      for i = 1, 12 do
        local card = section["Realm" .. i]
        if not card then break end
        if fn(card) then return card end
      end
    end
  end
end

-- Focus the first online card when none is focused; true if it focused one now.
function P.RealmAutoFocus(list)
  list = list or RealmList
  if not list or list.selected or not list.Focus or not Visible(list) then return false end
  if list.page == 4 or list.page == 5 then return false end
  local card = EachCard(list, function(c) return CardAutoOk(c) and c.info.isCurrent end)
            or EachCard(list, CardAutoOk)
  if not card then return false end
  if list.ScrollPage and card.info.page then list:ScrollPage(card.info.page) end
  list:Focus(card)
  return list.selected == card
end

local function CountUsableCards(list)
  local n = 0
  EachCard(list, function(c) if CardUsable(c) then n = n + 1 end end)
  return n
end

-- ---------------------------------------------------------------- markers
local layer, badges = nil, {}

local DPAD = {
  left  = { 1, 0, 0, 0, 1, 1, 0, 1 },
  right = { 0, 1, 1, 1, 0, 0, 1, 0 },
}

local function NewBadge(key, tex, size, coords)
  local b = CreateFrame("Frame", nil, layer)
  b:SetWidth(size)
  b:SetHeight(size)
  b.icon = b:CreateTexture(nil, "OVERLAY")
  b.icon:SetAllPoints(b)
  b.icon:SetTexture(ART .. tex)
  if coords then b.icon:SetTexCoord(unpack(coords)) end
  b.label = b:CreateFontString(nil, "OVERLAY", "GlueFontNormalSmall")
  b.label:SetPoint("RIGHT", b, "LEFT", -3, 0)
  b.key = key
  b:Hide()
  badges[key] = b
  return b
end

local function BuildLayer()
  layer = CreateFrame("Frame", "CoAGluePadLayer", GlueParent)
  layer:SetFrameStrata("TOOLTIP")
  layer:SetAllPoints(GlueParent)
  if layer.EnableMouse then layer:EnableMouse(false) end
  NewBadge("A", "btn_xb_a", GLYPH)
  NewBadge("B", "btn_xb_b", GLYPH)
  NewBadge("vertical", "dpad_vertical", 36)
  NewBadge("left", "dpadarrow", ARROW, DPAD.left)
  NewBadge("right", "dpadarrow", ARROW, DPAD.right)
  P.layer, P.badges = layer, badges
end

-- One marker: badge key, target frame, where, optional label, optional y offset.
--   left  = badge left of the target (A always goes left)
--   right = badge right of the target (B always goes right)
--   corner = inside the target's top-right corner, label to its left
--   outside = left of the target's top-left corner, label to its left (character select: clear of
--             the realm name at the top of the character list panel)
local function Add(plan, key, target, side, text, dy)
  if target and Visible(target) then
    plan[#plan + 1] = { key = key, target = target, side = side, text = text, dy = dy or 0 }
  end
end

local BLOCKERS = {   -- other windows that take the keys: no marker rather than a wrong one
  "CharacterDeleteDialog", "CharacterRenameDialog", "CharacterTemplateConfirmDialog",
  "ChangedOptionsDialog", "TokenEnterDialog", "WoWAccountSelectDialog", "SecurityMatrixLoginFrame",
  "TOSFrame", "ConnectionHelpFrame", "SurveyNotificationFrame", "VirtualKeypadFrame",
  "CinematicsFrame", "TutorialExpereinceSelect", "VideoOptionsFrame", "AudioOptionsFrame",
  "CharacterCreate", "RealmWizard", "PatchDownload", "TrialConvert", "MovieFrame", "CreditsFrame",
}
P.BLOCKERS = BLOCKERS

local function MenuLegend(plan, beside)
  -- Escape at the login and character screens opens / closes the game menu (no menu button
  -- to point at): a small "Menu [B]" in the top-right corner of the screen.
  local text = Shown("EscapeMenu") and "Close menu" or "Menu"
  if beside and Visible(beside) then
    Add(plan, "B", beside, "outside", text)
  else
    Add(plan, "B", GlueParent, "corner", text)
  end
end

local function PlanDialog(plan)
  local which = GlueDialog.which
  local info = which and GlueDialogTypes and GlueDialogTypes[which]
  if not info or info.ignoreKeys or info.hasEditBox then return "dialog-no-keys" end
  if info.escapeHides then   -- any key just closes it
    Add(plan, "B", GlueDialogBackground or GlueDialog, "corner", "Close")
    return "dialog-close"
  end
  Add(plan, "A", GlueDialogButton1, "left")
  if GlueDialogButton2 and GlueDialogButton2:IsShown() then
    Add(plan, "B", GlueDialogButton2, "right")
  else
    Add(plan, "B", GlueDialogButton1, "right")
  end
  return "dialog"
end

local function PlanRealm(plan, list)
  if list.page == 4 or list.page == 5 then
    local section = list.Scroll and list.Scroll.Content and list.Scroll.Content["Page" .. list.page]
    local sl = section and section.RealmScrollList
    local button = sl and sl.GetSelectedButton and sl:GetSelectedButton()
    if button then Add(plan, "A", button, "left") end
  elseif list.selected and list.selected.SelectButton and Enabled(list.selected.SelectButton) then
    Add(plan, "A", list.selected.SelectButton, "left")
    if CountUsableCards(list) > 1 then
      Add(plan, "left", list.selected, "left")
      Add(plan, "right", list.selected, "right")
    end
  end
  Add(plan, "B", RealmListClose, "right")
  return "realm"
end

-- Rows are recycled as the roster scrolls. Match the current index, including
-- the final visible row in the pool. An offscreen selection gets no row badge.
local function SelectedRow()
  local list = CharacterSelect.list
  if not list then return CharacterSelectCharacterFrame end
  local scroll = list.ScrollFrame
  local index = CharacterSelect.selectedIndex
  if not scroll or not index or index < 1 then return end
  for _, row in ipairs(scroll.buttons or {}) do
    if row.index == index and Visible(row) then
      local y = select(2, row:GetCenter())
      local bottom, top = scroll:GetBottom(), scroll:GetTop()
      if y and bottom and top then
        local scale = row:GetEffectiveScale() / scroll:GetEffectiveScale()
        local middle = y * scale
        if middle >= bottom and middle <= top then return row end
      end
    end
  end
end

local function PlanCharSelect(plan, quiet)
  local correct = true
  if CharacterSelect_IsCorrectClient then
    local ok, r = pcall(CharacterSelect_IsCorrectClient)
    correct = not ok or (r and true or false)
  end
  if not quiet and not CharacterSelect.viewingInactiveList and correct and Enabled(CharSelectEnterWorldButton) then
    Add(plan, "A", CharSelectEnterWorldButton, "left")
  end
  if not quiet and not CharacterSelect.viewingInactiveList and GetNumCharacters and (GetNumCharacters() or 0) > 1 then
    local row = SelectedRow()
    Add(plan, "vertical", row, "left")
  end
  if not quiet then MenuLegend(plan, CharacterSelectCharacterFrame) end
  return "charselect"
end

local function PlanLogin(plan, quiet)
  if Visible(AccountLoginLoginButton) and Enabled(AccountLoginLoginButton) then
    Add(plan, "A", AccountLoginLoginButton, "left")
  end
  if not quiet then MenuLegend(plan) end
  return "login"
end

function P.Plan(quiet)
  local plan = {}
  for _, name in ipairs(BLOCKERS) do
    if Shown(name) then return plan, "blocked:" .. name end
  end
  if Shown("GlueDialog") then
    if quiet then return plan, "off" end
    return plan, PlanDialog(plan)
  end
  if Shown("EscapeMenu") then
    if not quiet then MenuLegend(plan) end
    return plan, "menu"
  end
  local list = Shown("RealmList")
  if list then
    if quiet then return plan, "off" end
    return plan, PlanRealm(plan, list)
  end
  local addons = Shown("AddonPanel")
  if addons then
    if quiet then return plan, "off" end
    Add(plan, "A", addons.ApplyButton, "left")
    Add(plan, "B", addons.CloseButton, "right")
    return plan, "addons"
  end
  if Shown("CharacterSelect") then return plan, PlanCharSelect(plan, quiet) end
  if Shown("AccountLogin") then return plan, PlanLogin(plan, quiet) end
  return plan, "none"
end

function P.HideAll()
  for _, b in pairs(badges) do b:Hide() end
end

local function Apply(plan)
  local used = {}
  local pulse = 0.8 + 0.2 * math.sin(Now() * 4)
  for _, m in ipairs(plan) do
    local b = badges[m.key]
    if b and not used[m.key] then
      used[m.key] = true
      b:ClearAllPoints()
      if m.side == "outside" then
        b:SetPoint("TOPRIGHT", m.target, "TOPLEFT", -8, -4)
      elseif m.side == "left" then
        b:SetPoint("RIGHT", m.target, "LEFT", -4, m.dy)
      elseif m.side == "right" then
        b:SetPoint("LEFT", m.target, "RIGHT", 4, m.dy)
      else
        b:SetPoint("TOPRIGHT", m.target, "TOPRIGHT", -14 + (m.dx or 0), -14 + (m.dy or 0))
      end
      b.label:SetText(m.text or "")
      b:SetAlpha((m.target == AccountLoginLoginButton or m.key == "vertical") and 1 or pulse)
      b:Show()
      b.target, b.side = m.target, m.side
    end
  end
  for key, b in pairs(badges) do
    if not used[key] then b:Hide() end
  end
end

-- ---------------------------------------------------------------- refresh
local realmOpenedAt, realmPage
local function RealmOpened(list)
  realmOpenedAt, realmPage = Now(), list and list.page
  P.RealmAutoFocus(list)
end
P.RealmOpened = RealmOpened

function P.Tick()
  if MouseMoved() then P.UserInput() end
  if P.active and (not P.signalAt or Now() - P.signalAt > SIGNAL_TIMEOUT) then P.active = false end
  local list = Shown("RealmList")
  if list and not list.selected and realmOpenedAt and Now() - realmOpenedAt <= REALM_RETRY
     and list.page == realmPage then
    P.RealmAutoFocus(list)   -- the cards may come online a moment after the list opens
  end
  if P.active or Shown("AccountLogin") or Shown("CharacterSelect") then
    local plan, screen = P.Plan(not P.active)
    P.screen = screen
    Apply(plan)
  else
    P.screen = "off"
    P.HideAll()
  end
end

-- ---------------------------------------------------------------- hooks
local function WrapKeys(frame, translate)
  if type(frame) ~= "table" or not frame.GetScript then return false end
  local orig = frame:GetScript("OnKeyDown")
  if not orig then return false end
  frame:SetScript("OnKeyDown", function(self, key, ...)
    if translate then
      local ok2, k = pcall(translate, self, key)
      if ok2 then
        if k == nil then return end
        key = k
      end
    end
    return orig(self, key, ...)
  end)
  return true
end
P.WrapKeys = WrapKeys

local function RealmKeys(self, key)
  if not P.active then return key end
  if key == "UP" then return "LEFT" end
  if key == "DOWN" then return "RIGHT" end
  if key == "ENTER" and not self.selected and P.RealmAutoFocus(self) then
    return nil   -- nothing was focused: this press shows where A goes, the next one selects
  end
  return key
end

local function Install()
  BuildLayer()
  local acc = 0
  layer:SetScript("OnUpdate", function(self, elapsed)
    pcall(P.PollSignal)   -- every frame: the nudge lasts ~0.4 s, a slow client (8 fps) still sees it
    acc = acc + (elapsed or 0)
    if acc < TICK then return end
    acc = 0
    local ok, err = pcall(P.Tick)
    if not ok then
      P.failed = err
      self:SetScript("OnUpdate", nil)
      pcall(P.HideAll)
      Log("stopped: " .. tostring(err))
    end
  end)

  P.wrapped = {}
  if RealmList then
    P.wrapped.RealmList = WrapKeys(RealmList, RealmKeys)
    if type(RealmList.OPEN_REALM_LIST) == "function" then
      local open = RealmList.OPEN_REALM_LIST
      RealmList.OPEN_REALM_LIST = function(self, ...)
        local r = open(self, ...)
        pcall(RealmOpened, self)
        return r
      end
    end
    if RealmList.HookScript then
      RealmList:HookScript("OnShow", function(self) pcall(RealmOpened, self) end)
    end
  end
  -- (versions 1-2 kept a lone Shift, the pulse, away from GlueDialog and CinematicsFrame).
  -- A typed character means the keyboard is in use: markers off (the text itself is never read).
  for _, name in ipairs({ "AccountLoginAccountEdit", "AccountLoginPasswordEdit", "AccountLoginTokenEdit", "GlueDialogEditBox" }) do
    local eb = _G[name]
    if type(eb) == "table" and eb.HookScript then
      pcall(eb.HookScript, eb, "OnChar", function() P.UserInput() end)
    end
  end
end

local ok, err = pcall(Install)
if not ok then
  P.failed = err
  Log("not installed: " .. tostring(err))
end
end
-- an on-screen keyboard the pad drives at the login screen. It opens after a pad press while the login
-- screen shows and the account box or the password box is empty (account first). The D-pad (arrow keys)
-- moves over the keys, A (Enter) types the key into that box, B (Escape) deletes the last letter and, when
-- the box is empty, closes the keyboard. « Next » goes from the account box to the password box, « Log in »
-- logs in as Enter does. It only puts the picked letters into the client's own box: it keeps, stores and
-- sends nothing itself (the client's own « remember » boxes decide what the client saves). A key from the
-- real keyboard closes it and gives the box back its focus; it stays closed for that visit of the login
-- screen. The mouse can click its keys. Every part is guarded like the block above.
do
local P = CoAGluePad
local K = {}
P.Keyboard = K
P.version = 7   -- the login on-screen keyboard

local LAYERS = {
  lower   = { "1234567890", "qwertyuiop", "asdfghjkl", "zxcvbnm" },
  upper   = { "1234567890", "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM" },
  symbols = { "!@#$%^&*()", "-_=+[]{};:", "'\",.<>/?\\|", "`~" },
}
local SPECIAL = { "shift", "symbols", "space", "delete", "done" }
local PAD_KEYS = { ENTER = true, ESCAPE = true, UP = true, DOWN = true, LEFT = true, RIGHT = true }
local KEY_W, KEY_H, GAP = 40, 32, 3   -- compact enough to leave the password box visible at 720p
-- A pad press this long after a pad close (or Log in) opens it again, avoiding immediate re-open from the closing nudge.
local REOPEN_AFTER = 1.5
local TYPED_HOLD = 5       -- avoid auto-opening right after a character was typed on a physical keyboard
K.LAYERS, K.SPECIAL = LAYERS, SPECIAL
K.open, K.layer, K.row, K.col, K.target = false, "lower", 2, 1, nil
K.closedAt, K.closedBy, K.dismissed = nil, nil, false
K.typedAt, K.focusBox, K.refocus = nil, nil, nil

local function Now() return GetTime() end
local function Log(msg)   -- states only, never the box's text
  if C_Logger and C_Logger.LUA then pcall(C_Logger.LUA, "CoAGluePad keyboard " .. tostring(msg)) end
end
local function Box(name)
  local eb = _G[name]
  if type(eb) == "table" and eb.GetText then return eb end
end
local function Text(eb)
  local ok, t = pcall(eb.GetText, eb)
  return ok and type(t) == "string" and t or ""
end
local function Visible(f)
  return type(f) == "table" and f.IsVisible and f:IsVisible() and true or false
end

-- the rows of the current layer, then the special row
local function Rows()
  local rows = {}
  for i, s in ipairs(LAYERS[K.layer]) do
    local r = {}
    for c = 1, #s do r[c] = { char = s:sub(c, c) } end
    rows[i] = r
  end
  local last = {}
  for c, what in ipairs(SPECIAL) do last[c] = { special = what } end
  rows[#rows + 1] = last
  return rows
end
K.Rows = Rows

local function Label(cell)
  if cell.char then return cell.char end
  if cell.special == "shift" then return K.layer == "upper" and "abc" or "ABC" end
  if cell.special == "symbols" then return K.layer == "symbols" and "abc" or "#+=" end
  if cell.special == "space" then return "Space" end
  if cell.special == "delete" then return "Delete" end
  if K.target == "AccountLoginAccountEdit" then return "Next" end
  return "Log in"
end
K.Label = Label

-- ------------------------------------------------------------ frames
local frame, title, preview, buttons = nil, nil, nil, {}
local function Build()
  frame = CreateFrame("Frame", "CoAGlueKeyboard", GlueParent)
  frame:SetFrameStrata("FULLSCREEN_DIALOG")
  frame:SetWidth(10 * (KEY_W + GAP) + 3 * GAP)
  frame:SetHeight(5 * (KEY_H + GAP) + 52)
  frame:SetPoint("BOTTOM", GlueParent, "BOTTOM", 0, 12)
  -- [COA-UI-4]: Warm Obsidian flat 1px bordered container (zero borderless slab).
  frame:SetBackdrop({ bgFile = "Interface\\Buttons\\WHITE8X8", edgeFile = "Interface\\Buttons\\WHITE8X8",
    tile = false, edgeSize = 1, insets = { left = 1, right = 1, top = 1, bottom = 1 } })
  frame:SetBackdropColor(0.071, 0.078, 0.094, 0.94)
  frame:SetBackdropBorderColor(0.212, 0.251, 0.329, 1)
  local divider = frame:CreateTexture(nil, "ARTWORK")
  divider:SetTexture("Interface\\Buttons\\WHITE8X8")
  divider:SetVertexColor(0.16, 0.19, 0.25, 1)
  divider:SetPoint("TOPLEFT", frame, "TOPLEFT", 1, -34)
  divider:SetPoint("TOPRIGHT", frame, "TOPRIGHT", -1, -34)
  divider:SetHeight(1)
  title = frame:CreateFontString(nil, "OVERLAY", "GlueFontNormal")
  title:SetPoint("TOPLEFT", frame, "TOPLEFT", 12, -10)
  preview = frame:CreateFontString(nil, "OVERLAY", "GlueFontHighlight")
  preview:SetPoint("TOP", frame, "TOP", -18, -10)
  preview:SetWidth(180)
  preview:SetJustifyH("CENTER")
  if frame.EnableKeyboard then frame:EnableKeyboard(true) end
  frame:SetScript("OnKeyDown", function(self, key) pcall(K.OnKey, key) end)
  frame:Hide()
  K.frame = frame
end

local function Button(r, c)
  buttons[r] = buttons[r] or {}
  local b = buttons[r][c]
  if b then return b end
  b = CreateFrame("Button", nil, frame)
  b.bg = b:CreateTexture(nil, "BACKGROUND")
  b.bg:SetAllPoints(b)
  b.text = b:CreateFontString(nil, "OVERLAY", "GlueFontNormal")
  b.text:SetPoint("CENTER", b, "CENTER", 0, 0)
  b:SetScript("OnClick", function(self) pcall(K.Pick, self.r, self.c) end)
  buttons[r][c] = b
  return b
end

function K.Refresh()
  if not frame then return end
  local rows = Rows()
  for r = 1, math.max(#rows, #buttons) do
    for c, b in pairs(buttons[r] or {}) do
      if not (rows[r] and rows[r][c]) then b:Hide() end
    end
  end
  for r, row in ipairs(rows) do
    local special = r == #rows
    local w = special and math.floor((10 * (KEY_W + GAP) - #row * GAP) / #row) or KEY_W
    local x0 = special and GAP or GAP + math.floor((10 - #row) * (KEY_W + GAP) / 2)
    for c, cell in ipairs(row) do
      local b = Button(r, c)
      b.r, b.c, b.cell = r, c, cell
      b:SetWidth(w)
      b:SetHeight(KEY_H)
      b:ClearAllPoints()
      b:SetPoint("TOPLEFT", frame, "TOPLEFT", x0 + (c - 1) * (w + GAP), -42 - (r - 1) * (KEY_H + GAP))
      b.text:SetText(Label(cell))
      if r == K.row and c == K.col then
        b.bg:SetTexture(0.898, 0.722, 0.294, 0.96)
        b.text:SetTextColor(0.071, 0.078, 0.094, 1)
      else
        b.bg:SetTexture(0.125, 0.149, 0.196, 0.96)
        b.text:SetTextColor(0.933, 0.945, 0.965, 1)
      end
      b:Show()
    end
  end
  local eb = K.target and Box(K.target)
  local n = eb and #Text(eb) or 0
  if K.target == "AccountLoginAccountEdit" then
    title:SetText("Account name")
    preview:SetText(eb and Text(eb) or "")
  else
    title:SetText("Password")
    preview:SetText(string.rep("*", n))
  end
end

function K.Selected()
  local rows = Rows()
  local row = rows[K.row]
  return row and row[K.col], buttons[K.row] and buttons[K.row][K.col]
end

-- ------------------------------------------------------------ open / close
local function Focus(name)
  local eb = Box(name)
  if eb and eb.SetFocus then pcall(eb.SetFocus, eb) end
end

function K.Open(target)
  if not frame then Build() end
  K.target, K.open, K.refocus = target, true, nil
  K.layer, K.row, K.col = "lower", 2, 1
  K.focusBox = nil
  K.opening = true
  for _, name in ipairs({ "AccountLoginAccountEdit", "AccountLoginPasswordEdit" }) do
    local eb = Box(name)
    if eb and eb.HasFocus then
      local ok, has = pcall(eb.HasFocus, eb)
      if ok and has then K.focusBox = name end
    end
    if eb and eb.ClearFocus then pcall(eb.ClearFocus, eb) end
  end
  K.opening = false
  frame:Show()
  K.Refresh()
  Log("open " .. tostring(target))
end

-- The box that gets the focus back: the one the player was in when it opened (review #1), else the one it typed into.
function K.Close(by)
  K.open, K.closedAt, K.closedBy = false, Now(), by
  if by == "keyboard" or by == "clicked" then K.dismissed = true end
  if frame then frame:Hide() end
  Log("close " .. tostring(by))
  local box = K.focusBox or K.target
  if by == "pad" and K.target == "AccountLoginPasswordEdit" then box = K.target end   -- Next moved on to the password
  K.refocus = nil
  if by == "keyboard" or by == "pad" then
    if box then Focus(box) end
  elseif by ~= "screen" and by ~= "clicked" then   -- clicked: the player put the focus where they want it
    K.refocus = box   -- after Log in, a window or an error: back to the box once the login screen is free again (review #3)
  end
end

-- the box to fill: the account box when empty, else the password box when empty
function K.Wanted()
  for _, name in ipairs({ "AccountLoginAccountEdit", "AccountLoginPasswordEdit" }) do
    local eb = Box(name)
    if eb and Visible(eb) and Text(eb) == "" then return name end
  end
end

function K.Tick()
  if not Visible(AccountLogin) then
    if K.open then K.Close("screen") end
    K.dismissed, K.closedAt, K.closedBy = false, nil, nil
    return
  end
  local _, screen = P.BasePlan(true)
  if K.open then
    if screen ~= "login" then K.Close("other") end   -- a dialog or another window took the screen
    return
  end
  if screen ~= "login" then return end
  local function settle()   -- not reopening: the login screen is free again, give the box its focus back
    if K.refocus then Focus(K.refocus); K.refocus = nil end
  end
  if K.dismissed then return settle() end
  if K.typedAt and Now() - K.typedAt < TYPED_HOLD then return settle() end
  local back = K.closedBy == "other" and P.active   -- it stepped aside for a window: back as it was (review #4: pad in use)
  if not back then
    if not P.active or not P.signalAt then return settle() end
    if (K.closedBy == "pad" or K.closedBy == "login") and K.closedAt and P.signalAt < K.closedAt + REOPEN_AFTER then
      return settle()
    end
  end
  local want = K.Wanted()
  if want then K.Open(want) else
    if K.closedBy == "other" then K.closedBy = nil end
    settle()
  end
end

-- ------------------------------------------------------------ keys
local function Type(ch)
  local eb = Box(K.target)
  if not eb then return end
  local t = Text(eb)
  local max = eb.GetMaxLetters and eb:GetMaxLetters() or 0
  if max and max > 0 and #t >= max then return end
  eb:SetText(t .. ch)
end

local function Delete()
  local eb = Box(K.target)
  if not eb then return false end
  local t = Text(eb)
  if t == "" then return false end
  eb:SetText(t:sub(1, -2))
  return true
end

function K.Done()
  if K.target == "AccountLoginAccountEdit" then
    local pw = Box("AccountLoginPasswordEdit")
    if pw and Text(pw) == "" then
      K.target, K.layer, K.row, K.col = "AccountLoginPasswordEdit", "lower", 2, 1
      K.Refresh()
      Log("next AccountLoginPasswordEdit")
    else
      K.target = "AccountLoginPasswordEdit"
      K.Close("pad")
    end
    return
  end
  K.Close("login")
  if type(AccountLogin_Login) == "function" then AccountLogin_Login() end
end

function K.Pick(r, c)
  if r and c then K.row, K.col = r, c end
  local cell = K.Selected()
  if not cell then return end
  if cell.char then
    Type(cell.char)
  elseif cell.special == "space" then
    Type(" ")
  elseif cell.special == "delete" then
    Delete()
  elseif cell.special == "shift" then
    K.layer = K.layer == "upper" and "lower" or "upper"
  elseif cell.special == "symbols" then
    K.layer = K.layer == "symbols" and "lower" or "symbols"
  elseif cell.special == "done" then
    return K.Done()
  end
  local rows = Rows()
  K.row = math.min(K.row, #rows)
  K.col = math.min(K.col, #rows[K.row])
  K.Refresh()
end

local function Move(dr, dc)
  local rows = Rows()
  if dc ~= 0 then
    local n = #rows[K.row]
    K.col = (K.col - 1 + dc) % n + 1
  else
    local from = #rows[K.row]
    local at = (K.col - 0.5) / from
    K.row = (K.row - 1 + dr) % #rows + 1
    local to = #rows[K.row]
    K.col = math.max(1, math.min(to, math.floor(at * to) + 1))
  end
  K.Refresh()
end
K.Move = Move

function K.OnKey(key)
  if not K.open then return end
  if not PAD_KEYS[key] then
    if key == "PRINTSCREEN" then   -- the client's own login key handler does this (review #5)
      if type(Screenshot) == "function" then Screenshot() end
      return
    end
    if key == "LSHIFT" or key == "RSHIFT" or key == "SHIFT" or key == "LCTRL" or key == "RCTRL"
       or key == "LALT" or key == "RALT" then return end
    -- The real keyboard: this first key is typed when it is a letter or a digit (review #2: never lose it silently), then
    -- the box gets the focus back for the rest.
    local target = K.focusBox or K.target   -- the box Close gives the focus back to
    K.Close("keyboard")
    if type(key) == "string" and key:match("^[A-Z0-9]$") and target then
      local shift = type(IsShiftKeyDown) == "function" and IsShiftKeyDown()
      local ch = key:match("^%d$") and key or (shift and key or key:lower())
      if not (shift and key:match("^%d$")) then
        local prev = K.target
        K.target = target
        Type(ch)
        K.target = prev
      end
    end
    return
  end
  if key == "UP" then Move(-1, 0)
  elseif key == "DOWN" then Move(1, 0)
  elseif key == "LEFT" then Move(0, -1)
  elseif key == "RIGHT" then Move(0, 1)
  elseif key == "ENTER" then K.Pick()
  elseif key == "ESCAPE" then
    if not Delete() then K.Close("pad") else K.Refresh() end
  end
end

-- ------------------------------------------------------------ markers
-- While the keyboard is open the markers point at it: A « Type » outside its left edge (by a key it hid the next key,
-- loopkb run 1; the picked key is the gold one), B on the keyboard.
local function KeyboardPlan(quiet)
  local plan = {}
  if frame and Visible(frame) then plan[#plan + 1] = { key = "A", target = frame, side = "corner", text = "Type", dx = -98, dy = 11 } end
  local eb = Box(K.target)
  local text = (eb and Text(eb) ~= "") and "Delete" or "Close"
  plan[#plan + 1] = { key = "B", target = frame, side = "corner", text = text, dx = 0, dy = 11 }
  return plan, "keyboard"
end

local function Install()
  -- Real typing in a login box: no opening for TYPED_HOLD s (review #1); a box that gets the focus while the keyboard is
  -- open (a mouse click) closes it (review #4). The typed text itself is never read here.
  for _, name in ipairs({ "AccountLoginAccountEdit", "AccountLoginPasswordEdit" }) do
    local eb = _G[name]
    if type(eb) == "table" and eb.HookScript then
      pcall(eb.HookScript, eb, "OnChar", function() K.typedAt = Now() end)
      pcall(eb.HookScript, eb, "OnEditFocusGained", function()
        if K.open and not K.opening then pcall(K.Close, "clicked") end
      end)
    end
  end
  P.BasePlan = P.Plan
  P.Plan = function(quiet)
    if K.open and frame and frame:IsVisible() then return KeyboardPlan(quiet) end
    return P.BasePlan(quiet)
  end
  local driver = CreateFrame("Frame", nil, GlueParent)
  local acc = 0
  driver:SetScript("OnUpdate", function(self, elapsed)
    acc = acc + (elapsed or 0)
    if acc < 0.1 then return end
    acc = 0
    local ok, err = pcall(K.Tick)
    if not ok then
      K.failed = err
      self:SetScript("OnUpdate", nil)
      pcall(K.Close, "error")
      if C_Logger and C_Logger.LUA then pcall(C_Logger.LUA, "CoAGluePad keyboard stopped: " .. tostring(err)) end
    end
  end)
  K.driver = driver
end

if not P.failed then
  local ok, err = pcall(Install)
  if not ok then
    K.failed = err
    if C_Logger and C_Logger.LUA then pcall(C_Logger.LUA, "CoAGluePad keyboard not installed: " .. tostring(err)) end
  end
end
end
