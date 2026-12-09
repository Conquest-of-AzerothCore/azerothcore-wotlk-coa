from pathlib import Path
import os
import runpy
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[3]


def main():
    extract = runpy.run_path(str(ROOT / 'apps/coa-tests/client_compat/run.py'))['method']
    mod = ROOT / 'modules/mod-coa-challenges/src'
    scripts = (mod / 'CoA.Challenges.Scripts.cpp').read_text(encoding='utf-8')
    spells = (mod / 'CoA.Challenges.Spells.cpp').read_text(encoding='utf-8')
    defs = (mod / 'CoA.Challenges.Definitions.cpp').read_text(encoding='utf-8')
    curses = (mod / 'CoA.Challenges.Curses.cpp').read_text(encoding='utf-8')
    lifecycle = (mod / 'CoA.Challenges.Lifecycle.cpp').read_text(encoding='utf-8')
    review_h = (mod / 'CoA.Challenges.Review.h').read_text(encoding='utf-8')

    apply_creature = extract(spells, 'void ApplyActiveChallengeSpellsToCreature(Player* player, Creature* creature)')
    assert 'CachedCharChallenges' in apply_creature
    assert 'LoadActiveChallengeRows' not in apply_creature

    reapply_one = extract(spells, 'void ReapplyActiveSpells(Player* player)\n')
    assert 'CachedCharChallenges' in reapply_one
    assert 'LoadActiveChallengeRows' not in reapply_one

    initial_packets = extract(scripts, 'void OnPlayerSendInitialPacketsBeforeAddToMap(Player* player, WorldPacket& /*data*/) override')
    assert 'PlayerLoading()' in initial_packets
    teleport_branch = initial_packets.split('PlayerLoading()', 1)[1].split('PushLoginState', 1)[0]
    assert 'return;' in teleport_branch and 'CompleteAtLevelCap' not in teleport_branch

    history = (mod / 'CoA.Challenges.History.cpp').read_text(encoding='utf-8')
    trials = (mod / 'CoA.Challenges.Trials.cpp').read_text(encoding='utf-8')
    start_ok = scripts.split('"CHALLENGE_START_OK"', 1)[1].split('else', 1)[0]
    assert 'CompleteAtLevelCap(player)' in start_ok
    sync_add = history.split('ActivateChallenge(player, id, level);', 1)[1].split('LOG_INFO', 1)[0]
    assert 'if (!pending.remove)' in sync_add and 'CompleteAtLevelCap(player)' in sync_add
    trial_ok = trials.split('"ACTIVATE_CHALLENGE_OK"', 1)[1].split('void HandleDeactivateTrial', 1)[0]
    assert 'CompleteAtLevelCap(player)' in trial_ok

    credit_kill = extract(scripts, 'static void CreditKill(Player* player, Creature* killed)')
    assert 'PlayerHasAnyChallenge' in credit_kill
    shared_prefix = credit_kill.split('Kill credit shared:', 1)[0].rsplit('LOG_', 1)[1]
    assert shared_prefix.startswith('DEBUG(')

    assert 'std::shared_ptr<DefMap const> DefSnapshot' in defs
    assert 'bool ChallengeHasRule(' in defs
    def_has = extract(defs, 'bool DefHas(uint32 challengeID)')
    assert 'DefMutex' not in def_has

    assert 'DefSnapshotRef' not in review_h

    fail_challenge = extract(lifecycle, 'void FailChallenge(')
    assert 'ClearPermaDeathFailureCache' in fail_challenge

    curses_login = extract(curses, 'void CursesOnLogin(Player* player)')
    assert 'ChallengesEnabled' in curses_login

    curses_update = extract(curses, 'void CursesUpdate(Player* player, uint32 diff)')
    assert 'FLAG_CURSES_TRACKED' in curses_update
    assert 'CursesTrackedKey' not in curses_update
    assert 'CursesExternalEpoch' not in curses_update

    cosmetic_struct = extract(scripts, 'struct CosmeticEliteDisplay : DataMap::Base') + ';'
    cosmetic_update = extract(scripts, 'void UpdateCosmeticElite(Player* player, uint32 diff)')

    code = r'''
#include "CoAChallengeFastFlags.h"
#include <atomic>
#include <cassert>
#include <cstdint>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

using uint32 = std::uint32_t;

struct DataMap
{
    struct Base { virtual ~Base() = default; };
};

static std::string const CosmeticEliteKey = "coa_challenges.cosmetic_elite";
constexpr uint32 CosmeticEliteRefreshMs = 1000;
std::atomic<uint32> CosmeticEliteEntryCount{0};
''' + cosmetic_struct + r'''

struct WorldSession
{
    std::vector<uint32> resent;
};

struct Creature
{
    uint32 entry = 0;
    uint32 GetEntry() const { return entry; }
};

struct WorldObject
{
    Creature* creature = nullptr;
    Creature* ToCreature() { return creature; }
};

struct PlayerData
{
    CosmeticEliteDisplay display;
    template <class T>
    T* GetDefault(std::string const&) { return &display; }
};

struct Player
{
    WorldSession* session = nullptr;
    PlayerData CustomData;
    std::vector<Creature> visible;
    bool hasCosmeticRule = false;
    uint32 ruleChecks = 0;

    WorldSession* GetSession() { return session; }

    template <class Fn>
    void DoForAllVisibleWorldObjects(Fn&& fn)
    {
        for (Creature& c : visible)
        {
            WorldObject obj{&c};
            fn(&obj);
        }
    }
};

bool PlayerHasRule(Player* player, char const*)
{
    ++player->ruleChecks;
    return player->hasCosmeticRule;
}

void ResendCreatureQuery(WorldSession* session, uint32 entry)
{
    session->resent.push_back(entry);
}

''' + cosmetic_update + r'''

int main()
{
    CoAFastFlags::GuidFlagTable flags;
    assert(flags.Load(42) == 0);
    flags.UpdateBits(42, CoAFastFlags::FLAG_CHAR_MASK | CoAFastFlags::FLAG_CHAR_ADVENTURE,
        CoAFastFlags::FLAG_CHAR_NONE);
    flags.UpdateBits(42, CoAFastFlags::FLAG_MODE_MASK, CoAFastFlags::FLAG_MODE_NO_RULES);
    assert(CoAFastFlags::HasNoChallengeOrRuleMode(flags.Load(42)));
    assert(!CoAFastFlags::HasNoChallengeOrMode(flags.Load(42)));
    flags.ResetGuid(42);
    assert(flags.Load(42) == 0);

    WorldSession session;
    Player player;
    player.session = &session;
    player.visible.push_back(Creature{1234});

    for (int i = 0; i <= 100; ++i)
        UpdateCosmeticElite(&player, 10);
    assert(player.ruleChecks == 2);
    assert(session.resent.empty());

    for (int i = 0; i < 99; ++i)
        UpdateCosmeticElite(&player, 10);
    assert(player.ruleChecks == 2);

    player.hasCosmeticRule = true;
    UpdateCosmeticElite(&player, 10);
    assert(player.ruleChecks == 3);
    assert(session.resent == std::vector<uint32>{1234});

    for (int i = 0; i < 99; ++i)
        UpdateCosmeticElite(&player, 10);
    assert(player.ruleChecks == 3);

    player.hasCosmeticRule = false;
    UpdateCosmeticElite(&player, 10);
    assert(player.ruleChecks == 4);
    assert((session.resent == std::vector<uint32>{1234, 1234}));

    for (int i = 0; i < 99; ++i)
        UpdateCosmeticElite(&player, 10);
    assert(player.ruleChecks == 4);
    assert(session.resent.size() == 2);
    return 0;
}
'''
    compiler = shutil.which(os.environ.get('CXX', 'cl.exe' if os.name == 'nt' else 'c++'))
    assert compiler
    is_cl = Path(compiler).stem.lower() == 'cl'
    with tempfile.TemporaryDirectory(prefix='coa-challenge-hot-path-') as folder:
        src = Path(folder) / 'test.cpp'
        exe = Path(folder) / ('test.exe' if os.name == 'nt' else 'test')
        src.write_text(code, encoding='utf-8')
        flags = (['/std:c++20', '/EHsc', '/I' + str(mod), str(src), f'/Fe:{exe}']
                 if is_cl
                 else ['-std=c++20', '-I' + str(mod), str(src), '-o', str(exe)])
        subprocess.run([compiler, *flags], check=True)
        subprocess.run([str(exe)], check=True)

        gtest_dir = Path(folder) / 'gtest'
        gtest_dir.mkdir(parents=True, exist_ok=True)
        (gtest_dir / 'gtest.h').write_text(r'''#pragma once
#include <cstdlib>
#include <vector>
inline std::vector<void(*)()>& GTestRegistry()
{
    static std::vector<void(*)()> tests;
    return tests;
}
struct GTestRegistrar
{
    explicit GTestRegistrar(void(*fn)()) { GTestRegistry().push_back(fn); }
};
template <typename T1, typename T2>
inline bool GTestEq(T1 const& a, T2 const& b)
{
    return a == b;
}
template <typename T1, typename T2>
inline bool GTestNe(T1 const& a, T2 const& b)
{
    return a != b;
}
#define TEST(suite, name) \
    void suite##_##name(); \
    static GTestRegistrar reg_##suite##_##name(&suite##_##name); \
    void suite##_##name()
#define EXPECT_EQ(a, b) do { if (!GTestEq((a), (b))) std::abort(); } while (0)
#define EXPECT_NE(a, b) do { if (!GTestNe((a), (b))) std::abort(); } while (0)
#define EXPECT_TRUE(cond) do { if (!(cond)) std::abort(); } while (0)
#define EXPECT_FALSE(cond) do { if ((cond)) std::abort(); } while (0)
''', encoding='utf-8')
        unit_src = Path(folder) / 'fast_flags_unit.cpp'
        fast_flags_test = ROOT / 'modules/mod-coa-challenges/tests/CoAChallengeFastFlagsTest.cpp'
        unit_code = fast_flags_test.read_text(encoding='utf-8')
        unit_src.write_text(unit_code + '''
int main()
{
    if (GTestRegistry().size() != 3)
        return 2;
    for (auto fn : GTestRegistry())
        fn();
    return 0;
}
''', encoding='utf-8')
        unit_exe = Path(folder) / ('fast_flags_unit.exe' if os.name == 'nt' else 'fast_flags_unit')
        unit_flags = (['/std:c++20', '/W4', '/WX', '/EHsc', '/I' + str(folder), '/I' + str(mod),
                       str(unit_src), f'/Fe:{unit_exe}']
                      if is_cl
                      else ['-std=c++20', '-Wall', '-Wextra', '-Werror', '-pthread',
                            '-I' + str(folder), '-I' + str(mod), str(unit_src), '-o', str(unit_exe)])
        subprocess.run([compiler, *unit_flags], check=True)
        subprocess.run([str(unit_exe)], check=True, timeout=60)
    print('PASS: mod-coa-challenges hot-path guards, CosmeticElite throttle, and cache queries verified')


if __name__ == '__main__':
    main()
