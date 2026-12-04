import argparse
import os
from pathlib import Path
import re
import runpy
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE.parent))
from source_paths import git_source

method = runpy.run_path(str(HERE.parent / 'client_compat/run.py'))['method']


def normalize(text):
    return re.sub(r'\s+', ' ', text).strip()


def check_invariants(source):
    compat = source('src/server/coa/AscensionCompat.cpp')
    reputation = source('src/server/coa/AscensionAccountReputation.cpp')
    handler = source('src/server/game/Handlers/CharacterHandler.cpp')
    chardb_h = source('src/server/database/Database/Implementation/CharacterDatabase.h')
    chardb_cpp = source('src/server/database/Database/Implementation/CharacterDatabase.cpp')
    player_h = source('src/server/game/Entities/Player/Player.h')
    session_h = source('src/server/game/Server/WorldSession.h')

    assert 'CoALoginPrefetch.h' not in player_h
    assert 'CoALoginPrefetch.h' not in session_h

    send_visuals = normalize(method(compat, 'std::size_t SendSpellVisualRows('))
    assert 'WorldDatabase.Query' not in send_visuals
    assert 'PreparedPatchRows const& rows' in send_visuals
    for field in (
        'rows.SpellVisualPackets',
        'rows.SpellVisualKitPackets',
        'rows.SpellVisualKitModelAttachPackets',
        'rows.SpellVisualEffectNamePackets',
    ):
        assert field in send_visuals
    assert 'bytes += SendRowPacket(player, packet)' in send_visuals
    assert '"Streamed {} SpellVisual, {} SpellVisualKit, {} attach and {} effect rows to {}"' in send_visuals

    load_visuals = normalize(method(compat, 'static void LoadSpellVisualPatchRows('))
    for marker in (
        'spellvisual_dbc',
        'spellvisualkit_dbc',
        'result->GetFieldCount() >= 38',
        'spellvisualkitmodelattach_dbc',
        'spellvisualeffectname_dbc',
        'SMSG_PATCH_SPELL_VISUAL',
        'SMSG_PATCH_SPELL_VISUAL_KIT',
        'SMSG_PATCH_SPELL_VISUAL_KIT_MODEL_ATTACH',
        'SMSG_PATCH_SPELL_VISUAL_EFFECT_NAME',
        'rows.SpellVisualPackets',
        'rows.SpellVisualKitPackets',
        'rows.SpellVisualKitModelAttachPackets',
        'rows.SpellVisualEffectNamePackets',
    ):
        assert marker in load_visuals

    get_prepared = normalize(method(compat, 'PreparedPatchRows const &GetPreparedPatchRows()'))
    assert 'LoadSpellVisualPatchRows(_rows);' in get_prepared

    patch_stream = normalize(method(compat, 'void SendPatchStream(Player *player)'))
    assert 'SendSpellVisualRows(player, rows)' in patch_stream

    init_holder = normalize(method(handler, 'bool LoginQueryHolder::Initialize()'))
    assert 'SetSize(MAX_PLAYER_LOGIN_QUERY + 6);' in init_holder
    for stmt in (
        'CHAR_SEL_ACCOUNT_REPUTATIONS',
        'CHAR_SEL_ACCOUNT_APPEARANCE_COLLECTION',
        'CHAR_SEL_CHARACTER_APPEARANCE',
        'CHAR_SEL_CHARACTER_APPEARANCE_OUTFIT',
        'CHAR_SEL_CHARACTER_APPEARANCE_SETTINGS',
        'CHAR_SEL_ACCOUNT_VANITY_COLLECTION',
    ):
        assert stmt in init_holder

    login_from_db = normalize(method(handler, 'void WorldSession::HandlePlayerLoginFromDB('))
    assert 'CoALoginPrefetchKey' in login_from_db
    assert 'CustomData.Erase(CoALoginPrefetchKey)' in login_from_db
    assert 'prefetch->loaded = true;' in login_from_db
    assert login_from_db.index('LoadFromDB(playerGuid, holder)') < login_from_db.index('CoALoginPrefetchGuard')
    assert login_from_db.index('prefetch->loaded = true;') < login_from_db.index('SendInitialPacketsBeforeAddToMap')
    assert login_from_db.index('SendInitialPacketsBeforeAddToMap') < login_from_db.index('OnPlayerLogin(pCurrChar)')

    load_reputations = normalize(method(reputation, 'LoadSiblingStandings(Player* player)'))
    assert 'CoALoginPrefetchData' in load_reputations
    assert 'accountReputationsConsumed' in load_reputations
    assert 'prefetch->accountReputations' in load_reputations
    assert 'CharacterDatabase.Query(stmt)' in load_reputations

    load_state = normalize(method(compat, 'void LoadPlayerState(Player* player, PlayerCollectionState& state)'))
    for marker in (
        'auto result',
        'CoALoginPrefetchData',
        'collectionConsumed',
        'prefetch->accountAppearances',
        'prefetch->characterAppearances',
        'prefetch->characterAppearanceOutfits',
        'prefetch->characterAppearanceSettings',
        'prefetch->accountVanityItems',
        'fields[0].Get<uint8>()',
        'CharacterDatabase.Query(',
    ):
        assert marker in load_state

    assert re.search(
        r'PrepareStatement\(\s*CHAR_SEL_ACCOUNT_REPUTATIONS\b[\s\S]*?CONNECTION_BOTH\s*\)',
        chardb_cpp,
    )
    for enum_name, expected_sql in (
        (
            'CHAR_SEL_ACCOUNT_APPEARANCE_COLLECTION',
            'SELECT `appearance_id` FROM `account_appearance_collection` WHERE `account_id` = ?',
        ),
        (
            'CHAR_SEL_CHARACTER_APPEARANCE',
            'SELECT `category_id`, `appearance_id` FROM `character_appearance` WHERE `guid` = ?',
        ),
        (
            'CHAR_SEL_CHARACTER_APPEARANCE_OUTFIT',
            'SELECT `name`, `appearances` FROM `character_appearance_outfit` WHERE `guid` = ?',
        ),
        (
            'CHAR_SEL_CHARACTER_APPEARANCE_SETTINGS',
            'SELECT `can_see_item`, `can_see_spell` FROM `character_appearance_settings` WHERE `guid` = ?',
        ),
        (
            'CHAR_SEL_ACCOUNT_VANITY_COLLECTION',
            'SELECT `item_id` FROM `account_vanity_collection` WHERE `account_id` = ?',
        ),
    ):
        assert enum_name in chardb_h
        pattern = (
            r'PrepareStatement\(\s*' + enum_name + r'\s*,\s*"'
            + re.escape(expected_sql) + r'"\s*,\s*CONNECTION_ASYNC\s*\)'
        )
        assert re.search(pattern, chardb_cpp), enum_name


