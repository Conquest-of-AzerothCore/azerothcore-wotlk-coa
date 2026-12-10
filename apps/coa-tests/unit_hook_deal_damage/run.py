from pathlib import Path
import os
import re
import runpy
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[3]


def strip_cpp_comments(text):
    pattern = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/')
    return pattern.sub('', text)


def paren_group(text, open_pos):
    depth = 1
    pos = open_pos + 1
    while depth and pos < len(text):
        depth += (text[pos] == '(') - (text[pos] == ')')
        pos += 1
    assert depth == 0
    return text[open_pos + 1:pos - 1]


def check_static_registrations(unit_h, unit_cpp):
    extract = runpy.run_path(str(ROOT / 'apps/coa-tests/client_compat/run.py'))['method']
    enum_body = extract(unit_h, 'enum UnitHook')
    assert 'UNITHOOK_DEAL_DAMAGE' in enum_body
    assert enum_body.index('UNITHOOK_DEAL_DAMAGE') < enum_body.index('UNITHOOK_END')

    deal_fn = extract(
        unit_cpp,
        'uint32 ScriptMgr::DealDamage(Unit* AttackerUnit, Unit* pVictim, uint32 damage, '
        'DamageEffectType damagetype,',
    )
    assert 'CALL_ENABLED_HOOKS(UnitScript, UNITHOOK_DEAL_DAMAGE,' in deal_fn
    assert 'ScriptPointerList' not in deal_fn

    override_files = []
    unit_script_h = (ROOT / 'src/server/game/Scripting/ScriptDefines/UnitScript.h').resolve()
    subclass_re = re.compile(r'\b(?:class|struct)\s+(\w+)[^{;]*:\s*(?:public\s+)?[^{;]*\bUnitScript\b')
    for base in (ROOT / 'src', ROOT / 'modules'):
        for path in sorted(base.rglob('*')):
            if path.suffix not in ('.h', '.hpp', '.cpp', '.cc') or path.resolve() == unit_script_h:
                continue
            raw = path.read_text(encoding='utf-8', errors='replace')
            if 'UnitScript' not in raw or 'DealDamage' not in raw:
                continue
            clean = strip_cpp_comments(raw)
            for match in subclass_re.finditer(clean):
                cls_block = extract(clean, match.group(0))
                if not re.search(r'\buint32\s+DealDamage\s*\(', cls_block):
                    continue
                override_files.append(path.relative_to(ROOT).as_posix())
                ctor_match = re.search(r':\s*UnitScript\s*\(', cls_block)
                assert ctor_match, f'Missing UnitScript ctor in {path}'
                args = paren_group(cls_block, ctor_match.end() - 1)
                if '{' in args:
                    assert 'UNITHOOK_DEAL_DAMAGE' in args, f'{path}: {match.group(1)} lacks UNITHOOK_DEAL_DAMAGE'

    expected = {
        'modules/mod-coa-challenges/src/CoA.Challenges.Scripts.cpp',
        'modules/mod-destiny-weaver/src/destiny_weaver_scaling.cpp',
    }
    assert set(override_files) == expected, f'Unexpected DealDamage override set: {override_files}'


