import os
from pathlib import Path
import re
import runpy
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SMART = ROOT / "src/server/game/AI/SmartScripts"
PENDING = ROOT / "data/sql/updates/pending_db_world"
SCRIPT = "npc_coa_persistent_follower"
method = runpy.run_path(str(HERE.parent / "client_compat/run.py"))["method"]

HARNESS = r'''
#include <cassert>
#include <cmath>
#include <cstdint>
#include <map>
using uint32 = std::uint32_t;
enum QuestStatus { QUEST_STATUS_NONE, QUEST_STATUS_COMPLETE, QUEST_STATUS_INCOMPLETE, QUEST_STATUS_REWARDED };
constexpr float INTERACTION_DISTANCE = 5.5f;
enum SmartEscortVars { SMART_ESCORT_MAX_PLAYER_DIST = 60 };
struct ObjectGuid
{
    uint32 value = 0;
    bool IsPlayer() const { return value != 0; }
    bool operator!() const { return !value; }
};
struct Player
{
    ObjectGuid guid{ 1 };
    float x = 0.0f;
    int map = 1;
    bool flying = false;
    std::map<uint32, QuestStatus> quests;
    float GetOrientation() const { return 1.5f; }
    bool IsInFlight() const { return flying; }
    QuestStatus GetQuestStatus(uint32 quest) const
    {
        auto const found = quests.find(quest);
        return found == quests.end() ? QUEST_STATUS_NONE : found->second;
    }
    void GetPosition(float& outX, float& outY, float& outZ) const
    {
        outX = x;
        outY = 0.0f;
        outZ = 100.0f;
    }
};
struct Creature
{
    float x = 0.0f, z = 0.0f;
    int map = 1;
    uint32 areaBeyond = 452, areaWithin = 452;
    float border = 1000.0f;
    bool combat = false, instance = false, active = false;
    int teleports = 0, despawns = 0;
    bool IsInMap(Player const* player) const { return map == player->map; }
    bool IsInCombat() const { return combat; }
    bool GetInstanceScript() const { return instance; }
    bool IsWithinDistInMap(Player const* player, float distance) const
    {
        return IsInMap(player) && std::fabs(player->x - x) <= distance;
    }
    uint32 GetAreaId() const { return x > border ? areaBeyond : areaWithin; }
    void UpdateAllowedPositionZ(float, float, float& height) const { height = 5.0f; }
    void NearTeleportTo(float toX, float, float toZ, float)
    {
        x = toX;
        z = toZ;
        ++teleports;
    }
    void setActive(bool on) { active = on; }
    void DespawnOrUnsummon() { ++despawns; }
    Creature* FindNearestCreature(uint32, float, bool) { return nullptr; }
};
Player* WorldPlayer = nullptr;
namespace ObjectAccessor
{
Player* FindPlayer(ObjectGuid) { return WorldPlayer; }
}
struct SmartAI
{
    explicit SmartAI(Creature* creature) : me(creature) { }
    virtual ~SmartAI() = default;
    virtual void UpdateAI(uint32 diff) { UpdateFollow(diff); }
    uint32 GetData(uint32 id) const
    {
        auto const found = data.find(id);
        return found == data.end() ? 0 : found->second;
    }
    void StopFollow(bool) { mFollowGuid = {}; }
    void UpdateFollow(uint32 const diff);
    Creature* me;
    std::map<uint32, uint32> data;
    ObjectGuid mFollowGuid;
    uint32 mFollowArrivedTimer = 1000, _followCheckTimer = 0, mFollowArrivedEntry = 0;
    bool mFollowArrivedAlive = true;

protected:
    bool IsFollowingPlayer() const { return mFollowGuid.IsPlayer(); }
    virtual bool CanKeepFollowing(Player* player);
};
// SMART
// SOURCE

template <class AI>
struct Following
{
    Player player;
    Creature creature;
    AI ai{ &creature };
    Following()
    {
        WorldPlayer = &player;
        ai.mFollowGuid = player.guid;
    }
    void Seconds(int seconds)
    {
        for (int tick = 0; tick < seconds * 10; ++tick)
            if (!creature.despawns)
                ai.UpdateAI(100);
    }
};
using Plain = Following<SmartAI>;
using Persistent = Following<npc_coa_persistent_follower>;

void OrdinaryFollowersKeepTheirRange()
{
    Plain close;
    close.player.x = 60.0f;
    close.Seconds(5);
    assert(!close.creature.despawns && !close.creature.teleports && !close.creature.active);
    close.player.x = 61.0f;
    close.Seconds(2);
    assert(close.creature.despawns == 1 && !close.creature.teleports);

    Plain instance;
    instance.creature.instance = true;
    instance.player.x = 120.0f;
    instance.Seconds(5);
    assert(!instance.creature.despawns);
    instance.player.x = 121.0f;
    instance.Seconds(2);
    assert(instance.creature.despawns == 1);

    Plain gone;
    WorldPlayer = nullptr;
    gone.Seconds(2);
    assert(gone.creature.despawns == 1);
}

void FollowsAtAnyDistance()
{
    Persistent run;
    run.player.x = 40.0f;
    run.Seconds(5);
    assert(run.creature.active && !run.creature.teleports && !run.creature.despawns);
    run.player.x = 5000.0f;
    run.Seconds(2);
    assert(run.creature.teleports == 1 && run.creature.x == 5000.0f && run.creature.z == 5.0f);
    run.Seconds(3600);
    assert(run.creature.teleports == 1 && !run.creature.despawns);

    run.player.flying = true;
    run.player.x = 0.0f;
    run.Seconds(60);
    assert(run.creature.teleports == 1 && !run.creature.despawns);
    run.player.flying = false;
    run.creature.combat = true;
    run.Seconds(5);
    assert(run.creature.teleports == 1 && !run.creature.despawns);
    run.creature.combat = false;
    run.Seconds(2);
    assert(run.creature.teleports == 2 && !run.creature.despawns);

    run.ai.StopFollow(true);
    run.player.x = 9000.0f;
    run.Seconds(5);
    assert(!run.creature.active && run.creature.teleports == 2 && !run.creature.despawns);
}

void EndsWithThePlayerOrTheQuest()
{
    Persistent gone;
    WorldPlayer = nullptr;
    gone.Seconds(2);
    assert(gone.creature.despawns == 1);

    Persistent otherMap;
    otherMap.player.map = 0;
    otherMap.Seconds(2);
    assert(otherMap.creature.despawns == 1 && !otherMap.creature.teleports);

    for (QuestStatus status : { QUEST_STATUS_NONE, QUEST_STATUS_COMPLETE, QUEST_STATUS_REWARDED })
    {
        Persistent quest;
        quest.ai.data[9001] = 2078;
        quest.player.quests[2078] = QUEST_STATUS_INCOMPLETE;
        quest.Seconds(5);
        assert(!quest.creature.despawns);
        quest.player.quests[2078] = status;
        quest.Seconds(2);
        assert(quest.creature.despawns == 1);
    }
}

void StaysInsideItsArea()
{
    Persistent run;
    run.ai.data[9002] = 452;
    run.creature.areaBeyond = 443;
    run.player.x = 900.0f;
    run.Seconds(60);
    assert(run.creature.teleports == 1 && !run.creature.despawns);

    run.player.x = 1100.0f;
    run.Seconds(8);
    assert(run.creature.teleports == 2 && !run.creature.despawns);
    run.player.x = 900.0f;
    run.Seconds(60);
    assert(run.creature.teleports == 3 && !run.creature.despawns);

    run.player.x = 1100.0f;
    run.Seconds(13);
    assert(run.creature.despawns == 1);
}

int main()
{
    OrdinaryFollowersKeepTheirRange();
    FollowsAtAnyDistance();
    EndsWithThePlayerOrTheQuest();
    StaysInsideItsArea();
    return 0;
}
'''


