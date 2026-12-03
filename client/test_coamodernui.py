"""Offline Lua 5.1 / Lupa verification for client-addons/CoAModernUI."""

from pathlib import Path
import shutil
import subprocess
import unittest

try:
    from lupa.lua51 import LuaRuntime
except ImportError:
    LuaRuntime = None

REPO = Path(__file__).resolve().parents[1]
ADDON = REPO / "client-addons" / "CoAModernUI"


class CoAModernUITest(unittest.TestCase):
    def test_toc_files_and_bundled_assets_exist(self):
        toc = (ADDON / "CoAModernUI.toc").read_text(encoding="utf-8")
        lua_files = [ln.strip() for ln in toc.splitlines() if ln.strip() and not ln.strip().startswith("#")]
        self.assertGreaterEqual(len(lua_files), 9)
        self.assertLess(
            lua_files.index("Frames.lua"),
            lua_files.index("Regions.lua"),
            "Frames.lua must load before Regions.lua so F.Frames upvalue is populated",
        )
        self.assertLess(
            lua_files.index("Store.lua"),
            lua_files.index("Core.lua"),
            "Store.lua must load before Core.lua",
        )
        luac = shutil.which("luac5.1")
        for name in lua_files:
            path = ADDON / name
            self.assertTrue(path.is_file(), f"missing {name}")
            if luac:
                subprocess.run([luac, "-p", str(path)], check=True)
        for rel in (
            "Media/Flat.tga",
            "Media/PortraitMask.tga",
            "Media/PortraitRing.tga",
            "Media/Fonts/Inter-Regular.ttf",
            "Media/Fonts/Inter-SemiBold.ttf",
            "Media/Fonts/JetBrainsMono-Regular.ttf",
            "Media/Fonts/OFL-Inter.txt",
            "Media/Fonts/OFL-JetBrainsMono.txt",
            "NOTICES.txt",
        ):
            self.assertTrue((ADDON / rel).is_file(), f"missing asset {rel}")

    def test_store_layouts_and_frames_maxscale(self):
        if LuaRuntime is None:
            self.skipTest("lupa.lua51 is required for Lua 5.1 runtime tests")
        lua = LuaRuntime(unpack_returned_tuples=True)
        lua.execute(
            """
            local function makeObj()
                local o = { events = {}, scripts = {}, attrs = {}, shown = false, w = 100, h = 40, scale = 1 }
                function o:RegisterEvent(e) self.events[e] = true end
                function o:UnregisterEvent(e) self.events[e] = nil end
                function o:SetScript(k, fn) self.scripts[k] = fn end
                function o:HookScript() end
                function o:SetAttribute(k, v) self.attrs[k] = v end
                function o:GetAttribute(k) return self.attrs[k] end
                function o:Show() self.shown = true end
                function o:Hide() self.shown = false end
                function o:IsShown() return self.shown end
                function o:IsVisible() return self.shown end
                function o:SetPoint() end
                function o:ClearAllPoints() end
                function o:SetAllPoints() end
                function o:SetSize(w, h) self.w, self.h = w, h end
                function o:SetWidth(w) self.w = w end
                function o:SetHeight(h) self.h = h end
                function o:GetWidth() return self.w end
                function o:GetHeight() return self.h end
                function o:SetScale(s) self.scale = s end
                function o:GetScale() return self.scale end
                function o:GetEffectiveScale() return 1 end
                function o:SetFrameStrata() end
                function o:SetFrameLevel() end
                function o:SetParent() end
                function o:GetParent() return UIParent end
                function o:EnableMouse() end
                function o:SetClampedToScreen() end
                function o:SetMovable() end
                function o:CreateTexture() return makeObj() end
                function o:CreateFontString() return makeObj() end
                return o
            end
            CreateFrame = function() return makeObj() end
            UIParent = makeObj()
            UIParent.w, UIParent.h = 1920, 1080
            hooksecurefunc = function() end
            UnitName = function() return "Tester" end
            GetRealmName = function() return "CoA" end
            GetScreenWidth = function() return 1920 end
            GetScreenHeight = function() return 1080 end
            InCombatLockdown = function() return false end
            IsAddOnLoaded = function() return false end
            GetAddOnEnableState = function() return 0 end
            GetAddOnInfo = function() return nil end
            SlashCmdList = {}
            DEFAULT_CHAT_FRAME = { AddMessage = function() end }
            GetTime = function() return 10 end
            GetCVar = function() return "1" end
            """
        )
        lua.execute((ADDON / "Store.lua").read_text(encoding="utf-8"))
        lua.execute((ADDON / "Layouts.lua").read_text(encoding="utf-8"))
        lua.execute((ADDON / "Core.lua").read_text(encoding="utf-8"))
        lua.execute((ADDON / "Frames.lua").read_text(encoding="utf-8"))
        res = lua.execute(
            """
            local F = CoAModernUI
            local Store, Layouts, Frames = F.Store, F.Layouts, F.Frames
            assert(Store.SCALE_MIN == 0.5 and Store.SCALE_MAX == 2, "scale bounds must be defined")
            assert(Store.Bind() == true)
            assert(Store.Settled() == true)
            assert(Store.Key() == "Tester-CoA")
            assert(Layouts.BUILTIN.Wide ~= nil and Layouts.BUILTIN.Compact ~= nil and Layouts.BUILTIN.Pad ~= nil)
            assert(Layouts.DEFAULT == "Wide")
            local wideEntries = Layouts.Resolve(Store.DB(), "Wide")
            local compactEntries = Layouts.Resolve(Store.DB(), "Compact")
            assert(wideEntries.player ~= nil and compactEntries.player ~= nil)
            local applied, from = Layouts.Applied(Store.DB(), "Wide", 1280)
            assert(applied == "Compact" and from == "Wide")
            local appliedW, fromW = Layouts.Applied(Store.DB(), "Wide", 2200)
            assert(appliedW == "Wide" and fromW == nil)
            Store.DB().default = "Compact"
            assert(not Store.Unchanged())
            Store.RequestSave()
            assert(Store.Unchanged())
            assert(CoAModernUIDB.default == "Compact")
            assert(Frames.ClampScale(0.1) == 0.5 and Frames.ClampScale(3.5) == 2 and Frames.ClampScale(1.15) == 1.15)
            local ms = Frames.MaxScale(500, 40, 1920, 1080, 24)
            assert(type(ms) == "number" and ms >= Store.SCALE_MIN and ms <= Store.SCALE_MAX, "MaxScale must return bounded number")
            return true
            """
        )
        self.assertTrue(res)


if __name__ == "__main__":
    unittest.main()
