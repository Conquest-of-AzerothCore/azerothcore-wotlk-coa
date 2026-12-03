-- Options.lua - Esc > Interface > AddOns > AutoTarget, and /autotarget.

local AT = AutoTarget

local panel = CreateFrame("Frame", "AutoTargetOptionsPanel", UIParent)
panel.name = "AutoTarget"
panel:Hide()

local title = panel:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
title:SetPoint("TOPLEFT", 16, -16)
title:SetText("AutoTarget")

local sub = panel:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
sub:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
sub:SetWidth(560)
sub:SetJustifyH("LEFT")
sub:SetText("Press an attack and it picks the enemy for you: the enemy under the mouse (or the controller "
  .. "crosshair), else the enemy in the middle of the screen (your target stays while it is there), else your "
  .. "target if it is on the screen, else the nearest enemy. A marker "
  .. "shows the enemy your next attack will take. Mounts, potions and macros work exactly as before; "
  .. "healing spells too, unless \"Heals go to the ally I look at\" is on (page Healing and lock).")

local function Check(name, label, tip, y, get, set, x)
  local c = CreateFrame("CheckButton", name, panel, "UICheckButtonTemplate")
  c:SetPoint("TOPLEFT", sub, "BOTTOMLEFT", x or 0, y)
  local text = _G[name .. "Text"]
  if text then text:SetText(label) end
  c.tooltipText = tip
  c:SetScript("OnShow", function(self) self:SetChecked(get()) end)
  c:SetScript("OnClick", function(self) set(self:GetChecked() and true or false) end)
  return c
end

Check("AutoTargetOptEnabled", "Target automatically when I press an ability",
  "Key presses on your action bars pick an enemy first when the ability is harmful. Off: keys work exactly as without this add-on.",
  -16, function() return AT.DB().enabled end, function(v) AT.Set("enabled", v) end)
Check("AutoTargetOptAttack", "Also start auto attack",
  "When an attack picks or keeps an enemy, your auto attack starts too.",
  -46, function() return AT.DB().startAttack end, function(v) AT.Set("startAttack", v) end)

-- 1.1: aim at the enemy in the middle of the screen (nameplates)
local AIM_TIP = "With no enemy target and nobody under the mouse or crosshair, an attack picks the living enemy "
  .. "whose nameplate is nearest the middle of the screen (controller: the crosshair dot), inside the aim circle. "
  .. "Needs enemy nameplates shown. Nameplates show through walls and far away: you may get an enemy you cannot "
  .. "hit yet; the game then says out of range or not in line of sight."
local aimBox = Check("AutoTargetOptAim", "Aim at the enemy in the middle of the screen", AIM_TIP,
  -86, function() return AT.DB().aim end, function(v) AT.Set("aim", v) end)

local slider = CreateFrame("Slider", "AutoTargetOptAimSize", panel, "OptionsSliderTemplate")
slider:SetPoint("TOPLEFT", sub, "BOTTOMLEFT", 30, -136)
slider:SetWidth(220)
slider:SetMinMaxValues(AT.AIM_SIZE_MIN, AT.AIM_SIZE_MAX)
slider:SetValueStep(0.01)
slider.tooltipText = "Radius of the aim circle around the middle of the screen, as a part of the screen height. "
  .. "Bigger = easier to catch an enemy, smaller = more exact."
local function SliderLabel(v)
  local t = _G["AutoTargetOptAimSizeText"]
  if t then t:SetText(("Aim circle size: %d%% of the screen height"):format(floor(v * 100 + 0.5))) end
end
if _G["AutoTargetOptAimSizeLow"] then _G["AutoTargetOptAimSizeLow"]:SetText("small") end
if _G["AutoTargetOptAimSizeHigh"] then _G["AutoTargetOptAimSizeHigh"]:SetText("large") end
slider:SetScript("OnShow", function(self) self:SetValue(AT.DB().aimSize); SliderLabel(AT.DB().aimSize) end)
slider:SetScript("OnValueChanged", function(self, v)
  v = floor(v * 100 + 0.5) / 100
  SliderLabel(v)
  if v ~= AT.DB().aimSize then AT.Set("aimSize", v) end
end)