def build_harness():
    smart = (SMART / "SmartAI.cpp").read_text(encoding="utf-8")
    source = (ROOT / "src/server/coa/CoAPersistentFollower.cpp").read_text(encoding="utf-8")
    shared = "\n".join(method(smart, signature) for signature in (
        "bool SmartAI::CanKeepFollowing(Player* player)", "void SmartAI::UpdateFollow(const uint32 diff)"))
    body = source[source.index("enum PersistentFollowerData"):source.index("void AddSC_CoAPersistentFollower()")]
    return HARNESS.replace("// SMART", shared).replace("// SOURCE", body[:body.rindex("}")])


def compile_and_run(code):
    with tempfile.TemporaryDirectory(prefix="coa-persistent-follower-", ignore_cleanup_errors=True) as directory:
        out = Path(directory)
        cpp, exe = out / "follower.cpp", out / "follower.exe"
        cpp.write_text(code, encoding="utf-8")
        msvc = shutil.which("cl")
        if msvc is None and os.environ.get("VCToolsInstallDir"):
            msvc = str(Path(os.environ["VCToolsInstallDir"]) / "bin/Hostx64/x64/cl.exe")
        if msvc:
            command = [msvc, "/nologo", "/std:c++20", "/EHsc", "/W4", "/WX", "/wd4244", "/utf-8", "/UNDEBUG",
                       str(cpp), "/Fe" + str(exe)]
        else:
            compiler = shutil.which(os.environ.get("CXX", "g++"))
            assert compiler, "Run from a Visual Studio developer prompt or set CXX to a C++20 compiler."
            command = [compiler, "-std=c++20", "-Wall", "-Wextra", "-Werror", str(cpp), "-o", str(exe)]
        subprocess.run(command, cwd=out, check=True, timeout=120)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=15)