def build_cpp_harness(source):
    compat = source('src/server/coa/AscensionCompat.cpp')
    prefetch_h = source('src/server/game/Handlers/CoALoginPrefetch.h')
    datamap_h = source('src/common/Utilities/DataMap.h')

    opcodes = '\n'.join(
        re.search(r'^constexpr uint16 ' + name + r' = [^;]+;$', compat, re.M)[0]
        for name in (
            'SMSG_PATCH_SPELL_VISUAL',
            'SMSG_PATCH_SPELL_VISUAL_KIT',
            'SMSG_PATCH_SPELL_VISUAL_KIT_MODEL_ATTACH',
            'SMSG_PATCH_SPELL_VISUAL_EFFECT_NAME',
        )
    )
    append_sized = method(compat, 'static void AppendSizedString(')
    send_row = method(compat, 'static std::size_t SendRowPacket(')
    build_row = method(compat, 'static WorldPacket BuildSpellVisualRowPacket(')
    load_rows = method(compat, 'static void LoadSpellVisualPatchRows(')
    send_rows = method(compat, 'std::size_t SendSpellVisualRows(')

    return '\n'.join([
        '#include <algorithm>',
        '#include <array>',
        '#include <bit>',
        '#include <cassert>',
        '#include <cstddef>',
        '#include <cstdint>',
        '#include <cstring>',
        '#include <memory>',
        '#include <stdexcept>',
        '#include <string>',
        '#include <string_view>',
        '#include <type_traits>',
        '#include <unordered_map>',
        '#include <utility>',
        '#include <vector>',
        '',
        'using uint8 = std::uint8_t;',
        'using uint16 = std::uint16_t;',
        'using uint32 = std::uint32_t;',
        'using uint64 = std::uint64_t;',
        '',
        '#include "DatabaseEnvFwd.h"',
        '#include "DataMap.h"',
        '#include "CoALoginPrefetch.h"',
        '',
        opcodes,
        '',
        'struct WorldPacket',
        '{',
        '    uint16 opcode = 0;',
        '    std::vector<uint8> data;',
        '',
        '    WorldPacket() = default;',
        '    WorldPacket(uint16 op, std::size_t reserveBytes = 0) : opcode(op)',
        '    {',
        '        data.reserve(reserveBytes);',
        '    }',
        '',
        '    std::size_t size() const { return data.size(); }',
        '    uint16 GetOpcode() const { return opcode; }',
        '',
        '    void append(uint8 const* src, std::size_t count)',
        '    {',
        '        data.insert(data.end(), src, src + count);',
        '    }',
        '',
        '    WorldPacket& operator<<(uint32 value)',
        '    {',
        '        uint8 bytes[4];',
        '        std::memcpy(bytes, &value, sizeof(value));',
        '        append(bytes, sizeof(bytes));',
        '        return *this;',
        '    }',
        '',
        '    WorldPacket& operator<<(float value)',
        '    {',
        '        uint32 raw = std::bit_cast<uint32>(value);',
        '        return *this << raw;',
        '    }',
        '};',
        '',
        'struct Field',
        '{',
        '    uint32 u32 = 0;',
        '    float f32 = 0.0f;',
        '    std::string str;',
        '',
        '    template <typename T>',
        '    T Get() const;',
        '};',
        '',
        'template <> uint32 Field::Get<uint32>() const { return u32; }',
        'template <> float Field::Get<float>() const { return f32; }',
        'template <> std::string Field::Get<std::string>() const { return str; }',
        '',
        'class FakeResultSet',
        '{',
        'public:',
        '    explicit FakeResultSet(std::vector<std::vector<Field>> rows) : _rows(std::move(rows)) {}',
        '    uint64 GetRowCount() const { return _rows.size(); }',
        '    uint32 GetFieldCount() const { return _rows.empty() ? 0u : static_cast<uint32>(_rows[0].size()); }',
        '    Field* Fetch() { return _rows[_index].data(); }',
        '    bool NextRow() { return ++_index < _rows.size(); }',
        '',
        'private:',
        '    std::vector<std::vector<Field>> _rows;',
        '    std::size_t _index = 0;',
        '};',
        '',
        'using QueryResult = std::shared_ptr<FakeResultSet>;',
        '',
        'struct MockWorldDatabase',
        '{',
        '    std::size_t queryCount = 0;',
        '    std::vector<std::string> queries;',
        '    std::unordered_map<std::string, QueryResult> responses;',
        '',
        '    QueryResult Query(char const* sql)',
        '    {',
        '        ++queryCount;',
        '        queries.emplace_back(sql);',
        '        for (auto const& [needle, res] : responses)',
        '            if (queries.back().find(needle) != std::string::npos)',
        '                return res;',
        '        return nullptr;',
        '    }',
        '} WorldDatabase;',
        '',
        'struct LogEntry',
        '{',
        '    std::size_t visuals = 0;',
        '    std::size_t kits = 0;',
        '    std::size_t attaches = 0;',
        '    std::size_t effects = 0;',
        '    std::string playerName;',
        '};',
        '',
        'static std::vector<LogEntry> gLogs;',
        '',
        '#define LOG_INFO(cat, fmt, v, k, a, e, name) \\',
        '    gLogs.push_back(LogEntry{std::size_t(v), std::size_t(k), std::size_t(a), std::size_t(e), name})',
        '',
        'struct WorldSession',
        '{',
        '    std::vector<WorldPacket> sentPackets;',
        '    void SendPacket(WorldPacket const* packet) { sentPackets.push_back(*packet); }',
        '};',
        '',
        'struct Player',
        '{',
        '    std::string name;',
        '    WorldSession session;',
        '    DataMap CustomData;',
        '    WorldSession* GetSession() { return &session; }',
        '    std::string const& GetName() const { return name; }',
        '};',
        '',
        'struct ServiceHarness',
        '{',
        '    struct PreparedPatchRows',
        '    {',
        '        std::vector<WorldPacket> SpellVisualPackets;',
        '        std::vector<WorldPacket> SpellVisualKitPackets;',
        '        std::vector<WorldPacket> SpellVisualKitModelAttachPackets;',
        '        std::vector<WorldPacket> SpellVisualEffectNamePackets;',
        '    };',
        '',
        send_row,
        append_sized,
        build_row,
        load_rows,
        send_rows,
        '};',
        '',
        'static Field MakeU32(uint32 v) { Field f; f.u32 = v; return f; }',
        'static Field MakeF32(float v) { Field f; f.f32 = v; return f; }',
        'static Field MakeStr(std::string s) { Field f; f.str = std::move(s); return f; }',
        '',
        'static std::vector<uint8> ExpectedU32Packet(std::vector<uint32> const& vals)',
        '{',
        '    WorldPacket p(0, vals.size() * 4);',
        '    for (uint32 v : vals)',
        '        p << v;',
        '    return p.data;',
        '}',
        '',
        'static std::vector<uint8> ExpectedEffectPacket(',
        '    uint32 id, std::string const& name, std::string const& path,',
        '    float s1, float s2, float mn, float mx)',
        '{',
        '    WorldPacket p(SMSG_PATCH_SPELL_VISUAL_EFFECT_NAME, 128);',
        '    p << id;',
        '    p << uint32(name.size());',
        '    if (!name.empty()) p.append(reinterpret_cast<uint8 const*>(name.data()), name.size());',
        '    p << uint32(path.size());',
        '    if (!path.empty()) p.append(reinterpret_cast<uint8 const*>(path.data()), path.size());',
        '    p << s1 << s2 << mn << mx;',
        '    return p.data;',
        '}',
        '',
        'struct GuardTestScope',
        '{',
        '    static void Run(Player& player, bool throwAfterPopulate, bool earlyReturn)',
        '    {',
        '        struct CoALoginPrefetchGuard',
        '        {',
        '            Player* player;',
        '            ~CoALoginPrefetchGuard()',
        '            {',
        '                if (player)',
        '                    player->CustomData.Erase(CoALoginPrefetchKey);',
        '            }',
        '        } guard{ &player };',
        '',
        '        CoALoginPrefetchData* prefetch =',
        '            player.CustomData.GetDefault<CoALoginPrefetchData>(CoALoginPrefetchKey);',
        '        assert(prefetch != nullptr);',
        '        prefetch->accountReputations = std::make_shared<PreparedResultSet>(1);',
        '        prefetch->accountAppearances = std::make_shared<PreparedResultSet>(2);',
        '        prefetch->characterAppearances = std::make_shared<PreparedResultSet>(3);',
        '        prefetch->characterAppearanceOutfits = std::make_shared<PreparedResultSet>(4);',
        '        prefetch->characterAppearanceSettings = nullptr;',
        '        prefetch->accountVanityItems = std::make_shared<PreparedResultSet>(5);',
        '        prefetch->loaded = true;',
        '',
        '        if (earlyReturn)',
        '            return;',
        '        if (throwAfterPopulate)',
        '            throw std::runtime_error("abort");',
        '    }',
        '};',
        '',
        'static bool ConsumeAccountRep(Player& player, bool& usedSync)',
        '{',
        '    if (CoALoginPrefetchData* prefetch = player.CustomData.Get<CoALoginPrefetchData>(CoALoginPrefetchKey);',
        '        prefetch && prefetch->loaded && !prefetch->accountReputationsConsumed)',
        '    {',
        '        prefetch->accountReputationsConsumed = true;',
        '        usedSync = false;',
        '        return prefetch->accountReputations != nullptr;',
        '    }',
        '    usedSync = true;',
        '    return false;',
        '}',
        '',
        'static bool ConsumeCollections(Player& player, bool& usedSync)',
        '{',
        '    if (CoALoginPrefetchData* prefetch = player.CustomData.Get<CoALoginPrefetchData>(CoALoginPrefetchKey);',
        '        prefetch && prefetch->loaded && !prefetch->collectionConsumed)',
        '    {',
        '        prefetch->collectionConsumed = true;',
        '        usedSync = false;',
        '        return prefetch->accountAppearances != nullptr;',
        '    }',
        '    usedSync = true;',
        '    return false;',
        '}',
        '',
        'int main()',
        '{',
        '    assert(PreparedResultSet::liveCount == 0);',
        '    {',
        '        Player p;',
        '        p.name = "NormalLogin";',
        '        GuardTestScope::Run(p, false, false);',
        '        assert(p.CustomData.Get<CoALoginPrefetchData>(CoALoginPrefetchKey) == nullptr);',
        '        assert(PreparedResultSet::liveCount == 0);',
        '    }',
        '    {',
        '        Player p;',
        '        p.name = "EarlyReturn";',
        '        GuardTestScope::Run(p, false, true);',
        '        assert(p.CustomData.Get<CoALoginPrefetchData>(CoALoginPrefetchKey) == nullptr);',
        '        assert(PreparedResultSet::liveCount == 0);',
        '    }',
        '    {',
        '        Player p;',
        '        p.name = "Exception";',
        '        bool caught = false;',
        '        try { GuardTestScope::Run(p, true, false); } catch (std::runtime_error const&) { caught = true; }',
        '        assert(caught);',
        '        assert(p.CustomData.Get<CoALoginPrefetchData>(CoALoginPrefetchKey) == nullptr);',
        '        assert(PreparedResultSet::liveCount == 0);',
        '    }',
        '    {',
        '        Player p;',
        '        bool usedSync = true;',
        '        assert(!ConsumeAccountRep(p, usedSync) && usedSync);',
        '        assert(!ConsumeCollections(p, usedSync) && usedSync);',
        '',
        '        auto* prefetch = p.CustomData.GetDefault<CoALoginPrefetchData>(CoALoginPrefetchKey);',
        '        prefetch->accountReputations = nullptr;',
        '        prefetch->accountAppearances = std::make_shared<PreparedResultSet>(11);',
        '        prefetch->loaded = true;',
        '',
        '        assert(!ConsumeAccountRep(p, usedSync) && !usedSync);',
        '        assert(!ConsumeAccountRep(p, usedSync) && usedSync);',
        '        assert(ConsumeCollections(p, usedSync) && !usedSync);',
        '        assert(!ConsumeCollections(p, usedSync) && usedSync);',
        '        p.CustomData.Erase(CoALoginPrefetchKey);',
        '        assert(PreparedResultSet::liveCount == 0);',
        '    }',
        '',
        '    std::vector<Field> vis1, vis2;',
        '    for (uint32 i = 0; i < 26; ++i) { vis1.push_back(MakeU32(100 + i)); vis2.push_back(MakeU32(200 + i)); }',
        '    float vis1F[6] = { 1.5f, -2.25f, 3.0f, 0.0f, -0.5f, 4.75f };',
        '    float vis2F[6] = { -1.0f, 2.0f, -3.5f, 4.25f, 5.5f, -6.75f };',
        '    for (int i = 0; i < 6; ++i) { vis1.push_back(MakeF32(vis1F[i])); vis2.push_back(MakeF32(vis2F[i])); }',
        '    WorldDatabase.responses["`spellvisual_dbc`"] = std::make_shared<FakeResultSet>(',
        '        std::vector<std::vector<Field>>{vis1, vis2});',
        '',
        '    std::vector<Field> kit1, kit2;',
        '    for (uint32 i = 0; i < 38; ++i) { kit1.push_back(MakeU32(1000 + i)); kit2.push_back(MakeU32(2000 + i)); }',
        '    WorldDatabase.responses["`spellvisualkit_dbc`"] = std::make_shared<FakeResultSet>(',
        '        std::vector<std::vector<Field>>{kit1, kit2});',
        '',
        '    std::vector<Field> att1, att2;',
        '    for (uint32 i = 0; i < 4; ++i) { att1.push_back(MakeU32(300 + i)); att2.push_back(MakeU32(400 + i)); }',
        '    float att1F[6] = { 0.1f, -0.2f, 0.3f, 1.1f, -1.2f, 1.3f };',
        '    float att2F[6] = { -2.1f, 2.2f, -2.3f, 3.1f, 3.2f, -3.3f };',
        '    for (int i = 0; i < 6; ++i) { att1.push_back(MakeF32(att1F[i])); att2.push_back(MakeF32(att2F[i])); }',
        '    WorldDatabase.responses["`spellvisualkitmodelattach_dbc`"] = std::make_shared<FakeResultSet>(',
        '        std::vector<std::vector<Field>>{att1, att2});',
        '',
        '    std::vector<Field> eff1 = { MakeU32(501), MakeStr("Flame"), MakeStr("Spells\\\\Flame.m2"),',
        '        MakeF32(1.0f), MakeF32(1.25f), MakeF32(0.5f), MakeF32(2.5f) };',
        '    std::vector<Field> eff2 = { MakeU32(502), MakeStr(""), MakeStr("Spells\\\\Frost.m2"),',
        '        MakeF32(2.0f), MakeF32(0.75f), MakeF32(0.25f), MakeF32(3.0f) };',
        '    WorldDatabase.responses["`spellvisualeffectname_dbc`"] = std::make_shared<FakeResultSet>(',
        '        std::vector<std::vector<Field>>{eff1, eff2});',
        '',
        '    ServiceHarness::PreparedPatchRows cached;',
        '    ServiceHarness::LoadSpellVisualPatchRows(cached);',
        '    assert(WorldDatabase.queryCount == 4);',
        '    assert(cached.SpellVisualPackets.size() == 2);',
        '    assert(cached.SpellVisualKitPackets.size() == 2);',
        '    assert(cached.SpellVisualKitModelAttachPackets.size() == 2);',
        '    assert(cached.SpellVisualEffectNamePackets.size() == 2);',
        '',
        '    ServiceHarness svc;',
        '    Player p1;',
        '    p1.name = "Alice";',
        '    Player p2;',
        '    p2.name = "Bob";',
        '    std::size_t bytes1 = svc.SendSpellVisualRows(&p1, cached);',
        '    std::size_t bytes2 = svc.SendSpellVisualRows(&p2, cached);',
        '    assert(WorldDatabase.queryCount == 4);',
        '    assert(bytes1 == bytes2);',
        '    assert(p1.session.sentPackets.size() == 8);',
        '    assert(p2.session.sentPackets.size() == 8);',
        '',
        '    std::size_t expectedTotal = 0;',
        '    for (std::size_t i = 0; i < 8; ++i)',
        '    {',
        '        assert(p1.session.sentPackets[i].GetOpcode() == p2.session.sentPackets[i].GetOpcode());',
        '        assert(p1.session.sentPackets[i].data == p2.session.sentPackets[i].data);',
        '        expectedTotal += p1.session.sentPackets[i].size();',
        '    }',
        '    assert(bytes1 == expectedTotal);',
        '',
        '    std::vector<uint32> ev1, ev2, ek1, ek2, ea1, ea2;',
        '    for (uint32 i = 0; i < 26; ++i) { ev1.push_back(100 + i); ev2.push_back(200 + i); }',
        '    for (int i = 0; i < 6; ++i) { ev1.push_back(std::bit_cast<uint32>(vis1F[i]));',
        '        ev2.push_back(std::bit_cast<uint32>(vis2F[i])); }',
        '    for (uint32 i = 0; i < 38; ++i) { ek1.push_back(1000 + i); ek2.push_back(2000 + i); }',
        '    for (uint32 i = 0; i < 4; ++i) { ea1.push_back(300 + i); ea2.push_back(400 + i); }',
        '    for (int i = 0; i < 6; ++i) { ea1.push_back(std::bit_cast<uint32>(att1F[i]));',
        '        ea2.push_back(std::bit_cast<uint32>(att2F[i])); }',
        '',
        '    assert(p1.session.sentPackets[0].GetOpcode() == SMSG_PATCH_SPELL_VISUAL);',
        '    assert(p1.session.sentPackets[0].data == ExpectedU32Packet(ev1));',
        '    assert(p1.session.sentPackets[1].GetOpcode() == SMSG_PATCH_SPELL_VISUAL);',
        '    assert(p1.session.sentPackets[1].data == ExpectedU32Packet(ev2));',
        '    assert(p1.session.sentPackets[2].GetOpcode() == SMSG_PATCH_SPELL_VISUAL_KIT);',
        '    assert(p1.session.sentPackets[2].data == ExpectedU32Packet(ek1));',
        '    assert(p1.session.sentPackets[3].GetOpcode() == SMSG_PATCH_SPELL_VISUAL_KIT);',
        '    assert(p1.session.sentPackets[3].data == ExpectedU32Packet(ek2));',
        '    assert(p1.session.sentPackets[4].GetOpcode() == SMSG_PATCH_SPELL_VISUAL_KIT_MODEL_ATTACH);',
        '    assert(p1.session.sentPackets[4].data == ExpectedU32Packet(ea1));',
        '    assert(p1.session.sentPackets[5].GetOpcode() == SMSG_PATCH_SPELL_VISUAL_KIT_MODEL_ATTACH);',
        '    assert(p1.session.sentPackets[5].data == ExpectedU32Packet(ea2));',
        '    assert(p1.session.sentPackets[6].GetOpcode() == SMSG_PATCH_SPELL_VISUAL_EFFECT_NAME);',
        '    assert(p1.session.sentPackets[6].data == ExpectedEffectPacket(501, "Flame", "Spells\\\\Flame.m2",',
        '        1.0f, 1.25f, 0.5f, 2.5f));',
        '    assert(p1.session.sentPackets[7].GetOpcode() == SMSG_PATCH_SPELL_VISUAL_EFFECT_NAME);',
        '    assert(p1.session.sentPackets[7].data == ExpectedEffectPacket(502, "", "Spells\\\\Frost.m2",',
        '        2.0f, 0.75f, 0.25f, 3.0f));',
        '',
        '    assert(gLogs.size() == 2);',
        '    assert(gLogs[0].visuals == 2 && gLogs[0].kits == 2 && gLogs[0].attaches == 2 && gLogs[0].effects == 2);',
        '    assert(gLogs[0].playerName == "Alice");',
        '    assert(gLogs[1].visuals == 2 && gLogs[1].kits == 2 && gLogs[1].attaches == 2 && gLogs[1].effects == 2);',
        '    assert(gLogs[1].playerName == "Bob");',
        '',
        '    WorldDatabase.responses.clear();',
        '    ServiceHarness::PreparedPatchRows emptyRows;',
        '    ServiceHarness::LoadSpellVisualPatchRows(emptyRows);',
        '    assert(emptyRows.SpellVisualPackets.empty());',
        '    assert(emptyRows.SpellVisualKitPackets.empty());',
        '    assert(emptyRows.SpellVisualKitModelAttachPackets.empty());',
        '    assert(emptyRows.SpellVisualEffectNamePackets.empty());',
        '',
        '    WorldDatabase.responses["spellvisualkit_dbc"] =',
        '        std::make_shared<FakeResultSet>(std::vector<std::vector<Field>>{ std::vector<Field>(37) });',
        '    ServiceHarness::PreparedPatchRows shortRows;',
        '    ServiceHarness::LoadSpellVisualPatchRows(shortRows);',
        '    assert(shortRows.SpellVisualKitPackets.empty());',
        '    return 0;',
        '}',
        '',
    ]), prefetch_h, datamap_h