local nearestBox = Check("AutoTargetOptAimNearest", "Nearest enemy if nobody is in my aim",
  "On: with nobody inside the aim circle, the game's nearest enemy is taken (as without aim). "
  .. "Off: nothing is targeted and the attack says you have no target.",
  -166, function() return AT.DB().aimNearest end, function(v) AT.Set("aimNearest", v) end)

-- 1.2.0: switch to the enemy I look at (off = 1.1: a living enemy target is never left)
local switchBox = Check("AutoTargetOptSwitch", "Switch to the enemy I look at",
  "On: an enemy in the middle of the screen replaces a target you are not looking at (it ran off, it is behind "
  .. "you, or the game said it is out of range or out of sight), and with nobody in the middle a target that is "
  .. "not on the screen gives way to the nearest enemy. Your target stays while it is in the middle. "
  .. "Off: a living enemy target is always kept (as in version 1.1).",
  -196, function() return AT.DB().switch end, function(v) AT.Set("switch", v) end)

-- 1.3.0: a slider helper (value shown in its label)
local function Slider(name, x, y, lo, hi, step, tip, lowText, highText, label, field)
  local s = CreateFrame("Slider", name, panel, "OptionsSliderTemplate")
  s:SetPoint("TOPLEFT", sub, "BOTTOMLEFT", x, y)
  s:SetWidth(220)
  s:SetMinMaxValues(lo, hi)
  s:SetValueStep(step)
  s.tooltipText = tip
  if _G[name .. "Low"] then _G[name .. "Low"]:SetText(lowText) end
  if _G[name .. "High"] then _G[name .. "High"]:SetText(highText) end
  local function Label(v) local t = _G[name .. "Text"]; if t then t:SetText(label(v)) end end
  s:SetScript("OnShow", function(self) self:SetValue(AT.DB()[field]); Label(AT.DB()[field]) end)
  s:SetScript("OnValueChanged", function(self, v)
    v = floor(v / step + 0.5) * step
    Label(v)
    if math.abs(v - AT.DB()[field]) > step / 2 then AT.Set(field, v) end
  end)
  return s
end

-- 1.3.0 (item 5): prefer enemies that are fighting me
-- 1.4.1: off by default; greyed with "not available on this client" where the client does
-- not tell a monster's own target (AT.ProbeFightSignal).
local FIGHT_LABEL = "Prefer enemies that are fighting me"
local fightBox = Check("AutoTargetOptFight", FIGHT_LABEL,
  "On: an enemy that is fighting you, your minions or your group wins over a monster standing by, unless the "
  .. "monster standing by is much nearer the middle of the screen (the slider below). With nobody fighting, "
  .. "nothing changes. Needs a game client that tells a monster's own target to add-ons; where it does not, "
  .. "this option is greyed and does nothing (/autotarget probe shows it).",
  -226, function() return AT.DB().fight end, function(v) AT.Set("fight", v) end)
local fightSlider = Slider("AutoTargetOptFightWeight", 30, -276, AT.FIGHT_WEIGHT_MIN, AT.FIGHT_WEIGHT_MAX, 0.01,
  "How much nearer the middle of the screen a monster that is not fighting must be to win over one that is, "
  .. "as a part of the screen height. 0 = no preference.", "none", "strong",
  function(v) return ("Bystander must be nearer by: %d%% of the screen height"):format(floor(v * 100 + 0.5)) end,
  "fightWeight")

-- 1.3.0 (item 1): the preview marker
local previewBox = Check("AutoTargetOptPreview", "Show the enemy that will be targeted",
  "A soft glow around a nameplate and a small arrow above it: your next attack targets that enemy (warm white). "
  .. "Light blue: your current target is kept. No marker: the attack takes the game's nearest enemy, or nobody. "
  .. "Hidden while the pointer is over a window or a bar.",
  -306, function() return AT.DB().preview end, function(v) AT.Set("preview", v) end)
