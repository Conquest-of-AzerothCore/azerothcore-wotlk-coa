import os
from pathlib import Path
import re
import runpy
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SERVER_GAME = ROOT / 'src/server/game'
SERVER_SCRIPTS = ROOT / 'src/server/scripts'

method = runpy.run_path(str(HERE.parent / 'client_compat/run.py'))['method']

HAS_HOOKS_RE = re.compile(
    r'\bbool\s+HasGameEventHooks\s*\(\s*\)\s*const\s+(?:noexcept\s+)?'
    r'(?:override(?:\s+final)?|final(?:\s+override)?)\s*\{'
    r'\s*return\s+(?:true|mScript\s*\.\s*HasGameEventHooks\s*\(\s*\))\s*;\s*\}'
)

CLASS_DEF_RE = re.compile(
    r'\b(enum\s+)?(?:class|struct)\s+'
    r'(?:[A-Za-z_][A-Za-z0-9_]*_API\s+)?'
    r'([A-Za-z_][A-Za-z0-9_]*)'
    r'(?:\s+final)?'
    r'(?:\s*:\s*[^{;()=]*)?'
    r'\s*\{'
)

HOOK_DECL_RE = re.compile(
    r'(?:virtual\s+)?\bvoid\s+(?:sOnGameEvent|OnGameEvent)\s*\([^)]*\)\s*'
    r'(?:noexcept\s+)?(?:(?:override|final)\s*)*(?:;|\{)'
)


def normalize(text):
    return re.sub(r'\s+', ' ', text).strip()


def strip_cpp_comments_and_strings(text):
    out = []
    i = 0
    n = len(text)
    while i < n:
        ch = text[i]
        nxt = text[i + 1] if i + 1 < n else ''
        if ch == '/' and nxt == '/':
            out.append('  ')
            i += 2
            while i < n and text[i] != '\n':
                out.append(' ')
                i += 1
            continue
        if ch == '/' and nxt == '*':
            out.append('  ')
            i += 2
            while i < n:
                if text[i] == '*' and i + 1 < n and text[i + 1] == '/':
                    out.append('  ')
                    i += 2
                    break
                out.append('\n' if text[i] == '\n' else ' ')
                i += 1
            continue
        if ch == 'R' and nxt == '"':
            p = i
            while p > 0 and (text[p - 1].isalnum() or text[p - 1] == '_'):
                p -= 1
            if text[p:i] in ('', 'L', 'u', 'U', 'u8'):
                lparen = text.find('(', i + 2, min(n, i + 19))
                if lparen != -1:
                    delim = text[i + 2:lparen]
                    if not any(c in delim for c in '()\\\t\v\f\r\n '):
                        terminator = ')' + delim + '"'
                        term_idx = text.find(terminator, lparen + 1)
                        end = term_idx + len(terminator) if term_idx != -1 else n
                        for k in range(i, end):
                            out.append('\n' if text[k] == '\n' else ' ')
                        i = end
                        continue
        if (ch.isdigit() or (ch == '.' and nxt.isdigit())) and (
            i == 0 or not (text[i - 1].isalnum() or text[i - 1] == '_')
        ):
            while i < n and (
                text[i].isalnum()
                or text[i] in "_'"
                or (text[i] == '.' and i + 1 < n and text[i + 1].isdigit())
            ):
                out.append(text[i])
                i += 1
            continue
        if ch == '"' or ch == "'":
            quote = ch
            out.append(' ')
            i += 1
            while i < n:
                c = text[i]
                if quote == "'" and c == '\n':
                    out.append('\n')
                    i += 1
                    break
                if c == '\\' and i + 1 < n:
                    out.append('\n' if text[i + 1] == '\n' else ' ')
                    out.append(' ')
                    i += 2
                    continue
                if c == quote:
                    out.append(' ')
                    i += 1
                    break
                out.append('\n' if c == '\n' else ' ')
                i += 1
            continue
        out.append(ch)
        i += 1
    return ''.join(out)


def find_matching_brace(stripped, open_idx):
    depth = 1
    idx = open_idx + 1
    n = len(stripped)
    while idx < n and depth > 0:
        c = stripped[idx]
        if c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                return idx
        idx += 1
    return -1


def find_class_spans(stripped):
    spans = []
    for m in CLASS_DEF_RE.finditer(stripped):
        if m.group(1):
            continue
        prefix_line = stripped[max(0, stripped.rfind('\n', 0, m.start()) + 1):m.start()]
        if 'typedef' in prefix_line or 'using' in prefix_line:
            continue
        open_idx = stripped.find('{', m.start(), m.end())
        if open_idx == -1:
            continue
        close_idx = find_matching_brace(stripped, open_idx)
        if close_idx != -1:
            spans.append((m.group(2), open_idx, close_idx))
    return spans


def mask_nested_classes(class_open, class_close, body, all_spans):
    chars = list(body)
    for _, nested_open, nested_close in all_spans:
        if class_open < nested_open and nested_close < class_close:
            rel_start = nested_open - class_open
            rel_end = nested_close - class_open + 1
            for k in range(rel_start, rel_end):
                if chars[k] != '\n':
                    chars[k] = ' '
    return ''.join(chars)


def find_game_event_override_classes_in_text(rel_path, text):
    stripped = strip_cpp_comments_and_strings(text)
    spans = find_class_spans(stripped)
    results = []
    seen = set()
    for match in HOOK_DECL_RE.finditer(stripped):
        enclosing = [s for s in spans if s[1] < match.start() < s[2]]
        assert enclosing, f'Missing enclosing class for game event hook in {rel_path}'
        class_name, class_open, class_close = min(enclosing, key=lambda s: s[2] - s[1])
        if rel_path == 'src/server/game/AI/CoreAI/UnitAI.h' and class_name == 'UnitAI':
            continue
        if rel_path == 'src/server/game/AI/CoreAI/GameObjectAI.h' and class_name == 'GameObjectAI':
            continue
        key = (rel_path, class_name, class_open)
        if key in seen:
            continue
        seen.add(key)
        raw_body = stripped[class_open:class_close + 1]
        own_body = mask_nested_classes(class_open, class_close, raw_body, spans)
        results.append((rel_path, class_name, own_body))
    return results


def find_game_event_override_classes():
    overrides = []
    for root_dir in (ROOT / 'src', ROOT / 'modules'):
        if not root_dir.exists():
            continue
        for path in sorted(root_dir.rglob('*')):
            if path.suffix not in ('.h', '.hpp', '.cpp'):
                continue
            rel_path = path.relative_to(ROOT).as_posix()
            text = path.read_text(encoding='utf-8', errors='replace')
            overrides.extend(find_game_event_override_classes_in_text(rel_path, text))
    return overrides


