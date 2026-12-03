-- Preview.lua (1.3.0; 1.4.0) - "Show the enemy that will be targeted" (and the ally that will be healed).
--
-- Ten times a second the insecure copy of the secure chooser (Mirror.lua) says
-- which enemy the next damaging press would take, and a calm marker (four
-- corner brackets of our own, plain colour textures) is drawn around that
-- enemy's nameplate:
--   gold       = this enemy WILL be targeted by the next press
--   light blue = your current target is kept
-- Nothing is drawn when the option is off, when the press would take nobody,
-- or the game's own "nearest enemy" (we cannot know whom the game takes), when
-- the pointer is over a window or a bar, while a spell waits for its target,
-- while you are dead, and (option) out of combat.
--
-- How the marker follows the plate: it is NOT anchored to the plate. The plate
-- frames of this client are protected; our marker is an ordinary frame on
-- UIParent, and every frame (OnUpdate) it copies the plate's rectangle
-- (GetRect x effective scale, the very numbers the secure chooser reads) into
-- its own position. Reading a protected frame's rectangle is allowed to any
-- code; moving our own unprotected frame is allowed in combat. So it works the
-- same with the client's plates and with ElvUI's (ElvUI draws its own frame
-- above the same base plate, which is the frame read here).
-- The preview marker itself is an ordinary unprotected frame on UIParent (moving
-- it never taints plates, bars, bindings, or secure attributes). When the optional
-- "Dim other enemy nameplates" setting is enabled, non-targeted enemy plates' visual
-- alpha is temporarily reduced and restored to each plate's prior alpha.
-- 1.4.0: (a) a second marker, soft green, on the ally the next helpful press
-- would go to (option "Show the ally that will be healed"; only while
-- "Heals go to the ally I look at" is in force and a helpful action is on a
-- bar or a controller slot); "self" and "none" show nothing. (b) while the
-- lock is on and your target is kept, a small lock sign sits above the
-- light blue corners.
-- 1.5.0: the default marker is a thin outline with a soft glow around the plate
-- (one-pixel rings, snapped to the screen's pixels, fading outward; the glow's
-- corners are left open so it reads rounded) plus a small pixel chevron above
-- it, fading in when the pick changes. The lock sign replaces the chevron while
-- the lock holds. The old corner brackets stay as the option "Classic corner
-- marker" (and "Thin corners" applies to them only).

local AT = AutoTarget

local COLOURS = {
  pick = { 1.00, 0.82, 0.00 },   -- will be targeted
  keep = { 0.55, 0.85, 1.00 },   -- current target kept
  ally = { 0.45, 1.00, 0.55 },   -- 1.4.0: the next heal goes to this ally
}
AT.PREVIEW_COLOURS = COLOURS
local THICK, ARM, PAD = 2, 9, 3   -- UI units at size 1
-- 1.5.0: the glow marker. RINGS = opacity of each one-pixel ring, from the
-- outline (inner) outward; GLOW_PAD in UI units at size 1; the chevron is
-- CHEV cells (col, row) of CELL pixels at size 1, GAP pixels above the plate.
-- 1.5.1: the outline hugs the nameplate health bar (not the whole plate) with
-- one bright inner line and six fading halo pixels.
local RINGS = { 0.90, 0.50, 0.40, 0.30, 0.20, 0.11, 0.05 }
local GLOW_PAD = 1
local DIM_ALPHA = 0.50   -- 1.5.2: gentle alpha for non-targeted enemy nameplates while a target is active
AT.PREVIEW_DIM_ALPHA = DIM_ALPHA
local CHEV = { { 0, 0 }, { 6, 0 }, { 1, 1 }, { 5, 1 }, { 2, 2 }, { 4, 2 }, { 3, 3 } }
local CELL, GAP, FADE = 2, 4, 0.12
local GLOW_COLOURS = {
  pick = { 1.00, 0.93, 0.76 },   -- warm white: will be targeted
  keep = { 0.62, 0.86, 1.00 },   -- current target kept
  ally = { 0.55, 1.00, 0.62 },   -- the next heal goes to this ally
}
AT.PREVIEW_GLOW_COLOURS = GLOW_COLOURS
local HALO_COLOURS = {   -- 1.5.1: warm halo outside the inner outline
  pick = { 1.00, 0.84, 0.55 },
  keep = { 0.55, 0.80, 1.00 },
  ally = { 0.50, 0.95, 0.58 },
}
AT.PREVIEW_HALO_COLOURS = HALO_COLOURS