local previewCombatBox = Check("AutoTargetOptPreviewCombat", "Only in combat",
  "Show the marker only while you are in combat.",
  -336, function() return AT.DB().previewCombat end, function(v) AT.Set("previewCombat", v) end, 24)
Check("AutoTargetOptPreviewDim", "Dim other enemy nameplates",
  "Gently dim non-targeted enemy nameplates while you have an active target so your target and next pick stand out.",
  -336, function() return AT.DB().previewDim end, function(v) AT.Set("previewDim", v) end, 290)
-- 1.5.0: the glow marker is the default; the gold corners of 1.3-1.4 stay as an option.
local thinBox
local function ThinState()
  if not thinBox then return end
  if AT.DB().previewClassic then thinBox:Enable() else thinBox:Disable() end
end
Check("AutoTargetOptPreviewClassic", "Classic corner marker",
  "Draw the gold corners of earlier versions around the nameplate instead of the soft glow and arrow.",
  -361, function() return AT.DB().previewClassic end,
  function(v) AT.Set("previewClassic", v); ThinState() end, 24)
thinBox = Check("AutoTargetOptPreviewThin", "Thin corners",
  "Draw the classic corners with a one-pixel stroke. Only with the classic corner marker.",
  -361, function() return AT.DB().previewThin end, function(v) AT.Set("previewThin", v) end, 290)
local sizeSlider = Slider("AutoTargetOptPreviewSize", 30, -411, AT.PREVIEW_SIZE_MIN, AT.PREVIEW_SIZE_MAX, 0.1,
  "Size of the marker around the nameplate.", "small", "large",
  function(v) return ("Marker size: %d%%"):format(floor(v * 100 + 0.5)) end, "previewSize")
local alphaSlider = Slider("AutoTargetOptPreviewAlpha", 290, -411, AT.PREVIEW_ALPHA_MIN, 1, 0.1,
  "How solid the marker is drawn.", "faint", "solid",
  function(v) return ("Marker opacity: %d%%"):format(floor(v * 100 + 0.5)) end, "previewAlpha")

local platesBtn = CreateFrame("Button", "AutoTargetOptPlates", panel, "UIPanelButtonTemplate")
platesBtn:SetPoint("TOPLEFT", sub, "BOTTOMLEFT", 4, -445)
platesBtn:SetWidth(200)
platesBtn:SetHeight(22)
platesBtn:SetText("Show enemy nameplates")
platesBtn:SetScript("OnClick", function(self) if AT.TurnOnPlates() then self:Hide() end end)

local aimNote = panel:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
aimNote:SetPoint("TOPLEFT", sub, "BOTTOMLEFT", 0, -475)
aimNote:SetWidth(560)
aimNote:SetJustifyH("LEFT")

panel:SetScript("OnShow", function()
  ThinState()   -- 1.5.0
  local fightText = _G["AutoTargetOptFightText"]   -- 1.4.1
  if AT.ProbeFightSignal() == "broken" then
    if fightText then fightText:SetText(FIGHT_LABEL .. " |cff999999(not available on this client)|r") end
    fightBox:Disable()
    if fightSlider.Disable then fightSlider:Disable() end
  else
    if fightText then fightText:SetText(FIGHT_LABEL) end
  end
  if not AT.PlatesSupported() then
    aimNote:SetText("This game client has no nameplate unit tokens, so aiming at the middle of the screen is not "
      .. "available: AutoTarget uses the enemy under the mouse, then the nearest enemy.")
    aimBox:Disable(); nearestBox:Disable(); switchBox:Disable(); fightBox:Disable()
    if slider.Disable then slider:Disable() end
    if fightSlider.Disable then fightSlider:Disable() end
    platesBtn:Hide()
  elseif not AT.PlatesShown() then
    aimNote:SetText("Enemy nameplates are off: aiming finds nobody until they are shown.")
    platesBtn:Show()
  else
    aimNote:SetText("")
    platesBtn:Hide()
  end
end)