def test_override_scanner():
    missing_const = (
        'class BadAI : public UnitAI {\n'
        'public:\n'
        '    void sOnGameEvent(bool start, uint16 eventId) override {}\n'
        '    bool HasGameEventHooks() { return true; }\n'
        '};\n'
    )
    found = find_game_event_override_classes_in_text('test/Bad.h', missing_const)
    assert len(found) == 1 and found[0][1] == 'BadAI'
    assert HAS_HOOKS_RE.search(found[0][2]) is None

    opted_out = (
        'class OptedOutAI : public UnitAI {\n'
        'public:\n'
        '    void sOnGameEvent(bool, uint16) override {}\n'
        '    bool HasGameEventHooks() const override { return false; }\n'
        '};\n'
    )
    found = find_game_event_override_classes_in_text('test/OptedOut.h', opted_out)
    assert len(found) == 1 and found[0][1] == 'OptedOutAI'
    assert HAS_HOOKS_RE.search(found[0][2]) is None

    no_override_kw = (
        'class AC_GAME_API TrickyAI : public UnitAI {\n'
        '    class Player;\n'
        '    enum class Mode { A, B };\n'
        '    struct Helper { bool HasGameEventHooks() const override { return true; } };\n'
        'public:\n'
        '    void sOnGameEvent(bool, uint16) {}\n'
        '};\n'
    )
    found = find_game_event_override_classes_in_text('test/Tricky.h', no_override_kw)
    assert len(found) == 1 and found[0][1] == 'TrickyAI'
    assert HAS_HOOKS_RE.search(found[0][2]) is None

    commented_hook = (
        'class CommentedAI : public UnitAI {\n'
        'public:\n'
        '    // void sOnGameEvent(bool start, uint16 eventId) override {}\n'
        '    /* void OnGameEvent(bool, uint16) override; */\n'
        '    char const* msg = "void sOnGameEvent(bool, uint16) override {}";\n'
        '};\n'
    )
    assert find_game_event_override_classes_in_text('test/Comment.h', commented_hook) == []

    valid_final = (
        'struct Helper { int x; };\n'
        'class FinalGoAI final : public GameObjectAI {\n'
        'public:\n'
        '    void OnGameEvent(bool /*start*/, uint16 /*eventId*/) final;\n'
        '    bool HasGameEventHooks() const final { return true; }\n'
        '};\n'
    )
    found = find_game_event_override_classes_in_text('test/Final.h', valid_final)
    assert len(found) == 1 and found[0][1] == 'FinalGoAI'
    assert HAS_HOOKS_RE.search(found[0][2]) is not None

    digits_and_raw = (
        'int a = 15\'000;\n'
        'int b = 3\'600\'000;\n'
        'float f = 1.25\'5f;\n'
        'char const* r1 = R"lua("x")lua";\n'
        'char const* r2 = u8R"({"k": 1})";\n'
        'class HiddenAI : public UnitAI {\n'
        'public:\n'
        '    void sOnGameEvent(bool, uint16) override {}\n'
        '};\n'
    )
    found = find_game_event_override_classes_in_text('test/DigitsRaw.h', digits_and_raw)
    assert len(found) == 1 and found[0][1] == 'HiddenAI'
    assert HAS_HOOKS_RE.search(found[0][2]) is None

    noexcept_ai = (
        'class NoexceptAI : public GameObjectAI {\n'
        'public:\n'
        '    void OnGameEvent(bool, uint16) noexcept override;\n'
        '    bool HasGameEventHooks() const noexcept override { return true; }\n'
        '};\n'
    )
    found = find_game_event_override_classes_in_text('test/Noexcept.h', noexcept_ai)
    assert len(found) == 1 and found[0][1] == 'NoexceptAI'
    assert HAS_HOOKS_RE.search(found[0][2]) is not None

    zuldrak_s = strip_cpp_comments_and_strings(
        (SERVER_SCRIPTS / 'Northrend/zone_zuldrak.cpp').read_text(encoding='utf-8')
    )
    assert zuldrak_s.count('UpdateAI(') >= 2
    void_cycle_s = strip_cpp_comments_and_strings(
        (ROOT / 'src/server/coa/AscensionVoidPortalCycle.h').read_text(encoding='utf-8')
    )
    assert 'struct Point' in void_cycle_s
    client_lua_s = strip_cpp_comments_and_strings(
        (ROOT / 'src/server/coa/AscensionClientLua.cpp').read_text(encoding='utf-8')
    )
    assert 'struct Capability' in client_lua_s
    baseline_s = strip_cpp_comments_and_strings(
        (ROOT / 'src/test/server/database/WorldBaselineTest.cpp').read_text(encoding='utf-8')
    )
    assert any(name == 'WorldBaselineTest' for name, _, _ in find_class_spans(baseline_s))


