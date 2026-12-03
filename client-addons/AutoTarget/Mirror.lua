-- Mirror.lua (1.3.0) - the secure chooser's own text, run by insecure code.
--
-- The preview (Preview.lua) must show the SAME enemy the next press takes.
-- Instead of a second copy of the rule, this file compiles Rule.lua's
-- CHOOSE_SNIPPET (and CHOOSE11_SNIPPET) text as an ordinary Lua chunk and runs
-- it with an environment that offers the same names the restricted
-- environment offers (RestrictedEnvironment.lua), backed by the ordinary API:
--   UnitExists, UnitIsDead              -> the same client functions
--   PlayerCanAttack / PlayerCanAssist   -> UnitCanAttack / UnitCanAssist("player", u),
--   PlayerInCombat                      -> UnitAffectingCombat("player" or "pet"),
--                                          exactly as RestrictedEnvironment.lua defines them
--   newtable                            -> a few tables reused (wiped) on every run
--   tinsert, strmatch, tonumber, type   -> the same functions
--   format                              -> returns "" (the reason text is not
--                                          needed here; this keeps a run from
--                                          making new strings)
--   self                                -> a stand-in of the header: its attributes
--                                          are the real header's (read only)
--   frames                              -> the real plate frames (only read:
--                                          GetAttribute, GetRect, IsVisible, ...)
-- It always runs "dry" (third argument true): nothing is remembered and no
-- attribute is written. What the secure copy remembers about the target's
-- plate in combat (atTP / atTS / atGen) is copied in from the header
-- attributes "memtok" / "memgen" / "memn" that a real press publishes
-- (AT.MirrorAdoptMemory, called right after each press and on every update).
-- Plates: the secure copy reads the pool (frame references made out of combat)
-- plus the protected children of WorldFrame. This copy finds the same frames
-- through the nameplateN tokens (GetNamePlateForUnit); when WorldFrame is not
-- protected, only plates already in the pool are used, as the secure copy does
-- (probe 8: WorldFrame:IsProtected() is 1 in and out of combat on this client). A run makes no garbage (tests: aim13.lua, 1000 runs).
-- 1.4.2: the plate left for a refusal (atRP) is copied in from "memref" the same way; the pointer the last
-- press saw ("pmx" / "pmy" / "pmo") is a header attribute, read live like the others.
-- 1.4.0: the ally chooser (HELP_CHOOSE_SNIPPET) is compiled the same way and
-- shares the same environment (so the same target-plate memory); the header's
-- "lock" attribute is read live like every other attribute.

local AT = AutoTarget

AT.PLATE_TOKENS, AT.PLATE_TARGET_TOKENS = {}, {}
for i = 1, 40 do
  AT.PLATE_TOKENS[i] = "nameplate" .. i
  -- Kept alive on purpose: the chooser builds u .. "target"; an equal string
  -- that already exists is reused by Lua, so that line allocates nothing.
  AT.PLATE_TARGET_TOKENS[i] = "nameplate" .. i .. "target"
end
local TOK = AT.PLATE_TOKENS

local function Compile(body)
  if type(loadstring) ~= "function" or type(setfenv) ~= "function" then return nil, "no loadstring / setfenv" end
  local def, err = loadstring("return function (self, ...) " .. body .. "\nend", "AutoTarget mirror")
  if not def then return nil, err end
  setfenv(def, {})
  return def()
end

local m = {}          -- mirror state
AT.mirror = m

local function Wipe(t)
  for k in pairs(t) do t[k] = nil end
  return t
end