local note = panel:CreateFontString(nil, "ARTWORK", "GameFontDisableSmall")
note:SetPoint("TOPLEFT", sub, "BOTTOMLEFT", 0, -501)
note:SetWidth(560)
note:SetJustifyH("LEFT")
note:SetText("Changes made during combat apply when combat ends. Clicking a bar button with the mouse is not changed. "
  .. "/autotarget check lists your keys and what each one does.")

if InterfaceOptions_AddCategory then InterfaceOptions_AddCategory(panel) end

---------------------------------------------------------------------------
-- 1.4.0: page "Healing and lock" (a sub-page of AutoTarget): heals go to the
-- ally I look at, the hold-to-lock key, and the per-ability rules.
---------------------------------------------------------------------------
local hpanel = CreateFrame("Frame", "AutoTargetOptionsHealPanel", UIParent)
hpanel.name = "Healing and lock"
hpanel.parent = panel.name
hpanel:Hide()
local htitle = hpanel:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
htitle:SetPoint("TOPLEFT", 16, -16)
htitle:SetText("AutoTarget: healing and lock")
local hsub = hpanel:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
hsub:SetPoint("TOPLEFT", htitle, "BOTTOMLEFT", 0, -8)
hsub:SetWidth(560)
hsub:SetJustifyH("LEFT")
hsub:SetText("A heal goes to the ally you look at: the ally under the mouse (a party or raid frame too) or the "
  .. "controller crosshair, else your friendly target while it is in the middle of the screen, else the friendly "
  .. "nameplate nearest the middle, else yourself. Your target is NOT changed, so you keep your enemy. Buffs and "
  .. "dispels work the same way; a resurrection looks for a dead ally. Never an enemy.")

local function HCheck(name, label, tip, y, get, set, x)
  local c = CreateFrame("CheckButton", name, hpanel, "UICheckButtonTemplate")
  c:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", x or 0, y)
  local text = _G[name .. "Text"]
  if text then text:SetText(label) end
  c.tooltipText = tip
  c:SetScript("OnShow", function(self) self:SetChecked(get()) end)
  c:SetScript("OnClick", function(self) set(self:GetChecked() and true or false) end)
  return c
end
local healBox = HCheck("AutoTargetOptHeal", "Heals go to the ally I look at",
  "Helpful spells on your action bars (heals, buffs, dispels, resurrections) are cast on the ally you look at, "
  .. "without changing your target. Off: they work exactly as without this add-on.",
  -16, function() return AT.DB().heal end, function(v) AT.Set("heal", v) end)
local selfBox = HCheck("AutoTargetOptHealSelf", "With nobody in my aim, heal myself",
  "On: a heal with no ally in view and no friendly target lands on you (as the game's own auto self-cast). "
  .. "Off: the game decides as without this add-on.",
  -46, function() return AT.DB().selfCast end, function(v) AT.Set("selfCast", v) end, 24)
local allyBox = HCheck("AutoTargetOptPreviewAlly", "Show the ally that will be healed",
  "A soft green glow around the nameplate of the ally your next heal goes to (green corners with the classic marker).",
  -76, function() return AT.DB().previewAlly end, function(v) AT.Set("previewAlly", v) end, 24)
local friendBtn = CreateFrame("Button", "AutoTargetOptFriendPlates", hpanel, "UIPanelButtonTemplate")
friendBtn:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", 28, -108)
friendBtn:SetWidth(220)
friendBtn:SetHeight(22)
friendBtn:SetText("Show friendly nameplates")
friendBtn.tooltipText = "Turns on the game's friendly nameplates (and those of pets and guardians, so your own "
  .. "minions can be healed by looking at them). Needed to heal an ally by looking at it in the world."