def check_sources():
    unit_ai_h = (SERVER_GAME / 'AI/CoreAI/UnitAI.h').read_text(encoding='utf-8')
    assert 'virtual bool HasGameEventHooks() const { return false; }' in normalize(unit_ai_h)

    go_ai_h = (SERVER_GAME / 'AI/CoreAI/GameObjectAI.h').read_text(encoding='utf-8')
    assert 'virtual bool HasGameEventHooks() const { return false; }' in normalize(go_ai_h)

    overrides = find_game_event_override_classes()
    override_names = {name for _, name, _ in overrides}
    assert {'SmartAI', 'SmartGameObjectAI', 'npc_cameron'}.issubset(override_names)
    for rel_path, class_name, class_body in overrides:
        assert HAS_HOOKS_RE.search(class_body) is not None, (
            f'{class_name} in {rel_path} overrides game event hook without opting in through HasGameEventHooks()'
        )

    smart_ai_h = (SERVER_GAME / 'AI/SmartScripts/SmartAI.h').read_text(encoding='utf-8')
    smart_ai_body = method(smart_ai_h, 'class SmartAI')
    assert re.search(
        r'\bbool\s+HasGameEventHooks\s*\(\s*\)\s*const\s+override\s*\{\s*return\s+mScript\.HasGameEventHooks\(\)\s*;',
        smart_ai_body,
    )
    smart_go_body = method(smart_ai_h, 'class SmartGameObjectAI')
    assert re.search(
        r'\bbool\s+HasGameEventHooks\s*\(\s*\)\s*const\s+override\s*\{\s*return\s+mScript\.HasGameEventHooks\(\)\s*;',
        smart_go_body,
    )

    elwynn_cpp = (SERVER_SCRIPTS / 'EasternKingdoms/zone_elwynn_forest.cpp').read_text(encoding='utf-8')
    cameron_body = method(elwynn_cpp, 'struct npc_cameron')
    assert re.search(
        r'\bbool\s+HasGameEventHooks\s*\(\s*\)\s*const\s+override\s*\{\s*return\s+true\s*;',
        cameron_body,
    )

    smart_script_h = (SERVER_GAME / 'AI/SmartScripts/SmartScript.h').read_text(encoding='utf-8')
    assert 'bool HasGameEventHooks() const { return _hasGameEventHooks; }' in normalize(smart_script_h)
    assert 'bool _hasGameEventHooks;' in smart_script_h

    smart_script_cpp = (SERVER_GAME / 'AI/SmartScripts/SmartScript.cpp').read_text(encoding='utf-8')
    ctor = normalize(method(smart_script_cpp, 'SmartScript::SmartScript()'))
    assert '_hasGameEventHooks = false;' in ctor
    install_events = normalize(method(smart_script_cpp, 'void SmartScript::InstallEvents()'))
    assert 'IsGameEventHook(*i)' in install_events
    assert '_hasGameEventHooks = true;' in install_events
    assert 'me->UpdateGameEventHookRegistration();' in install_events
    assert 'go->UpdateGameEventHookRegistration();' in install_events
    fill_script = normalize(method(
        smart_script_cpp,
        'void SmartScript::FillScript(SmartAIEventList e, WorldObject* obj, AreaTrigger const* at)',
    ))
    assert fill_script.count('IsGameEventHook(*i)') == 2
    on_init = normalize(method(
        smart_script_cpp,
        'void SmartScript::OnInitialize(WorldObject* obj, AreaTrigger const* at)',
    ))
    assert on_init.index('GetScript();') < on_init.index('me->UpdateGameEventHookRegistration();')
    assert on_init.index('me->UpdateGameEventHookRegistration();') < on_init.index('ProcessEventsFor(')
    assert on_init.index('go->UpdateGameEventHookRegistration();') < on_init.index('ProcessEventsFor(')

    map_h = (SERVER_GAME / 'Maps/Map.h').read_text(encoding='utf-8')
    for token in (
        'RegisterGameEventCreature(',
        'UnregisterGameEventCreature(',
        'RegisterGameEventGameObject(',
        'UnregisterGameEventGameObject(',
        'SnapshotGameEventSubscribers(',
        '_gameEventSubscribersMutex',
        '_gameEventCreatures',
        '_gameEventGameObjects',
    ):
        assert token in map_h

    map_cpp = (SERVER_GAME / 'Maps/Map.cpp').read_text(encoding='utf-8')
    snapshot_fn = normalize(method(map_cpp, 'void Map::SnapshotGameEventSubscribers('))
    assert '_gameEventSubscribersMutex' in snapshot_fn
    assert '_gameEventCreatures' in snapshot_fn
    assert '_gameEventGameObjects' in snapshot_fn

    creature_h = (SERVER_GAME / 'Entities/Creature/Creature.h').read_text(encoding='utf-8')
    creature_cpp = (SERVER_GAME / 'Entities/Creature/Creature.cpp').read_text(encoding='utf-8')
    assert re.search(
        r'\bm_registeredGameEventHook\s*(?:\(\s*false\s*\)|=\s*false|\{\s*false\s*\})',
        creature_h + '\n' + creature_cpp,
    )
    creature_add = normalize(method(creature_cpp, 'void Creature::AddToWorld()'))
    assert creature_add.index('Unit::AddToWorld();') < creature_add.index('AIM_Initialize();')
    creature_remove = normalize(method(creature_cpp, 'void Creature::RemoveFromWorld()'))
    assert creature_remove.index('UnregisterGameEventHook();') < creature_remove.index('Unit::RemoveFromWorld();')
    creature_aim = normalize(method(creature_cpp, 'bool Creature::AIM_Initialize(CreatureAI* ai)'))
    assert 'UnregisterGameEventHook();' in creature_aim
    assert creature_aim.index('i_AI->InitializeAI();') < creature_aim.index('UpdateGameEventHookRegistration();')
    creature_reg = normalize(method(creature_cpp, 'void Creature::UpdateGameEventHookRegistration()'))
    assert 'IsAIEnabled' not in creature_reg
    assert 'IsInWorld() && !IsDuringRemoveFromWorld() && AI() && AI()->HasGameEventHooks()' in creature_reg

    pet_cpp = (SERVER_GAME / 'Entities/Pet/Pet.cpp').read_text(encoding='utf-8')
    pet_add = normalize(method(pet_cpp, 'void Pet::AddToWorld()'))
    assert pet_add.index('Unit::AddToWorld();') < pet_add.index('AIM_Initialize();')
    pet_remove = normalize(method(pet_cpp, 'void Pet::RemoveFromWorld()'))
    assert pet_remove.index('UnregisterGameEventHook();') < pet_remove.index('Unit::RemoveFromWorld();')

    go_h = (SERVER_GAME / 'Entities/GameObject/GameObject.h').read_text(encoding='utf-8')
    go_cpp = (SERVER_GAME / 'Entities/GameObject/GameObject.cpp').read_text(encoding='utf-8')
    assert re.search(
        r'\bm_registeredGameEventHook\s*(?:\(\s*false\s*\)|=\s*false|\{\s*false\s*\})',
        go_h + '\n' + go_cpp,
    )
    go_aim = normalize(method(go_cpp, 'bool GameObject::AIM_Initialize()'))
    assert 'UnregisterGameEventHook();' in go_aim
    assert go_aim.index('m_AI->InitializeAI();') < go_aim.index('UpdateGameEventHookRegistration();')
    go_reg = normalize(method(go_cpp, 'void GameObject::UpdateGameEventHookRegistration()'))
    assert 'IsDuringRemoveFromWorld' not in go_reg
    assert 'IsInWorld() && AI() && AI()->HasGameEventHooks()' in go_reg
    go_add = normalize(method(go_cpp, 'void GameObject::AddToWorld()'))
    assert go_add.index('WorldObject::AddToWorld();') < go_add.index('UpdateGameEventHookRegistration();')
    go_remove = normalize(method(go_cpp, 'void GameObject::RemoveFromWorld()'))
    assert go_remove.index('UnregisterGameEventHook();') < go_remove.index('WorldObject::RemoveFromWorld();')

    ge_cpp = (SERVER_GAME / 'Events/GameEventMgr.cpp').read_text(encoding='utf-8')
    assert 'GameEventAIHookWorker' not in ge_cpp
    run_sai = normalize(method(ge_cpp, 'void GameEventMgr::RunSmartAIScripts(uint16 eventId, bool activate)'))
    assert 'SnapshotGameEventSubscribers(' in run_sai
    assert 'GetObjectsStore' not in run_sai
    ge_update = normalize(method(ge_cpp, 'uint32 GameEventMgr::Update()'))
    assert 'sWorldState->clearWorldStateIfPresent(itr);' in ge_update
    assert 'sWorldState->getWorldState(itr)' not in ge_update
    ge_stop = normalize(method(ge_cpp, 'void GameEventMgr::StopEvent(uint16 eventId, bool overwrite)'))
    assert 'sWorldState->setWorldState(eventId, 0);' in ge_stop

    ws_h = (SERVER_GAME / 'World/WorldState.h').read_text(encoding='utf-8')
    assert 'mutable std::mutex _worldStatesMutex;' in ws_h
    ws_cpp = (SERVER_GAME / 'World/WorldState.cpp').read_text(encoding='utf-8')
    for sig in (
        'void WorldState::LoadWorldStates()',
        'void WorldState::setWorldState(uint32 index, uint64 timeValue)',
        'void WorldState::clearWorldStateIfPresent(uint32 index)',
        'uint64 WorldState::getWorldState(uint32 index) const',
    ):
        assert 'std::lock_guard<std::mutex> lock(_worldStatesMutex);' in method(ws_cpp, sig)


