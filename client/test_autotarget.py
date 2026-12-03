from pathlib import Path
import unittest
from lupa.lua51 import LuaRuntime


ROOT = Path(__file__).resolve().parents[1]
MOCK = r'''
SPELLS = {
 Fireball = { harm = true },
 ["Flash Heal"] = { help = true },
 ["Holy Shock"] = { harm = true, help = true },
 Attack = { attack = true },
 ["Arcane Intellect"] = { help = true },
}
function IsHarmfulSpell(name) local s = SPELLS[name]; return s and s.harm and 1 or nil end
function IsHelpfulSpell(name) local s = SPELLS[name]; return s and s.help and 1 or nil end
function IsAttackSpell(name) local s = SPELLS[name]; return s and s.attack and 1 or nil end

-- The chooser runs in the game's restricted environment: only these names exist there.
units, combat = {}, false
local function U(u) return units[u] end
SW, SH = 1365, 768
local Handle = {}
Handle.__index = Handle
function Handle:GetAttribute(k) return self.a[k] end
function Handle:SetAttribute(k, v) self.a[k] = v end
function Handle:GetMousePosition() if mouse then return mouse[1], mouse[2] end end
function Handle:GetFrameRef(k) return self.refs[k] end
function Handle:IsProtected() return true end
function Handle:IsVisible() return self.visible ~= false end
function Handle:GetEffectiveScale() return self.eff end
function Handle:GetRect() local r = self.rect; return r.l / self.eff, r.b / self.eff, r.w / self.eff, r.h / self.eff end
function Handle:GetChildList(t) return t end
function NewHandle(a, refs, rect, eff)
 return setmetatable({ a = a, refs = refs or {}, rect = rect, eff = eff or 1 }, Handle)
end
function NewPlate(unit, x, bottom)
 return NewHandle({ unit = unit }, nil, { l = x - 55, b = bottom, w = 110, h = 22 }, 1.2)
end
control = {}
env = {
 control = control,
 UnitExists = function(u) return U(u) ~= nil end,
 UnitIsDead = function(u) return U(u) and U(u).dead or false end,
 PlayerCanAttack = function(u) return U(u) and U(u).hostile or false end,
 PlayerCanAssist = function(u) return U(u) and U(u).friendly or false end,
 PlayerInCombat = function() return combat end,
 newtable = function() return {} end, tinsert = table.insert, strmatch = string.match,
 format = string.format, tonumber = tonumber, type = type,
}
setmetatable(env, { __index = function() return nil end })
'''

SETUP = r'''
header = NewHandle({ fb = 1, aim = 1, aimsize = AutoTarget.AIM_SIZE_DEFAULT, aimyw = AutoTarget.AIM_Y_WEIGHT, np = 0,
 sw = 1, stick = AutoTarget.STICK_MARGIN, tgen = 0, tstate = "none", nokeep = 0,
 ["at-choose"] = AutoTarget.CHOOSE_SNIPPET, ["at-choose11"] = AutoTarget.CHOOSE11_SNIPPET },
 { screen = NewHandle({}, nil, { l = 0, b = 0, w = SW, h = SH }, 0.85), world = NewHandle({}) })
local function Compile(body)
 local def = assert(loadstring("return function (self, ...) " .. body .. "\nend"))
 setfenv(def, {})
 local f = def()
 setfenv(f, env)
 return f
end
function control:RunAttribute(name, ...) return Compile(header.a[name])(header, ...) end
choose = Compile(AutoTarget.CHOOSE_SNIPPET)
-- What the add-on does out of combat: tell the chooser which plate is the target.
function Sync(state, plate)
 header.a.tgen = header.a.tgen + 1
 header.a.tstate = state
 header.refs.tp = plate
end
function Pool(list)
 header.a.np = #list
 for i, p in ipairs(list) do header.refs["p" .. i] = p end
end
HOST, DEAD, FRIEND = { hostile = true }, { hostile = true, dead = true }, { hostile = false }
CX, CY = SW / 2, SH / 2
'''