def run_cpp_harness(source):
    cpp_src, prefetch_h, datamap_h = build_cpp_harness(source)
    compiler = shutil.which(os.environ.get('CXX', 'cl.exe' if os.name == 'nt' else 'c++'))
    assert compiler, 'Enable a C++20 compiler.'
    with tempfile.TemporaryDirectory(prefix='coa-login-hot-path-') as directory:
        out = Path(directory)
        (out / 'DatabaseEnvFwd.h').write_text('\n'.join([
            '#ifndef DATABASE_ENV_FWD_H',
            '#define DATABASE_ENV_FWD_H',
            '#include <cstddef>',
            '#include <memory>',
            'struct PreparedResultSet',
            '{',
            '    inline static std::size_t liveCount = 0;',
            '    int id = 0;',
            '    explicit PreparedResultSet(int i = 0) : id(i) { ++liveCount; }',
            '    ~PreparedResultSet() { --liveCount; }',
            '};',
            'using PreparedQueryResult = std::shared_ptr<PreparedResultSet>;',
            '#endif',
            '',
        ]), encoding='utf-8')
        (out / 'DataMap.h').write_text(datamap_h, encoding='utf-8')
        (out / 'CoALoginPrefetch.h').write_text(prefetch_h, encoding='utf-8')
        cpp = out / 'harness.cpp'
        cpp.write_text(cpp_src, encoding='utf-8')
        executable = out / ('regressions.exe' if os.name == 'nt' else 'regressions')
        if Path(compiler).stem.lower() == 'cl':
            flags = ['/nologo', '/std:c++20', '/EHsc', '/utf-8', '/I' + str(out), str(cpp), '/Fe' + str(executable)]
        else:
            flags = ['-std=c++20', '-Wall', '-Wextra', '-Werror', '-I' + str(out), str(cpp), '-o', str(executable)]
        subprocess.run([compiler, *flags], cwd=out, check=True, timeout=60)
        subprocess.run([str(executable)], cwd=out, check=True, timeout=15)


def main():
    parser = argparse.ArgumentParser(description='Verify login hot-path cache invariants and C++ behavior.')
    parser.add_argument('--source-ref')
    args = parser.parse_args()

    def source(name):
        if args.source_ref:
            return git_source(['git', 'show', f'{args.source_ref}:{name}'], cwd=ROOT).decode('utf-8')
        return (ROOT / name).read_text(encoding='utf-8')

    check_invariants(source)
    run_cpp_harness(source)
    print('login_hot_path_cache: PASSED')


if __name__ == '__main__':
    main()
