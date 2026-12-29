from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[2]
BATTLEGROUND = ROOT / "src/server/game/Battlegrounds/Battleground.cpp"
MAIN = ROOT / "src/server/apps/worldserver/Main.cpp"


def function_body(source, signature):
    start = source.index(signature)
    open_brace = source.index("{", start)
    depth = 0
    for index in range(open_brace, len(source)):
        if source[index] == "{":
            depth += 1
        elif source[index] == "}":
            depth -= 1
            if not depth:
                return source[open_brace:index + 1]
    raise AssertionError(signature + " has no closing brace")


class BattlegroundShutdownDeserterTest(unittest.TestCase):
    def test_leaving_at_shutdown_schedules_no_deserter(self):
        body = function_body(BATTLEGROUND.read_text(encoding="utf-8"), "void Battleground::RemovePlayerAtLeave(")
        schedule = body.index("ScheduleDelayedOperation(DELAYED_SPELL_CAST_DESERTER)")
        guard = body.rindex("if (isBattleground()", 0, schedule)
        condition = body[guard:schedule]
        self.assertRegex(condition, r"!\s*World::IsStopped\(\)")

    def test_shutdown_kicks_players_after_the_world_stops(self):
        source = MAIN.read_text(encoding="utf-8")
        loop = source.rindex("    WorldUpdateLoop();")
        handle = source.index("std::shared_ptr<void> sWorldSocketMgrHandle")
        self.assertTrue(re.search(r"while\s*\(\s*!World::IsStopped\(\)\s*\)", source))
        deleter = source[handle:loop]
        self.assertIn("sWorldSessionMgr->KickAll();", deleter)
        self.assertNotRegex(source[handle:], r"sWorldSocketMgrHandle\s*\.\s*reset\(")


if __name__ == "__main__":
    unittest.main()