def main():
    defines_dir = ROOT / 'src/server/game/Scripting/ScriptDefines'
    scripting_dir = ROOT / 'src/server/game/Scripting'
    unit_h = (defines_dir / 'UnitScript.h').read_text(encoding='utf-8')
    unit_cpp = (defines_dir / 'UnitScript.cpp').read_text(encoding='utf-8')
    macros_h = (scripting_dir / 'ScriptMgrMacros.h').read_text(encoding='utf-8')

    check_static_registrations(unit_h, unit_cpp)

    extract = runpy.run_path(str(ROOT / 'apps/coa-tests/client_compat/run.py'))['method']
    enum_unit_hook = extract(unit_h, 'enum UnitHook') + ';'
    deal_sig = (
        'uint32 ScriptMgr::DealDamage(Unit* AttackerUnit, Unit* pVictim, uint32 damage, '
        'DamageEffectType damagetype,'
    )
    deal_body = extract(unit_cpp, deal_sig)
    ctor_sig = 'UnitScript::UnitScript(char const* name, bool addToScripts, std::vector<uint16> enabledHooks)'
    ctor_body = extract(unit_cpp, ctor_sig)

    macro_lines = []
    in_macro = False
    for line in macros_h.splitlines():
        if line.startswith('#define CALL_ENABLED_HOOKS('):
            in_macro = True
        if in_macro:
            macro_lines.append(line)
            if not line.endswith('\\'):
                break
    assert len(macro_lines) >= 2
    call_enabled_macro = '\n'.join(macro_lines)

    code = '\n'.join([
        '#include <cassert>',
        '#include <cstdint>',
        '#include <map>',
        '#include <optional>',
        '#include <utility>',
        '#include <vector>',
        'using uint8 = std::uint8_t;',
        'using uint16 = std::uint16_t;',
        'using uint32 = std::uint32_t;',
        'enum DamageEffectType { DIRECT_DAMAGE = 0 };',
        'class Unit {};',
        'class Player {};',
        'class SpellInfo {};',
        'class HealInfo {};',
        'class Aura {};',
        'class AuraApplication {};',
        'class AuraEffect {};',
        'class ByteBuffer {};',
        'struct BuildValuesCachePosPointers {};',
        'enum AuraRemoveMode { AURA_REMOVE_DEFAULT = 0 };',
        'enum ReputationRank : uint8 { REP_NEUTRAL = 4 };',
        enum_unit_hook,
        'class ScriptObject',
        '{',
        'public:',
        '    ScriptObject(char const* name, uint16 totalHooks)',
        '        : _name(name), _totalAvailableHooks(totalHooks) {}',
        '    virtual ~ScriptObject() = default;',
        '    virtual bool isAfterLoadScript() const { return false; }',
        '    virtual void checkValidity() const {}',
        '    uint16 GetTotalAvailableHooks() const { return _totalAvailableHooks; }',
        '    char const* GetName() const { return _name; }',
        'private:',
        '    char const* _name;',
        '    uint16 _totalAvailableHooks;',
        '};',
        'struct ScriptMgrStub',
        '{',
        '    void IncreaseScriptCount() {}',
        '};',
        'inline ScriptMgrStub sScriptMgrInstance;',
        'inline ScriptMgrStub* sScriptMgr = &sScriptMgrInstance;',
        'class UnitScript;',
        'template <class TScript>',
        'struct ScriptRegistry',
        '{',
        '    static inline std::map<uint32, TScript*> ScriptPointerList;',
        '    static inline std::vector<std::vector<TScript*>> EnabledHooks;',
        '    static inline uint32 _scriptIdCounter = 0;',
        '    static void InitEnabledHooksIfNeeded(uint16 totalAvailableHooks)',
        '    {',
        '        EnabledHooks.resize(totalAvailableHooks);',
        '    }',
        '    static void AddScript(TScript* const script, std::vector<uint16> enabledHooks = {})',
        '    {',
        '        if (EnabledHooks.empty())',
        '            InitEnabledHooksIfNeeded(script->GetTotalAvailableHooks());',
        '        for (uint16 v : enabledHooks)',
        '            EnabledHooks[v].emplace_back(script);',
        '        ScriptPointerList[_scriptIdCounter++] = script;',
        '        sScriptMgr->IncreaseScriptCount();',
        '    }',
        '};',
        call_enabled_macro,
        'struct ScriptMgr',
        '{',
        '    uint32 DealDamage(Unit* AttackerUnit, Unit* pVictim, uint32 damage, DamageEffectType damagetype,',
        '        std::optional<uint32>* scriptHealthLeechDamage);',
        '};',
        'class UnitScript : public ScriptObject',
        '{',
        'protected:',
        '    UnitScript(char const* name, bool addToScripts = true,',
        '        std::vector<uint16> enabledHooks = std::vector<uint16>());',
        'public:',
        '    virtual uint32 DealDamage(Unit*, Unit*, uint32 damage, DamageEffectType,',
        '        std::optional<uint32>*) { return damage; }',
        '};',
        ctor_body,
        deal_body,
        'struct DispatchLog',
        '{',
        '    std::vector<int> order;',
        '};',
        'class OnDamageOnlyScript final : public UnitScript',
        '{',
        'public:',
        '    explicit OnDamageOnlyScript(int& c) : UnitScript("on_dmg", true, { UNITHOOK_ON_DAMAGE }), calls(c) {}',
        '    uint32 DealDamage(Unit*, Unit*, uint32 damage, DamageEffectType,',
        '        std::optional<uint32>*) override',
        '    {',
        '        ++calls;',
        '        return damage + 999;',
        '    }',
        '    int& calls;',
        '};',
        'class ExplicitDealScript final : public UnitScript',
        '{',
        'public:',
        '    ExplicitDealScript(int& c, DispatchLog& l)',
        '        : UnitScript("deal_explicit", true, { UNITHOOK_DEAL_DAMAGE }), calls(c), log(l) {}',
        '    uint32 DealDamage(Unit*, Unit*, uint32 damage, DamageEffectType,',
        '        std::optional<uint32>* leech) override',
        '    {',
        '        ++calls;',
        '        log.order.push_back(1);',
        '        if (leech)',
        '            *leech = 77u;',
        '        return damage * 2u;',
        '    }',
        '    int& calls;',
        '    DispatchLog& log;',
        '};',
        'class AllHooksScript final : public UnitScript',
        '{',
        'public:',
        '    AllHooksScript(int& c, DispatchLog& l)',
        '        : UnitScript("all_hooks"), calls(c), log(l) {}',
        '    uint32 DealDamage(Unit*, Unit*, uint32 damage, DamageEffectType,',
        '        std::optional<uint32>* leech) override',
        '    {',
        '        ++calls;',
        '        log.order.push_back(2);',
        '        if (leech)',
        '            *leech = 99u;',
        '        return damage + 15u;',
        '    }',
        '    int& calls;',
        '    DispatchLog& log;',
        '};',
        'int main()',
        '{',
        '    ScriptMgr mgr;',
        '    ScriptRegistry<UnitScript>::InitEnabledHooksIfNeeded(UNITHOOK_END);',
        '    std::optional<uint32> leech;',
        '    assert(mgr.DealDamage(nullptr, nullptr, 100u, DIRECT_DAMAGE, &leech) == 100u);',
        '    assert(!leech.has_value());',
        '    int ignoredCalls = 0;',
        '    int explicitCalls = 0;',
        '    int allHooksCalls = 0;',
        '    DispatchLog log;',
        '    OnDamageOnlyScript ignored(ignoredCalls);',
        '    assert(mgr.DealDamage(nullptr, nullptr, 100u, DIRECT_DAMAGE, &leech) == 100u);',
        '    assert(!leech.has_value());',
        '    assert(ignoredCalls == 0);',
        '    ExplicitDealScript first(explicitCalls, log);',
        '    assert(mgr.DealDamage(nullptr, nullptr, 50u, DIRECT_DAMAGE, &leech) == 100u);',
        '    assert(leech == std::optional<uint32>{77u});',
        '    assert(explicitCalls == 1 && ignoredCalls == 0);',
        '    assert((log.order == std::vector<int>{1}));',
        '    log.order.clear();',
        '    leech.reset();',
        '    AllHooksScript second(allHooksCalls, log);',
        '    assert(mgr.DealDamage(nullptr, nullptr, 50u, DIRECT_DAMAGE, &leech) == 115u);',
        '    assert(leech == std::optional<uint32>{99u});',
        '    assert(explicitCalls == 2 && allHooksCalls == 1 && ignoredCalls == 0);',
        '    assert((log.order == std::vector<int>{1, 2}));',
        '    assert(mgr.DealDamage(nullptr, nullptr, 50u, DIRECT_DAMAGE, nullptr) == 115u);',
        '    return 0;',
        '}',
    ])

    compiler = shutil.which(os.environ.get('CXX', 'cl.exe' if os.name == 'nt' else 'c++'))
    assert compiler
    is_cl = Path(compiler).stem.lower() == 'cl'
    with tempfile.TemporaryDirectory(prefix='coa-unit-hook-deal-damage-') as folder:
        src = Path(folder) / 'test.cpp'
        exe = Path(folder) / ('test.exe' if os.name == 'nt' else 'test')
        src.write_text(code, encoding='utf-8')
        flags = (['/nologo', '/std:c++20', '/W4', '/WX', '/EHsc', str(src), f'/Fe:{exe}']
                 if is_cl
                 else ['-std=c++20', '-Wall', '-Wextra', '-Werror', str(src), '-o', str(exe)])
        subprocess.run([compiler, *flags], check=True)
        subprocess.run([str(exe)], check=True)
    print('PASS: ScriptMgr::DealDamage dispatches strictly via UNITHOOK_DEAL_DAMAGE')


if __name__ == '__main__':
    main()
