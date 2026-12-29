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
#include <algorithm>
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
    uint32 areaBeyond = 452;
    float border = 1000.0f;
    std::map<uint32, QuestStatus> quests;
    uint32 GetAreaId() const { return x > border ? areaBeyond : 452; }
    QuestStatus GetQuestStatus(uint32 quest) const
    {
        auto const found = quests.find(quest);
        return found == quests.end() ? QUEST_STATUS_NONE : found->second;
    }
};
constexpr float LongestPath = 296.0f;
constexpr float RunSpeed = 8.0f;
struct MotionMaster
{
    bool planned = false;
    int restarts = 0;
    float plannedFor = 0.0f, pathEnd = 0.0f;
    void ReinitializeMovement()
    {
        planned = false;
        ++restarts;
    }
};
struct Creature
{
    float x = 0.0f;
    int map = 1;
    bool combat = false, instance = false, active = false, stopped = true;
    int despawns = 0;
    MotionMaster motion;
    MotionMaster* GetMotionMaster() { return &motion; }
    bool IsStopped() const { return stopped; }
    bool IsInMap(Player const* player) const { return map == player->map; }
    bool IsInCombat() const { return combat; }
    bool GetInstanceScript() const { return instance; }
    bool IsWithinDistInMap(Player const* player, float distance) const
    {
        return IsInMap(player) && std::fabs(player->x - x) <= distance;
    }
    void Walk(Player const& player, float seconds)
    {
        if (!motion.planned || motion.plannedFor != player.x)
        {
            motion.planned = true;
            motion.plannedFor = player.x;
            motion.pathEnd = x + std::clamp(player.x - x, -LongestPath, LongestPath);
        }
        float const step = RunSpeed * seconds;
        x += std::clamp(motion.pathEnd - x, -step, step);
        stopped = x == motion.pathEnd;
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
    virtual bool CanTeleportToFollowedPlayer() const { return true; }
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
    void Seconds(int seconds, bool walking = false)
    {
        for (int tick = 0; tick < seconds * 10 && !creature.despawns; ++tick)
        {
            if (walking)
                creature.Walk(player, 0.1f);
            ai.UpdateAI(100);
        }
    }
};
using Plain = Following<SmartAI>;
using Persistent = Following<npc_coa_persistent_follower>;

void OrdinaryFollowersKeepTheirRange()
{
    Plain close;
    close.player.x = 60.0f;
    close.Seconds(5);
    assert(!close.creature.despawns && !close.creature.active);
    close.player.x = 61.0f;
    close.Seconds(2);
    assert(close.creature.despawns == 1);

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

void WalksToThePlayerFromAnyDistance()
{
    Persistent run;
    run.player.x = 100.0f;
    run.Seconds(5, true);
    assert(run.creature.active && !run.creature.despawns);
    assert(run.creature.x > 35.0f && run.creature.x < 45.0f);
    run.Seconds(10, true);
    assert(run.creature.x == 100.0f && !run.creature.motion.restarts);

    run.player.x = 1000.0f;
    run.Seconds(130, true);
    assert(run.creature.x == 1000.0f && run.creature.motion.restarts && !run.creature.despawns);
    assert(!run.ai.CanTeleportToFollowedPlayer());
    int const restarts = run.creature.motion.restarts;
    run.Seconds(3600, true);
    assert(run.creature.motion.restarts == restarts && !run.creature.despawns);

    run.creature.combat = true;
    run.player.x = 500.0f;
    run.Seconds(5);
    assert(run.creature.motion.restarts == restarts && !run.creature.despawns);

    run.ai.StopFollow(true);
    run.creature.combat = false;
    run.Seconds(5);
    assert(!run.creature.active && run.creature.motion.restarts == restarts && !run.creature.despawns);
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
    assert(otherMap.creature.despawns == 1);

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

void EndsWhenThePlayerLeavesItsArea()
{
    Persistent run;
    run.ai.data[9002] = 452;
    run.player.areaBeyond = 443;
    run.player.x = 900.0f;
    run.Seconds(60, true);
    assert(!run.creature.despawns);
    run.player.x = 1100.0f;
    run.Seconds(8, true);
    assert(!run.creature.despawns);
    run.player.x = 900.0f;
    run.Seconds(60, true);
    assert(!run.creature.despawns);
    run.player.x = 1100.0f;
    run.Seconds(13, true);
    assert(run.creature.despawns == 1);
}

int main()
{
    OrdinaryFollowersKeepTheirRange();
    WalksToThePlayerFromAnyDistance();
    EndsWithThePlayerOrTheQuest();
    EndsWhenThePlayerLeavesItsArea();
    return 0;
}
'''


PATH_HARNESS = r'''
#include <cassert>
#include <cstdint>
#include <cstring>
#include <vector>
using uint32 = std::uint32_t;
using dtStatus = unsigned int;
constexpr dtStatus DT_FAILURE = 1u << 31, DT_SUCCESS = 1u << 30, DT_SLOPE_TOO_STEEP = 1u << 7;
constexpr int VERTEX_SIZE = 3, MAX_POINT_PATH_LENGTH = 74;
#define LOG_ERROR(...) (void)0
bool dtStatusFailed(dtStatus status) { return (status & DT_FAILURE) != 0; }
void dtVcopy(float* to, float const* from) { std::memcpy(to, from, sizeof(float) * VERTEX_SIZE); }
namespace G3D
{
struct Vector3
{
    float x = 0.0f, y = 0.0f, z = 0.0f;
    Vector3() = default;
    Vector3(float px, float py, float pz) : x(px), y(py), z(pz) { }
};
}
enum PathType
{
    PATHFIND_BLANK = 0x00, PATHFIND_NORMAL = 0x01, PATHFIND_INCOMPLETE = 0x04, PATHFIND_NOPATH = 0x08,
    PATHFIND_NOT_USING_PATH = 0x10, PATHFIND_SHORT = 0x20
};
struct Query
{
    dtStatus findStraightPath(float const*, float const*, std::uint64_t const*, uint32, float*, unsigned char*,
                              std::uint64_t*, int*, uint32) const
    { return DT_FAILURE; }
};
struct PathGenerator
{
    std::uint64_t _pathPolyRefs[MAX_POINT_PATH_LENGTH] = {};
    uint32 _polyLength = 5, _pointPathLimit = MAX_POINT_PATH_LENGTH;
    bool _useRaycast = false, _useStraightPath = false, _forceDestination = false, _keepTruncatedPath = false;
    PathType _type = PATHFIND_NORMAL;
    std::vector<G3D::Vector3> _pathPoints;
    G3D::Vector3 _actualEnd, _end{ 1000.0f, 0.0f, 0.0f }, _start;
    Query query;
    Query const* _navMeshQuery = &query;
    int* _source = nullptr;
    int points = 0, shortcuts = 0;
    void BuildShortcut() { ++shortcuts; _pathPoints = { _start, _end }; }
    void NormalizePath() { }
    G3D::Vector3 const& GetStartPosition() const { return _start; }
    G3D::Vector3 const& GetEndPosition() const { return _end; }
    G3D::Vector3 const& GetActualEndPosition() const { return _actualEnd; }
    void SetActualEndPosition(G3D::Vector3 const& point) { _actualEnd = point; }
    bool InRange(G3D::Vector3 const& a, G3D::Vector3 const& b, float range, float) const
    { return a.x - b.x < range && b.x - a.x < range; }
    float Dist3DSqr(G3D::Vector3 const& a, G3D::Vector3 const& b) const { return (a.x - b.x) * (a.x - b.x); }
    dtStatus FindSmoothPath(float const*, float const*, std::uint64_t const*, uint32, float* path, int* size,
                            uint32 limit)
    {
        assert(points <= int(limit));
        for (int i = 0; i < points; ++i)
        {
            path[i * VERTEX_SIZE] = path[i * VERTEX_SIZE + 1] = 0.0f;
            path[i * VERTEX_SIZE + 2] = 4.0f * i;
        }
        *size = points;
        return points > 0 && points < MAX_POINT_PATH_LENGTH ? DT_SUCCESS : DT_FAILURE;
    }
    void BuildPointPath(float const* startPoint, float const* endPoint);
};
// SOURCE

PathGenerator Build(int points, bool keep, bool force = false)
{
    PathGenerator path;
    path.points = points;
    path._keepTruncatedPath = keep;
    path._forceDestination = force;
    float const start[] = { 0.0f, 0.0f, 0.0f }, end[] = { 0.0f, 0.0f, 1000.0f };
    path.BuildPointPath(start, end);
    return path;
}

int main()
{
    assert(Build(MAX_POINT_PATH_LENGTH, false)._type & PATHFIND_NOPATH);
    for (bool force : { false, true })
    {
        PathGenerator const kept = Build(MAX_POINT_PATH_LENGTH, true, force);
        assert(kept._type == PATHFIND_INCOMPLETE && !kept.shortcuts);
        assert(kept._pathPoints.size() == MAX_POINT_PATH_LENGTH && kept._actualEnd.x == 292.0f);
    }
    for (bool keep : { false, true })
    {
        PathGenerator const whole = Build(20, keep);
        assert(whole._type == PATHFIND_NORMAL && whole._pathPoints.size() == 20 && !whole.shortcuts);
        assert(Build(0, keep)._type & PATHFIND_NOPATH);
    }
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


def build_path_harness():
    paths = (ROOT / "src/server/game/Movement/MovementGenerators/PathGenerator.cpp").read_text(encoding="utf-8")
    return PATH_HARNESS.replace("// SOURCE", method(
        paths, "void PathGenerator::BuildPointPath(float const* startPoint, float const* endPoint)"))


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
    movement = (ROOT / "src/server/game/Movement/MovementGenerators/TargetedMovementGenerator.cpp").read_text(
        encoding="utf-8")
    stuck = movement[movement.index("// Teleport if stuck and too far away"):]
    assert "isFollowingPlayer && canTeleport" in stuck[:stuck.index("NearTeleportTo")]
    follow = movement[movement.index("bool FollowMovementGenerator<T>::DoUpdate"):]
    follow = follow[:follow.index("i_path->CalculatePath(")]
    assert "!cOwner->AI() || cOwner->AI()->CanTeleportToFollowedPlayer();" in follow
    assert "i_path->SetKeepTruncatedPath(!canTeleport);" in follow
    assert movement.count("SetKeepTruncatedPath") == 1
    paths = (ROOT / "src/server/game/Movement/MovementGenerators/PathGenerator.h").read_text(encoding="utf-8")
    assert "bool _keepTruncatedPath = false;" in paths
    creature_ai = (ROOT / "src/server/game/AI/CreatureAI.h").read_text(encoding="utf-8")
    assert "virtual bool CanTeleportToFollowedPlayer() const { return true; }" in creature_ai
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
    compile_and_run(build_path_harness())
    print("PASS: ordinary SmartAI followers still leave past 60 yards (120 in instances); a persistent follower "
          "walks to its player from any distance and for any time, walks the first part of a path that is too long "
          "and plans the next, stays loaded only while it follows, and leaves when its player is gone or on another "
          "map, its quest is no longer incomplete or its player spent 10 s outside its area; the script, loader "
          "and migration bindings")


if __name__ == "__main__":
    main()
