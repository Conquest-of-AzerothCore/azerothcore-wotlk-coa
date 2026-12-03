-- Rule.lua - the auto-target rule: macro text, secure snippets, and the
-- "is this button's content harmful?" decision. No frames are made here, so
-- the offline test harness (tests/run.lua) can load this file alone.
--
-- The rule, pressed on a harmful ability:
--   1. you have a living hostile target   -> keep it
--   2. else an enemy under the mouse / crosshair (alive) -> target it
--   3. else (1.1, client with nameplate unit tokens) the living enemy whose
--      nameplate is nearest the aim point (screen centre; for the pointer-aimed
--      button: the pointer), inside the aim circle -> target it
--   4. else the game's own "nearest enemy" pick (/targetenemy), unless the
--      option "nearest if nobody is in my aim" is off
--   then the real ability is pressed as before.
-- Helpful spells, self buffs, mounts, macros, potions: pressed exactly as before.
-- 1.1.1: a spell that both heals and harms (Holy Shock, Penance) keeps a living
-- friendly target: the pick runs only when the target is not one
-- (/click [nohelp][dead] ...). Pure harmful spells: unchanged.
-- 1.1.1: each real bar button is clicked exactly once per key press, on the
-- edge (key down or key up) it is registered for (see KEY_SNIPPET).
-- 1.2.0: "the enemy I am looking at wins" (option "Switch to the enemy I look
-- at", default on; off = the 1.1 rule above, exactly). With it on:
--   1. a living enemy under the pointer / crosshair (pointer on the screen) -> it
--   2. a living enemy target whose nameplate is inside the aim circle -> kept,
--      unless another enemy is nearer the aim point by more than the
--      stickiness margin (AT.STICK_MARGIN of the screen height) -> that one
--   3. a living enemy target NOT inside the aim circle (outside it, off the
--      screen, no nameplate, or its nameplate is not known) and an enemy inside
--      the circle -> the enemy inside the circle (nearest the aim point)
--   4. nobody inside the circle: the target is kept when its nameplate is on
--      the screen (or not known); when it is NOT on the screen -> the nearest
--      enemy if "nearest if nobody is in my aim" is on, else kept
--   5. no target, a dead one, a friendly one, your own minion, anything you
--      cannot attack, or one the game refused for the last press (out of range,
--      not in line of sight, facing, invalid target: seen out of combat) ->
--      the enemy in the aim circle, else the nearest (by option)
-- 1.3.0: (a) "Prefer enemies that are fighting me" (default on): when enemies
-- are compared (who is nearest the aim, does another one beat my target), an
-- enemy that is not fighting my side counts AT.FIGHT_WEIGHT of the screen height
-- farther (see CHOOSE_SNIPPET). Nobody fighting, or the option off = 1.2.0.
-- (b) "Show the enemy that will be targeted" (Mirror.lua, Preview.lua): insecure
-- code runs this file's CHOOSE_SNIPPET text itself and draws a marker; it never
-- changes what a press does.
-- 1.4.0: (a) "Heals go to the ally I look at": a helpful-only spell (slot kind 3,
-- a resurrection: kind 4) is cast through our own secure button on the ally
-- the chooser HELP_CHOOSE_SNIPPET picks (the ally under the pointer, else your
-- friendly target while it is in the aim, else the friendly nameplate nearest
-- the aim point, else yourself by option), WITHOUT changing your target.
-- (b) Per-ability rules (per character): "never pick" (kind 0: pressed as
-- before) and "always the one I look at" (kind + 10: no stickiness).
-- (c) A hold-to-lock key: header attribute "lock" (set by a secure button on
-- key down / up) makes every chooser keep the current target.
-- Every new option off = 1.3.0.
-- 1.4.2: (a) in combat the remembered target plate is not proven to be the target (a change by Tab or a
-- click is not seen in combat): a remembered enemy inside the aim circle is TARGETED AGAIN by its plate
-- (the stickiness margin kept), instead of "keep"; (b) the mouse-over counts only when the pointer moved
-- since the last press (header pmx / pmy / pmo): a parked or frozen pointer never chooses, and unmoved
-- after a mouse-over pick the target is kept; (c) after a refusal the chooser never goes straight back to
-- the enemy it just left for a refusal (atRP, published as "memref"). Everything else follows 1.4.1.
-- 1.4.3: a press that took the enemy under the
-- pointer, then a target changed by hand (unseen in combat), then a press with the pointer unmoved KEPT the
-- hand-made target. A pointer pick is no longer taken as proof of what the target is now: in combat (where a
-- change by hand is never seen) the press runs the aim rule instead of that "keep" (the remembered pick is
-- "unknown"); out of combat the insecure side (AutoTarget.lua AT.ForgetPointerPick, with UnitIsUnit) ends the
-- pick as soon as the target is not the unit under the pointer, so the "keep" only keeps the pick itself. Not
-- "take the mouse-over again": a parked pointer over two monsters would flicker again. Everything else follows 1.4.2.
-- Lua 5.1, WoW 3.3.5 API only.

AutoTarget = AutoTarget or {}
local AT = AutoTarget

AT.VERSION = "1.5.2"
AT.FIGHT_WEIGHT_DEFAULT = 0.10             -- 1.3.0: a bystander must be this much nearer the aim to win
AT.FIGHT_WEIGHT_MIN, AT.FIGHT_WEIGHT_MAX = 0.00, 0.30
AT.STICK_MARGIN = 0.06                     -- 1.2.0: keep the target in the aim unless another is this much nearer
AT.PREVIEW_SIZE_MIN, AT.PREVIEW_SIZE_MAX = 0.5, 2.0     -- 1.3.0: preview marker size (1 = normal)
AT.PREVIEW_ALPHA_MIN, AT.PREVIEW_ALPHA_DEFAULT = 0.2, 0.9  -- 1.3.0: preview marker opacity
AT.PREVIEW_INTERVAL = 0.1                  -- 1.3.0: seconds between two preview choices (10 a second)
AT.PICK_BUTTON = "AutoTargetPick"          -- the secure button that runs the rule (aim = screen centre)
AT.PICK_PAD_BUTTON = "AutoTargetPickPad"   -- same rule, aim = the pointer
AT.PICK_ALWAYS_BUTTON = "AutoTargetPickAlways"        -- 1.4.0: rule "always the one I look at" (no stickiness)
AT.PICK_PAD_ALWAYS_BUTTON = "AutoTargetPickPadAlways" -- 1.4.0: same, aim = the pointer
AT.HELP_KEY_BUTTON = "AutoTargetHelpKey"   -- 1.4.0: casts a key's helpful action on the chosen ally
AT.HELP_PAD_PREFIX = "AutoTargetHelpPad"   -- 1.4.0: one per helpful spell of a pointer-aimed slot
AT.MAX_HELP_PAD = 60
AT.LOCK_BUTTON = "AutoTargetLock"          -- 1.4.0: hold-to-lock key (or toggle by option)
AT.LOCK_TAP_BUTTON = "AutoTargetLockTap"   -- 1.4.0: a tap toggles the lock (for a key that only taps)
AT.MAX_SLOT = 120                          -- action slots above this (vehicle / possess pages) are never touched
AT.MAX_PLATES = 60                         -- plate frames remembered (the client reuses its plate frames)
AT.AIM_SIZE_DEFAULT = 0.18                 -- aim circle radius, fraction of the screen height
AT.AIM_SIZE_MIN, AT.AIM_SIZE_MAX = 0.05, 0.40
AT.AIM_Y_WEIGHT = 0.5                      -- vertical offsets count half (plates sit above heads and stack upwards)

-- Macro text for a choice made by the secure chooser (CHOOSE_SNIPPET).
-- tok: "keep" | "mouseover" | "nameplateN" | "nearest" | "next" | "none"
-- 1.2.0: "next" = the nearest enemy while a living enemy target is held (its
-- nameplate is not on the screen, or the game refused it): /targetenemy
-- without conditions, so it leaves that target.
-- startAttack: add /startattack; fallback: add the /targetenemy safety line
-- after a chosen unit. "" = nothing to run. The secure PICK_SNIPPET builds the
-- very same text (tests/run.lua checks both agree).
function AT.MacroFor(tok, startAttack, fallback)
  local t = ""
  if tok == "mouseover" or (type(tok) == "string" and tok:match("^nameplate%d+$")) then
    t = "/target [target=" .. tok .. ",harm,nodead]"
    if fallback then t = t .. "\n/targetenemy [noharm][dead]" end
  elseif tok == "nearest" then
    t = "/targetenemy [noharm][dead]"
  elseif tok == "next" then
    t = "/targetenemy"
  end
  if startAttack and tok ~= "none" and tok ~= nil then
    if t ~= "" then t = t .. "\n" end
    t = t .. "/startattack [harm,nodead]"
  end
  return t
end

-- Line put in front of an ability (slots of another add-on may use the pointer-aimed pick button).
-- dual = the spell also helps (1.1.1): pick only without a living friendly target.
function AT.PrefixLine(button, dual)
  return "/click " .. (dual and "[nohelp][dead] " or "") .. (button or AT.PICK_BUTTON) .. "\n"
end

---------------------------------------------------------------------------
-- Secure snippets (run by the game's restricted code: work in combat).
-- Only functions of the 3.3.5 restricted environment are used:
-- UnitExists, UnitIsDead, PlayerCanAttack, IsModifiedClick,
-- GetActionBarPage, GetBonusBarOffset, newtable, tinsert, strmatch, format,
-- tonumber, type, frame handle methods (GetAttribute, GetFrameRef, GetRect,
-- GetEffectiveScale, IsProtected, IsVisible, GetChildList, GetMousePosition)
-- and control:RunAttribute.
-- RestrictedExecution.lua refuses any snippet that contains the word
-- "f-u-n-c-t-i-o-n" or a curly brace, even in a comment: keep them out.
---------------------------------------------------------------------------

-- The chooser: header attribute "at-choose", run with control:RunAttribute
-- (self = the header). Arguments: aimAt ("centre" | "pointer"), verbose.
-- Returns tok, why, list (list only when verbose).
-- Plates are read from (a) the pool of plate frame references p1..pN made out
-- of combat as plates appear, and (b) the protected children of WorldFrame
-- when the WorldFrame handle is usable (always out of combat; in combat only
-- if WorldFrame counts as protected), which also finds a plate frame first
-- created during combat. A plate counts when it is protected, shown, its
-- "unit" attribute is a nameplateN token of a living attackable unit, and its
-- reference point (centre x, bottom y) is on the screen.
-- 1.2.0: this is the 1.1 chooser, kept word for word as header attribute
-- "at-choose11"; the 1.2.0 chooser (below) hands over to it when the option
-- "Switch to the enemy I look at" is off (header attribute sw ~= 1).
AT.CHOOSE11_SNIPPET = [=[
  local aimAt, verbose = ...
  if UnitExists("target") and PlayerCanAttack("target") and not UnitIsDead("target") then
    return "keep", "you have a living enemy target", ""
  end
  if UnitExists("mouseover") and PlayerCanAttack("mouseover") and not UnitIsDead("mouseover") then
    return "mouseover", "a living enemy is under the pointer or crosshair", ""
  end
  local miss = "none"
  if self:GetAttribute("fb") == 1 then miss = "nearest" end
  if self:GetAttribute("aim") ~= 1 then
    return miss, "aim is off or not available on this client", ""
  end
  local scr = self:GetFrameRef("screen")
  local sl, sb, sw, sh
  if scr then sl, sb, sw, sh = scr:GetRect() end
  if not sw or sw <= 0 or not sh or sh <= 0 then
    return miss, "screen size unknown", ""
  end
  local se = scr:GetEffectiveScale()
  local L, B, W, H = sl * se, sb * se, sw * se, sh * se
  local fx, fy = 0.5, 0.5
  if aimAt == "pointer" then
    local mx, my = scr:GetMousePosition()
    if mx and my then fx, fy = mx, my end
  end
  local ax, ay = L + W * fx, B + H * fy
  local rad = tonumber(self:GetAttribute("aimsize")) or 0.18
  local yw = tonumber(self:GetAttribute("aimyw")) or 0.5
  local cands = newtable()
  local np = tonumber(self:GetAttribute("np")) or 0
  for i = 1, np do
    local p = self:GetFrameRef("p" .. i)
    if p then tinsert(cands, p) end
  end
  local world = self:GetFrameRef("world")
  local walked = 0
  if world and world:IsProtected() then
    world:GetChildList(cands)
    walked = 1
  end
  local done = newtable()
  local best, bestd = nil, nil
  local seen, nDead, nFriend, nOff, nFar = 0, 0, 0, 0, 0
  local list = ""
  for i = 1, #cands do
    local p = cands[i]
    if p and not done[p] and p:IsProtected() and p:IsVisible() then
      done[p] = true
      local u = p:GetAttribute("unit")
      if type(u) == "string" and strmatch(u, "^nameplate%d+$") and UnitExists(u) then
        seen = seen + 1
        if UnitIsDead(u) then
          nDead = nDead + 1
          if verbose then list = list .. " " .. u .. ":dead" end
        elseif not PlayerCanAttack(u) then
          nFriend = nFriend + 1
          if verbose then list = list .. " " .. u .. ":friendly" end
        else
          local l, b, w, h = p:GetRect()
          if l and b and w then
            local e = p:GetEffectiveScale()
            local x, y = (l + w / 2) * e, b * e
            if x < L or x > L + W or y < B or y > B + H then
              nOff = nOff + 1
              if verbose then list = list .. " " .. u .. ":offscreen" end
            else
              local dx, dy = x - ax, (y - ay) * yw
              local d = ((dx * dx + dy * dy) ^ 0.5) / H
              if verbose then list = list .. " " .. u .. format(":%.2f", d) end
              if d > rad then
                nFar = nFar + 1
              elseif not bestd or d < bestd or (d == bestd and tonumber(strmatch(u, "%d+")) < tonumber(strmatch(best, "%d+"))) then   -- 1.4.1: ties -> lower token
                best, bestd = u, d
              end
            end
          end
        end
      end
    end
  end
  local counts = format("%d plates (%d dead, %d friendly, %d off screen, %d outside the circle; world walk %d)",
                        seen, nDead, nFriend, nOff, nFar, walked)
  if best then
    return best, format("nearest the aim: %.2f of the screen height (circle %.2f); ", bestd, rad) .. counts, list
  end
  if miss == "nearest" then
    return "nearest", "nobody in the aim circle, nearest enemy: " .. counts, list
  end
  return "none", "nobody in the aim circle, nearest is off: " .. counts, list
]=]

-- 1.2.0 chooser: "the enemy I am looking at wins" (rule at the top of this file).
-- Header attribute "at-choose", run with control:RunAttribute (self = header).
-- Arguments: aimAt ("centre" | "pointer"), verbose, dry (dry = "/autotarget aim
-- who" and the 1.3.0 preview: nothing is remembered or cleared).
-- Which nameplate carries the current target: the restricted environment of
-- 3.3.5 has no UnitIsUnit, no UnitGUID, no range or line-of-sight test and no
-- frame GetAlpha (RestrictedEnvironment.lua, RestrictedFrames.lua line 173), so
-- the snippet cannot ask. It REMEMBERS it, in the header's own restricted
-- environment (its globals atTP / atTS / atGen live as long as the header):
--  * out of combat, AutoTarget.lua finds the target's plate with UnitIsUnit and
--    writes it as frame reference "tp" + attribute "tstate" ("plate" | "noplate"
--    | "none") and bumps "tgen"; the snippet adopts that when tgen changed;
--  * in combat, every choice this snippet makes updates the memory itself
--    (a nameplate it targets = known; mouse-over / nearest = "unknown").
-- A target the player changes in combat by Tab or a click is not seen until
-- combat ends: the memory may then name the old plate (limit, documented).
-- Attribute "nokeep" = 1: the game refused the current target after the last
-- press (out of range, line of sight, facing, invalid target; set out of
-- combat only by AutoTarget.lua); cleared here when the snippet takes another.
--
-- 1.3.0 (item 5, option "Prefer enemies that are fighting me", header "pf" = 1,
-- weight "pfw"): an enemy whose own target is a living unit the player can
-- assist (the player, his minions, his party, any friendly unit) counts as
-- "fighting my side"; while the player (or his pet) is in combat
-- (PlayerInCombat), any other enemy (a bystander) counts its distance to the
-- aim point pfw (fraction of the screen height) FARTHER when enemies are
-- ranked and when one is weighed against the held target. The held target
-- itself never gets that handicap (the player chose it), and out of combat
-- nothing changes (= 1.2.0). The aim circle itself is not changed: who is
-- inside is decided by the real distance. The only signal the
-- restricted environment gives for it: UnitExists / PlayerCanAssist / UnitIsDead
-- on the token "nameplateNtarget" (no unit "combat" conditional exists in
-- 3.3.5; no UnitAffectingCombat, no UnitThreatSituation in secure code). With
-- "pf" off every line below gives exactly the 1.2.0 result (tests aim13.lua).
-- With "pf" on and "sw" off: the 1.1 order (keep a living enemy target, then
-- the mouse-over, then the plates) with the same ranking.
-- 1.3.0 (item 1, the preview): the very same text is also run by insecure code
-- (Mirror.lua) to show which enemy the next press takes. For that copy to stay
-- in step with this one, a real press publishes what the snippet now remembers:
-- header attributes "memtok" (the token of the remembered plate at that moment,
-- "" = not known), "memgen" (the tgen adopted) and "memn" (a counter).
-- 1.4.0: 4th argument "always" (per-ability rule "always the one I look at",
-- passed by the pick buttons AutoTargetPickAlways / AutoTargetPickPadAlways):
-- the 1.2.0 rule runs even with "switch" off, with a stickiness margin of 0.
-- Header attribute "lock" = 1 (the hold-to-lock key is held, or toggled on):
-- a living enemy target is kept, whatever is looked at; with none, the normal
-- rule runs (a lock has nothing to keep). With always false and lock 0 every
-- line gives the 1.3.0 result (tests aim14.lua).
AT.CHOOSE_SNIPPET = [=[
  local aimAt, verbose, dry, always = ...
  local pf = self:GetAttribute("pf") == 1
  if self:GetAttribute("sw") ~= 1 and not pf and not always then
    return control:RunAttribute("at-choose11", aimAt, verbose)
  end
  local old = self:GetAttribute("sw") ~= 1 and not always
  local pfw = 0
  local inFight = PlayerInCombat()   -- 1.4.2
  if pf and inFight then pfw = tonumber(self:GetAttribute("pfw")) or 0.1 end
  if not old then
    local g = self:GetAttribute("tgen")
    if g ~= atGen then
      atGen = g
      atTS = self:GetAttribute("tstate") or "unknown"
      atTP = nil
      if atTS == "plate" then
        atTP = self:GetFrameRef("tp")
        if not atTP then atTS = "unknown" end
      end
    end
  end
  local tgtOK = UnitExists("target") and PlayerCanAttack("target") and not UnitIsDead("target")
  if tgtOK and self:GetAttribute("lock") == 1 then
    return "keep", "locked: your living enemy target is kept while the lock is on", ""
  end
  if old and tgtOK then
    return "keep", "you have a living enemy target", ""
  end
  local refused = tgtOK and self:GetAttribute("nokeep") == 1
  local keepable = tgtOK and not refused
  if not dry and not refused and atRP then   -- 1.4.2: a press the game did not refuse: back and forth is over
    atRP = nil
    self:SetAttribute("memref", "")
    self:SetAttribute("memn", (tonumber(self:GetAttribute("memn")) or 0) + 1)
  end
  local scr = self:GetFrameRef("screen")
  local tok, why, newTP = nil, nil, nil
  local px, py
  if scr then px, py = scr:GetMousePosition() end
  local moved, lmo, moIdle = false, false, false
  if not old then   -- 1.4.2: the pointer at the last press, and whether that press took the mouse-over
    local lx, ly = self:GetAttribute("pmx"), self:GetAttribute("pmy")
    moved = (px and py and lx and ly and (px - lx) * (px - lx) + (py - ly) * (py - ly) > 0.000016) and true or false
    lmo = self:GetAttribute("pmo") == 1
    if not dry then
      self:SetAttribute("pmx", px)
      self:SetAttribute("pmy", py)
      self:SetAttribute("pmo", 0)
    end
  end
  if UnitExists("mouseover") and PlayerCanAttack("mouseover") and not UnitIsDead("mouseover") then
    if old then
      return "mouseover", "a living enemy is under the pointer or crosshair", ""
    end
    if px and py then
      if moved then   -- 1.4.2: only a pointer moved since the last press steers the pick
        tok, why = "mouseover", "a living enemy is under the pointer or crosshair"
        if not dry then self:SetAttribute("pmo", 1) end
      elseif lmo and keepable and not inFight then   -- 1.4.3: out of combat only (AutoTarget.lua ends it on a hand change)
        if not dry then self:SetAttribute("pmo", 1) end
        return "keep", "keep: you took your target under the pointer and the pointer has not moved since", ""
      else
        moIdle = true   -- 1.4.2: kept as the last choice, before the game's nearest (below)
      end
    end
  end
  local miss = "none"
  if self:GetAttribute("fb") == 1 then miss = "nearest" end
  local list = ""
  if not tok and self:GetAttribute("aim") ~= 1 then
    if keepable then
      return "keep", "you have a living enemy target (aim is off or not available on this client)", ""
    end
    tok, why = miss, "aim is off or not available on this client"
    if refused and miss == "nearest" then tok, why = "next", "the game refused your target; aim is off: nearest enemy" end
  end
  local sl, sb, sw, sh
  if not tok then
    if scr then sl, sb, sw, sh = scr:GetRect() end
    if not sw or sw <= 0 or not sh or sh <= 0 then
      if keepable then return "keep", "you have a living enemy target (screen size unknown)", "" end
      tok, why = miss, "screen size unknown"
      if refused and miss == "nearest" then tok = "next" end
    end
  end
  if old and tok then
    return tok, why, ""
  end
  if not tok then
    local se = scr:GetEffectiveScale()
    local L, B, W, H = sl * se, sb * se, sw * se, sh * se
    local fx, fy = 0.5, 0.5
    if aimAt == "pointer" then
      local mx, my = scr:GetMousePosition()
      if mx and my then fx, fy = mx, my end
    end
    local ax, ay = L + W * fx, B + H * fy
    local rad = tonumber(self:GetAttribute("aimsize")) or 0.18
    local yw = tonumber(self:GetAttribute("aimyw")) or 0.5
    local margin = tonumber(self:GetAttribute("stick")) or 0.06
    if always then margin = 0 end
    local tSt = "none"
    local tOn, tIn, dT = false, false, nil
    local memOnly, tU = false, nil   -- 1.4.2
    if tgtOK then
      tSt = atTS or "unknown"
      if tSt == "plate" then
        local p = atTP
        tSt = "offscreen"
        memOnly = inFight   -- 1.4.2: in combat a target changed by hand is not seen: the plate is only remembered
        if p and p:IsProtected() and p:IsVisible() then
          local u = p:GetAttribute("unit")
          if type(u) == "string" and strmatch(u, "^nameplate%d+$") and UnitExists(u) then
            if UnitIsDead(u) or not PlayerCanAttack(u) then
              tSt = "unknown"
            else
              tU = u   -- 1.4.2
              local l, b, w, h = p:GetRect()
              if l and b and w then
                local e = p:GetEffectiveScale()
                local x, y = (l + w / 2) * e, b * e
                if x >= L and x <= L + W and y >= B and y <= B + H then
                  local dx, dy = x - ax, (y - ay) * yw
                  dT = ((dx * dx + dy * dy) ^ 0.5) / H
                  tSt, tOn, tIn = "plate", true, dT <= rad
                end
              end
            end
          end
        end
      elseif tSt ~= "noplate" then
        tSt = "unknown"
      end
      if tSt ~= "plate" and tSt ~= "offscreen" then memOnly = false end   -- 1.4.2
    end
    local cands = newtable()
    local np = tonumber(self:GetAttribute("np")) or 0
    for i = 1, np do
      local p = self:GetFrameRef("p" .. i)
      if p then tinsert(cands, p) end
    end
    local world = self:GetFrameRef("world")
    local walked = 0
    if world and world:IsProtected() then
      world:GetChildList(cands)
      walked = 1
    end
    local done = newtable()
    local best, bestd, bests, bestP = nil, nil, nil, nil
    local seen, nDead, nFriend, nOff, nFar, nFight = 0, 0, 0, 0, 0, 0
    for i = 1, #cands do
      local p = cands[i]
      if p and not done[p] and p:IsProtected() and p:IsVisible() then
        done[p] = true
        local u = p:GetAttribute("unit")
        if type(u) == "string" and strmatch(u, "^nameplate%d+$") and UnitExists(u) then
          seen = seen + 1
          if UnitIsDead(u) then
            nDead = nDead + 1
            if verbose then list = list .. " " .. u .. ":dead" end
          elseif not PlayerCanAttack(u) then
            nFriend = nFriend + 1
            if verbose then list = list .. " " .. u .. ":friendly" end
          else
            local l, b, w, h = p:GetRect()
            if l and b and w then
              local e = p:GetEffectiveScale()
              local x, y = (l + w / 2) * e, b * e
              if x < L or x > L + W or y < B or y > B + H then
                nOff = nOff + 1
                if verbose then list = list .. " " .. u .. ":offscreen" end
              else
                local dx, dy = x - ax, (y - ay) * yw
                local d = ((dx * dx + dy * dy) ^ 0.5) / H
                local s = d
                local fight = false
                if pf then
                  local ut = u .. "target"
                  fight = UnitExists(ut) and PlayerCanAssist(ut) and not UnitIsDead(ut)
                  if fight then nFight = nFight + 1 else s = d + pfw end
                end
                local mine = tSt == "plate" and p == atTP and not (memOnly and keepable and tIn)   -- 1.4.2: it competes
                if verbose then
                  list = list .. " " .. u .. format(":%.2f", d) .. (mine and ":target" or "")
                  if fight then list = list .. ":fighting" end
                end
                if d > rad then
                  nFar = nFar + 1
                elseif not mine and (not bests or s < bests or (s == bests and tonumber(strmatch(u, "%d+")) < tonumber(strmatch(best, "%d+")))) then   -- 1.4.1: ties -> lower token
                  best, bestd, bests, bestP = u, d, s, p
                end
              end
            end
          end
        end
      end
    end
    local counts = format("%d plates (%d dead, %d friendly, %d off screen, %d outside the circle; world walk %d)",
                          seen, nDead, nFriend, nOff, nFar, walked)
    if pf then
      counts = counts .. format("; %d fighting your side, a bystander counts %.2f farther", nFight, pfw)
    end
    local tWhere = "your target is not on the screen"
    if tSt == "plate" then
      tWhere = format("your target is outside the aim circle (%.2f, circle %.2f)", dT, rad)
    elseif tSt == "noplate" then
      tWhere = "your target has no nameplate on the screen"
    elseif tSt == "unknown" then
      tWhere = "your target's nameplate is not known (chosen in combat by Tab, a click or the nearest pick)"
    end
    if keepable and memOnly and tIn and tU then   -- 1.4.2: in combat the plate is only remembered
      if bestP == atTP or not best or bests + margin >= dT then   -- as 1.4.1's keep: its own distance, never weighted
        tok, why = tU, format("in combat: the remembered enemy is in the aim circle (%.2f, circle %.2f), nobody nearer by more than %.2f: targeted again; ",
                              dT, rad, margin) .. counts
        newTP = atTP
      else
        tok, why = best, format("switch: another enemy is nearer the aim (%.2f) than the remembered one (%.2f) by more than %.2f; ",
                                bestd, dT, margin) .. counts
        newTP = bestP
      end
    elseif keepable and tIn then
      if best and bests + margin < dT then
        tok, why = best, format("switch: another enemy is nearer the aim (%.2f) than your target (%.2f) by more than %.2f; ",
                                bestd, dT, margin) .. counts
        newTP = bestP
      else
        local other = ""
        if best then other = format(", another enemy at %.2f is not nearer by more than %.2f", bestd, margin) end
        return "keep", format("keep: your target is in the aim circle (%.2f, circle %.2f)", dT, rad) .. other .. "; " .. counts, list
      end
    elseif keepable then
      if best then
        tok, why = best, format("switch: %s, the enemy nearest the aim is at %.2f; ", tWhere, bestd) .. counts
        newTP = bestP
      elseif tSt == "plate" then
        return "keep", "keep: your target is on the screen and nobody else is in the aim circle; " .. counts, list
      elseif tSt == "unknown" then
        return "keep", "keep: nobody is in the aim circle and " .. tWhere .. "; " .. counts, list
      elseif miss == "nearest" then
        tok, why = "next", "nearest: " .. tWhere .. " and nobody is in the aim circle; " .. counts
      else
        return "keep", "keep: " .. tWhere .. ", nobody is in the aim circle, nearest is off; " .. counts, list
      end
    else
      local whyT = "no living enemy target"
      if refused then whyT = "the game refused your target after the last press" end
      if refused and best and bestP == atRP then   -- 1.4.2: never straight back to the enemy just left for a refusal
        return "keep", "keep: the game refused your target, and the enemy nearest the aim was left for the same reason just before; " .. counts, list
      end
      if best then
        tok, why = best, format("%s; nearest the aim: %.2f of the screen height (circle %.2f); ", whyT, bestd, rad) .. counts
        newTP = bestP
      elseif miss == "nearest" then
        tok, why = "nearest", whyT .. ", nobody in the aim circle, nearest enemy: " .. counts
        if refused then tok = "next" end
      else
        tok, why = "none", whyT .. ", nobody in the aim circle, nearest is off: " .. counts
      end
    end
    if old then
      return tok, why, list
    end
  end
  if moIdle and (tok == "nearest" or tok == "next" or tok == "none") then   -- 1.4.2: nobody in the aim circle
    tok, why, newTP = "mouseover", "nobody in the aim circle: the enemy under the pointer or crosshair (it has not moved)", nil
    if not dry then self:SetAttribute("pmo", 1) end
  end
  if not dry and tok ~= "none" then
    if refused and newTP and atTS == "plate" and atTP and atTP ~= newTP then   -- 1.4.2: left for a refusal
      atRP = atTP
      self:SetAttribute("memref", atTP:GetAttribute("unit") or "")
    end
    if newTP then
      atTP, atTS = newTP, "plate"
      self:SetAttribute("memtok", tok)
    else
      atTP, atTS = nil, "unknown"
      self:SetAttribute("memtok", "")
    end
    self:SetAttribute("memgen", atGen)
    self:SetAttribute("memn", (tonumber(self:GetAttribute("memn")) or 0) + 1)
    if self:GetAttribute("nokeep") == 1 then self:SetAttribute("nokeep", 0) end
  end
  return tok, why, list
]=]

-- Pre-click of AutoTargetPick / AutoTargetPickPad (owner = the AutoTarget
-- header). The wrapped pre-click runs before the button's own OnClick
-- (SecureHandlers.lua Wrapped_Click), so the macrotext written here is the one
-- the click then runs.
-- 1.3.0: the choice is also written to the header as "lasttok" (read by the
-- insecure preview check, "/autotarget preview check").
-- 1.4.0: a pick button with attribute "at-always" = 1 passes "always" to the chooser.
AT.PICK_SNIPPET = [=[
  if owner:GetAttribute("enabled") ~= 1 then return false end
  if IsModifiedClick("SELFCAST") or IsModifiedClick("FOCUSCAST") then return false end
  local tok = control:RunAttribute("at-choose", self:GetAttribute("aim-at") or "centre", false, false, self:GetAttribute("at-always") == 1)
  owner:SetAttribute("lasttok", tok or "none")
  local text = ""
  if tok == "mouseover" or strmatch(tok or "", "^nameplate%d+$") then
    text = "/target [target=" .. tok .. ",harm,nodead]"
    if owner:GetAttribute("fb") == 1 then text = text .. "\n/targetenemy [noharm][dead]" end
  elseif tok == "nearest" then
    text = "/targetenemy [noharm][dead]"
  elseif tok == "next" then
    text = "/targetenemy"
  end
  if owner:GetAttribute("sa") == 1 and tok and tok ~= "none" then
    if text ~= "" then text = text .. "\n" end
    text = text .. "/startattack [harm,nodead]"
  end
  if text == "" then return false end
  self:SetAttribute("macrotext", text)
]=]

-- Run by SecureHandlerExecute out of combat for "/autotarget aim who".
AT.WHO_SNIPPET = [=[
  local tok, why, list = control:RunAttribute("at-choose", "centre", true, true)
  self:SetAttribute("who-tok", tok)
  self:SetAttribute("who-why", why)
  self:SetAttribute("who-list", list)
]=]

-- 1.4.0 (item 3): the ally chooser, header attribute "at-choose-help", run with
-- control:RunAttribute (self = header) by HELP_PICK_SNIPPET, the "who" line and
-- the preview copy. Arguments: aimAt ("centre" | "pointer"), verbose, dry (not
-- used: this chooser never changes your target, so it remembers nothing),
-- mode ("help" = living allies | "dead" = dead allies, for resurrections),
-- always (per-ability rule: no stickiness).
-- Returns "mouseover" | "keep" (your friendly target) | "nameplateN" | "self" |
-- "none", the reason, and the list (verbose).
-- The rule, the enemy rule mirrored ("the ally I am looking at wins"):
--   0. lock on and a friendly target of the right kind (living / dead) -> keep
--   1. an ally of the right kind under the pointer / crosshair (unit frames
--      included: the game sets "mouseover" for them) -> it
--   2. your friendly target's plate inside the aim circle -> kept, unless
--      another ally is nearer the aim point by more than the stickiness margin
--   3. your friendly target outside the circle, off the screen, with no plate
--      or not known, and an ally inside the circle -> the ally nearest the aim
--   4. nobody inside the circle: your friendly target is kept
--   5. no friendly target: the ally nearest the aim inside the circle, else
--      yourself ("self") when option "sf" is on (never for "dead"), else
--      "none" (the action is used as the game would use it without us).
-- An enemy is never a candidate (PlayerCanAssist). Your own pets and minions
-- count when they show a friendly nameplate. Which plate carries your target:
-- the same memory as the enemy chooser (atTP / atTS, adopted from "tgen"),
-- only read here.
AT.HELP_CHOOSE_SNIPPET = [=[
  local aimAt, verbose, dry, mode, always = ...
  local dead = mode == "dead"
  local g = self:GetAttribute("tgen")
  if g ~= atGen then
    atGen = g
    atTS = self:GetAttribute("tstate") or "unknown"
    atTP = nil
    if atTS == "plate" then
      atTP = self:GetFrameRef("tp")
      if not atTP then atTS = "unknown" end
    end
  end
  local who = "living ally"
  if dead then who = "dead ally" end
  local td = UnitIsDead("target") and true or false
  local tgtOK = UnitExists("target") and PlayerCanAssist("target") and td == dead
  if tgtOK and self:GetAttribute("lock") == 1 then
    return "keep", "locked: your friendly target is kept while the lock is on", ""
  end
  local scr = self:GetFrameRef("screen")
  local md = UnitIsDead("mouseover") and true or false
  if UnitExists("mouseover") and PlayerCanAssist("mouseover") and md == dead then
    local px, py
    if scr then px, py = scr:GetMousePosition() end
    if px and py then
      return "mouseover", "a " .. who .. " is under the pointer or crosshair", ""
    end
  end
  local miss = "none"
  if not dead and self:GetAttribute("sf") == 1 then miss = "self" end
  if self:GetAttribute("aim") ~= 1 then
    if tgtOK then return "keep", "your friendly target (aim is off or not available on this client)", "" end
    return miss, "aim is off or not available on this client", ""
  end
  local sl, sb, sw, sh
  if scr then sl, sb, sw, sh = scr:GetRect() end
  if not sw or sw <= 0 or not sh or sh <= 0 then
    if tgtOK then return "keep", "your friendly target (screen size unknown)", "" end
    return miss, "screen size unknown", ""
  end
  local se = scr:GetEffectiveScale()
  local L, B, W, H = sl * se, sb * se, sw * se, sh * se
  local fx, fy = 0.5, 0.5
  if aimAt == "pointer" then
    local mx, my = scr:GetMousePosition()
    if mx and my then fx, fy = mx, my end
  end
  local ax, ay = L + W * fx, B + H * fy
  local rad = tonumber(self:GetAttribute("aimsize")) or 0.18
  local yw = tonumber(self:GetAttribute("aimyw")) or 0.5
  local margin = tonumber(self:GetAttribute("stick")) or 0.06
  if always then margin = 0 end
  local tSt, tIn, dT = "none", false, nil
  if tgtOK then
    tSt = atTS or "unknown"
    if tSt == "plate" then
      local p = atTP
      tSt = "offscreen"
      if p and p:IsProtected() and p:IsVisible() then
        local u = p:GetAttribute("unit")
        if type(u) == "string" and strmatch(u, "^nameplate%d+$") and UnitExists(u) then
          local ud = UnitIsDead(u) and true or false
          if ud ~= dead or not PlayerCanAssist(u) then
            tSt = "unknown"
          else
            local l, b, w, h = p:GetRect()
            if l and b and w then
              local e = p:GetEffectiveScale()
              local x, y = (l + w / 2) * e, b * e
              if x >= L and x <= L + W and y >= B and y <= B + H then
                local dx, dy = x - ax, (y - ay) * yw
                dT = ((dx * dx + dy * dy) ^ 0.5) / H
                tSt, tIn = "plate", dT <= rad
              end
            end
          end
        end
      end
    elseif tSt ~= "noplate" then
      tSt = "unknown"
    end
  end
  local cands = newtable()
  local np = tonumber(self:GetAttribute("np")) or 0
  for i = 1, np do
    local p = self:GetFrameRef("p" .. i)
    if p then tinsert(cands, p) end
  end
  local world = self:GetFrameRef("world")
  local walked = 0
  if world and world:IsProtected() then
    world:GetChildList(cands)
    walked = 1
  end
  local done = newtable()
  local best, bestd = nil, nil
  local seen, nEnemy, nOther, nOff, nFar = 0, 0, 0, 0, 0
  local list = ""
  for i = 1, #cands do
    local p = cands[i]
    if p and not done[p] and p:IsProtected() and p:IsVisible() then
      done[p] = true
      local u = p:GetAttribute("unit")
      if type(u) == "string" and strmatch(u, "^nameplate%d+$") and UnitExists(u) then
        seen = seen + 1
        local ud = UnitIsDead(u) and true or false
        if not PlayerCanAssist(u) then
          nEnemy = nEnemy + 1
          if verbose then list = list .. " " .. u .. ":not-ally" end
        elseif ud ~= dead then
          nOther = nOther + 1
          if verbose then list = list .. " " .. u .. (ud and ":dead" or ":living") end
        else
          local l, b, w, h = p:GetRect()
          if l and b and w then
            local e = p:GetEffectiveScale()
            local x, y = (l + w / 2) * e, b * e
            if x < L or x > L + W or y < B or y > B + H then
              nOff = nOff + 1
              if verbose then list = list .. " " .. u .. ":offscreen" end
            else
              local dx, dy = x - ax, (y - ay) * yw
              local d = ((dx * dx + dy * dy) ^ 0.5) / H
              local mine = tSt == "plate" and p == atTP
              if verbose then list = list .. " " .. u .. format(":%.2f", d) .. (mine and ":target" or "") end
              if d > rad then
                nFar = nFar + 1
              elseif not mine and (not bestd or d < bestd or (d == bestd and tonumber(strmatch(u, "%d+")) < tonumber(strmatch(best, "%d+")))) then   -- 1.4.1: ties -> lower token
                best, bestd = u, d
              end
            end
          end
        end
      end
    end
  end
  local counts = format("%d plates (%d not allies, %d of the other kind, %d off screen, %d outside the circle; world walk %d)",
                        seen, nEnemy, nOther, nOff, nFar, walked)
  if tgtOK and tIn then
    if best and bestd + margin < dT then
      return best, format("switch: another %s is nearer the aim (%.2f) than your target (%.2f) by more than %.2f; ", who, bestd, dT, margin) .. counts, list
    end
    return "keep", format("keep: your friendly target is in the aim circle (%.2f, circle %.2f); ", dT, rad) .. counts, list
  end
  if tgtOK then
    if best then
      return best, format("switch: your friendly target is not in the aim circle, the %s nearest the aim is at %.2f; ", who, bestd) .. counts, list
    end
    return "keep", "keep: your friendly target, nobody else is in the aim circle; " .. counts, list
  end
  if best then
    return best, format("the %s nearest the aim: %.2f of the screen height (circle %.2f); ", who, bestd, rad) .. counts, list
  end
  if miss == "self" then
    return "self", "nobody in the aim circle: yourself; " .. counts, list
  end
  return "none", "nobody in the aim circle: the action is used as without AutoTarget; " .. counts, list
]=]

-- 1.4.0: "/autotarget aim who" also asks the ally chooser (out of combat).
AT.WHO_HELP_SNIPPET = [=[
  local tok, why, list = control:RunAttribute("at-choose-help", "centre", true, true, "help", false)
  self:SetAttribute("who-tok", tok)
  self:SetAttribute("who-why", why)
  self:SetAttribute("who-list", list)
]=]

-- 1.4.0: pre-click of AutoTargetHelpKey (keyboard keys; attribute at-from = "key":
-- the action slot, mode and rule were just written to the header by KEY_SNIPPET)
-- and of the AutoTargetHelpPad<n> buttons (pointer-aimed slots of another add-on:
-- type "spell", their own at-mode / at-always). Sets the button's own "unit":
-- the secure action button then casts on that unit (SecureTemplates.lua:
-- SECURE_ACTIONS.action -> UseAction(action, unit), .spell -> CastSpellByName(
-- spell, unit)). Your target is not changed. unit nil = as the game would
-- (your target if it can take the spell, else the game's self-cast rules);
-- the self-cast / focus-cast modifiers leave the unit nil (checkselfcast /
-- checkfocuscast then apply, as on a bar button).
AT.HELP_PICK_SNIPPET = [=[
  local mode = self:GetAttribute("at-mode") or "help"
  local always = self:GetAttribute("at-always") == 1
  if self:GetAttribute("at-from") == "key" then
    local slot = owner:GetAttribute("hcslot")
    if not slot then return false end
    self:SetAttribute("action", slot)
    mode = owner:GetAttribute("hcmode") or "help"
    always = owner:GetAttribute("hcalways") == 1
  end
  local tok = "none"
  if owner:GetAttribute("enabled") == 1 and owner:GetAttribute("hp") == 1
     and not IsModifiedClick("SELFCAST") and not IsModifiedClick("FOCUSCAST") then
    tok = control:RunAttribute("at-choose-help", self:GetAttribute("aim-at") or "centre", false, false, mode, always) or "none"
  end
  owner:SetAttribute("lasthelp", tok)
  if tok == "keep" then
    self:SetAttribute("unit", "target")
  elseif tok == "self" then
    self:SetAttribute("unit", "player")
  elseif tok == "mouseover" or strmatch(tok, "^nameplate%d+$") then
    self:SetAttribute("unit", tok)
  else
    self:SetAttribute("unit", nil)
  end
]=]

-- 1.4.0 (item 4): the hold-to-lock key. AutoTargetLock is registered for
-- "AnyDown", "AnyUp" and bound with SetOverrideBindingClick, like the key
-- buttons (KEY_SNIPPET reads the same "down" argument), so it gets both edges:
-- hold mode = lock while held; toggle mode = each key-down flips the lock.
-- Secure code may set its header's attributes in combat (PICK_SNIPPET does).
-- The click itself does nothing (return false).
AT.LOCK_SNIPPET = [=[
  if owner:GetAttribute("lockmode") == "toggle" then
    if down then
      if owner:GetAttribute("lock") == 1 then owner:SetAttribute("lock", 0) else owner:SetAttribute("lock", 1) end
    end
  elseif down then
    owner:SetAttribute("lock", 1)
  else
    owner:SetAttribute("lock", 0)
  end
  return false
]=]

-- 1.4.0: AutoTargetLockTap (registered "AnyDown" only): every click flips the
-- lock, for a key or controller signal that only taps (no held state).
AT.LOCK_TAP_SNIPPET = [=[
  if owner:GetAttribute("lock") == 1 then owner:SetAttribute("lock", 0) else owner:SetAttribute("lock", 1) end
  return false
]=]

-- Pre-click of each AutoTargetKey<n> button (one per bound key; owner = header).
-- Finds the real action button and its action slot now (paging, stance, bonus
-- bar can change in combat), then builds the macro: pick (harmful only) +
-- /click the real button.
-- 1.1.1 (review B1): the real button gets exactly ONE click per key press,
-- whatever Button:Click() does with the button's RegisterForClicks setting:
-- the key button acts on one edge only and drops the other (return false).
-- Which edge: "kd" (or "kd-bonus" / "kd-veh" for the Blizzard main bar's
-- twins) = 1 when the real button is registered for key / mouse DOWN (ElvUI
-- "cast on key down", the client's hold-to-cast), 0 for UP (Blizzard bars).
-- Written out of combat by AutoTarget.lua (AT.ClickEdge). On the down edge the
-- click says "down" ("LeftButton 1"), on the up edge it is a plain click, so a
-- client that does honour the registration fires it too.
-- Manual override (header "clickmode"): auto (default) | down | up |
-- split (1.1.0: both edges, may fire twice) | single (1.1.0: plain click on key down).
-- 1.4.0: kinds 11 / 12 ("always the one I look at") click AutoTargetPickAlways;
-- kinds 3 / 4 / 13 / 14 (helpful only / resurrection) do NOT click the real
-- button: the slot, the mode and the rule go to header attributes hcslot /
-- hcmode / hcalways and the key clicks AutoTargetHelpKey, whose pre-click
-- (HELP_PICK_SNIPPET) casts that same action slot on the chosen ally
-- (UseAction(slot, unit) through the "action" type: your target is untouched).
AT.KEY_SNIPPET = [=[
  local real = self:GetFrameRef("btn")
  local kind = self:GetAttribute("at-kind")
  local id = self:GetAttribute("at-id") or 0
  local kdn = "kd"
  local slot
  if kind == "blizzmain" then
    local veh = (self:GetAttribute("at-hasveh") == 1) and self:GetFrameRef("veh") or nil
    local bon = self:GetFrameRef("bonus")
    local page = GetActionBarPage()
    if veh and veh:IsVisible() then
      real = veh
      kdn = "kd-veh"
    elseif bon and bon:IsVisible() then
      real = bon
      kdn = "kd-bonus"
      local off = GetBonusBarOffset()
      if page == 1 and off > 0 then slot = id + (5 + off) * 12 else slot = id + (page - 1) * 12 end
    else
      slot = id + (page - 1) * 12
    end
  elseif kind == "fixed" then
    slot = id + ((self:GetAttribute("at-page") or 1) - 1) * 12
  elseif real and real:GetAttribute("type") == "action" then
    slot = real:GetAttribute("action")
  end
  if not real then return false end
  local name = real:GetName()
  local mode = owner:GetAttribute("clickmode")
  local isDown = down and true or false
  if mode == "split" then
    if not isDown then
      self:SetAttribute("macrotext", "/click " .. name)
      return
    end
  else
    local onDown = self:GetAttribute(kdn) == 1
    if mode == "down" or mode == "single" then onDown = true elseif mode == "up" then onDown = false end
    if isDown ~= onDown then return false end
  end
  local pre = ""
  if owner:GetAttribute("enabled") == 1 and slot and slot >= 1 and slot <= 120 then
    local h = owner:GetAttribute("h" .. slot)
    if h == 1 then
      pre = "/click AutoTargetPick\n"
    elseif h == 2 then
      pre = "/click [nohelp][dead] AutoTargetPick\n"
    elseif h == 11 or h == 12 then
      pre = "/click AutoTargetPickAlways\n"
    elseif h == 3 or h == 4 or h == 13 or h == 14 then
      owner:SetAttribute("hcslot", slot)
      owner:SetAttribute("hcmode", (h == 4 or h == 14) and "dead" or "help")
      owner:SetAttribute("hcalways", (h > 10) and 1 or 0)
      self:SetAttribute("macrotext", "/click AutoTargetHelpKey")
      return
    end
  end
  if isDown and mode ~= "single" then
    self:SetAttribute("macrotext", pre .. "/click " .. name .. " LeftButton 1")
  else
    self:SetAttribute("macrotext", pre .. "/click " .. name)
  end
]=]

-- Which edge a real bar button acts on (insecure, out of combat): 1 = key /
-- mouse down, 0 = up. Read from what the button was registered with:
--  * this client (CoA FrameXML SecureTemplates.lua, SecureActionButton_OnLoad)
--    keeps the RegisterForClicks arguments in btn.DesiredClickButtons, and a
--    hold-to-cast button (btn.IsHoldCast) is registered for both edges;
--  * LibActionButton (ElvUI 7.27): btn.clickState / btn.config.clickOnDown
--    ("AnyDown" when ElvUI's "cast on key down" is on, LibActionButton-1.0.lua 636);
--  * else 0: stock Blizzard action buttons are registered "AnyUp"
--    (ActionButton.lua ActionButton_OnLoad).
function AT.EdgeOfList(list)
  if type(list) ~= "table" then return nil end
  for _, v in ipairs(list) do
    if type(v) == "string" and v:lower():find("down$") then return 1 end
  end
  return 0
end
function AT.ClickEdge(btn)
  if type(btn) ~= "table" then return 0 end
  if rawget(btn, "IsHoldCast") then return 1 end
  local e = AT.EdgeOfList(rawget(btn, "DesiredClickButtons"))
  if e then return e end
  local st = rawget(btn, "clickState")
  if type(st) == "string" then return AT.EdgeOfList({ st }) end
  local cfg = rawget(btn, "config")
  if type(cfg) == "table" and cfg.clickOnDown ~= nil then return cfg.clickOnDown and 1 or 0 end
  return 0
end

---------------------------------------------------------------------------
-- Harmful or not (insecure, out of combat; results go into header attributes)
---------------------------------------------------------------------------
local function safe(f, ...)
  if type(f) ~= "function" then return nil end
  local ok, a = pcall(f, ...)
  if ok then return a end
  return nil
end

-- A spell by name: harmful (damage / debuff on an enemy) or an attack spell.
function AT.IsHarmfulSpellName(name)
  if type(name) ~= "string" or name == "" then return false end
  if safe(IsHarmfulSpell, name) then return true end
  if safe(IsAttackSpell, name) then return true end   -- "Attack" (auto attack)
  return false
end

-- 1.1.1 (review S8): harmful AND helpful (Holy Shock, Penance): the pick must
-- not move a living friendly target away.
function AT.IsDualSpellName(name)
  if not AT.IsHarmfulSpellName(name) then return false end
  return safe(IsHelpfulSpell, name) and true or false
end

function AT.IsHarmfulItemRef(item)
  if item == nil then return false end
  return safe(IsHarmfulItem, item) and true or false
end

-- The spell name behind a GetActionInfo "spell" result. 3.3.5 returns
-- (type, id, subType, spellID); id is read as a spellbook slot only if the
-- 4th value is missing. The name is what IsHarmfulSpell(name) takes.
local function ActionSpellName(id, sub, gid)
  local name = gid and safe(GetSpellInfo, gid)
  if name then return name end
  if type(id) == "number" then
    name = safe(GetSpellName, id, (sub == "pet") and "pet" or "spell")
    if name then return name end
    name = safe(GetSpellInfo, id)
  end
  return name
end

---------------------------------------------------------------------------
-- 1.4.0: helpful-only spells, resurrections, per-ability rules
---------------------------------------------------------------------------
-- What is in force (written by AutoTarget.lua's AT.Apply, out of combat):
-- opts.heal = option "Heals go to the ally I look at"; rules = the player's
-- per-ability rules, lower-case spell name -> "never" | "always".
-- Defaults here = 1.3.0 (a harness that loads Rule.lua alone gets 1.3.0).
AT.opts = AT.opts or { heal = false }
AT.rules = AT.rules or {}

-- The rule key of a spell name: lower case, without a "(Rank N)" part.
function AT.RuleKey(name)
  if type(name) ~= "string" or name == "" then return nil end
  return (name:gsub("%s*%(.-%)%s*$", "")):lower()
end
function AT.RuleFor(name)
  local k = AT.RuleKey(name)
  local r = k and type(AT.rules) == "table" and AT.rules[k]
  if r == "never" or r == "always" then return r end
  return "auto"
end

-- Resurrections need a DEAD friend: the six of the stock 3.3.5 game by spell id
-- (Resurrection, Redemption, Ancestral Spirit, Revive, Rebirth, Raise Ally:
-- compared by name, so every rank counts), plus any helpful spell whose own
-- tooltip says "dead" (English client; the stock six all say it).
AT.RES_SPELL_IDS = { 2006, 7328, 2008, 50769, 20484, 61999 }
local function HasWord(text, w)
  return type(text) == "string" and ((" " .. text:lower() .. " "):find("[^%a]" .. w .. "[^%a]") ~= nil)
end
function AT.IsResurrection(name, text)
  if type(name) ~= "string" then return false end
  for _, id in ipairs(AT.RES_SPELL_IDS) do
    if safe(GetSpellInfo, id) == name then return true end
  end
  return HasWord(text, "dead")
end
-- Helpful spells that work only on your own pet or minion (Mend Pet, Health
-- Funnel): never retargeted (an ally would be an invalid target). English
-- tooltip words; when the text is not known nothing is excluded.
AT.PET_ONLY_WORDS = { "pet", "minion", "demon" }
function AT.IsPetOnlyText(text)
  for _, w in ipairs(AT.PET_ONLY_WORDS) do
    if HasWord(text, w) then return true end
  end
  return false
end

-- Kind of a spell that is not harmful, by name: 0 (as before), 3 (helpful,
-- can be cast on another unit: heals, buffs, dispels), 4 (resurrection).
-- Not 3: self-only spells (no range: SpellHasRange), pet-only spells, spells
-- the game does not call helpful. The tooltip text comes from AT.SpellText
-- (AutoTarget.lua, out of combat); nil = unknown.
function AT.HelpKindOfSpell(name)
  if type(name) ~= "string" or name == "" then return 0 end
  if not safe(IsHelpfulSpell, name) then return 0 end
  local text = type(AT.SpellText) == "function" and AT.SpellText(name) or nil
  if AT.IsResurrection(name, text) then return 4 end
  if type(SpellHasRange) == "function" and not safe(SpellHasRange, name) then return 0 end
  if AT.IsPetOnlyText(text) then return 0 end
  return 3
end

-- Decision for one action slot. Macros are left alone on purpose: a macro
-- already says who it targets, and its spell can change with its conditions.
-- 1.1.1: AT.SlotKind(slot) = 0 (pressed as before), 1 (harmful: pick first),
-- 2 (harmful and helpful: pick only without a living friendly target).
-- 1.4.0: 3 (helpful only: cast on the ally I look at) and 4 (resurrection:
-- the dead ally I look at), only with opts.heal; rule "never" -> 0; rule
-- "always" -> kind + 10 (11, 12, 13, 14). Items, pet abilities and macros are
-- never 3 / 4. opts.heal off and no rules = the 1.3.0 values.
function AT.SlotBaseKind(slot)
  if not AT.SlotIsHarmful(slot) then
    if AT.opts.heal and safe(HasAction, slot) then
      local t, id, sub, gid = GetActionInfo(slot)
      if t == "spell" and sub ~= "pet" then return AT.HelpKindOfSpell(ActionSpellName(id, sub, gid)) end
    end
    return 0
  end
  if safe(IsAttackAction, slot) then return 1 end
  local t, id, sub, gid = GetActionInfo(slot)
  if t == "spell" and sub ~= "pet" and AT.IsDualSpellName(ActionSpellName(id, sub, gid)) then return 2 end
  return 1
end
function AT.SlotSpellName(slot)
  if not safe(HasAction, slot) then return nil end
  local t, id, sub, gid = GetActionInfo(slot)
  if t == "spell" then return ActionSpellName(id, sub, gid) end
  if t == "item" then return safe(GetItemInfo, id) end
  return nil
end
function AT.SlotKind(slot)
  local k = AT.SlotBaseKind(slot)
  if k == 0 then return 0 end
  local r = AT.RuleFor(AT.SlotSpellName(slot))
  if r == "never" then return 0 end
  if r == "always" then return k + 10 end
  return k
end

function AT.SlotIsHarmful(slot)
  if not safe(HasAction, slot) then return false end
  if safe(IsAttackAction, slot) then return true end
  local t, id, sub, gid = GetActionInfo(slot)
  if t == "spell" then
    if sub == "pet" then
      -- pet ability placed on a player bar: by book slot
      if type(id) == "number" and safe(IsHarmfulSpell, id, "pet") then return true end
    end
    return AT.IsHarmfulSpellName(ActionSpellName(id, sub, gid))
  elseif t == "item" then
    return AT.IsHarmfulItemRef(id)
  end
  return false   -- macro, companion (mounts, pets), equipmentset, empty
end

-- Slot data of another add-on ({kind=, name=, id=}) -> macro text with the rule,
-- or nil when the slot must stay as it is. Such slots click the pointer-aimed
-- pick button: its aim point is the pointer, so the mouse-over step and the
-- plate step look at the same spot.
-- 1.4.0: per-ability rules ("never" -> nil, "always" -> the pointer-aimed
-- always pick button, no [nohelp][dead]); with opts.heal a helpful-only spell
-- (or a resurrection) clicks its own AutoTargetHelpPad<n> button (made by
-- AT.HelpPadButton out of combat; nil when it cannot be made), which casts
-- the spell on the chosen ally without changing your target.
function AT.SlotMacro(d)
  if type(d) ~= "table" then return nil end
  local rule = (d.kind == "spell" or d.kind == "item") and AT.RuleFor(d.kind == "spell" and d.name or safe(GetItemInfo, d.id)) or "auto"
  if rule == "never" then return nil end
  local pick = (rule == "always") and AT.PICK_PAD_ALWAYS_BUTTON or AT.PICK_PAD_BUTTON
  if d.kind == "spell" and AT.IsHarmfulSpellName(d.name) then
    return AT.PrefixLine(pick, rule ~= "always" and AT.IsDualSpellName(d.name)) .. "/cast " .. d.name
  elseif d.kind == "item" and d.id and AT.IsHarmfulItemRef(d.id) then
    return AT.PrefixLine(pick) .. "/use item:" .. d.id
  elseif d.kind == "spell" and AT.opts.heal and type(AT.HelpPadButton) == "function" then
    local k = AT.HelpKindOfSpell(d.name)
    if k == 3 or k == 4 then
      local b = AT.HelpPadButton(d.name, k == 4 and "dead" or "help", rule == "always")
      if b then return "/click " .. b end
    end
  end
  return nil
end

---------------------------------------------------------------------------
-- Which keys to take over, and which real button each one presses.
---------------------------------------------------------------------------
-- Blizzard bars without a bar add-on: command -> bar, fixed action page.
AT.BLIZZ_MULTI = {
  MULTIACTIONBAR1BUTTON = { "MultiBarBottomLeftButton", 6 },
  MULTIACTIONBAR2BUTTON = { "MultiBarBottomRightButton", 5 },
  MULTIACTIONBAR3BUTTON = { "MultiBarRightButton", 3 },
  MULTIACTIONBAR4BUTTON = { "MultiBarLeftButton", 4 },
}

local function keysOf(cmd)
  local out = {}
  if type(GetBindingKey) ~= "function" then return out end
  local all = { GetBindingKey(cmd) }
  for i = 1, #all do
    if type(all[i]) == "string" and all[i] ~= "" then out[#out + 1] = all[i] end
  end
  return out
end

-- Keys another add-on owns (listed in AutoTarget.reservedKeys): never taken over.
function AT.ReservedKeys()
  local r = {}
  if type(AT.reservedKeys) == "table" then
    for _, k in pairs(AT.reservedKeys) do r[k] = true end
  end
  -- 1.4.3: a key written "HELD+KEY" (keys held while another is tapped, e.g. "F12+F1") reserves its held keys too
  local held = {}
  for k in pairs(r) do
    if type(k) == "string" then for h in k:gmatch("([^+]+)%+") do held[#held + 1] = h end end
  end
  for _, h in ipairs(held) do r[h] = true end
  return r
end

-- Returns a list of { key=, kind=, id=, page=, btn=, bonus=, veh=, cmd= }.
-- kind: "attr" (bar add-on button, slot read from its "action" attribute),
-- "blizzmain" (Blizzard main bar, with bonus and vehicle twins), "fixed"
-- (Blizzard side / bottom bars, fixed page).
function AT.BuildTargets()
  local list, seen = {}, {}
  local reserved = AT.ReservedKeys()
  local function add(key, t)
    if seen[key] or reserved[key] then return end
    seen[key] = true
    local e = { key = key }
    for k, v in pairs(t) do e[k] = v end
    list[#list + 1] = e
  end
  local mapped = {}   -- binding command prefix -> handled by a bar add-on
  local known = {}    -- button names we know, for CLICK bindings
  -- ElvUI (and anything shaped like it): ElvUI_Bar<i>.bindButtons
  if rawget(_G, "ElvUI_Bar1Button1") then
    for i = 1, 10 do
      local bar = rawget(_G, "ElvUI_Bar" .. i)
      local cmd = type(bar) == "table" and rawget(bar, "bindButtons")
      if type(cmd) == "string" then
        mapped[cmd] = true
        for n = 1, 12 do
          local name = "ElvUI_Bar" .. i .. "Button" .. n
          if rawget(_G, name) then
            known[#known + 1] = { name = name, t = { kind = "attr", btn = name, cmd = cmd .. n } }
            for _, key in ipairs(keysOf(cmd .. n)) do add(key, { kind = "attr", btn = name, cmd = cmd .. n }) end
          end
        end
      end
    end
  end
  if not mapped.ACTIONBUTTON then
    for n = 1, 12 do
      local t = { kind = "blizzmain", id = n, btn = "ActionButton" .. n, bonus = "BonusActionButton" .. n,
                  veh = (n <= 6) and ("VehicleMenuBarActionButton" .. n) or nil, cmd = "ACTIONBUTTON" .. n }
      known[#known + 1] = { name = t.btn, t = t }
      for _, key in ipairs(keysOf("ACTIONBUTTON" .. n)) do add(key, t) end
    end
  end
  for cmd, b in pairs(AT.BLIZZ_MULTI) do
    if not mapped[cmd] then
      for n = 1, 12 do
        local t = { kind = "fixed", id = n, page = b[2], btn = b[1] .. n, cmd = cmd .. n }
        known[#known + 1] = { name = t.btn, t = t }
        for _, key in ipairs(keysOf(cmd .. n)) do add(key, t) end
      end
    end
  end
  -- Keys bound straight to a button ("CLICK ElvUI_Bar1Button1:LeftButton").
  for _, k in ipairs(known) do
    for _, key in ipairs(keysOf("CLICK " .. k.name .. ":LeftButton")) do add(key, k.t) end
  end
  table.sort(list, function(a, b) return a.key < b.key end)
  return list
end