friendBtn:SetScript("OnClick", function(self) if AT.TurnOnFriendPlates() then self:Hide() end end)
local friendNote = hpanel:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
friendNote:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", 28, -134)
friendNote:SetWidth(530)
friendNote:SetJustifyH("LEFT")

local lockBox = HCheck("AutoTargetOptLockToggle", "Lock key: tap to lock, tap again to release",
  "Off (default): the target stays only while you hold the key. Set the key in Esc > Key Bindings > AutoTarget "
  .. "(\"Keep my target\").",
  -156, function() return AT.DB().lockMode == "toggle" end, function(v) AT.Set("lockMode", v and "toggle" or "hold") end)
local lockNote = hpanel:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
lockNote:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", 28, -184)
lockNote:SetWidth(530)
lockNote:SetJustifyH("LEFT")
lockNote:SetText("While the lock is on, every ability keeps your current target, whatever you look at. "
  .. "Set the key in Esc > Key Bindings > AutoTarget.")

-- Per-ability rules: the abilities on your bars that AutoTarget acts on.
local rulesTitle = hpanel:CreateFontString(nil, "ARTWORK", "GameFontNormal")
rulesTitle:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", 0, -214)
rulesTitle:SetText("Per ability (this character)")
local rulesHelp = hpanel:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
rulesHelp:SetPoint("TOPLEFT", rulesTitle, "BOTTOMLEFT", 0, -4)
rulesHelp:SetWidth(560)
rulesHelp:SetJustifyH("LEFT")
rulesHelp:SetText("Automatic: the rule above. Never pick: the ability uses the target you chose (crowd control, "
  .. "taunts, interrupts). Always the one I look at: no stickiness. Click a button to change it. Also: "
  .. "/autotarget rule <spell name> auto | never | always")
