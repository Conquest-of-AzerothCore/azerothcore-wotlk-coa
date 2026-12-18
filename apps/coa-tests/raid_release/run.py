import os
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
method = runpy.run_path(str(HERE.parent / 'client_compat/run.py'))['method']

EXPECTED_STAGES = {
    880: 2, 881: 2, 309: 3, 409: 4, 882: 4, 883: 4, 884: 4, 889: 4, 890: 4, 249: 5, 469: 6, 509: 7, 531: 7,
}
DIFFICULTY_STAGES = {0: 0, 1: 1, 2: 2}
UNGATED_MAPS = (0, 1, 36, 229, 230, 532, 533, 535, 603, 951)
UNGATED_RAIDS = (532, 533, 535, 603)
DUNGEONS = (36, 229, 230)


def command(source, exe):
    if os.environ.get('VCToolsInstallDir'):
        compiler = Path(os.environ['VCToolsInstallDir']) / 'bin/Hostx64/x64/cl.exe'
        return [str(compiler), '/nologo', '/std:c++20', '/EHsc', '/W4', '/WX', '/I', str(ROOT / 'src/server/coa'),
                str(source), '/Fe' + str(exe)]
    compiler = shutil.which(os.environ.get('CXX', 'g++'))
    assert compiler, 'Set CXX to a C++17 compiler or run from an MSVC developer environment.'
    return [compiler, '-std=c++17', '-Wall', '-Wextra', '-Werror', '-I', str(ROOT / 'src/server/coa'), str(source),
            '-o', str(exe)]