-- realHeader: the AutoTarget header (attributes are read from it).
-- screen: the AutoTargetScreen frame. plateFor(unit) -> plate frame or nil.
-- tpFrame() -> the frame last written as frame reference "tp" (AT.SyncTarget).
-- pooled(frame) -> true when the frame is in the secure pool (p1..pN).
function AT.MirrorInit(realHeader, screen, plateFor, tpFrame, pooled)
  m.header, m.screen, m.plateFor, m.tpFrame, m.pooled = realHeader, screen, plateFor, tpFrame, pooled
  m.lastMemn = nil
  local tables, nTables = { {}, {}, {}, {} }, 0
  m.resetTables = function() nTables = 0 end
  local env = {}
  m.env = env
  env.UnitExists = function(u) return UnitExists(u) end
  env.UnitIsDead = function(u) return UnitIsDead(u) end
  env.PlayerCanAttack = function(u) return UnitCanAttack("player", u) end
  env.PlayerCanAssist = function(u) return UnitCanAssist("player", u) end
  env.PlayerInCombat = function() return UnitAffectingCombat("player") or UnitAffectingCombat("pet") end
  env.newtable = function()
    nTables = nTables + 1
    local t = tables[nTables]
    if not t then t = {}; tables[nTables] = t end
    return Wipe(t)
  end
  env.tinsert = table.insert
  env.strmatch = string.match
  env.tonumber = tonumber
  env.type = type
  env.format = function() return "" end
  -- stand-in of the header
  local fh = {}
  local scr, world = {}, {}
  function fh:GetAttribute(k)
    if k == "np" then return 0 end        -- the pool is read through the world walk below
    return realHeader:GetAttribute(k)
  end
  function fh:SetAttribute() end         -- never writes (dry run)
  function fh:GetFrameRef(k)
    if k == "screen" then return scr elseif k == "world" then return world elseif k == "tp" then return tpFrame() end
    return nil
  end
  -- the screen, as RestrictedFrames.lua HANDLE:GetRect / GetEffectiveScale / GetMousePosition
  function scr:IsProtected() return true end
  function scr:GetRect() return screen:GetRect() end
  function scr:GetEffectiveScale() return screen:GetEffectiveScale() end
  function scr:GetMousePosition()
    local x, y = GetCursorPosition()
    local l, b, w, h = screen:GetRect()
    if not w or not h or w == 0 or h == 0 then return nil end
    local e = screen:GetEffectiveScale()
    x, y = x / e - l, y / e - b
    if x < 0 or x > w or y < 0 or y > h then return nil end
    return x / w, y / h
  end
  -- WorldFrame's plates
  function world:IsProtected() return true end
  function world:GetChildList(t)
    local wf = rawget(_G, "WorldFrame")
    local walk = wf and wf:IsProtected() and true or false   -- the secure copy walks WorldFrame only then
    for i = 1, #TOK do
      local u = TOK[i]
      if UnitExists(u) then
        local f = plateFor(u)
        if f and (walk or pooled(f)) then t[#t + 1] = f end
      end
    end
    return t
  end
  m.fh = fh
  local choose, e1 = Compile(AT.CHOOSE_SNIPPET)
  local choose11, e2 = Compile(AT.CHOOSE11_SNIPPET)
  local chooseHelp, e3 = Compile(AT.HELP_CHOOSE_SNIPPET)   -- 1.4.0
  if not choose or not choose11 or not chooseHelp then
    m.ready, m.err = false, tostring(e1 or e2 or e3)   -- no preview (the press itself is not affected)
    return false
  end
  local control = {}
  function control:RunAttribute(attr, ...)
    if attr == "at-choose11" then return choose11(fh, ...) end
    if attr == "at-choose-help" then return chooseHelp(fh, ...) end
    return choose(fh, ...)
  end
  env.control = control
  setfenv(choose, env)
  setfenv(choose11, env)
  setfenv(chooseHelp, env)
  m.choose = choose
  m.chooseHelp = chooseHelp
  m.ready = true
  return true
end

function AT.MirrorReady() return m.ready == true end

-- What the secure chooser remembers, copied from the header after a press.
function AT.MirrorAdoptMemory()
  if not m.ready then return false end
  local h = m.header
  local n = h:GetAttribute("memn")
  if n == m.lastMemn then return false end
  m.lastMemn = n
  local env = m.env
  env.atGen = h:GetAttribute("memgen")
  local t = h:GetAttribute("memtok")
  if type(t) == "string" and t ~= "" then
    local f = m.plateFor(t)
    env.atTP = f
    env.atTS = f and "plate" or "unknown"
  else
    env.atTP, env.atTS = nil, "unknown"
  end
  -- 1.4.2: the plate the secure copy left because the game refused it ("no back and forth")
  local r = h:GetAttribute("memref")
  env.atRP = (type(r) == "string" and r ~= "") and m.plateFor(r) or nil
  return true
end

-- The token the next press would choose now: "keep" | "mouseover" |
-- "nameplateN" | "nearest" | "next" | "none" (nil when not ready).
-- 1.4.0: always = the per-ability rule "always the one I look at".
function AT.MirrorChoose(aimAt, always)
  if not m.ready then return nil end
  m.resetTables()
  return (m.choose(m.fh, aimAt or "centre", false, true, always and true or false))
end

-- 1.4.0: the ally the next helpful press would go to: "mouseover" | "keep" |
-- "nameplateN" | "self" | "none" (nil when not ready). mode "help" | "dead".
function AT.MirrorChooseHelp(aimAt, mode, always)
  if not m.ready then return nil end
  m.resetTables()
  return (m.chooseHelp(m.fh, aimAt or "centre", false, true, mode or "help", always and true or false))
end