class AutoTargetTest(unittest.TestCase):
    def setUp(self):
        self.lua = LuaRuntime(unpack_returned_tuples=True)
        self.lua.execute(MOCK)
        source = ROOT / 'client-addons/AutoTarget/Rule.lua'
        self.lua.execute(source.read_text(encoding='utf-8'))
        self.lua.execute(SETUP)

    def choose(self):
        return self.lua.eval('(choose(header, "centre"))')

    def dry(self):
        return self.lua.eval('(choose(header, "centre", false, true))')

    def test_secure_snippets_obey_the_restricted_code_rules(self):
        for name in ('CHOOSE_SNIPPET', 'CHOOSE11_SNIPPET', 'PICK_SNIPPET', 'WHO_SNIPPET', 'KEY_SNIPPET',
                     'HELP_CHOOSE_SNIPPET', 'HELP_PICK_SNIPPET', 'WHO_HELP_SNIPPET', 'LOCK_SNIPPET', 'LOCK_TAP_SNIPPET'):
            self.assertFalse(self.lua.eval(f'AutoTarget.{name}:find("function", 1, true) ~= nil'), name)
            self.assertFalse(self.lua.eval(f'AutoTarget.{name}:find("[{{}}]") ~= nil'), name)

    def test_macro_text_for_each_choice(self):
        macro = 'AutoTarget.MacroFor'
        self.assertEqual(self.lua.eval(f'{macro}("keep", false, true)'), '')
        self.assertEqual(self.lua.eval(f'{macro}("nameplate2", false, false)'),
                         '/target [target=nameplate2,harm,nodead]')
        self.assertEqual(self.lua.eval(f'{macro}("nameplate2", false, true)'),
                         '/target [target=nameplate2,harm,nodead]\n/targetenemy [noharm][dead]')
        self.assertEqual(self.lua.eval(f'{macro}("nearest", true, true)'),
                         '/targetenemy [noharm][dead]\n/startattack [harm,nodead]')
        self.assertEqual(self.lua.eval(f'{macro}("none", true, true)'), '')
        self.assertEqual(self.lua.eval(f'{macro}("next", false, true)'), '/targetenemy')

    def test_only_harmful_actions_are_picked_for(self):
        harmful = 'AutoTarget.IsHarmfulSpellName'
        self.assertTrue(self.lua.eval(f'{harmful}("Fireball")'))
        self.assertTrue(self.lua.eval(f'{harmful}("Attack")'))
        self.assertFalse(self.lua.eval(f'{harmful}("Flash Heal")'))
        self.assertFalse(self.lua.eval(f'{harmful}("Arcane Intellect")'))
        self.assertFalse(self.lua.eval(f'{harmful}("")'))

    def test_spell_that_heals_and_harms_is_dual(self):
        self.assertTrue(self.lua.eval('AutoTarget.IsDualSpellName("Holy Shock")'))
        self.assertFalse(self.lua.eval('AutoTarget.IsDualSpellName("Fireball")'))
        self.assertEqual(self.lua.eval('AutoTarget.PrefixLine(nil, true)'),
                         '/click [nohelp][dead] AutoTargetPick\n')
        self.assertEqual(self.lua.eval('AutoTarget.PrefixLine()'), '/click AutoTargetPick\n')

    def test_living_enemy_target_in_the_middle_is_kept(self):
        self.lua.execute('''
            units.target = HOST; units.nameplate1 = HOST
            local p = NewPlate("nameplate1", CX, CY); Pool({ p }); Sync("plate", p)
        ''')
        self.assertEqual(self.choose(), 'keep')

    def test_enemy_under_the_mouse_comes_before_the_plates(self):
        # 1.4.2: only a pointer that moved since the last press steers the pick (header pmx / pmy = the last press)
        self.lua.execute('units.mouseover = HOST; mouse = { 0.7, 0.4 }; units.nameplate1 = HOST; Pool({ NewPlate("nameplate1", CX, CY) })')
        self.lua.execute('header.a.pmx, header.a.pmy = 0.2, 0.2')
        self.assertEqual(self.choose(), 'mouseover')
        self.lua.execute('mouse = nil')
        self.assertEqual(self.dry(), 'nameplate1')

    def test_a_pointer_that_has_not_moved_does_not_steer_the_pick(self):
        # 1.4.2: a parked or frozen pointer over an enemy (a controller's crosshair, a mouse left there) is not a choice
        self.lua.execute('units.mouseover = HOST; mouse = { 0.7, 0.4 }; units.nameplate1 = HOST; Pool({ NewPlate("nameplate1", CX, CY) })')
        self.lua.execute('header.a.pmx, header.a.pmy = 0.7, 0.4')
        self.assertEqual(self.dry(), 'nameplate1')

    def test_parked_pointer_allows_reaim_after_manual_target_change_in_combat(self):
        self.lua.execute('''
            local aimed, other = { hostile = true }, { hostile = true }
            units.mouseover, units.nameplate1, units.nameplate2 = aimed, aimed, other
            Pool({ NewPlate("nameplate1", CX, CY), NewPlate("nameplate2", CX + 0.30 * SH, CY) })
            combat, mouse = true, { 0.5, 0.5 }
            header.a.pmx, header.a.pmy = 0.2, 0.2
        ''')
        self.assertEqual(self.choose(), 'mouseover')
        self.lua.execute('units.target = units.nameplate2')
        self.assertEqual(self.choose(), 'nameplate1')

    def test_target_behind_the_camera_gives_way_to_the_enemy_in_the_middle(self):
        self.lua.execute('''
            OLD, NEW = { hostile = true }, { hostile = true }
            units.target, units.nameplate1, units.nameplate2 = OLD, OLD, NEW
            local old = NewPlate("nameplate1", CX, CY)
            Pool({ old, NewPlate("nameplate2", CX + 15, CY + 10) }); Sync("plate", old)
            old.visible = false
        ''')
        self.assertEqual(self.choose(), 'nameplate2')

    def test_target_in_the_middle_is_kept_beside_a_slightly_nearer_one(self):
        self.lua.execute('''
            A, B = { hostile = true }, { hostile = true }
            units.target, units.nameplate1, units.nameplate2 = A, A, B
            local a = NewPlate("nameplate1", CX + 0.04 * SH, CY)
            Pool({ a, NewPlate("nameplate2", CX - 0.01 * SH, CY) }); Sync("plate", a)
        ''')
        self.assertEqual(self.dry(), 'keep')
        self.lua.execute('header.refs.p1.rect.l = CX + 0.10 * SH - 55')
        self.assertEqual(self.dry(), 'nameplate2')

    def test_target_off_screen_and_nobody_in_the_middle_takes_the_nearest(self):
        self.lua.execute('''
            A = { hostile = true }
            units.target, units.nameplate1 = A, A
            local a = NewPlate("nameplate1", -300, CY); Pool({ a }); Sync("plate", a)
        ''')
        self.assertEqual(self.dry(), 'next')
        self.lua.execute('header.a.fb = 0')
        self.assertEqual(self.dry(), 'keep')

    def test_refused_target_is_left(self):
        self.lua.execute('''
            Z, G = { hostile = true }, { hostile = true }
            units.target, units.nameplate1, units.nameplate2 = Z, Z, G
            local z = NewPlate("nameplate1", CX, CY)
            Pool({ z, NewPlate("nameplate2", CX + 0.12 * SH, CY) }); Sync("plate", z)
        ''')
        self.assertEqual(self.dry(), 'keep')
        self.lua.execute('header.a.nokeep = 1')
        # one evaluation: the press, then the mark it cleared
        self.assertEqual(self.lua.eval('(choose(header, "centre")) .. ":" .. header.a.nokeep'), 'nameplate2:0')

    def test_friendly_or_unattackable_target_is_never_kept(self):
        self.lua.execute('''
            units.target = FRIEND; units.nameplate1 = FRIEND; units.nameplate2 = HOST
            Pool({ NewPlate("nameplate1", CX, CY), NewPlate("nameplate2", CX + 0.15 * SH, CY) })
        ''')
        self.assertEqual(self.dry(), 'nameplate2')

    def test_option_off_is_the_version_1_1_rule(self):
        self.lua.execute('''
            OLD, NEW = { hostile = true }, { hostile = true }
            units.target, units.nameplate1, units.nameplate2 = OLD, OLD, NEW
            local old = NewPlate("nameplate1", CX, CY); old.visible = false
            Pool({ old, NewPlate("nameplate2", CX, CY) }); Sync("plate", old)
            header.a.sw = 0
        ''')
        self.assertEqual(self.choose(), 'keep')

    def test_middle_of_the_screen_wins_over_nearer_at_the_side(self):
        self.lua.execute('''
            units.nameplate1, units.nameplate2 = HOST, HOST
            Pool({ NewPlate("nameplate1", CX + 420, CY - 150), NewPlate("nameplate2", CX + 10, CY + 20) })
        ''')
        self.assertEqual(self.choose(), 'nameplate2')

    def test_dead_and_friendly_plates_are_skipped(self):
        self.lua.execute('''
            units.nameplate1, units.nameplate2, units.nameplate3 = DEAD, FRIEND, HOST
            Pool({ NewPlate("nameplate1", CX, CY), NewPlate("nameplate2", CX + 5, CY),
                   NewPlate("nameplate3", CX + 90, CY + 10) })
        ''')
        self.assertEqual(self.choose(), 'nameplate3')

    def test_nobody_in_the_circle_uses_the_nearest_enemy_option(self):
        self.lua.execute('''
            units.nameplate1 = HOST
            Pool({ NewPlate("nameplate1", 80, 300) })
        ''')
        self.assertEqual(self.choose(), 'nearest')
        self.lua.execute('header.a.fb = 0')
        self.assertEqual(self.choose(), 'none')

    def test_without_nameplate_tokens_only_the_simple_rule_runs(self):
        self.lua.execute('''
            header.a.aim = 0
            units.nameplate1 = HOST
            Pool({ NewPlate("nameplate1", CX, CY) })
        ''')
        self.assertEqual(self.choose(), 'nearest')

    # 1.3.0: prefer enemies that are fighting me
    def fight_layout(self, weight, in_combat=True):
        self.lua.execute(f'''
            combat = {"true" if in_combat else "false"}
            header.a.pf, header.a.pfw = 1, {weight}
            units.nameplate1 = HOST
            units.nameplate2 = HOST
            units.nameplate2target = {{ friendly = true }}
            Pool({{ NewPlate("nameplate1", CX + 0.02 * SH, CY), NewPlate("nameplate2", CX + 0.15 * SH, CY) }})
        ''')

    def test_monster_fighting_me_at_the_edge_beats_a_bystander_by_the_weight(self):
        self.fight_layout(0.15)
        self.assertEqual(self.dry(), 'nameplate2')
        self.lua.execute('header.a.pfw = 0.10')
        self.assertEqual(self.dry(), 'nameplate1')     # the bystander is 0.13 nearer: more than 0.10

    def test_preference_does_nothing_out_of_combat_or_when_off(self):
        self.fight_layout(0.30, in_combat=False)
        self.assertEqual(self.dry(), 'nameplate1')
        self.lua.execute('combat = true; header.a.pf = 0')
        self.assertEqual(self.dry(), 'nameplate1')

    def test_own_target_is_never_handicapped(self):
        self.lua.execute('''
            combat = false
            T, B = { hostile = true }, { hostile = true }
            units.target, units.nameplate1, units.nameplate2 = T, T, B
            local t = NewPlate("nameplate1", CX + 0.12 * SH, CY)
            Pool({ t, NewPlate("nameplate2", CX, CY) }); Sync("plate", t)
            combat = true; header.a.pf, header.a.pfw = 1, 0.10
        ''')
        # 1.4.2: in combat the remembered target in the circle is targeted again by its plate (the same unit)
        self.assertEqual(self.dry(), 'nameplate1')
        self.lua.execute('header.a.pf = 0')
        self.assertEqual(self.dry(), 'nameplate2')

    def test_marker_copy_of_the_rule_agrees_with_the_secure_chooser(self):
        self.fight_layout(0.15)
        self.lua.execute('''
            UnitExists = function(u) return units[u] ~= nil end
            UnitIsDead = function(u) return units[u] and units[u].dead or false end
            UnitCanAttack = function(_, u) return units[u] and units[u].hostile or false end
            UnitCanAssist = function(_, u) return units[u] and units[u].friendly or false end
            UnitAffectingCombat = function(u) return u == "player" and combat or nil end
            InCombatLockdown = function() return combat end
            WorldFrame = { IsProtected = function() return true end }
            GetCursorPosition = function() return -1, -1 end
        ''')
        self.lua.execute((ROOT / 'client-addons/AutoTarget/Mirror.lua').read_text(encoding='utf-8'))
        self.lua.execute('''
            local function plateFor(u)
              for i = 1, header.a.np do local p = header.refs["p" .. i]; if p.a.unit == u then return p end end
            end
            AutoTarget.MirrorInit(header, header.refs.screen, plateFor,
              function() return header.refs.tp end, function() return true end)
        ''')
        for weight in ('0.15', '0.10', '0'):
            self.lua.execute(f'header.a.pfw = {weight}')
            self.assertEqual(self.lua.eval('AutoTarget.MirrorChoose("centre")'), self.dry())