local pv = { plate = nil, state = nil, acc = 0, shownAt = nil, lastL = nil, lastB = nil, lastW = nil, lastH = nil }
AT.preview = pv
local pa = { plate = nil, state = nil, lastL = nil, lastB = nil, lastW = nil, lastH = nil }   -- 1.4.0: ally marker
AT.previewAlly = pa
local marker, ticker
local allyMarker      -- 1.4.0

local function NewMarker(name)
  local f = CreateFrame("Frame", name, UIParent)
  f:SetFrameStrata("LOW")
  f:EnableMouse(false)
  f:Hide()
  f.tex = {}
  -- two textures per corner: { point, horizontal? }
  local corners = { "TOPLEFT", "TOPRIGHT", "BOTTOMLEFT", "BOTTOMRIGHT" }
  for _, c in ipairs(corners) do
    for k = 1, 2 do
      local t = f:CreateTexture(nil, "OVERLAY")
      t:SetTexture(1, 1, 1, 1)
      t:SetPoint(c, f, c, 0, 0)
      t.horizontal = (k == 1)
      t.corner = c
      t.top = c == "TOPLEFT" or c == "TOPRIGHT"
      f.tex[#f.tex + 1] = t
    end
  end
  -- 1.5.0: glow rings (4 edges each) and the chevron cells (laid out in GlowLayout)
  f.rings = {}
  for k = 1, #RINGS do
    local ring = {}
    for e = 1, 4 do
      local t = f:CreateTexture(nil, "OVERLAY")
      t:SetTexture(1, 1, 1, 1)
      t.edge = e   -- 1 top, 2 bottom, 3 left, 4 right
      ring[e] = t
    end
    f.rings[k] = ring
  end
  local g = CreateFrame("Frame", nil, f)
  g:EnableMouse(false)
  g.cells = {}
  for i = 1, #CHEV do
    local t = g:CreateTexture(nil, "OVERLAY")
    t:SetTexture(1, 1, 1, 1)
    g.cells[i] = t
  end
  f.chev = g
  return f
end

-- 1.5.0: the lock sign sits where the chevron is (glow) or just above the corners (classic).
local function PlaceLock(f, y)
  if not f.lock then return end
  f.lock:ClearAllPoints()
  f.lock:SetPoint("BOTTOM", f, "TOP", 0, y)
end

-- 1.5.0: every glow / chevron texture of a marker, for colouring.
local function GlowParts(f)
  local list = {}
  for _, ring in ipairs(f.rings) do for _, t in ipairs(ring) do list[#list + 1] = t end end
  for _, t in ipairs(f.chev.cells) do list[#list + 1] = t end
  return list
end

-- 1.5.0: place the rings and the chevron for one screen pixel size (UI units).
-- Ring k is the outline of the marker's rectangle grown by k-1 pixels. The
-- outline (k = 1) is closed: its top / bottom own the corner pixels, its sides
-- skip them. Each outer ring leaves out only its own four corner pixels, so the
-- glow's corners step in diagonally and read rounded. Only redone when the
-- pixel size or the marker size changes.
local function GlowLayout(f, pixel)
  local size = f.size or 1
  local rclip = f.rightClip and true or false
  if f.glowPixel == pixel and f.glowSize == size and f.glowRightClip == rclip then return end
  f.glowPixel, f.glowSize, f.glowRightClip = pixel, size, rclip
  for k, ring in ipairs(f.rings) do
    local o = (k - 1) * pixel
    local hx = (k == 1) and 0 or (o - pixel)       -- how far top / bottom reach past the rectangle's sides
    local hxR = (rclip and k > 2) and 0 or hx      -- 1.5.2: do not shoot outer halo through the right-side level badge
    local vy = (k == 1) and -pixel or (o - pixel)  -- how far the sides reach past its top / bottom
    local top, bottom, left, right = ring[1], ring[2], ring[3], ring[4]
    top:ClearAllPoints()
    top:SetPoint("TOPLEFT", f, "TOPLEFT", -hx, o)
    top:SetPoint("TOPRIGHT", f, "TOPRIGHT", hxR, o)
    top:SetHeight(pixel)
    bottom:ClearAllPoints()
    bottom:SetPoint("BOTTOMLEFT", f, "BOTTOMLEFT", -hx, -o)
    bottom:SetPoint("BOTTOMRIGHT", f, "BOTTOMRIGHT", hxR, -o)
    bottom:SetHeight(pixel)
    left:ClearAllPoints()
    left:SetPoint("TOPLEFT", f, "TOPLEFT", -o, vy)
    left:SetPoint("BOTTOMLEFT", f, "BOTTOMLEFT", -o, -vy)
    left:SetWidth(pixel)
    right:ClearAllPoints()
    right:SetPoint("TOPRIGHT", f, "TOPRIGHT", o, vy)
    right:SetPoint("BOTTOMRIGHT", f, "BOTTOMRIGHT", o, -vy)
    right:SetWidth(pixel)
    for e, t in ipairs(ring) do
      t:SetAlpha(RINGS[k])
      if not f.classic then
        if rclip and e == 4 and k > 2 then t:Hide() else t:Show() end
      end
    end
  end
  local cell = math.max(1, math.floor(CELL * size + 0.5)) * pixel
  local g = f.chev
  local lift = (GAP + #RINGS) * pixel + (f.chevLift or 0)   -- 1.5.1: above the name when the marker hugs the bar
  f.chevAt = f.chevLift or 0
  g:ClearAllPoints()
  g:SetPoint("BOTTOM", f, "TOP", 0, lift)
  g:SetWidth(7 * cell); g:SetHeight(4 * cell)
  PlaceLock(f, lift)
  for i, c in ipairs(CHEV) do
    local t = g.cells[i]
    t:ClearAllPoints()
    t:SetPoint("TOPLEFT", g, "TOPLEFT", c[1] * cell, -c[2] * cell)
    t:SetWidth(cell); t:SetHeight(cell)
  end
end

-- 1.4.0: the lock sign: a small padlock of plain textures (body + shackle)
-- above the top middle of the enemy marker, shown only while locked + kept.
local function MakeLockSign(f)
  local g = CreateFrame("Frame", nil, f)
  g:SetPoint("BOTTOM", f, "TOP", 0, 2)
  g:SetWidth(8); g:SetHeight(9)
  local c = COLOURS.keep
  local parts = { { "BOTTOM", 0, 0, 8, 5 }, { "TOPLEFT", 1, 0, 1, 5 }, { "TOPRIGHT", -1, 0, 1, 5 }, { "TOP", 0, 0, 6, 1 } }
  for _, s in ipairs(parts) do
    local t = g:CreateTexture(nil, "OVERLAY")
    t:SetTexture(1, 1, 1, 1)
    t:SetVertexColor(c[1], c[2], c[3])
    t:SetPoint(s[1], g, s[1], s[2], s[3])
    t:SetWidth(s[4]); t:SetHeight(s[5])
  end
  g:Hide()
  return g
end

-- 1.5.0: colour a marker for a state: brackets in the classic colours, glow in the glow colours.
local function Recolour(f, state)
  if not f or not state then return end
  local c, g, h = COLOURS[state], GLOW_COLOURS[state], HALO_COLOURS[state]
  if c then for _, t in ipairs(f.tex) do t:SetVertexColor(c[1], c[2], c[3]) end end
  if g then for _, t in ipairs(GlowParts(f)) do t:SetVertexColor(g[1], g[2], g[3]) end end
  if h then   -- 1.5.1: rings 2+ are the halo; ring 1 (the outline) and the chevron keep the outline colour
    for k = 2, #f.rings do for _, t in ipairs(f.rings[k]) do t:SetVertexColor(h[1], h[2], h[3]) end end
  end
end

local Look   -- 1.4.1: defined below; the markers get their size and opacity when made (review 10)
local function MakeMarker()
  if marker then return marker end
  marker = NewMarker("AutoTargetPreview")
  marker.lock = MakeLockSign(marker)
  Look(marker, pv)   -- 1.4.1
  return marker
end
local function MakeAllyMarker()   -- 1.4.0
  if allyMarker then return allyMarker end
  allyMarker = NewMarker("AutoTargetPreviewAlly")
  pa.state = "ally"
  Recolour(allyMarker, "ally")   -- 1.5.0: brackets and glow
  Look(allyMarker, pa)   -- 1.4.1 (review 10): was left without bracket sizes until another refresh
  return allyMarker
end

function Look(f, st)   -- (the local declared above MakeMarker)
  if not f then return end
  local db = AT.DB()
  f.classic = db.previewClassic   -- 1.5.0
  f.thin = f.classic and db.previewThin
  f.size = db.previewSize
  f.glowPixel = nil
  for _, t in ipairs(f.tex) do if f.classic then t:Show() else t:Hide() end end
  for _, ring in ipairs(f.rings) do for _, t in ipairs(ring) do if f.classic then t:Hide() else t:Show() end end end
  if f.classic then f.chev:Hide(); PlaceLock(f, 2) else f.chev:Show() end
  if f.classic and not f.thin then
    for _, t in ipairs(f.tex) do
      if t.horizontal then
        t:SetWidth(ARM * f.size); t:SetHeight(THICK)
      else
        if f.pixel then
          t:ClearAllPoints()
          t:SetPoint(t.corner, f, t.corner, 0, 0)
          t:Show()
        end
        t:SetWidth(THICK); t:SetHeight(ARM * f.size)
      end
    end
    f.pixel = nil
  end
  f:SetAlpha(db.previewAlpha)
  f.alphaTarget = db.previewAlpha   -- 1.5.0: the fade-in goes up to this
  Recolour(f, st.state)
  st.lastL = nil
end
local function ApplyLook()
  Look(marker, pv)
  Look(allyMarker, pa)   -- 1.4.0
end
AT.PreviewApplyLook = ApplyLook

local function SetState(state)
  if pv.state == state then return end
  pv.state = state
  Recolour(marker, state)   -- 1.5.0
end

-- The plate frame of a unit, found through the nameplateN tokens.
local function PlateOf(unit)
  local TOK = AT.PLATE_TOKENS
  for i = 1, #TOK do
    local u = TOK[i]
    if UnitExists(u) and UnitIsUnit(u, unit) then return AT.PlateForUnit(u) end
  end
  return nil
end
AT.PreviewPlateOf = PlateOf

-- Where the next press aims: the middle of the screen (keys), or the pointer
-- when a controller layer sets AT.pointerAimActive().
function AT.PreviewAimAt()
  local f = AT.pointerAimActive
  if type(f) == "function" and f() then return "pointer" end
  return "centre"
end

-- Should a preview be drawn at all now? (cheap tests first)
-- 1.4.0: ally = for the ally marker (its own option instead of "preview").
local function Wanted(ally)
  if not AT.IsEnabled() then return false end
  local db = AT.DB()
  if not ally and not db.preview then return false end
  if db.previewCombat and not InCombatLockdown() then return false end
  if UnitIsDeadOrGhost("player") then return false end
  if SpellIsTargeting and SpellIsTargeting() then return false end
  local focus = GetMouseFocus()
  if focus and focus ~= WorldFrame then return false end   -- pointer over a window or a bar
  return true
end

-- One decision: returns the plate frame and "pick" | "keep", or nil.
function AT.PreviewDecide()
  if not Wanted() or not AT.MirrorReady() then return nil end
  AT.MirrorAdoptMemory()
  local tok = AT.MirrorChoose(AT.PreviewAimAt())
  if tok == "keep" then
    return PlateOf("target"), "keep"
  elseif tok == "mouseover" then
    local f = PlateOf("mouseover")
    if UnitIsUnit("mouseover", "target") then return f, "keep" end
    return f, "pick"
  elseif type(tok) == "string" and strmatch(tok, "^nameplate%d+$") then
    local f = AT.PlateForUnit(tok)
    if UnitIsUnit(tok, "target") then return f, "keep" end
    return f, "pick"
  end
  return nil   -- "nearest" / "next" (the game's pick), "none"
end

-- 1.4.0: the ally the next helpful press would go to (plate frame), or nil.
-- Runs only when the option is on, heals are in force, and a helpful action
-- is on a bar / slot (cheap flags first).
function AT.PreviewDecideAlly()
  if not AT.HealActive or not AT.HealActive() then return nil end
  local db = AT.DB()
  if not db.previewAlly then return nil end
  if not (AT.HasHelpActions and AT.HasHelpActions()) then return nil end
  if not Wanted(true) or not AT.MirrorReady() then return nil end
  local tok = AT.MirrorChooseHelp(AT.PreviewAimAt(), "help")
  if tok == "keep" then
    return PlateOf("target")
  elseif tok == "mouseover" then
    return PlateOf("mouseover")
  elseif type(tok) == "string" and strmatch(tok, "^nameplate%d+$") then
    return AT.PlateForUnit(tok)
  end
  return nil   -- "self" (no plate), "none"
end

local legacyResolution, legacyHeight
local function PixelUnit(scale)
  local height = GetPhysicalScreenSize and select(2, GetPhysicalScreenSize())
  if not height or height <= 0 then
    -- The 3.3.5 client reports its viewport through gxResolution.
    local resolution = GetCVar and GetCVar("gxResolution")
    if legacyResolution ~= resolution then
      legacyResolution = resolution
      legacyHeight = resolution and tonumber(resolution:match("%d+x(%d+)"))
    end
    height = legacyHeight
  end
  if not height or height <= 0 then return 1 end
  return 768 / height / scale
end

local function ThinArms(f, pixel, width, height)
  local length = math.max(1, math.floor(ARM * f.size / pixel + 0.5))
  local armW = math.min(length, math.floor(width / 2))
  local armH = math.min(length, math.floor(height / 2))
  if pixel == f.pixel and armW == f.armW and armH == f.armH then return end
  f.pixel, f.armW, f.armH = pixel, armW, armH
  for _, t in ipairs(f.tex) do
    if t.horizontal then
      t:SetWidth(armW * pixel); t:SetHeight(pixel)
    else
      -- The horizontal arm owns the corner pixel. Start the vertical arm one pixel inward.
      t:ClearAllPoints()
      t:SetPoint(t.corner, f, t.corner, 0, t.top and -pixel or pixel)
      if armH > 1 then
        t:SetWidth(pixel); t:SetHeight((armH - 1) * pixel)
        t:Show()
      else
        t:Hide()
      end
    end
  end
end

-- 1.5.1: the plate's health bar (the client's own plates: plate.UnitFrame.healthBar) and its name, when shown.
-- Other plate add-ons have no such bar: the marker then keeps the whole plate's rectangle.
local function BarOf(p)
  local uf = rawget(p, "UnitFrame")
  local bar = type(uf) == "table" and (rawget(uf, "healthBar") or rawget(uf, "HealthBar"))
  if type(bar) ~= "table" or not bar.IsVisible or not bar:IsVisible() or not bar.GetRect or not bar.GetEffectiveScale then
    return nil
  end
  -- A plate add-on that keeps this plate but makes it transparent draws its own bar elsewhere: whole plate then.
  if bar.GetEffectiveAlpha and bar:GetEffectiveAlpha() <= 0 then return nil end
  local l, b, w, h = bar:GetRect()
  if not l or not w or w <= 0 or h <= 0 then return nil end
  return bar, uf
end
AT.PreviewBarOf = BarOf

-- 1.5.2: detect a right-side level badge touching the health bar so outer right halo rings do not cut across it.
local function HasRightBadge(uf, barRight, scale, pixel)
  if type(uf) ~= "table" then return false end
  local badge = rawget(uf, "levelFrame") or rawget(uf, "LevelFrame")
             or rawget(uf, "levelBorder") or rawget(uf, "level")
             or rawget(uf, "LevelText") or rawget(uf, "levelText")
  if type(badge) ~= "table" or not badge.IsShown or not badge:IsShown() or not badge.GetLeft then return false end
  local bl = badge:GetLeft()
  if not bl then return false end
  local bs = badge.GetEffectiveScale and badge:GetEffectiveScale()
  if not bs then
    local parent = badge.GetParent and badge:GetParent()
    bs = type(parent) == "table" and parent.GetEffectiveScale and parent:GetEffectiveScale()
  end
  if not bs then return false end
  local edge = bl * (bs / scale)
  return edge >= barRight - 6 * pixel and edge <= barRight + (#RINGS + 2) * pixel
end

-- Copy the plate's rectangle (the glow: its health bar's) into a marker (every frame while shown).
local function FollowOn(f, st)
  local p = st.plate
  if not p or not p:IsVisible() then f:Hide(); st.plate = nil; return end
  local src, uf = p, nil
  if not f.classic then
    local bar, frame = BarOf(p)
    if bar then src, uf = bar, frame end
  end
  local l, b, w, h = src:GetRect()
  if not l or not w then f:Hide(); st.plate = nil; return end
  local scale = UIParent:GetEffectiveScale()
  local e = src:GetEffectiveScale() / scale
  local lift = 0   -- 1.5.1: how far the name stands above the bar (UI units), for the chevron
  local rightClip = false
  local pixel = PixelUnit(scale)
  if uf then
    local name = rawget(uf, "name")
    local top = type(name) == "table" and name.IsShown and name:IsShown() and name.GetTop and name:GetTop()
    -- GetTop is in the name's parent's scale; no parent scale: no lift.
    local parent = top and name.GetParent and name:GetParent()
    local ps = type(parent) == "table" and parent.GetEffectiveScale and parent:GetEffectiveScale()
    if top and ps then lift = math.max(0, top * (ps / scale) - (b + h) * e) end
    rightClip = HasRightBadge(uf, (l + w) * e, scale, pixel)
  end
  -- Keep at least one whole screen pixel between the outline and the health bar.
  local pad = f.classic and PAD * f.size or math.max(GLOW_PAD * f.size, pixel)
  l, b, w, h = l * e - pad, b * e - pad, w * e + 2 * pad, h * e + 2 * pad
  if not f.classic then
    local left, bottom = math.floor(l / pixel + 0.5), math.floor(b / pixel + 0.5)
    local width = math.max(2, math.floor((l + w) / pixel + 0.5) - left)
    local height = math.max(2, math.floor((b + h) / pixel + 0.5) - bottom)
    local liftPx = math.floor(lift / pixel + 0.5) * pixel
    if f.chevLift ~= liftPx or f.rightClip ~= rightClip then
      f.chevLift = liftPx
      f.rightClip = rightClip
      f.glowPixel = nil
    end
    GlowLayout(f, pixel)
    l, b, w, h = left * pixel, bottom * pixel, width * pixel, height * pixel
  elseif f.thin then
    -- Round both outside edges in screen pixels before converting back to UI units.
    local left, bottom = math.floor(l / pixel + 0.5), math.floor(b / pixel + 0.5)
    local width = math.max(2, math.floor((l + w) / pixel + 0.5) - left)
    local height = math.max(2, math.floor((b + h) / pixel + 0.5) - bottom)
    ThinArms(f, pixel, width, height)
    l, b, w, h = left * pixel, bottom * pixel, width * pixel, height * pixel
  end
  if l == st.lastL and b == st.lastB and w == st.lastW and h == st.lastH then return end
  st.lastL, st.lastB, st.lastW, st.lastH = l, b, w, h
  f:ClearAllPoints()
  f:SetPoint("BOTTOMLEFT", UIParent, "BOTTOMLEFT", l, b)
  f:SetWidth(w)
  f:SetHeight(h)
end
-- 1.5.0: a short fade-in when the marker moves to another plate (the glow style only).
function AT.PreviewFadeStart(f)
  if not f or f.classic then return end
  f.fadeAt = GetTime()
  f:SetAlpha(0)
end
local function FadeStep(f)
  if not f or not f.fadeAt then return end
  local target = f.alphaTarget or 1
  local k = (GetTime() - f.fadeAt) / FADE
  if k >= 1 then f.fadeAt = nil; f:SetAlpha(target) else f:SetAlpha(target * k) end
end
AT.PreviewFadeStep = FadeStep
local function Follow() FollowOn(marker, pv); FadeStep(marker) end
local function AllyOnUpdate() if pa.plate then FollowOn(allyMarker, pa); FadeStep(allyMarker) end end   -- 1.4.0

-- 1.4.0: the ally marker's update (after the enemy one, same tick).
function AT.PreviewTickAlly()
  local f = AT.PreviewDecideAlly()
  if not f then
    if allyMarker and allyMarker:IsShown() then allyMarker:Hide() end
    pa.plate = nil
    return nil
  end
  MakeAllyMarker()
  if not allyMarker:GetScript("OnUpdate") then allyMarker:SetScript("OnUpdate", AllyOnUpdate) end
  if f ~= pa.plate then pa.plate = f; pa.lastL = nil; AT.PreviewFadeStart(allyMarker) end
  FollowOn(allyMarker, pa)
  if pa.plate and not allyMarker:IsShown() then allyMarker:Show() end
  return f
end

-- 1.5.2: gently dim non-targeted nameplates while an active target exists, restoring 1.0 immediately when target clears or changes.
local dimmed = setmetatable({}, { __mode = "k" })
AT.previewDimmed = dimmed

local function DimTargetOf(p)
  if type(p) ~= "table" then return nil end
  local uf = rawget(p, "UnitFrame")
  if type(uf) == "table" and type(uf.SetAlpha) == "function" then return uf end
  if type(p.SetAlpha) == "function" then return p end
  return nil
end

local function GetPlateAlpha(target)
  if target and type(target.GetAlpha) == "function" then
    local ok, a = pcall(target.GetAlpha, target)
    if ok and type(a) == "number" then return a end
  end
  return 1
end

local function SetPlateAlpha(target, alpha)
  if target and type(target.SetAlpha) == "function" then
    pcall(target.SetAlpha, target, alpha)
  end
end

local function RestoreAllDimmed()
  for t, orig in pairs(dimmed) do
    SetPlateAlpha(t, type(orig) == "number" and orig or 1)
    dimmed[t] = nil
  end
end
AT.PreviewDimClear = RestoreAllDimmed

local function UpdateDimming(pickPlate, allyPlate)
  local db = AT.DB()
  if not (AT.IsEnabled() and db and db.preview and db.previewDim and UnitExists and UnitExists("target")) then
    RestoreAllDimmed()
    return
  end
  if db.previewCombat and (not InCombatLockdown or not InCombatLockdown()) then
    RestoreAllDimmed()
    return
  end
  local targetPlate = PlateOf("target")
  local keepT, keepP, keepA = DimTargetOf(targetPlate), DimTargetOf(pickPlate), DimTargetOf(allyPlate)
  local want = {}
  local TOK = AT.PLATE_TOKENS
  if TOK then
    for i = 1, #TOK do
      local u = TOK[i]
      if UnitExists(u) and not UnitIsUnit(u, "player") and (not UnitCanAttack or UnitCanAttack("player", u)) then
        local p = AT.PlateForUnit(u)
        if p and p.IsVisible and p:IsVisible() then
          local t = DimTargetOf(p)
          if t and t ~= keepT and t ~= keepP and t ~= keepA then
            local live = GetPlateAlpha(t)
            -- Skip plates intentionally hidden by nameplate add-ons (alpha near 0), even if dimmed earlier.
            if live < 0.05 then
              dimmed[t] = nil
            else
              local cur = dimmed[t]
              want[t] = cur ~= nil and cur or live
            end
          end
        end
      end
    end
  end
  for t, orig in pairs(dimmed) do
    if want[t] == nil then
      SetPlateAlpha(t, type(orig) == "number" and orig or 1)
      dimmed[t] = nil
    end
  end
  for t, orig in pairs(want) do
    dimmed[t] = orig
    local targetAlpha = orig < DIM_ALPHA and orig or DIM_ALPHA
    SetPlateAlpha(t, targetAlpha)
  end
end
AT.PreviewDimUpdate = UpdateDimming

-- One preview update (10 a second): decide, then show / hide / recolour.
function AT.PreviewTick()
  AT.PreviewTickAlly()   -- 1.4.0 (nothing when the ally marker is not wanted)
  local f, state = AT.PreviewDecide()
  if not f then
    if marker and marker:IsShown() then marker:Hide() end
    pv.plate = nil
    UpdateDimming(nil, pa.plate)
    return nil
  end
  MakeMarker()
  if f ~= pv.plate then pv.plate = f; pv.lastL = nil; AT.PreviewFadeStart(marker) end
  SetState(state)
  Follow()
  if pv.plate and not marker:IsShown() then marker:Show() end
  -- 1.4.0: lock sign while the lock is on and the target is kept
  local locked = state == "keep" and AT.IsLocked and AT.IsLocked()
  if locked then
    if not marker.lock:IsShown() then marker.lock:Show() end
  elseif marker.lock:IsShown() then
    marker.lock:Hide()
  end
  if not marker.classic then   -- 1.5.0: the lock sign takes the chevron's place
    if locked then marker.chev:Hide() elseif not marker.chev:IsShown() then marker.chev:Show() end
  end
  UpdateDimming(pv.plate, pa.plate)
  return f, state
end

local function OnTick(_, elapsed)
  pv.acc = pv.acc + elapsed
  if pv.acc < AT.PREVIEW_INTERVAL then return end
  pv.acc = 0
  AT.PreviewTick()
end

local function OnTickerEvent(_, event, unit)
  if event == "PLAYER_TARGET_CHANGED" then
    UpdateDimming(pv.plate, pa.plate)
    pv.acc = AT.PREVIEW_INTERVAL
  elseif event == "NAME_PLATE_UNIT_REMOVED" and unit then
    local p = AT.PlateForUnit and AT.PlateForUnit(unit)
    local t = DimTargetOf(p)
    if t and dimmed[t] then
      local orig = dimmed[t]
      dimmed[t] = nil
      if GetPlateAlpha(t) >= 0.05 then
        SetPlateAlpha(t, type(orig) == "number" and orig or 1)
      end
    end
  end
end

-- Start / stop the updates (called after every AT.Apply, out of combat; the
-- ticker frame is ours and unprotected, so showing it in combat would also be fine).
function AT.PreviewRefresh()
  if not ticker then
    ticker = CreateFrame("Frame", "AutoTargetPreviewTicker", UIParent)
    ticker:SetScript("OnUpdate", OnTick)
    ticker:SetScript("OnEvent", OnTickerEvent)
    ticker:RegisterEvent("PLAYER_TARGET_CHANGED")
    pcall(ticker.RegisterEvent, ticker, "NAME_PLATE_UNIT_REMOVED")
  end
  MakeMarker()
  if not marker:GetScript("OnUpdate") then marker:SetScript("OnUpdate", function() if pv.plate then Follow() end end) end
  ApplyLook()
  local db = AT.DB()
  -- 1.4.0: the ticker also runs for the ally marker alone
  local allyWanted = db.previewAlly and AT.HealActive and AT.HealActive()
  if AT.IsEnabled() and (db.preview or allyWanted) then
    ticker:Show()
    pv.acc = AT.PREVIEW_INTERVAL      -- decide on the next frame
  else
    ticker:Hide()
  end
  if not (AT.IsEnabled() and db.preview) then
    marker:Hide()
    pv.plate = nil
    RestoreAllDimmed()
  elseif not db.previewDim then
    RestoreAllDimmed()
  end
  if not allyWanted and allyMarker then allyMarker:Hide(); pa.plate = nil end
end
AT.RegisterCallback(function() AT.PreviewRefresh() end)

-- Right after a press: decide again on the next frame (the target changed).
function AT.PreviewAfterPress(btn)
  pv.acc = AT.PREVIEW_INTERVAL
  AT.PreviewCheckAfter(btn)
end

---------------------------------------------------------------------------
-- "/autotarget preview check on": does the preview agree with the real pick?
-- An insecure PreClick on the two pick buttons runs the copy at the very
-- instant of the press; after the click the secure choice ("lasttok", written
-- by PICK_SNIPPET) is compared with it. Off by default: with it off the pick
-- buttons have no PreClick at all (1.2.0's buttons exactly).
---------------------------------------------------------------------------
local check = { on = false, same = 0, diff = 0, lastDiff = nil, predicted = nil }
AT.previewCheck = check

local function PreClick(btn)
  if not AT.MirrorReady() then check.predicted = nil; return end
  AT.MirrorAdoptMemory()
  check.predicted = AT.MirrorChoose(btn:GetAttribute("aim-at") or "centre", btn:GetAttribute("at-always") == 1)
end

function AT.PreviewCheckAfter(btn)
  if not check.on or not check.predicted then return end
  if IsModifiedClick("SELFCAST") or IsModifiedClick("FOCUSCAST") then check.predicted = nil; return end
  local real = AT.header and AT.header:GetAttribute("lasttok")
  if real == check.predicted then
    check.same = check.same + 1
  else
    check.diff = check.diff + 1
    check.lastDiff = ("%s preview=%s pick=%s"):format(date("%H:%M:%S"), tostring(check.predicted), tostring(real))
  end
  check.predicted = nil
end

function AT.PreviewCheckSet(on)
  if InCombatLockdown() then AT.Print("In combat: try again when combat ends."); return false end
  check.on = on and true or false
  for _, name in ipairs({ AT.PICK_BUTTON, AT.PICK_PAD_BUTTON, AT.PICK_ALWAYS_BUTTON, AT.PICK_PAD_ALWAYS_BUTTON }) do
    local b = _G[name]
    if b then b:SetScript("PreClick", check.on and PreClick or nil) end
  end
  if check.on then check.same, check.diff, check.lastDiff = 0, 0, nil end
  return true
end

function AT.PreviewCheckLine()
  if not check.on then return "preview check: off (/autotarget preview check on)" end
  return ("preview check: the preview agreed with the real pick %d of %d presses%s"):format(check.same,
         check.same + check.diff, check.lastDiff and (" (last disagreement " .. check.lastDiff .. ")") or "")
end