def harness(source):
    hook = method(source, 'bool OnPlayerCanEnterMap(').replace(' override', '')
    refresh = method(source, 'void RefreshDungeonFinderLocks(')
    reentry = method(source, 'void OnPlayerMapChanged(').replace(' override', '')
    expected = ','.join(f'{{{map_id},{stage}}}' for map_id, stage in EXPECTED_STAGES.items())
    difficulties = ','.join(f'{{{difficulty},{stage}}}' for difficulty, stage in DIFFICULTY_STAGES.items())
    ungated = ','.join(str(map_id) for map_id in UNGATED_MAPS)
    raids = ','.join(str(map_id) for map_id in (*EXPECTED_STAGES, *UNGATED_RAIDS))
    ungated_raids = ','.join(str(map_id) for map_id in UNGATED_RAIDS)
    dungeons = ','.join(str(map_id) for map_id in DUNGEONS)
    return f'''#include "AscensionRaidReleasePolicy.h"
#include <cassert>
#include <cstdint>
#include <utility>
#include <shared_mutex>
#include <mutex>
#include <unordered_map>
using uint32 = std::uint32_t;
constexpr uint32 LANG_INSTANCE_CLOSED = 2010;
enum Difficulty : uint32 {{ DUNGEON_DIFFICULTY_NORMAL, DUNGEON_DIFFICULTY_HEROIC, DUNGEON_DIFFICULTY_EPIC }};
uint32 const raidMaps[] = {{{raids}}};
struct MapEntry
{{
    uint32 MapID;
    bool IsRaid() const
    {{
        for (uint32 raid : raidMaps)
            if (raid == MapID)
                return true;
        return false;
    }}
}};
struct InstanceTemplate {{ }};
struct MapDifficulty {{ }};
bool CoAIsWorldBossMap(uint32 id) {{ return id >= 880 && id <= 890; }}
constexpr uint32 RAID_DIFFICULTY_10MAN_NORMAL = 0;
uint32 raidDifficulty = 0;
Difficulty g_mapTopDifficulty = DUNGEON_DIFFICULTY_EPIC;
MapDifficulty const* GetDownscaledMapDifficultyData(uint32, Difficulty& difficulty)
{{
    static MapDifficulty const data;
    if (difficulty > g_mapTopDifficulty)
        difficulty = g_mapTopDifficulty;
    return &data;
}}
struct WorldSession
{{
    uint32 messages = 0;
    void SendAreaTriggerMessage(uint32 text) {{ assert(text == LANG_INSTANCE_CLOSED); ++messages; }}
}};
struct Group {{ uint32 difficulty = 0; uint32 GetRaidDifficulty() const {{ return difficulty; }} }};
struct Player
{{
    bool inWorld = true;
    Group* group = nullptr;
    uint32 refreshes = 0;
    uint32 lockedStage = 0;
    bool IsInWorld() const {{ return inWorld; }}
    Group* GetGroup() const {{ return group; }}
    WorldSession session;
    Difficulty dungeonDifficulty = DUNGEON_DIFFICULTY_NORMAL;
    WorldSession* GetSession() {{ return &session; }}
    uint32 GetRaidDifficulty() const {{ return raidDifficulty; }}
    Difficulty GetDifficulty(bool isRaid) const {{ return isRaid ? DUNGEON_DIFFICULTY_NORMAL : dungeonDifficulty; }}
}};
uint32 g_raidReleaseStage = RaidRelease::AllReleased;
struct LFGMgr
{{
    void InitializeLockedDungeons(Player* player, Group const* group)
    {{
        assert(player->IsInWorld());
        assert(group == player->GetGroup());
        ++player->refreshes;
        player->lockedStage = g_raidReleaseStage;
    }}
}} lfgMgr;
#define sLFGMgr (&lfgMgr)
std::shared_mutex playersLock;
namespace ObjectAccessor
{{
    std::unordered_map<uint32, Player*> players;
    auto const& GetPlayers() {{ return players; }}
}}
template<class T> struct HashMapHolder
{{
    static std::shared_mutex* GetLock() {{ return &playersLock; }}
}};
{refresh}
struct Hook
{{
{reentry}
{hook}
}};

bool Enter(Hook& hook, uint32 mapId, Difficulty difficulty, bool login = false, Group* group = nullptr)
{{
    Player player;
    player.group = group;
    player.dungeonDifficulty = difficulty;
    MapEntry entry{{ mapId }};
    bool const open = hook.OnPlayerCanEnterMap(&player, &entry, nullptr, nullptr, login);
    assert(player.session.messages == (open ? 0u : 1u));
    return open;
}}

int main()
{{
    std::pair<uint32, uint32> const expected[] = {{{expected}}};
    std::pair<uint32, uint32> const difficulties[] = {{{difficulties}}};
    uint32 const ungated[] = {{{ungated}}};
    uint32 const ungatedRaids[] = {{{ungated_raids}}};
    uint32 const dungeons[] = {{{dungeons}}};
    Hook hook;
    Player online, transferring;
    Group group;
    transferring.group = &group;
    transferring.inWorld = false;
    ObjectAccessor::players = {{{{1, &online}}, {{2, &transferring}}}};
    for (uint32 stage : {{ RaidRelease::StageMythicDungeons, uint32(0) }})
    {{
        g_raidReleaseStage = stage;
        uint32 const previousRefreshes = transferring.refreshes;
        RefreshDungeonFinderLocks();
        assert(online.lockedStage == stage);
        assert(transferring.refreshes == previousRefreshes);
        transferring.inWorld = true;
        hook.OnPlayerMapChanged(&transferring);
        assert(transferring.refreshes == previousRefreshes + 1);
        assert(transferring.lockedStage == stage);
        transferring.inWorld = false;
    }}
    assert(online.refreshes == 2);
    ObjectAccessor::players.clear();
    static_assert(RaidRelease::AllReleased == 8);
    for (uint32 stage = 0; stage <= RaidRelease::AllReleased; ++stage)
    {{
        assert(RaidRelease::IsLootReferenceReleased(978060, stage) == (stage == 2 || stage == 3));
        assert(RaidRelease::IsLootReferenceReleased(978064, stage) == (stage >= 4));
        assert(RaidRelease::IsLootReferenceReleased(978059, stage));
        assert(RaidRelease::IsLootReferenceReleased(0, stage));
    }}
    static_assert(RaidRelease::RaidLootStage(309) == RaidRelease::StageZulGurub);
    static_assert(RaidRelease::RaidLootStage(533) == RaidRelease::StageNaxxramas);
    static_assert(RaidRelease::RaidLootStage(36) == 0);
    for (uint32 stage = 0; stage <= 10; ++stage)
    {{
        g_raidReleaseStage = stage;
        for (auto const& [mapId, raidStage] : expected)
            for (Difficulty selected : {{ DUNGEON_DIFFICULTY_NORMAL, DUNGEON_DIFFICULTY_EPIC }})
            {{
                assert(Enter(hook, mapId, selected) == (raidStage <= stage));
                assert(Enter(hook, mapId, selected, true) == (raidStage <= stage));
            }}
        for (uint32 mapId : ungated)
            assert(Enter(hook, mapId, DUNGEON_DIFFICULTY_NORMAL));
        for (uint32 mapId : ungatedRaids)
            assert(Enter(hook, mapId, DUNGEON_DIFFICULTY_EPIC));
        for (uint32 mapId : dungeons)
            for (auto const& [difficulty, difficultyStage] : difficulties)
            {{
                assert(Enter(hook, mapId, Difficulty(difficulty)) == (difficultyStage <= stage));
                assert(Enter(hook, mapId, Difficulty(difficulty), true) == (difficultyStage <= stage));
            }}
    }}

    g_raidReleaseStage = RaidRelease::StageMoltenCore;
    for (raidDifficulty = 1; raidDifficulty <= 3; ++raidDifficulty)
    {{
        for (uint32 id = 880; id <= 890; ++id)
            assert(!Enter(hook, id, DUNGEON_DIFFICULTY_NORMAL));
        assert(Enter(hook, 409, DUNGEON_DIFFICULTY_NORMAL));
    }}
    raidDifficulty = 0;
    Group heroicRaid{{1}};
    assert(!Enter(hook, 881, DUNGEON_DIFFICULTY_NORMAL, false, &heroicRaid));
    assert(!Enter(hook, 884, DUNGEON_DIFFICULTY_NORMAL, false, &heroicRaid));
    assert(Enter(hook, 409, DUNGEON_DIFFICULTY_NORMAL, false, &heroicRaid));
    assert(Enter(hook, 884, DUNGEON_DIFFICULTY_NORMAL));
    g_raidReleaseStage = RaidRelease::StageZulGurub;
    assert(!Enter(hook, 884, DUNGEON_DIFFICULTY_NORMAL));
    assert(Enter(hook, 309, DUNGEON_DIFFICULTY_NORMAL));
    assert(!Enter(hook, 409, DUNGEON_DIFFICULTY_NORMAL));
    assert(!Enter(hook, 249, DUNGEON_DIFFICULTY_NORMAL));
    assert(Enter(hook, 36, DUNGEON_DIFFICULTY_HEROIC));
    assert(Enter(hook, 36, DUNGEON_DIFFICULTY_EPIC));

    g_raidReleaseStage = RaidRelease::StageMythicDungeons;
    assert(Enter(hook, 36, DUNGEON_DIFFICULTY_EPIC));
    assert(Enter(hook, 880, DUNGEON_DIFFICULTY_NORMAL));
    assert(Enter(hook, 881, DUNGEON_DIFFICULTY_NORMAL));
    assert(!Enter(hook, 309, DUNGEON_DIFFICULTY_NORMAL));
    assert(!Enter(hook, 409, DUNGEON_DIFFICULTY_NORMAL));

    g_raidReleaseStage = RaidRelease::StageHeroicDungeons;
    assert(Enter(hook, 36, DUNGEON_DIFFICULTY_HEROIC));
    assert(!Enter(hook, 36, DUNGEON_DIFFICULTY_EPIC));
    g_mapTopDifficulty = DUNGEON_DIFFICULTY_HEROIC;
    assert(Enter(hook, 36, DUNGEON_DIFFICULTY_EPIC));

    g_raidReleaseStage = 0;
    g_mapTopDifficulty = DUNGEON_DIFFICULTY_NORMAL;
    assert(Enter(hook, 36, DUNGEON_DIFFICULTY_EPIC));

    static_assert(RaidRelease::MaxClassicLootItemLevel(0) == 65);
    static_assert(RaidRelease::MaxClassicLootItemLevel(RaidRelease::StageHeroicDungeons) == 65);
    static_assert(RaidRelease::MaxClassicLootItemLevel(RaidRelease::StageMythicDungeons) == 70);
    static_assert(RaidRelease::MaxClassicLootItemLevel(RaidRelease::StageZulGurub) == 78);
    static_assert(RaidRelease::MaxClassicLootItemLevel(RaidRelease::StageMoltenCore) == 83);
    static_assert(RaidRelease::MaxClassicLootItemLevel(RaidRelease::StageOnyxiasLair) == 83);
    static_assert(RaidRelease::MaxClassicLootItemLevel(RaidRelease::StageBlackwingLair) == 91);
    static_assert(RaidRelease::MaxClassicLootItemLevel(RaidRelease::StageAhnQiraj) == 98);
    static_assert(RaidRelease::MaxClassicLootItemLevel(RaidRelease::StageNaxxramas) == 0xFFFFFFFFu);

    static_assert(RaidRelease::ItemRequiredStageFromDescription("") == 0);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Worldforged@") == 0);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Heroic@") == RaidRelease::StageHeroicDungeons);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Heroic Dungeon@") == RaidRelease::StageHeroicDungeons);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Mythic@") == RaidRelease::StageMythicDungeons);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Mythic Dungeon@") == RaidRelease::StageMythicDungeons);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Mythic 1@") == RaidRelease::StageMythicDungeons);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Mythic 40@") == RaidRelease::StageMythicDungeons);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Heroic Zul'Gurub@") == RaidRelease::StageZulGurub);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Ascended Zul'Gurub@") == RaidRelease::StageZulGurub);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Heroic Raid@") == RaidRelease::StageZulGurub);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Heroic Molten Core@") == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Ascended Onyxia@\\nflavor") == RaidRelease::StageOnyxiasLair);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Mythic Blackwing Lair@") == RaidRelease::StageBlackwingLair);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Heroic Ruins of Ahn'Qiraj@") == RaidRelease::StageAhnQiraj);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Ascended Temple of Ahn'Qiraj@") == RaidRelease::StageAhnQiraj);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("@Heroic Naxxramas@") == RaidRelease::StageNaxxramas);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("This Token is a Global Token for Tier 1 Chest Slot items.") == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("This Token is a Global Token for Tier 2 Leg Slot items.") == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("This Token is a Global Token for Tier 2 Head Slot items.") == RaidRelease::StageOnyxiasLair);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("This Token is a Global Token for Tier 2 Chest Slot items.") == RaidRelease::StageBlackwingLair);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("This Token is a Global Token for Tier 2.5 Boots Slot items.") == RaidRelease::StageAhnQiraj);
    static_assert(RaidRelease::ItemRequiredStageFromDescription("This Token is a Global Token for Tier 3 Chest Slot items.") == RaidRelease::StageNaxxramas);

    static_assert(RaidRelease::SpecialRaidItemStage(2400040) == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::SpecialRaidItemStage(17204) == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::SpecialRaidItemStage(18563) == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::SpecialRaidItemStage(18564) == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::SpecialRaidItemStage(217204) == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::SpecialRaidItemStage(318564) == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::SpecialRaidItemStage(1317204) == RaidRelease::StageMoltenCore);
    static_assert(RaidRelease::SpecialRaidItemStage(21232) == RaidRelease::StageAhnQiraj);
    static_assert(RaidRelease::SpecialRaidItemStage(21237) == RaidRelease::StageAhnQiraj);
    static_assert(RaidRelease::SpecialRaidItemStage(11885) == 0);

    static_assert(RaidRelease::IsClassicCombatGear(2, 13, 4, 60));
    static_assert(!RaidRelease::IsClassicCombatGear(2, 13, 4, 70));
    static_assert(!RaidRelease::IsClassicCombatGear(12, 0, 1, 0));
    static_assert(!RaidRelease::IsClassicCombatGear(4, 19, 4, 60));

    static_assert(RaidRelease::IsItemAllowedForReleaseStage(RaidRelease::StageHeroicDungeons, 61, true, RaidRelease::StageHeroicDungeons));
    static_assert(RaidRelease::IsItemAllowedForReleaseStage(0, 64, true, RaidRelease::StageHeroicDungeons));
    static_assert(RaidRelease::IsItemAllowedForReleaseStage(0, 65, true, RaidRelease::StageHeroicDungeons));
    static_assert(RaidRelease::IsItemAllowedForReleaseStage(0, 66, false, RaidRelease::StageHeroicDungeons));
    static_assert(!RaidRelease::IsItemAllowedForReleaseStage(0, 66, true, RaidRelease::StageHeroicDungeons));
    static_assert(!RaidRelease::IsItemAllowedForReleaseStage(RaidRelease::StageMoltenCore, 60, false, RaidRelease::StageHeroicDungeons));
    static_assert(!RaidRelease::IsItemAllowedForReleaseStage(RaidRelease::StageMoltenCore, 65, true, RaidRelease::StageHeroicDungeons));
    static_assert(RaidRelease::IsItemAllowedForReleaseStage(RaidRelease::StageMoltenCore, 83, true, RaidRelease::StageMoltenCore));
    static_assert(!RaidRelease::IsItemAllowedForReleaseStage(RaidRelease::StageBlackwingLair, 87, true, RaidRelease::StageMoltenCore));
    static_assert(!RaidRelease::IsItemAllowedForReleaseStage(0, 84, true, RaidRelease::StageMoltenCore));
    static_assert(RaidRelease::IsItemAllowedForReleaseStage(RaidRelease::StageNaxxramas, 104, true, RaidRelease::AllReleased));
    return 0;
}}
'''