class AutoTarget14Test(AutoTargetTest):
    """1.4.0: heals go to the ally I look at, per-ability rules, the lock."""

    def setUp(self):
        super().setUp()
        self.lua.execute('''
            header.a["at-choose-help"] = AutoTarget.HELP_CHOOSE_SNIPPET
            header.a.hp, header.a.sf, header.a.lock, header.a.lockmode = 1, 1, 0, "hold"
            ALLY, DEADALLY = { friendly = true }, { friendly = true, dead = true }
            env.IsModifiedClick = function() return false end
            local function Snip(sig, body)
              local def = assert(loadstring("return function (" .. sig .. ") " .. body .. "\\nend"))
              setfenv(def, {})
              local f = def()
              setfenv(f, env)
              return f
            end
            env.owner = header
            help = Snip("self, ...", AutoTarget.HELP_CHOOSE_SNIPPET)
            helpPick = Snip("self, button, down", AutoTarget.HELP_PICK_SNIPPET)
            keySnip = Snip("self, button, down", AutoTarget.KEY_SNIPPET)
            lockSnip = Snip("self, button, down", AutoTarget.LOCK_SNIPPET)
            env.GetActionBarPage = function() return 1 end
            env.GetBonusBarOffset = function() return 0 end
            local HM = getmetatable(NewHandle({}))
            function HM:GetName() return self.name end
        ''')

    def heal(self, mode='help', always='false'):
        return self.lua.eval(f'(help(header, "centre", false, true, "{mode}", {always}))')

    def test_new_snippets_obey_the_restricted_code_rules(self):
        for name in ('HELP_CHOOSE_SNIPPET', 'HELP_PICK_SNIPPET', 'LOCK_SNIPPET', 'LOCK_TAP_SNIPPET'):
            self.assertFalse(self.lua.eval(f'AutoTarget.{name}:find("function", 1, true) ~= nil'), name)

    def test_heal_goes_to_the_ally_in_the_middle_never_to_an_enemy(self):
        self.lua.execute('''
            units.nameplate1, units.nameplate2, units.nameplate3 = HOST, ALLY, ALLY
            Pool({ NewPlate("nameplate1", CX, CY), NewPlate("nameplate2", CX + 0.03 * SH, CY),
                   NewPlate("nameplate3", CX + 0.12 * SH, CY) })
        ''')
        self.assertEqual(self.heal(), 'nameplate2')

    def test_nobody_in_the_aim_heals_me_or_leaves_it_to_the_game(self):
        self.lua.execute('units.nameplate1 = HOST; Pool({ NewPlate("nameplate1", CX, CY) })')
        self.assertEqual(self.heal(), 'self')
        self.lua.execute('header.a.sf = 0')
        self.assertEqual(self.heal(), 'none')

    def test_resurrection_wants_a_dead_ally(self):
        self.lua.execute('''
            units.nameplate1, units.nameplate2 = ALLY, DEADALLY
            Pool({ NewPlate("nameplate1", CX, CY), NewPlate("nameplate2", CX + 0.1 * SH, CY) })
        ''')
        self.assertEqual(self.heal('dead'), 'nameplate2')
        self.lua.execute('units.nameplate2 = ALLY')
        self.assertEqual(self.heal('dead'), 'none')

    def test_friendly_target_in_the_middle_is_kept_unless_the_rule_says_always(self):
        self.lua.execute('''
            T = { friendly = true }
            units.target, units.nameplate1, units.nameplate2 = T, T, ALLY
            local t = NewPlate("nameplate1", CX + 0.08 * SH, CY)
            Pool({ t, NewPlate("nameplate2", CX + 0.04 * SH, CY) }); Sync("plate", t)
        ''')
        self.assertEqual(self.heal(), 'keep')
        self.assertEqual(self.heal('help', 'true'), 'nameplate2')

    def test_the_heal_casts_on_the_ally_without_changing_the_target(self):
        self.lua.execute('''
            units.target, units.nameplate1 = HOST, ALLY
            Pool({ NewPlate("nameplate1", CX, CY) })
            real = NewHandle({ type = "action", action = 5 }); real.name = "ActionBarButton"
            key = NewHandle({ ["at-kind"] = "attr", kd = 0 }, { btn = real })
            hk = NewHandle({ ["at-from"] = "key", ["aim-at"] = "centre" })
            header.a.enabled, header.a.h5 = 1, 3
            keySnip(key, "LeftButton", false)
            helpPick(hk, "LeftButton", false)
        ''')
        self.assertEqual(self.lua.eval('key.a.macrotext'), '/click AutoTargetHelpKey')
        self.assertEqual(self.lua.eval('hk.a.action'), 5)
        self.assertEqual(self.lua.eval('hk.a.unit'), 'nameplate1')
        self.assertTrue(self.lua.eval('units.target == HOST'))

    def test_lock_keeps_the_target_while_held(self):
        self.lua.execute('''
            T = { hostile = true }
            units.target, units.nameplate1, units.nameplate2 = T, T, HOST
            local t = NewPlate("nameplate1", CX + 0.3 * SH, CY)
            Pool({ t, NewPlate("nameplate2", CX, CY) }); Sync("plate", t)
            lk = NewHandle({})
        ''')
        self.assertEqual(self.dry(), 'nameplate2')
        self.lua.execute('lockSnip(lk, "LeftButton", true)')
        self.assertEqual(self.dry(), 'keep')
        self.lua.execute('lockSnip(lk, "LeftButton", false)')
        self.assertEqual(self.dry(), 'nameplate2')

    def test_per_ability_rules_change_the_slot_kind(self):
        self.lua.execute('''
            ACT = { [1] = "Fireball", [2] = "Flash Heal" }
            HasAction = function(s) return ACT[s] ~= nil end
            GetActionInfo = function(s) return "spell", 1, "spell", s end
            GetSpellInfo = function(id) return ACT[id] end
            IsAttackAction = function() return nil end
            SpellHasRange = function() return 1 end
        ''')
        self.assertEqual(self.lua.eval('AutoTarget.SlotKind(2)'), 0)        # option off: as before
        self.lua.execute('AutoTarget.opts.heal = true')
        self.assertEqual(self.lua.eval('AutoTarget.SlotKind(2)'), 3)
        self.lua.execute('AutoTarget.rules = { fireball = "never", ["flash heal"] = "always" }')
        self.assertEqual(self.lua.eval('AutoTarget.SlotKind(1)'), 0)
        self.assertEqual(self.lua.eval('AutoTarget.SlotKind(2)'), 13)

    def test_marker_copy_of_the_ally_rule_agrees(self):
        self.lua.execute('''
            UnitExists = function(u) return units[u] ~= nil end
            UnitIsDead = function(u) return units[u] and units[u].dead or false end
            UnitCanAttack = function(_, u) return units[u] and units[u].hostile or false end
            UnitCanAssist = function(_, u) return units[u] and units[u].friendly or false end
            UnitAffectingCombat = function(u) return u == "player" and combat or nil end
            WorldFrame = { IsProtected = function() return true end }
            GetCursorPosition = function() return -1, -1 end
            units.nameplate1, units.nameplate2, units.nameplate3 = HOST, ALLY, DEADALLY
            Pool({ NewPlate("nameplate1", CX, CY), NewPlate("nameplate2", CX + 0.05 * SH, CY),
                   NewPlate("nameplate3", CX - 0.04 * SH, CY) })
        ''')
        self.lua.execute((ROOT / 'client-addons/AutoTarget/Mirror.lua').read_text(encoding='utf-8'))
        self.lua.execute('''
            local function plateFor(u)
              for i = 1, header.a.np do local p = header.refs["p" .. i]; if p.a.unit == u then return p end end
            end
            AutoTarget.MirrorInit(header, header.refs.screen, plateFor,
              function() return header.refs.tp end, function() return true end)
        ''')
        for mode in ('help', 'dead'):
            self.assertEqual(self.lua.eval(f'AutoTarget.MirrorChooseHelp("centre", "{mode}")'), self.heal(mode))