AT.RULE_LABELS = { auto = "Automatic", never = "Never pick", always = "Always the one I look at" }
local NEXT_RULE = { auto = "never", never = "always", always = "auto" }
local ROWS, rows, page, items = 8, {}, 1, {}
local pageText = hpanel:CreateFontString("AutoTargetOptRulesPage", "ARTWORK", "GameFontHighlightSmall")
local function ShowRules()
  if InCombatLockdown() then return end   -- reads the bars and tooltips: out of combat
  items = AT.BarAbilities()
  local pages = math.max(1, math.ceil(#items / ROWS))
  if page > pages then page = pages end
  for i = 1, ROWS do
    local r, it = rows[i], items[(page - 1) * ROWS + i]
    if it then
      r.name:SetText(it.name .. (it.kind and "" or " (not on your bars)"))
      r.btn:SetText(AT.RULE_LABELS[it.rule] or it.rule)
      r.item = it
      r.name:Show(); r.btn:Show()
    else
      r.item = nil
      r.name:Hide(); r.btn:Hide()
    end
  end
  pageText:SetText(("%d / %d"):format(page, pages))
end
for i = 1, ROWS do
  local y = -262 - (i - 1) * 24
  local name = hpanel:CreateFontString(nil, "ARTWORK", "GameFontHighlight")
  name:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", 4, y - 4)
  name:SetWidth(300)
  name:SetJustifyH("LEFT")
  local btn = CreateFrame("Button", "AutoTargetOptRule" .. i, hpanel, "UIPanelButtonTemplate")
  btn:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", 320, y)
  btn:SetWidth(200)
  btn:SetHeight(20)
  btn:SetScript("OnClick", function(self)
    local it = rows[i].item
    if not it then return end
    local nxt = NEXT_RULE[it.rule] or "auto"
    AT.SetRule(it.key, nxt)
    ShowRules()
  end)
  rows[i] = { name = name, btn = btn }
end
pageText:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", 110, -262 - ROWS * 24 - 4)
local prevBtn = CreateFrame("Button", "AutoTargetOptRulesPrev", hpanel, "UIPanelButtonTemplate")
prevBtn:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", 4, -262 - ROWS * 24)
prevBtn:SetWidth(90); prevBtn:SetHeight(20); prevBtn:SetText("Previous")
prevBtn:SetScript("OnClick", function()
  if InCombatLockdown and InCombatLockdown() then return end
  if page > 1 then page = page - 1 end
  ShowRules()
end)
local nextBtn = CreateFrame("Button", "AutoTargetOptRulesNext", hpanel, "UIPanelButtonTemplate")
nextBtn:SetPoint("TOPLEFT", hsub, "BOTTOMLEFT", 170, -262 - ROWS * 24)
nextBtn:SetWidth(90); nextBtn:SetHeight(20); nextBtn:SetText("Next")
nextBtn:SetScript("OnClick", function()
  if InCombatLockdown and InCombatLockdown() then return end
  page = page + 1
  ShowRules()
end)
AT.OptionsShowRules = ShowRules

hpanel:SetScript("OnShow", function()
  if not AT.PlatesSupported() then
    friendNote:SetText("This game client has no nameplate unit tokens: heals go to the ally under the mouse, your "
      .. "friendly target, or you.")
    friendBtn:Hide()
  elseif not AT.FriendPlatesShown() then
    friendNote:SetText("Friendly nameplates are off: looking at an ally in the world finds nobody until they are shown.")
    friendBtn:Show()
  else
    friendNote:SetText("")
    friendBtn:Hide()
  end
  ShowRules()
end)
if InterfaceOptions_AddCategory then InterfaceOptions_AddCategory(hpanel) end

local function Open()
  if InterfaceOptionsFrame_OpenToCategory then
    InterfaceOptionsFrame_OpenToCategory(panel)
    InterfaceOptionsFrame_OpenToCategory(panel)   -- 3.3.5 needs two calls the first time
  end
end

SLASH_AUTOTARGET1 = "/autotarget"
SlashCmdList.AUTOTARGET = function(msg)
  local a, b, rest = (msg or ""):match("^%s*(%S*)%s*(%S*)%s*(.*)$")
  a, b = (a or ""):lower(), (b or ""):lower()
  if a == "on" or a == "off" then
    local ok, reason = AT.Set("enabled", a == "on")
    if reason == "failed" then
      AT.Print("Target automatically: not active (could not read action bars).")
    else
      AT.Print("Target automatically: " .. a)
    end
  elseif a == "attack" and (b == "on" or b == "off") then
    AT.Set("startAttack", b == "on")
    AT.Print("Also start auto attack: " .. b)
  elseif a == "clicks" and AT.CLICK_MODES[b] then
    -- auto (default): one click per key press, on the bar button's own edge.
    -- Manual override: down | up (always that edge), split | single (1.1.0 ways).
    AT.Set("clickMode", b)
    AT.Print("Click mode: " .. b)
  elseif a == "clicks" then
    AT.Print("Click mode now: " .. tostring(AT.DB().clickMode) .. ". /autotarget clicks auto | down | up | split | single")
  elseif a == "aim" then
    local c = (rest or ""):match("^(%S*)") or ""
    local cl = c:lower()
    if b == "on" or b == "off" then
      AT.Set("aim", b == "on")
      AT.Print("Aim at the enemy in the middle of the screen: " .. b
        .. (AT.PlatesSupported() and "" or " (not available on this client: no nameplate unit tokens)"))
      if b == "on" then AT.CheckPlatesShown(true) end
    elseif b == "size" then
      local v = tonumber(c)
      if v and v > 1 then v = v / 100 end        -- "18" = 18 %
      if v and v >= AT.AIM_SIZE_MIN and v <= AT.AIM_SIZE_MAX then
        v = floor(v * 100 + 0.5) / 100
        AT.Set("aimSize", v)
        AT.Print(("Aim circle size: %.2f of the screen height"):format(v))
      else
        AT.Print(("Aim size: a number from %.2f to %.2f (or %d to %d percent)."):format(AT.AIM_SIZE_MIN,
          AT.AIM_SIZE_MAX, AT.AIM_SIZE_MIN * 100, AT.AIM_SIZE_MAX * 100))
      end
    elseif b == "nearest" and (cl == "on" or cl == "off") then
      AT.Set("aimNearest", cl == "on")
      AT.Print("Nearest enemy if nobody is in my aim: " .. cl)
    elseif b == "who" then
      AT.AimWho(c ~= "" and c or nil)
    elseif b == "plates" then
      AT.TurnOnPlates()
    else
      local db = AT.DB()
      AT.Print(("aim=%s size=%.2f nearest=%s. Commands: /autotarget aim on | off | size N | who [label] | nearest on|off | plates")
               :format(tostring(db.aim), db.aimSize, tostring(db.aimNearest)))
    end
  elseif a == "switch" and (b == "on" or b == "off") then   -- 1.2.0
    AT.Set("switch", b == "on")
    AT.Print("Switch to the enemy I look at: " .. b .. (b == "off" and " (a living enemy target is always kept)" or ""))
  elseif a == "switch" then
    AT.Print("Switch to the enemy I look at: " .. (AT.DB().switch and "on" or "off") .. ". /autotarget switch on | off")
  elseif a == "fight" and (b == "on" or b == "off") then   -- 1.3.0
    AT.Set("fight", b == "on")
    AT.Print("Prefer enemies that are fighting me: " .. b)
    if b == "on" and AT.ProbeFightSignal() == "broken" then   -- 1.4.1
      AT.Print("Not available on this client: it does not tell a monster's own target, so nothing changes.")
    end
  elseif a == "fight" and b == "weight" then
    local v = tonumber((rest or ""):match("^(%S*)"))
    if v and v > 1 then v = v / 100 end
    if v and v >= AT.FIGHT_WEIGHT_MIN and v <= AT.FIGHT_WEIGHT_MAX then
      v = floor(v * 100 + 0.5) / 100
      AT.Set("fightWeight", v)
      AT.Print(("A bystander must be nearer the middle by %.2f of the screen height."):format(v))
    else
      AT.Print(("Weight: a number from %.2f to %.2f (or %d to %d percent)."):format(AT.FIGHT_WEIGHT_MIN,
        AT.FIGHT_WEIGHT_MAX, AT.FIGHT_WEIGHT_MIN * 100, AT.FIGHT_WEIGHT_MAX * 100))
    end
  elseif a == "fight" then
    local db = AT.DB()
    AT.Print(("Prefer enemies that are fighting me: %s, weight %.2f. /autotarget fight on | off | weight N")
             :format(db.fight and "on" or "off", db.fightWeight))
  elseif a == "preview" then   -- 1.3.0
    local c = ((rest or ""):match("^(%S*)") or ""):lower()
    if b == "on" or b == "off" then
      AT.Set("preview", b == "on")
      AT.Print("Show the enemy that will be targeted: " .. b)
    elseif b == "combat" and (c == "on" or c == "off") then
      AT.Set("previewCombat", c == "on")
      AT.Print("Preview only in combat: " .. c)
    elseif b == "size" or b == "alpha" then
      local v = tonumber(c)
      local lo, hi = AT.PREVIEW_SIZE_MIN, AT.PREVIEW_SIZE_MAX
      if b == "alpha" then lo, hi = AT.PREVIEW_ALPHA_MIN, 1 end
      if v and v > hi and v <= hi * 100 then v = v / 100 end
      if v and v >= lo and v <= hi then
        v = floor(v * 10 + 0.5) / 10
        AT.Set(b == "size" and "previewSize" or "previewAlpha", v)
        AT.Print(("Preview %s: %.1f"):format(b, v))
      else
        AT.Print(("Preview %s: a number from %.1f to %.1f."):format(b, lo, hi))
      end
    elseif b == "ally" and (c == "on" or c == "off") then   -- 1.4.0
      AT.Set("previewAlly", c == "on")
      AT.Print("Show the ally that will be healed: " .. c)
    elseif b == "check" and (c == "on" or c == "off") then
      if AT.PreviewCheckSet(c == "on") then AT.Print(AT.PreviewCheckLine()) end
    elseif b == "check" then
      AT.Print(AT.PreviewCheckLine())
    else
      local db = AT.DB()
      AT.Print(("preview=%s combat only=%s size=%.1f opacity=%.1f. Commands: /autotarget preview on | off | combat on|off | size N | alpha N | check on|off")
               :format(tostring(db.preview), tostring(db.previewCombat), db.previewSize, db.previewAlpha))
    end
  elseif a == "heal" then   -- 1.4.0
    local c = ((rest or ""):match("^(%S*)") or ""):lower()
    if b == "on" or b == "off" then
      local hinted = AT.FriendPlatesHinted()
      AT.Set("heal", b == "on")
      AT.Print("Heals go to the ally I look at: " .. b)
      if b == "on" and hinted then AT.CheckFriendPlatesShown(true) end   -- the first time, AT.Apply already said it
    elseif b == "self" and (c == "on" or c == "off") then
      AT.Set("selfCast", c == "on")
      AT.Print("With nobody in my aim, heal myself: " .. c)
    elseif b == "plates" then
      AT.TurnOnFriendPlates()
    else
      local db = AT.DB()
      AT.Print(("heal=%s self=%s ally marker=%s. Commands: /autotarget heal on | off | self on|off | plates")
               :format(tostring(db.heal), tostring(db.selfCast), tostring(db.previewAlly)))
    end
  elseif a == "lock" then   -- 1.4.0
    if b == "hold" or b == "toggle" then
      AT.Set("lockMode", b)
      AT.Print("Lock key: " .. (b == "hold" and "keeps the target while held" or "tap to lock, tap again to release"))
    else
      AT.Print(("Lock key mode: %s, locked now: %s. /autotarget lock hold | toggle (the key: Esc > Key Bindings > AutoTarget)")
               :format(AT.DB().lockMode, tostring(AT.IsLocked())))
    end
  elseif a == "rule" then   -- 1.4.0: /autotarget rule <spell name> auto|never|always
    local body = (msg or ""):match("^%s*%S+%s*(.-)%s*$") or ""
    local name, mode = body:match("^(.-)%s+(%S+)$")
    mode = mode and mode:lower()
    if name and name ~= "" and (mode == "auto" or mode == "never" or mode == "always") then
      AT.SetRule(name, mode)
      AT.Print(("%s: %s"):format(name, AT.RULE_LABELS[mode]))
      if AT.OptionsShowRules then AT.OptionsShowRules() end
    else
      local n = 0
      for k, v in pairs(AT.CharDB().rules) do AT.Print(("  %s: %s"):format(k, AT.RULE_LABELS[v] or v)); n = n + 1 end
      AT.Print(("%d rule(s). /autotarget rule <spell name> auto | never | always"):format(n))
    end
  elseif a == "check" then
    AT.Check()
  elseif a == "probe" then   -- 1.4.1
    AT.Probe()
  elseif a == "who" then
    AT.Who(b ~= "" and b or nil)
  elseif a == "options" or a == "config" then
    Open()
  else
    local db = AT.DB()
    AT.Print(("on=%s, attack=%s, aim=%s, switch=%s, fight=%s, preview=%s, heal=%s, lock=%s. Commands: /autotarget on | off | attack on|off | aim ... | switch on|off | fight ... | preview ... | heal ... | lock hold|toggle | rule ... | check | probe | who | options")
             :format(tostring(db.enabled), tostring(db.startAttack), tostring(db.aim), tostring(db.switch),
                     tostring(db.fight), tostring(db.preview), tostring(db.heal), tostring(db.lockMode)))
  end
end