def build_cpp_fixture():
    map_cpp = (SERVER_GAME / 'Maps/Map.cpp').read_text(encoding='utf-8')
    creature_cpp = (SERVER_GAME / 'Entities/Creature/Creature.cpp').read_text(encoding='utf-8')
    go_cpp = (SERVER_GAME / 'Entities/GameObject/GameObject.cpp').read_text(encoding='utf-8')
    smart_script_cpp = (SERVER_GAME / 'AI/SmartScripts/SmartScript.cpp').read_text(encoding='utf-8')
    ge_cpp = (SERVER_GAME / 'Events/GameEventMgr.cpp').read_text(encoding='utf-8')
    ws_cpp = (SERVER_GAME / 'World/WorldState.cpp').read_text(encoding='utf-8')

    spliced_methods = '\n\n'.join([
        method(map_cpp, 'void Map::RegisterGameEventCreature(ObjectGuid const& guid)'),
        method(map_cpp, 'void Map::UnregisterGameEventCreature(ObjectGuid const& guid)'),
        method(map_cpp, 'void Map::RegisterGameEventGameObject(ObjectGuid const& guid)'),
        method(map_cpp, 'void Map::UnregisterGameEventGameObject(ObjectGuid const& guid)'),
        method(map_cpp, 'void Map::SnapshotGameEventSubscribers('),
        method(creature_cpp, 'void Creature::UpdateGameEventHookRegistration()'),
        method(creature_cpp, 'void Creature::UnregisterGameEventHook()'),
        method(go_cpp, 'void GameObject::UpdateGameEventHookRegistration()'),
        method(go_cpp, 'void GameObject::UnregisterGameEventHook()'),
        method(smart_script_cpp, 'bool IsGameEventHook(SmartScriptHolder const& holder)'),
        method(smart_script_cpp, 'void SmartScript::InstallEvents()'),
        method(ge_cpp, 'void GameEventMgr::RunSmartAIScripts(uint16 eventId, bool activate)'),
        method(ws_cpp, 'void WorldState::setWorldState(uint32 index, uint64 timeValue)'),
        method(ws_cpp, 'void WorldState::setWorldStateUnlocked(uint32 index, uint64 timeValue)'),
        method(ws_cpp, 'void WorldState::clearWorldStateIfPresent(uint32 index)'),
        method(ws_cpp, 'uint64 WorldState::getWorldState(uint32 index) const'),
    ])

    parts = [
        '#include <cassert>',
        '#include <chrono>',
        '#include <cstdint>',
        '#include <deque>',
        '#include <functional>',
        '#include <future>',
        '#include <limits>',
        '#include <map>',
        '#include <memory>',
        '#include <mutex>',
        '#include <thread>',
        '#include <unordered_map>',
        '#include <unordered_set>',
        '#include <utility>',
        '#include <vector>',
        '',
        'using uint16 = uint16_t;',
        'using uint32 = uint32_t;',
        'using uint64 = uint64_t;',
        'using uint8 = uint8_t;',
        'using ObjectGuid = uint64;',
        '',
        'constexpr uint32 SMART_EVENT_UPDATE = 1;',
        'constexpr uint32 SMART_EVENT_GAME_EVENT_START = 68;',
        'constexpr uint32 SMART_EVENT_GAME_EVENT_END = 69;',
        '',
        'struct SmartScriptHolder',
        '{',
        '    struct EventData { uint32 type = 0; } event;',
        '    uint32 GetEventType() const { return event.type; }',
        '};',
        '',
        'using SmartAIEventList = std::vector<SmartScriptHolder>;',
        '',
        'struct UnitAI',
        '{',
        '    virtual ~UnitAI() = default;',
        '    virtual void InitializeAI() {}',
        '    virtual void sOnGameEvent(bool, uint16) {}',
        '    virtual bool HasGameEventHooks() const { return false; }',
        '};',
        '',
        'struct GameObjectAI',
        '{',
        '    virtual ~GameObjectAI() = default;',
        '    virtual void InitializeAI() {}',
        '    virtual void OnGameEvent(bool, uint16) {}',
        '    virtual bool HasGameEventHooks() const { return false; }',
        '};',
        '',
        'struct Creature;',
        'struct GameObject;',
        '',
        'struct Map',
        '{',
        '    std::unordered_map<ObjectGuid, Creature*> _creatures;',
        '    std::unordered_map<ObjectGuid, GameObject*> _gameObjects;',
        '    mutable std::mutex _gameEventSubscribersMutex;',
        '    std::unordered_set<ObjectGuid> _gameEventCreatures;',
        '    std::unordered_set<ObjectGuid> _gameEventGameObjects;',
        '',
        '    void RegisterGameEventCreature(ObjectGuid const& guid);',
        '    void UnregisterGameEventCreature(ObjectGuid const& guid);',
        '    void RegisterGameEventGameObject(ObjectGuid const& guid);',
        '    void UnregisterGameEventGameObject(ObjectGuid const& guid);',
        '    void SnapshotGameEventSubscribers(std::vector<ObjectGuid>& creatures,',
        '        std::vector<ObjectGuid>& gameObjects) const;',
        '',
        '    Creature* GetCreature(ObjectGuid const& guid)',
        '    {',
        '        auto it = _creatures.find(guid);',
        '        return it != _creatures.end() ? it->second : nullptr;',
        '    }',
        '',
        '    GameObject* GetGameObject(ObjectGuid const& guid)',
        '    {',
        '        auto it = _gameObjects.find(guid);',
        '        return it != _gameObjects.end() ? it->second : nullptr;',
        '    }',
        '};',
        '',
        'struct MapMgrStub',
        '{',
        '    std::vector<Map*> maps;',
        '',
        '    template<typename Fn>',
        '    void DoForAllMaps(Fn&& fn)',
        '    {',
        '        for (Map* map : maps)',
        '            fn(map);',
        '    }',
        '};',
        'static MapMgrStub gMapMgr;',
        'static MapMgrStub* const sMapMgr = &gMapMgr;',
        '',
        'struct Creature',
        '{',
        '    ObjectGuid _guid = 0;',
        '    Map* _map = nullptr;',
        '    bool _inWorld = false;',
        '    bool _duringRemoveFromWorld = false;',
        '    bool IsAIEnabled = false;',
        '    bool _aiLocked = false;',
        '    bool _charmed = false;',
        '    bool m_registeredGameEventHook = false;',
        '    UnitAI* i_AI = nullptr;',
        '    UnitAI* _disabledAI = nullptr;',
        '',
        '    virtual ~Creature()',
        '    {',
        '        delete i_AI;',
        '        delete _disabledAI;',
        '    }',
        '    ObjectGuid GetGUID() const { return _guid; }',
        '    Map* FindMap() const { return _map; }',
        '    void SetMap(Map* map) { _map = map; }',
        '    bool IsInWorld() const { return _inWorld; }',
        '    bool IsDuringRemoveFromWorld() const { return _duringRemoveFromWorld; }',
        '    UnitAI* AI() const { return i_AI; }',
        '',
        '    void UpdateGameEventHookRegistration();',
        '    void UnregisterGameEventHook();',
        '',
        '    bool AIM_Initialize(UnitAI* ai = nullptr)',
        '    {',
        '        if (_aiLocked)',
        '            return false;',
        '        UnregisterGameEventHook();',
        '        UnitAI* oldAI = i_AI;',
        '        i_AI = ai ? ai : new UnitAI();',
        '        delete oldAI;',
        '        IsAIEnabled = true;',
        '        i_AI->InitializeAI();',
        '        UpdateGameEventHookRegistration();',
        '        return true;',
        '    }',
        '',
        '    virtual void AddToWorld(UnitAI* ai = nullptr)',
        '    {',
        '        if (!_inWorld)',
        '        {',
        '            _map->_creatures[_guid] = this;',
        '            _inWorld = true;',
        '            AIM_Initialize(ai);',
        '        }',
        '    }',
        '',
        '    virtual void RemoveFromWorld()',
        '    {',
        '        if (_inWorld)',
        '        {',
        '            UnregisterGameEventHook();',
        '            _inWorld = false;',
        '            _map->_creatures.erase(_guid);',
        '        }',
        '    }',
        '',
        '    void UpdateCharmAI()',
        '    {',
        '        if (_disabledAI)',
        '        {',
        '            if (!_charmed)',
        '            {',
        '                delete i_AI;',
        '                i_AI = _disabledAI;',
        '                _disabledAI = nullptr;',
        '            }',
        '        }',
        '        else if (_charmed)',
        '        {',
        '            _disabledAI = i_AI;',
        '            i_AI = new UnitAI();',
        '        }',
        '    }',
        '};',
        '',
        'struct Pet : Creature',
        '{',
        '    void RemoveFromWorld() override',
        '    {',
        '        if (_inWorld)',
        '        {',
        '            UnregisterGameEventHook();',
        '            _inWorld = false;',
        '            _map->_creatures.erase(_guid);',
        '        }',
        '    }',
        '};',
        '',
        'struct GameObject',
        '{',
        '    ObjectGuid _guid = 0;',
        '    Map* _map = nullptr;',
        '    bool _inWorld = false;',
        '    bool m_registeredGameEventHook = false;',
        '    GameObjectAI* m_AI = nullptr;',
        '',
        '    ~GameObject() { delete m_AI; }',
        '    ObjectGuid GetGUID() const { return _guid; }',
        '    Map* FindMap() const { return _map; }',
        '    void SetMap(Map* map) { _map = map; }',
        '    bool IsInWorld() const { return _inWorld; }',
        '    GameObjectAI* AI() const { return m_AI; }',
        '',
        '    void UpdateGameEventHookRegistration();',
        '    void UnregisterGameEventHook();',
        '',
        '    bool AIM_Initialize(GameObjectAI* ai = nullptr)',
        '    {',
        '        UnregisterGameEventHook();',
        '        delete m_AI;',
        '        m_AI = ai ? ai : new GameObjectAI();',
        '        if (!m_AI)',
        '            return false;',
        '        m_AI->InitializeAI();',
        '        UpdateGameEventHookRegistration();',
        '        return true;',
        '    }',
        '',
        '    void AddToWorld()',
        '    {',
        '        if (!_inWorld)',
        '        {',
        '            _map->_gameObjects[_guid] = this;',
        '            _inWorld = true;',
        '            UpdateGameEventHookRegistration();',
        '        }',
        '    }',
        '',
        '    void RemoveFromWorld()',
        '    {',
        '        if (_inWorld)',
        '        {',
        '            UnregisterGameEventHook();',
        '            _inWorld = false;',
        '            _map->_gameObjects.erase(_guid);',
        '        }',
        '    }',
        '};',
        '',
        'struct SmartScript',
        '{',
        '    SmartAIEventList mEvents;',
        '    SmartAIEventList mInstallEvents;',
        '    Creature* me = nullptr;',
        '    GameObject* go = nullptr;',
        '    bool _hasGameEventHooks = false;',
        '',
        '    bool HasGameEventHooks() const { return _hasGameEventHooks; }',
        '    void AddEvent(uint32 eventType) { mInstallEvents.push_back(SmartScriptHolder{{eventType}}); }',
        '    void InstallEvents();',
        '',
        '    void FillScript(SmartAIEventList const& source)',
        '    {',
        '        for (SmartScriptHolder const& holder : source)',
        '        {',
        '            if (holder.GetEventType() == SMART_EVENT_GAME_EVENT_START ||',
        '                holder.GetEventType() == SMART_EVENT_GAME_EVENT_END)',
        '                _hasGameEventHooks = true;',
        '            mEvents.push_back(holder);',
        '        }',
        '    }',
        '',
        '    void OnInitialize(Creature* c, GameObject* g, SmartAIEventList const& dbEvents)',
        '    {',
        '        me = c;',
        '        go = g;',
        '        FillScript(dbEvents);',
        '        if (me)',
        '            me->UpdateGameEventHookRegistration();',
        '        else if (go)',
        '            go->UpdateGameEventHookRegistration();',
        '        InstallEvents();',
        '    }',
        '};',
        '',
        'struct SmartCreatureAI : UnitAI',
        '{',
        '    Creature* owner = nullptr;',
        '    SmartAIEventList dbEvents;',
        '    SmartScript mScript;',
        '    std::vector<std::pair<bool, uint16>> seen;',
        '    std::function<void()> onEventCallback;',
        '',
        '    explicit SmartCreatureAI(Creature* c, std::vector<uint32> const& events) : owner(c)',
        '    {',
        '        for (uint32 e : events)',
        '            dbEvents.push_back(SmartScriptHolder{{e}});',
        '    }',
        '    void InitializeAI() override { mScript.OnInitialize(owner, nullptr, dbEvents); }',
        '    void sOnGameEvent(bool start, uint16 eventId) override',
        '    {',
        '        seen.emplace_back(start, eventId);',
        '        if (onEventCallback)',
        '            onEventCallback();',
        '    }',
        '    bool HasGameEventHooks() const override { return mScript.HasGameEventHooks(); }',
        '};',
        '',
        'struct SmartGoAI : GameObjectAI',
        '{',
        '    GameObject* owner = nullptr;',
        '    SmartAIEventList dbEvents;',
        '    SmartScript mScript;',
        '    std::vector<std::pair<bool, uint16>> seen;',
        '',
        '    explicit SmartGoAI(GameObject* g, std::vector<uint32> const& events) : owner(g)',
        '    {',
        '        for (uint32 e : events)',
        '            dbEvents.push_back(SmartScriptHolder{{e}});',
        '    }',
        '    void InitializeAI() override { mScript.OnInitialize(nullptr, owner, dbEvents); }',
        '    void OnGameEvent(bool start, uint16 eventId) override { seen.emplace_back(start, eventId); }',
        '    bool HasGameEventHooks() const override { return mScript.HasGameEventHooks(); }',
        '};',
        '',
        'struct CountingBasicAI : UnitAI',
        '{',
        '    int calls = 0;',
        '    void sOnGameEvent(bool, uint16) override { ++calls; }',
        '};',
        '',
        'struct GameEventMgr',
        '{',
        '    void RunSmartAIScripts(uint16 eventId, bool activate);',
        '};',
        '',
        'struct SidecarStub',
        '{',
        '    bool crossrealm = false;',
        '    bool IsCrossrealm() const { return crossrealm; }',
        '};',
        'static SidecarStub gSidecar;',
        'static SidecarStub* const sToCloud9Sidecar = &gSidecar;',
        '',
        'enum CharacterStatements { CHAR_UPSERT_WORLDSTATE };',
        '',
        'struct CharacterDatabasePreparedStatement',
        '{',
        '    uint32 data[3]{};',
        '    void SetData(uint8 idx, uint32 val) { data[idx] = val; }',
        '};',
        '',
        'struct TransactionStub',
        '{',
        '    std::unique_ptr<CharacterDatabasePreparedStatement> statement;',
        '    void Append(CharacterDatabasePreparedStatement* stmt) { statement.reset(stmt); }',
        '};',
        '',
        'using TransactionFuture = std::future<bool>;',
        '',
        'struct CharacterDbStub',
        '{',
        '    struct Write',
        '    {',
        '        uint32 index;',
        '        uint32 insertValue;',
        '        uint32 updateValue;',
        '        std::promise<bool> result;',
        '        bool completed = false;',
        '    };',
        '    std::mutex mutex;',
        '    std::deque<Write> writes;',
        '    std::map<uint32, uint32> persisted;',
        '    CharacterDatabasePreparedStatement* GetPreparedStatement(CharacterStatements)',
        '    {',
        '        return new CharacterDatabasePreparedStatement();',
        '    }',
        '    std::shared_ptr<TransactionStub> BeginTransaction() { return std::make_shared<TransactionStub>(); }',
        '    struct CommitResult { TransactionFuture m_future; };',
        '    CommitResult AsyncCommitTransaction(std::shared_ptr<TransactionStub> const& transaction)',
        '    {',
        '        std::lock_guard<std::mutex> lock(mutex);',
        '        auto const& data = transaction->statement->data;',
        '        writes.push_back({ data[0], data[1], data[2], {}, false });',
        '        return { writes.back().result.get_future() };',
        '    }',
        '    void Complete(bool success)',
        '    {',
        '        std::lock_guard<std::mutex> lock(mutex);',
        '        auto& write = writes.back();',
        '        if (!write.completed)',
        '        {',
        '            write.completed = true;',
        '            if (success)',
        '            {',
        '                auto [it, inserted] = persisted.try_emplace(write.index, write.insertValue);',
        '                if (!inserted)',
        '                    it->second = write.updateValue;',
        '            }',
        '            write.result.set_value(success);',
        '        }',
        '    }',
        '    void CompleteAllPending(bool success)',
        '    {',
        '        std::lock_guard<std::mutex> lock(mutex);',
        '        for (auto& write : writes)',
        '        {',
        '            if (write.completed)',
        '                continue;',
        '            write.completed = true;',
        '            if (success)',
        '            {',
        '                auto [it, inserted] = persisted.try_emplace(write.index, write.insertValue);',
        '                if (!inserted)',
        '                    it->second = write.updateValue;',
        '            }',
        '            write.result.set_value(success);',
        '        }',
        '    }',
        '};',
        'static CharacterDbStub CharacterDatabase;',
        '',
        'struct WorldState',
        '{',
        '    mutable std::mutex _worldStatesMutex;',
        '    std::map<uint32, uint64> _worldstates;',
        '    std::map<uint32, TransactionFuture> _worldStateWrites;',
        '    void setWorldState(uint32 index, uint64 timeValue);',
        '    void setWorldStateUnlocked(uint32 index, uint64 timeValue);',
        '    void clearWorldStateIfPresent(uint32 index);',
        '    uint64 getWorldState(uint32 index) const;',
        '};',
        '',
        spliced_methods,
        '',
        'int main()',
        '{',
        '    Map mapA;',
        '    Map mapB;',
        '    gMapMgr.maps = { &mapA, &mapB };',
        '    GameEventMgr geMgr;',
        '',
        '    std::vector<ObjectGuid> snapCreatures{ 999 };',
        '    std::vector<ObjectGuid> snapGos{ 888 };',
        '    mapA.SnapshotGameEventSubscribers(snapCreatures, snapGos);',
        '    assert(snapCreatures.empty() && snapGos.empty());',
        '',
        '    Creature plainMob;',
        '    plainMob._guid = 100;',
        '    plainMob.SetMap(&mapA);',
        '    auto* countingAI = new CountingBasicAI();',
        '    plainMob.AddToWorld(countingAI);',
        '    assert(mapA._gameEventCreatures.empty());',
        '    assert(!plainMob.m_registeredGameEventHook);',
        '',
        '    Creature eventMob;',
        '    eventMob._guid = 200;',
        '    eventMob.SetMap(&mapA);',
        '    auto* smartMobAI = new SmartCreatureAI(&eventMob, { SMART_EVENT_GAME_EVENT_START });',
        '    eventMob.AddToWorld(smartMobAI);',
        '    assert(mapA._gameEventCreatures.size() == 1);',
        '    assert(eventMob.m_registeredGameEventHook);',
        '',
        '    GameObject earlyGo;',
        '    earlyGo._guid = 300;',
        '    earlyGo.SetMap(&mapA);',
        '    auto* earlyGoAI = new SmartGoAI(&earlyGo, { SMART_EVENT_GAME_EVENT_END });',
        '    earlyGo.AIM_Initialize(earlyGoAI);',
        '    assert(mapA._gameEventGameObjects.empty());',
        '    earlyGo.AddToWorld();',
        '    assert(mapA._gameEventGameObjects.size() == 1);',
        '    assert(earlyGo.m_registeredGameEventHook);',
        '',
        '    GameObject lazyGo;',
        '    lazyGo._guid = 301;',
        '    lazyGo.SetMap(&mapA);',
        '    lazyGo.AddToWorld();',
        '    assert(mapA._gameEventGameObjects.size() == 1);',
        '    auto* lazyGoAI = new SmartGoAI(&lazyGo, { SMART_EVENT_GAME_EVENT_START });',
        '    lazyGo.AIM_Initialize(lazyGoAI);',
        '    assert(mapA._gameEventGameObjects.size() == 2);',
        '',
        '    geMgr.RunSmartAIScripts(42, true);',
        '    assert(countingAI->calls == 0);',
        '    assert(smartMobAI->seen.size() == 1 && smartMobAI->seen[0].first && smartMobAI->seen[0].second == 42);',
        '    assert(earlyGoAI->seen.size() == 1 && lazyGoAI->seen.size() == 1);',
        '',
        '    Creature dynamicMob;',
        '    dynamicMob._guid = 400;',
        '    dynamicMob.SetMap(&mapA);',
        '    auto* dynAI = new SmartCreatureAI(&dynamicMob, { SMART_EVENT_UPDATE });',
        '    dynamicMob.AddToWorld(dynAI);',
        '    assert(!dynamicMob.m_registeredGameEventHook);',
        '    dynAI->mScript.AddEvent(SMART_EVENT_GAME_EVENT_END);',
        '    dynAI->mScript.InstallEvents();',
        '    assert(dynamicMob.m_registeredGameEventHook);',
        '    assert(mapA._gameEventCreatures.contains(400));',
        '',
        '    GameObject dynamicGo;',
        '    dynamicGo._guid = 302;',
        '    dynamicGo.SetMap(&mapA);',
        '    dynamicGo.AddToWorld();',
        '    auto* dynGoAI = new SmartGoAI(&dynamicGo, { SMART_EVENT_UPDATE });',
        '    dynamicGo.AIM_Initialize(dynGoAI);',
        '    assert(!dynamicGo.m_registeredGameEventHook);',
        '    dynGoAI->mScript.AddEvent(SMART_EVENT_GAME_EVENT_START);',
        '    dynGoAI->mScript.InstallEvents();',
        '    assert(dynamicGo.m_registeredGameEventHook);',
        '    assert(mapA._gameEventGameObjects.contains(302));',
        '    dynamicGo.RemoveFromWorld();',
        '    assert(!mapA._gameEventGameObjects.contains(302));',
        '',
        '    Pet eventPet;',
        '    eventPet._guid = 500;',
        '    eventPet.SetMap(&mapA);',
        '    auto* petAI = new SmartCreatureAI(&eventPet, { SMART_EVENT_GAME_EVENT_START });',
        '    eventPet.AddToWorld(petAI);',
        '    assert(mapA._gameEventCreatures.contains(500));',
        '    eventPet.RemoveFromWorld();',
        '    assert(!eventPet.m_registeredGameEventHook);',
        '    assert(!mapA._gameEventCreatures.contains(500));',
        '',
        '    dynamicMob.AIM_Initialize(new CountingBasicAI());',
        '    assert(!dynamicMob.m_registeredGameEventHook);',
        '    assert(!mapA._gameEventCreatures.contains(400));',
        '    dynamicMob.RemoveFromWorld();',
        '',
        '    Creature spawnerMob;',
        '    spawnerMob._guid = 600;',
        '    spawnerMob.SetMap(&mapA);',
        '    auto* spawnerAI = new SmartCreatureAI(&spawnerMob, { SMART_EVENT_GAME_EVENT_START });',
        '    spawnerMob.AddToWorld(spawnerAI);',
        '',
        '    Creature spawnedMob;',
        '    spawnedMob._guid = 601;',
        '    spawnedMob.SetMap(&mapA);',
        '    auto* spawnedAI = new SmartCreatureAI(&spawnedMob, { SMART_EVENT_GAME_EVENT_START });',
        '    int despawnedCalls = 0;',
        '    Creature doomedMob;',
        '    doomedMob._guid = 602;',
        '    doomedMob.SetMap(&mapA);',
        '    auto* doomedAI = new SmartCreatureAI(&doomedMob, { SMART_EVENT_GAME_EVENT_START });',
        '    doomedAI->onEventCallback = [&]() { ++despawnedCalls; };',
        '    doomedMob.AddToWorld(doomedAI);',
        '    smartMobAI->seen.clear();',
        '    smartMobAI->onEventCallback = [&]() { doomedMob.RemoveFromWorld(); };',
        '    spawnerAI->onEventCallback = [&]()',
        '    {',
        '        if (!spawnedMob.IsInWorld())',
        '            spawnedMob.AddToWorld(spawnedAI);',
        '    };',
        '    geMgr.RunSmartAIScripts(77, false);',
        '    assert(!mapA._gameEventCreatures.contains(602));',
        '    assert(mapA._gameEventCreatures.contains(601));',
        '    assert(spawnedAI->seen.empty());',
        '    assert(despawnedCalls == 0 || despawnedCalls == 1);',
        '    geMgr.RunSmartAIScripts(78, true);',
        '    assert(spawnedAI->seen.size() == 1);',
        '',
        '    spawnedMob.IsAIEnabled = false;',
        '    geMgr.RunSmartAIScripts(79, true);',
        '    assert(spawnedMob.m_registeredGameEventHook);',
        '    assert(mapA._gameEventCreatures.contains(601));',
        '    assert(spawnedAI->seen.size() == 1);',
        '    spawnedMob.IsAIEnabled = true;',
        '    geMgr.RunSmartAIScripts(80, false);',
        '    assert(spawnedAI->seen.size() == 2);',
        '',
        '    spawnedMob._charmed = true;',
        '    spawnedMob.UpdateCharmAI();',
        '    assert(spawnedMob.m_registeredGameEventHook);',
        '    assert(mapA._gameEventCreatures.contains(601));',
        '    geMgr.RunSmartAIScripts(81, true);',
        '    assert(spawnedAI->seen.size() == 2);',
        '    spawnedMob._charmed = false;',
        '    spawnedMob.UpdateCharmAI();',
        '    geMgr.RunSmartAIScripts(82, true);',
        '    assert(spawnedAI->seen.size() == 3);',
        '',
        '    lazyGo.RemoveFromWorld();',
        '    lazyGo.SetMap(&mapB);',
        '    lazyGo.AddToWorld();',
        '    assert(!mapA._gameEventGameObjects.contains(301));',
        '    assert(mapB._gameEventGameObjects.contains(301));',
        '    size_t const lazyBeforeMove = lazyGoAI->seen.size();',
        '    geMgr.RunSmartAIScripts(83, true);',
        '    assert(lazyGoAI->seen.size() == lazyBeforeMove + 1);',
        '    lazyGo.RemoveFromWorld();',
        '    earlyGo.RemoveFromWorld();',
        '    assert(mapA._gameEventGameObjects.empty() && mapB._gameEventGameObjects.empty());',
        '',
        '    {',
        '        Map concMap;',
        '        std::vector<std::thread> threads;',
        '        for (int t = 0; t < 4; ++t)',
        '        {',
        '            threads.emplace_back([&concMap, t]()',
        '            {',
        '                for (uint64 i = 1; i <= 200; ++i)',
        '                {',
        '                    ObjectGuid guid = uint64(t) * 1000 + i;',
        '                    concMap.RegisterGameEventCreature(guid);',
        '                    if (i % 3 == 0)',
        '                        concMap.UnregisterGameEventCreature(guid);',
        '                }',
        '            });',
        '        }',
        '        for (int r = 0; r < 50; ++r)',
        '        {',
        '            std::vector<ObjectGuid> cs;',
        '            std::vector<ObjectGuid> gs;',
        '            concMap.SnapshotGameEventSubscribers(cs, gs);',
        '        }',
        '        for (auto& th : threads)',
        '            th.join();',
        '        std::vector<ObjectGuid> cs;',
        '        std::vector<ObjectGuid> gs;',
        '        concMap.SnapshotGameEventSubscribers(cs, gs);',
        '        assert(cs.size() == 4 * (200 - 66));',
        '        assert(gs.empty());',
        '    }',
        '',
        '    gSidecar.crossrealm = false;',
        '    auto& db = CharacterDatabase;',
        '    WorldState ws;',
        '    ws._worldstates = {{ 10, 0 }, { 20, 1234 }};',
        '    db.persisted = {{ 10, 0 }, { 20, 1234 }};',
        '    for (uint32 evt : { 10u, 20u, 30u })',
        '        ws.clearWorldStateIfPresent(evt);',
        '    assert(db.writes.size() == 1 && ws.getWorldState(20) == 0);',
        '    assert(!ws._worldstates.contains(30));',
        '    ws.setWorldState(20, 0);',
        '    assert(db.writes.size() == 1);',
        '    db.Complete(false);',
        '    assert(db.persisted.at(20) == 1234);',
        '    ws.clearWorldStateIfPresent(20);',
        '    assert(db.writes.size() == 2);',
        '    db.Complete(false);',
        '    ws.setWorldState(20, 0);',
        '    assert(db.writes.size() == 3);',
        '    db.Complete(true);',
        '    assert(db.persisted.at(20) == 0);',
        '    ws.clearWorldStateIfPresent(20);',
        '    ws.setWorldState(20, 0);',
        '    assert(db.writes.size() == 3);',
        '',
        '    ws.setWorldState(99, 0);',
        '    db.Complete(false);',
        '    ws.clearWorldStateIfPresent(99);',
        '    db.Complete(true);',
        '    assert(db.persisted.at(99) == 0 && db.writes.size() == 5);',
        '',
        '    uint64 const hi1 = (uint64(1) << 32) | 5ULL;',
        '    uint64 const hi2 = (uint64(2) << 32) | 5ULL;',
        '    ws.setWorldState(105, hi1);',
        '    assert(ws.getWorldState(105) == hi1);',
        '    db.Complete(true);',
        '    assert(db.persisted.at(105) == 5);',
        '    ws.setWorldState(105, hi1);',
        '    assert(db.writes.size() == 6);',
        '    ws.setWorldState(105, hi2);',
        '    assert(ws.getWorldState(105) == hi2 && db.writes.size() == 7);',
        '    db.Complete(true);',
        '    assert(db.persisted.at(105) == 5);',
        '',
        '    ws.setWorldState(106, 111);',
        '    assert(ws._worldStateWrites.contains(106));',
        '    gSidecar.crossrealm = true;',
        '    ws.setWorldState(106, 222);',
        '    assert(!ws._worldStateWrites.contains(106) && ws.getWorldState(106) == 222);',
        '    ws.setWorldState(99, 555);',
        '    assert(db.writes.size() == 8 && ws.getWorldState(99) == 555);',
        '    ws.clearWorldStateIfPresent(99);',
        '    assert(db.writes.size() == 8 && ws.getWorldState(99) == 0);',
        '',
        '    gSidecar.crossrealm = false;',
        '    WorldState concWs;',
        '    std::vector<std::thread> wsThreads;',
        '    for (uint32 t = 0; t < 4; ++t)',
        '    {',
        '        wsThreads.emplace_back([&, t]()',
        '        {',
        '            for (uint32 step = 0; step < 150; ++step)',
        '            {',
        '                uint32 const key = 200u + (step % 16u);',
        '                concWs.setWorldState(key, (uint64(t) << 32) | step);',
        '                if (step % 5u == 0)',
        '                    concWs.clearWorldStateIfPresent(key);',
        '                (void)concWs.getWorldState(key);',
        '                if (step % 3u == 0)',
        '                    db.CompleteAllPending(step % 6u != 0);',
        '            }',
        '        });',
        '    }',
        '    for (auto& th : wsThreads)',
        '        th.join();',
        '    db.CompleteAllPending(true);',
        '    for (uint32 k = 200u; k < 216u; ++k)',
        '        concWs.clearWorldStateIfPresent(k);',
        '    db.CompleteAllPending(true);',
        '    for (uint32 k = 200u; k < 216u; ++k)',
        '        assert(concWs.getWorldState(k) == 0);',
        '    return 0;',
        '}',
    ]
    return '\n'.join(parts) + '\n'


