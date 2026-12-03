"""Offline Lua 5.1 / Lupa verification for client/Interface/GlueXML/CoAGluePadOSK.lua."""

from pathlib import Path
import shutil
import subprocess
import unittest

try:
    from lupa.lua51 import LuaRuntime
except ImportError:
    LuaRuntime = None

REPO = Path(__file__).resolve().parents[1]
OSK = REPO / "client" / "Interface" / "GlueXML" / "CoAGluePadOSK.lua"


class CoAGluePadOSKTest(unittest.TestCase):
    def test_lua51_syntax_valid(self):
        self.assertTrue(OSK.is_file())
        luac = shutil.which("luac5.1")
        if luac:
            subprocess.run([luac, "-p", str(OSK)], check=True)

    def test_osk_lifecycle_typing_layers_backspace_and_quiet_mode(self):
        if LuaRuntime is None:
            self.skipTest("lupa.lua51 is required for Lua 5.1 runtime tests")
        lua = LuaRuntime(unpack_returned_tuples=True)
        lua.execute(
            """
            local t = 100
            GetTime = function() return t end
            GetCursorPosition = function() return 400, 300 end
            GetNumCharacters = function() return 3 end
            local function makeObj(name)
                local o = { name = name, shown = false, enabled = true, text = "", scripts = {}, alpha = 1 }
                function o:Show() self.shown = true end
                function o:Hide() self.shown = false end
                function o:IsShown() return self.shown end
                function o:IsVisible() return self.shown end
                function o:IsEnabled() return self.enabled and 1 or nil end
                function o:SetScript(k, fn) self.scripts[k] = fn end
                function o:GetScript(k) return self.scripts[k] end
                function o:SetPoint() end
                function o:ClearAllPoints() end
                function o:SetAllPoints() end
                function o:SetSize() end
                function o:SetWidth() end
                function o:SetHeight() end
                function o:SetBackdrop() end
                function o:SetBackdropColor() end
                function o:SetBackdropBorderColor() end
                function o:SetFrameStrata() end
                function o:SetFrameLevel() end
                function o:EnableMouse() end
                function o:EnableKeyboard() end
                function o:SetAlpha(a) self.alpha = a end
                function o:GetAlpha() return self.alpha end
                function o:GetEffectiveScale() return 1 end
                function o:GetCenter() return 500, 350 end
                function o:GetLeft() return 400 end
                function o:GetRight() return 600 end
                function o:GetTop() return 370 end
                function o:GetBottom() return 330 end
                function o:SetTexture() end
                function o:SetVertexColor() end
                function o:SetTexCoord() end
                function o:SetJustifyH() end
                function o:SetJustifyV() end
                function o:SetFont() end
                function o:SetTextColor() end
                function o:SetText(s) self.text = s or "" end
                function o:GetText() return self.text end
                function o:Insert(s) self.text = self.text .. (s or "") end
                function o:SetCursorPosition() end
                function o:HighlightText() end
                function o:SetFocus() end
                function o:ClearFocus() end
                function o:GetName() return self.name end
                function o:CreateTexture() return makeObj() end
                function o:CreateFontString() return makeObj() end
                if name then _G[name] = o end
                return o
            end
            CreateFrame = function(_, name) return makeObj(name) end
            GlueParent = makeObj("GlueParent")
            GlueParent:Show()
            AccountLoginUI = makeObj("AccountLoginUI"); AccountLoginUI:Show()
            AccountLoginAccountEdit = makeObj("AccountLoginAccountEdit"); AccountLoginAccountEdit:Show()
            AccountLoginPasswordEdit = makeObj("AccountLoginPasswordEdit"); AccountLoginPasswordEdit:Show()
            AccountLoginLoginButton = makeObj("AccountLoginLoginButton"); AccountLoginLoginButton:Show()
            CharacterSelect = makeObj("CharacterSelect")
            CharacterSelect.selectedIndex = 1
            CharacterSelectCharacterFrame = makeObj("CharacterSelectCharacterFrame")
            CharSelectEnterWorldButton = makeObj("CharSelectEnterWorldButton")
            CharSelectCharacterButton1 = makeObj("CharSelectCharacterButton1")
            """
        )
        lua.execute(OSK.read_text(encoding="utf-8"))
        res = lua.execute(
            """
            local P = CoAGluePad
            local K = P.Keyboard
            assert(P ~= nil and K ~= nil and P.failed == nil, "CoAGluePad must load cleanly without errors")

            -- Quiet mode at character select adds ZERO controller badges for keyboard/mouse users
            AccountLoginUI:Hide()
            CharacterSelect:Show()
            CharacterSelectCharacterFrame:Show()
            CharSelectEnterWorldButton:Show()
            CharSelectCharacterButton1:Show()
            local quietPlan = P.Plan(true)
            assert(#quietPlan == 0, "quiet mode must produce zero badges")
            CharacterSelect:Hide()
            AccountLoginUI:Show()

            -- Open on account edit box, type lowercase 'q'
            K.Open("AccountLoginAccountEdit")
            assert(K.open == true, "OSK should be open")
            K.Pick(2, 1)
            assert(AccountLoginAccountEdit:GetText() == "q", "expected 'q'")

            -- Shift (row 5 col 1) -> uppercase 'W' (row 2 col 2)
            K.Pick(5, 1)
            assert(K.layer == "upper", "shift should switch to upper layer")
            K.Pick(2, 2)
            assert(AccountLoginAccountEdit:GetText() == "qW", "expected 'qW'")

            -- Symbols (row 5 col 2) -> '!' (row 1 col 1)
            K.Pick(5, 2)
            assert(K.layer == "symbols", "symbols should switch to symbols layer")
            K.Pick(1, 1)
            assert(AccountLoginAccountEdit:GetText() == "qW!", "expected 'qW!'")

            -- Space (row 5 col 3) then Delete/Backspace (row 5 col 4) x2
            K.Pick(5, 3)
            assert(AccountLoginAccountEdit:GetText() == "qW! ", "expected space")
            K.Pick(5, 4)
            K.Pick(5, 4)
            assert(AccountLoginAccountEdit:GetText() == "qW", "backspace should remove last two chars")

            -- Close cleanly via pad
            K.Close("pad")
            assert(K.open == false)
            assert(P.failed == nil, "no runtime errors during OSK lifecycle")
            return true
            """
        )
        self.assertTrue(res)


if __name__ == "__main__":
    unittest.main()
