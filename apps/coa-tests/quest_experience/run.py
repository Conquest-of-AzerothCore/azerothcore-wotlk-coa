import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from client_data import dbc_dir  # noqa: E402

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
extract = runpy.run_path(str(HERE.parent / 'client_compat/run.py'))['method']


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--dbc-dir', type=Path)
    parser.add_argument('--before', action='store_true')
    args = parser.parse_args()
    args.dbc_dir = args.dbc_dir or dbc_dir()

    def source(path):
        return (ROOT / path).read_text()

    def rows(name):
        blob = (args.dbc_dir / (name + '.dbc')).read_bytes()
        count, fields, size = struct.unpack_from('<3I', blob, 4)
        return {r[0]: r for r in struct.iter_unpack('<' + str(fields) + 'I', blob[20:20 + count * size])}

    spells = rows('Spell')
    ids = (57353, 71354, 157353, 818046, 819046, 818059, 804821, 302053, 302882)
    init = []
    for sid in ids:
        r = spells[sid]
        init.append(f'    spells[{sid}].Id={sid};')
        for i in range(3):
            base = struct.unpack('<i', struct.pack('<I', r[80 + i]))[0]
            init.append(f'    spells[{sid}].Effects[{i}]={{ {i},{r[71+i]},{r[95+i]},'
                        f'{base},{r[74+i]},{r[110+i]},{r[86+i]},{r[89+i]},{r[92+i]} }};')
    compat = source('src/server/coa/AscensionCompat.cpp')
    correction = (extract(compat, 'static bool IsAdventureModeTierAura')
                  + extract(compat, 'void ApplyAscensionExperienceContracts'))
    assert 'ApplyAscensionExperienceContracts(spellInfo);' in compat
    quest_source = source('src/server/game/Entities/Player/PlayerQuest.cpp')
    quest = extract(quest_source, 'uint32 Player::CalculateQuestRewardXP')
    multiplier = extract(source('src/server/game/Entities/Unit/Unit.cpp'),
                         'float Unit::GetTotalAuraMultiplier(AuraType auraType,')
    player_source = source('src/server/game/Entities/Player/Player.cpp')
    header = source('src/server/game/Entities/Player/Player.h')
    xp_sources = '\n'.join(extract(header, f'enum {name}') + ';' for name in ('PlayerXPSource', 'XPSourceMask'))
    raf = ''.join(extract(player_source, signature) for signature in (
        'bool Player::GetsRecruitAFriendXPBonus(', 'float Player::GetXPBonusAuraMultiplier(',
        'float Player::GetRecruitAFriendXPMultiplier(', 'uint32 Player::GetRecruitAFriendBonusXP('))
    kills = source('src/server/game/Entities/Player/KillRewarder.cpp')
    start = kills.index('bool const noBonusExperience')
    kills = kills[start:kills.index('// 4.2.3.', start)]
    manastorm = source('src/server/coa/AscensionManastorm.cpp')
    snapshot = manastorm[manastorm.index('bool const noBonusExperience'):]
    snapshot = snapshot[:snapshot.index('uint32 const xp')]
    claim = manastorm[manastorm.index('uint32 const award'):]
    claim = claim[:claim.index('player->GiveXP(award')]
    code = r'''
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <functional>
#include <map>
#include <vector>
using uint8=std::uint8_t;using uint32=std::uint32_t;using int32=std::int32_t;
using AuraType=int;using SpellGroup=int;
constexpr int SPELL_AURA_MOD_XP_PCT=200,SPELL_AURA_MOD_XP_QUEST_PCT=291,
    SPELL_EFFECT_APPLY_AREA_AURA_PARTY=35,EFFECT_1=1,EFFECT_2=2,CONFIG_RECRUIT_A_FRIEND_XP_BONUS=0;
''' + xp_sources + r'''
struct SpellEffectInfo
{int EffectIndex=0,Effect=0,ApplyAuraName=0,BasePoints=0,DieSides=0,MiscValue=0,TargetA=0,TargetB=0,RadiusEntry=0;};
struct SpellInfo {uint32 Id=0;std::array<SpellEffectInfo,3> Effects;};
struct AuraEffect
{
    SpellInfo const* spell;uint8 index;
    uint32 GetId()const{return spell->Id;}SpellInfo const* GetSpellInfo()const{return spell;}
    uint8 GetEffIndex()const{return index;}int GetAmount()const{return spell->Effects[index].BasePoints+1;}
    int GetMiscValue()const{return spell->Effects[index].MiscValue;}
};
using AuraEffectList=std::vector<AuraEffect const*>;
template<class T> void AddPct(T& value,int amount){value*=1.0f+amount/100.0f;}
struct Manager
{
    bool AddSameEffectStackRuleSpellGroups(SpellInfo const*,uint8,uint32,int,std::map<int,int>&){return false;}
} manager;
auto sSpellMgr=&manager;
struct World {uint32 rafBonus=200;uint32 getIntConfig(int)const{return rafBonus;}} world;
auto sWorld=&world;
struct Unit
{
    bool IsPlayer()const{return false;}
    std::map<AuraType,AuraEffectList> auras;
    AuraEffectList const& GetAuraEffectsByType(AuraType type)const
    {static AuraEffectList empty;auto i=auras.find(type);return i==auras.end()?empty:i->second;}
    float GetTotalAuraMultiplier(AuraType,std::function<bool(AuraEffect const*)> const&)const;
    float GetTotalAuraMultiplier(AuraType type)const
    {return GetTotalAuraMultiplier(type,[](AuraEffect const*){return true;});}
};
struct Quest {uint32 XPValue(uint8,bool)const{return 900;}bool IsDFQuest()const{return false;}
    int GetQuestLevel()const{return 7;}};
namespace LocalLevelScaling {bool QuestScalingEnabled(void const*){return true;}}
class Player:public Unit
{
public:
    uint8 playerLevel=13;bool raf=false;
    uint8 GetLevel()const{return playerLevel;}float GetQuestRate(bool,int)const{return 1;}
    bool GetsRecruitAFriendBonus(bool)const{return raf;}
    bool GetsRecruitAFriendXPBonus(PlayerXPSource);
    float GetXPBonusAuraMultiplier(PlayerXPSource,Unit const* =nullptr);
    float GetRecruitAFriendXPMultiplier(PlayerXPSource,Unit const* =nullptr);
    uint32 GetRecruitAFriendBonusXP(uint32,PlayerXPSource,Unit const* =nullptr);
    uint32 CalculateQuestRewardXP(Quest const*);uint32 KillXP(uint32);float ManastormMultiplier();
    uint32 ManastormAward(uint32);
};
struct ScriptMgr
{
    bool noBonus=false;
    void OnPlayerBeforeGetLevelForXPGain(Player*,uint8&) {}
    bool OnPlayerHasNoBonusExperience(Player*)const{return noBonus;}
} scripts;
auto sScriptMgr=&scripts;
''' + correction + multiplier + raf + quest + r'''
uint32 Player::KillXP(uint32 xp){Player* player=this;Unit creature;Unit* _victim=&creature;
''' + kills + r'''return xp;}
float Player::ManastormMultiplier(){Player* player=this;
''' + snapshot + r'''return xpMultiplier;}
uint32 Player::ManastormAward(uint32 amount){Player* player=this;
''' + claim + r'''return award;}
int main()
{
    std::map<uint32,SpellInfo> spells;
''' + '\n'.join(init) + r'''
    Player player;Quest quest;
    assert(player.CalculateQuestRewardXP(&quest)==900);
''' + ('' if args.before else '    for(auto& pair:spells)ApplyAscensionExperienceContracts(&pair.second);\n') + r'''
    std::vector<AuraEffect> active;
    auto equip=[&](std::initializer_list<uint32> ids)
    {
        active.clear();player.auras.clear();active.reserve(20);
        for(uint32 id:ids)for(uint8 i=0;i<3;++i)
        {
            auto& effect=spells[id].Effects[i];
            if(effect.Effect && (effect.ApplyAuraName==200 || effect.ApplyAuraName==291))
            {active.push_back({&spells[id],i});player.auras[effect.ApplyAuraName].push_back(&active.back());}
        }
    };
    equip({818046});assert(player.CalculateQuestRewardXP(&quest)==1125 && player.KillXP(100)==125);
    equip({819046});assert(player.CalculateQuestRewardXP(&quest)==1350 && player.KillXP(100)==107);
    for(uint32 id:{57353u,71354u})
    {equip({id});assert(player.CalculateQuestRewardXP(&quest)==990 && player.KillXP(100)==110);}
    equip({157353});assert(player.CalculateQuestRewardXP(&quest)==1080 && player.KillXP(100)==120);
    equip({818059});assert(player.CalculateQuestRewardXP(&quest)==1350 && player.KillXP(100)==150);
    assert(player.ManastormMultiplier()==1.5f);
    auto const& party=spells[818059];
    assert(party.Effects[2].EffectIndex==2 && party.Effects[2].Effect==35 && party.Effects[2].RadiusEntry==30);
    player.raf=true;
    auto questTotal=[&]{uint32 value=player.CalculateQuestRewardXP(&quest);
        return value+player.GetRecruitAFriendBonusXP(value,XPSOURCE_QUEST);};
    auto killTotal=[&]{uint32 value=player.KillXP(100);
        return value+player.GetRecruitAFriendBonusXP(value,XPSOURCE_KILL);};
    assert(questTotal()==3150 && killTotal()==350 && player.ManastormMultiplier()==1.5f);
    auto claimTotal=[&](uint32 saved){uint32 value=player.ManastormAward(saved);
        return value+player.GetRecruitAFriendBonusXP(value,XPSOURCE_KILL);};
    assert(claimTotal(3600)==3600);
    scripts.noBonus=true;assert(player.ManastormMultiplier()==1.0f && claimTotal(3600)==3600);scripts.noBonus=false;
    equip({});assert(questTotal()==2700 && killTotal()==300 && claimTotal(3600)==3600);
    equip({818046});assert(questTotal()==2925 && killTotal()==325);
    equip({818046,818059});assert(killTotal()==386);
    assert(player.GetRecruitAFriendBonusXP(100,XPSOURCE_EXPLORE)==200);
    assert(player.GetRecruitAFriendBonusXP(100,XPSOURCE_PROFESSION)==0);
    world.rafBonus=0;assert(killTotal()==187 && !player.GetsRecruitAFriendXPBonus(XPSOURCE_KILL));world.rafBonus=200;
    scripts.noBonus=true;assert(questTotal()==900 && killTotal()==100);scripts.noBonus=false;
    player.raf=false;equip({});assert(player.CalculateQuestRewardXP(&quest)==900);
    equip({302053});assert(player.CalculateQuestRewardXP(&quest)==1800 && player.KillXP(100)==50);
    equip({302882});assert(player.CalculateQuestRewardXP(&quest)==2250 && player.KillXP(100)==50);
    assert(spells[804821].Effects[0].ApplyAuraName==200); // Unrelated profession aura is unchanged.
}
'''
    compiler = str(Path(os.environ['VCToolsInstallDir']) / 'bin/Hostx64/x64/cl.exe')
    with tempfile.TemporaryDirectory(prefix='coa-quest-xp-') as directory:
        out = Path(directory)
        cpp, exe = out / 'xp.cpp', out / 'xp.exe'
        cpp.write_text(code, encoding='utf-8')
        subprocess.run([compiler, '/nologo', '/std:c++17', '/EHsc', '/W4', '/WX', '/wd4244', '/utf-8',
                        str(cpp), '/Fe' + str(exe)], cwd=out, check=True, timeout=60)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=15)
    print('PASS: potions/heirlooms/party aura; separate kill/quest bonuses; additive RaF bonus; '
          'Adventure Mode quest bonus and kill penalty')


if __name__ == '__main__':
    main()