def check_binding():
    header = (SMART / "SmartAI.h").read_text(encoding="utf-8")
    assert "virtual bool CanKeepFollowing(Player* player);" in header
    smart = (SMART / "SmartAI.cpp").read_text(encoding="utf-8")
    assert "_followCheckTimer = 1000;" in method(smart, "SmartAI::SmartAI(Creature* c) : CreatureAI(c)")
    source = (ROOT / "src/server/coa/CoAPersistentFollower.cpp").read_text(encoding="utf-8")
    assert f"RegisterCreatureAI({SCRIPT});" in source
    loader = (ROOT / "src/server/coa/CoAScriptLoader.cpp").read_text(encoding="utf-8")
    assert loader.count("AddSC_CoAPersistentFollower();") == 2
    for name, entry, limits in (
            ("16_coa_petals_butterflies_keep_following", 161847, ("9001, 1660017",)),
            ("17_coa_threshwackonator_keeps_following", 6669, ("9001, 2078", "9002, 452"))):
        sql = (PENDING / f"zzzz_rev_20261229_{name}.sql").read_text(encoding="utf-8")
        assert f"SET `ScriptName` = '{SCRIPT}' WHERE `entry` = {entry};" in sql
        if entry == 6669:
            assert "SET `action_param2` = 180" in sql
        assert re.findall(r" 45, (900\d, \d+), 0, 0, 0, 0, 1,", sql) == list(limits)


def main():
    check_binding()
    compile_and_run(build_harness())
    print("PASS: ordinary SmartAI followers still leave past 60 yards (120 in instances); a persistent follower "
          "catches up to its player's own spot past 40 yards, at any distance and for any time, waits out flights "
          "and combat, stays loaded only while it follows, and leaves when its player is gone or on another map, "
          "its quest is no longer incomplete or it spent 10 s outside its area; the script, loader and migration "
          "bindings")


if __name__ == "__main__":
    main()
