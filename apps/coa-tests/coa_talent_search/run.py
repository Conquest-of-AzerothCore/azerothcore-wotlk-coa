from pathlib import Path
import re
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SOURCE = ROOT / 'src/server/coa/AscensionCoATalentSearch.cpp'
LOADER = ROOT / 'src/server/coa/CoAScriptLoader.cpp'
CHUNK = re.compile(r'constexpr char Lua\[\] = R"lua\((.*?)\)lua";', re.S)


def run_with_lupa(harness, chunk):
    import lupa.lua51
    runtime = lupa.lua51.LuaRuntime()
    runtime.execute('arg = {...}', str(chunk))
    runtime.execute(harness.read_text(encoding='utf-8'))


def main():
    source = SOURCE.read_text(encoding='utf-8')
    assert 'RunAscensionClientLua(player, chunk)' in source, 'the chunk goes through the shared client Lua sender'
    assert 'PLAYERHOOK_ON_LOGIN' in source, 'the chunk is sent at login'
    assert 'AddSC_AscensionCoATalentSearch();' in LOADER.read_text(encoding='utf-8'), 'the script is registered'

    with tempfile.TemporaryDirectory(prefix='coa-talent-search-') as directory:
        chunk = Path(directory) / 'chunk.lua'
        chunk.write_text(CHUNK.search(source).group(1), encoding='utf-8')
        lua = shutil.which('lua5.1') or shutil.which('lua')
        if lua:
            subprocess.run([lua, str(HERE / 'harness.lua'), str(chunk)], check=True, timeout=60)
            return
        try:
            run_with_lupa(HERE / 'harness.lua', chunk)
        except ImportError:
            raise SystemExit('Lua 5.1 (lua5.1, lua or the lupa package) is required for the talent search regression.')


if __name__ == '__main__':
    main()