def main():
    source = (ROOT / 'src/server/coa/AscensionRaidRelease.cpp').read_text(encoding='utf-8')
    loader = (ROOT / 'src/server/coa/CoAScriptLoader.cpp').read_text(encoding='utf-8')
    config = (ROOT / 'src/server/coa/conf/coa.conf.dist').read_text(encoding='utf-8')
    assert '{ PLAYERHOOK_CAN_ENTER_MAP, PLAYERHOOK_ON_MAP_CHANGED })' in source
    assert '"Ascension.CallboardCache.ReleaseStage"' in source
    assert 'WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_AFTER_CONFIG_LOAD' in source
    assert loader.count('AddSC_AscensionRaidRelease()') == 2
    assert 'GLOBALHOOK_ON_ITEM_ROLL' in source and 'new ascension_world_boss_chest_loot()' in source
    assert '\nAscension.CallboardCache.ReleaseStage = 3\n' in config
    assert 'AutoAdvance' not in config and 'AutoAdvance' not in source
    assert '\nAscension.PrestigiousCache.PreviousStageOnly = 0\n' in config
    assert 'PLAYERHOOK_ON_CREATURE_KILL' not in source
    assert '"raidphase"' in source and 'WorldStateStageOverride = 20120' in source
    gear = (ROOT / 'src/server/coa/AscensionRaidGearData.h').read_text(encoding='utf-8')
    for item, map_id in ((19866, 309), (17076, 409), (18549, 249), (19366, 469), (21392, 509), (21242, 531),
                         (22812, 533)):
        assert f'{{ {item}, {map_id} }}' in gear, item
    assert 'Ascension.RaidLock' not in config
    with tempfile.TemporaryDirectory(prefix='coa-raid-release-') as directory:
        out = Path(directory)
        cpp, exe = out / 'raid_release.cpp', out / 'raid_release.exe'
        cpp.write_text(harness(source), encoding='utf-8')
        subprocess.run(command(cpp, exe), cwd=out, check=True, timeout=60)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=15)
    print('PASS: Heroic and Mythic dungeon difficulties and the Classic raids open in release-stage order (Zul\'Gurub '
          'before Molten Core, Setis and Azuregos with the Mythic dungeons and Lord Kazzak, '
          'The Will of Soggoth, Korrim Snowgrave and '
          'Atal\'zul with Molten Core), each stage keeps the earlier ones open, closed content refuses entry and '
          'login with "Instance is closed", normal dungeons, Wrath Naxxramas and other maps stay open, the default opens up to '
          'Molten Core, the Treasures of Azeroth chests roll one world boss pool from the Mythic stage on, and the stage '
          'comes only from the config or .raidphase, never from raid kills')


if __name__ == '__main__':
    main()