def compile_and_run(source):
    explicit_cxx = os.environ.get('CXX')
    if explicit_cxx:
        compiler = shutil.which(explicit_cxx)
        assert compiler, f'Configured CXX compiler not found: {explicit_cxx}'
    else:
        compiler = shutil.which('cl.exe' if os.name == 'nt' else 'c++')
        if not compiler and os.name != 'nt':
            compiler = shutil.which('clang++') or shutil.which('g++')
    assert compiler, 'A C++20 compiler is required.'
    compiler = os.path.abspath(compiler)
    with tempfile.TemporaryDirectory(prefix='game-event-ai-subscribers-') as directory:
        out = Path(directory)
        cpp = out / 'fixture.cpp'
        exe = out / ('fixture.exe' if os.name == 'nt' else 'fixture')
        cpp.write_text(source, encoding='utf-8', newline='\n')
        flags = (
            ['/nologo', '/std:c++20', '/EHsc', '/utf-8', str(cpp), '/Fe' + str(exe)]
            if Path(compiler).stem.lower() == 'cl'
            else ['-std=c++20', '-pthread', '-Wall', '-Wextra', '-Werror', str(cpp), '-o', str(exe)]
        )
        subprocess.run([compiler, *flags], cwd=out, check=True, timeout=120)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=30)


def main():
    test_override_scanner()
    check_sources()
    compile_and_run(build_cpp_fixture())
    print('PASS: game_event_ai_subscribers source invariants and spliced C++20 unit tests')


if __name__ == '__main__':
    main()