class PreviewDimmingAndBadgeTest(unittest.TestCase):
    def setUp(self):
        self.lua = LuaRuntime(unpack_returned_tuples=True)
        self.lua.execute('''
            AutoTarget = {
              PLATE_TOKENS = { "nameplate1", "nameplate2", "nameplate3", "nameplate4", "nameplate5" },
              db = { preview = true, previewDim = true, previewCombat = false, previewAlpha = 0.9, previewSize = 1 },
            }
            AutoTarget.DB = function() return AutoTarget.db end
            AutoTarget.IsEnabled = function() return true end
            AutoTarget.IsLocked = function() return false end
            AutoTarget.MirrorChoose = function() return nil end
            AutoTarget.MirrorChooseHelp = function() return nil end
            AutoTarget.RegisterCallback = function() end
            local function makeObj()
              local o = { shown = false, alpha = 1 }
              function o:Show() self.shown = true end
              function o:Hide() self.shown = false end
              function o:IsShown() return self.shown end
              function o:IsVisible() return self.shown end
              function o:SetAlpha(a) self.alpha = a end
              function o:GetAlpha() return self.alpha end
              function o:SetPoint() end
              function o:ClearAllPoints() end
              function o:SetSize() end
              function o:SetTexture() end
              function o:SetVertexColor() end
              function o:SetFrameStrata() end
              function o:SetFrameLevel() end
              function o:EnableMouse() end
              function o:SetScript() end
              function o:RegisterEvent() end
              function o:CreateTexture() return makeObj() end
              function o:CreateFontString() return makeObj() end
              function o:GetEffectiveScale() return 1 end
              return o
            end
            CreateFrame = function() return makeObj() end
            UIParent = makeObj()
            GetTime = function() return 10 end
            GetPhysicalScreenSize = function() return 1920, 1080 end
            GetScreenWidth = function() return 1920 end
            GetScreenHeight = function() return 1080 end
            inCombat = false
            InCombatLockdown = function() return inCombat end
            units = {}
            plates = {}
            targetUnit = nil
            UnitExists = function(u)
              if u == "target" then return targetUnit ~= nil end
              return units[u] ~= nil
            end
            UnitIsUnit = function(a, b)
              if b == "target" then return a == targetUnit end
              if b == "player" then return units[a] and units[a].isPlayer or false end
              return a == b
            end
            UnitCanAttack = function(_, u) return units[u] and units[u].hostile or false end
            AutoTarget.PlateForUnit = function(u) return plates[u] end
        ''')
        self.lua.execute((ROOT / 'client-addons/AutoTarget/Preview.lua').read_text(encoding='utf-8'))

    def test_enemy_only_dimming_preserves_hidden_and_original_alpha_and_combat_gate(self):
        res = self.lua.execute('''
            local function mkPlate(alpha)
              local uf = { alpha = alpha }
              function uf:GetAlpha() return self.alpha end
              function uf:SetAlpha(a) self.alpha = a end
              return {
                UnitFrame = uf,
                IsVisible = function() return true end,
              }
            end
            units.nameplate1 = { hostile = true }                 -- current target
            units.nameplate2 = { hostile = true }                 -- other enemy (alpha 1.0)
            units.nameplate3 = { hostile = false }                -- friendly NPC
            units.nameplate4 = { hostile = true }                 -- addon-hidden plate (alpha 0.0)
            units.nameplate5 = { hostile = true }                 -- pre-faded enemy (alpha 0.75)
            plates.nameplate1 = mkPlate(1.0)
            plates.nameplate2 = mkPlate(1.0)
            plates.nameplate3 = mkPlate(1.0)
            plates.nameplate4 = mkPlate(0.0)
            plates.nameplate5 = mkPlate(0.75)
            targetUnit = "nameplate1"

            AutoTarget.PreviewDimUpdate(plates.nameplate1, nil)
            assert(plates.nameplate1.UnitFrame.alpha == 1.0, "target plate stays 1.0")
            assert(math.abs(plates.nameplate2.UnitFrame.alpha - 0.50) < 0.001, "other enemy dimmed to 0.50")
            assert(plates.nameplate3.UnitFrame.alpha == 1.0, "friendly plate untouched")
            assert(plates.nameplate4.UnitFrame.alpha == 0.0, "addon-hidden 0-alpha plate untouched")
            assert(math.abs(plates.nameplate5.UnitFrame.alpha - 0.50) < 0.001, "0.75 enemy dimmed to 0.50")

            -- Only-in-combat gate restores original alphas out of combat
            AutoTarget.db.previewCombat = true
            inCombat = false
            AutoTarget.PreviewDimUpdate(plates.nameplate1, nil)
            assert(plates.nameplate2.UnitFrame.alpha == 1.0, "restored to 1.0 out of combat")
            assert(math.abs(plates.nameplate5.UnitFrame.alpha - 0.75) < 0.001, "restored to original 0.75")
            assert(plates.nameplate4.UnitFrame.alpha == 0.0, "hidden plate still 0.0")

            -- In combat it dims again, then target clear restores exact original alphas
            inCombat = true
            AutoTarget.PreviewDimUpdate(plates.nameplate1, nil)
            assert(math.abs(plates.nameplate2.UnitFrame.alpha - 0.50) < 0.001)
            targetUnit = nil
            AutoTarget.PreviewDimUpdate(nil, nil)
            assert(plates.nameplate2.UnitFrame.alpha == 1.0)
            assert(math.abs(plates.nameplate5.UnitFrame.alpha - 0.75) < 0.001)
            return true
        ''')
        self.assertTrue(res)

    def test_version_constant_matches_toc(self):
        import re
        toc = (ROOT / 'client-addons/AutoTarget/AutoTarget.toc').read_text(encoding='utf-8')
        m = re.search(r'^##\s*Version:\s*(\S+)', toc, re.M)
        self.assertIsNotNone(m, 'AutoTarget.toc missing ## Version:')
        lua = LuaRuntime(unpack_returned_tuples=True)
        lua.execute((ROOT / 'client-addons/AutoTarget/Rule.lua').read_text(encoding='utf-8'))
        self.assertEqual(lua.eval('AutoTarget.VERSION'), m.group(1))


if __name__ == '__main__':
    unittest.main()
