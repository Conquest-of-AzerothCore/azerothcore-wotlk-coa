CLI_DESCRIPTION = """Exercise the actual Firegut Emblem equip contract against a bounded SpellInfo.

With --spell-dbc it also checks that each breath is the proc target of a trinket aura without a weapon
requirement while the breath itself demands a weapon, which is what made the emblem silent unarmed.
"""
import argparse
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
BREATHS = {201178: 201179, 312480: 312481, 316480: 316481, 320480: 320481}
EQUIPPED_ITEM_CLASS = 68
AURA_NAME = 95
TRIGGER_SPELL = 116


def check_dbc(path):
    raw = path.read_bytes()
    count, fields, size = struct.unpack_from("<3I", raw, 4)
    wanted = set(BREATHS) | set(BREATHS.values())
    rows = {}
    for index in range(count):
        start = 20 + index * size
        sid = struct.unpack_from("<I", raw, start)[0]
        if sid in wanted:
            rows[sid] = struct.unpack_from(f"<{fields}i", raw, start)
    assert set(rows) == wanted, sorted(wanted - set(rows))
    for aura, breath in BREATHS.items():
        assert rows[aura][AURA_NAME] == 42 and rows[aura][TRIGGER_SPELL] == breath
        assert rows[aura][EQUIPPED_ITEM_CLASS] == -1
        assert rows[breath][EQUIPPED_ITEM_CLASS] == 2
    print("PASS: client breaths demand a weapon that their trinket auras do not")


def check_call_site():
    compat = (ROOT / "src/server/coa/AscensionCompat.cpp").read_text(encoding="utf-8")
    assert '#include "AscensionFiregutEmblem.h"' in compat
    assert "ApplyAscensionFiregutEmblemContract(spellInfo);" in compat


def main():
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument("--spell-dbc", type=Path)
    args = parser.parse_args()
    if args.spell_dbc:
        check_dbc(args.spell_dbc)
    check_call_site()
    source = (ROOT / "src/server/coa/AscensionFiregutEmblem.cpp").read_text(encoding="utf-8")
    source = re.sub(r"^#include.*\n", "", source, flags=re.M)
    harness = (HERE / "harness.cpp").read_text(encoding="utf-8").replace("// ACTUAL_SOURCE", source)
    tools = os.environ.get("VCToolsInstallDir")
    compiler = (str(Path(tools) / "bin/Hostx64/x64/cl.exe") if tools else
                shutil.which(os.environ.get("CXX", "cl.exe" if os.name == "nt" else "c++")))
    if not compiler:
        raise RuntimeError("Enable a C++20 compiler")
    with tempfile.TemporaryDirectory(prefix="coa-firegut-emblem-") as directory:
        out = Path(directory)
        cpp = out / "harness.cpp"
        cpp.write_text(harness, encoding="utf-8")
        exe = out / ("test.exe" if os.name == "nt" else "test")
        flags = (["/nologo", "/std:c++20", "/EHsc", "/W4", "/WX", "/utf-8", str(cpp), "/Fe" + str(exe)]
                 if Path(compiler).stem.lower() == "cl" else
                 ["-std=c++20", "-Wall", "-Wextra", "-Werror", str(cpp), "-o", str(exe)])
        subprocess.run([compiler, *flags], cwd=out, check=True)
        subprocess.run([str(exe)], cwd=out, check=True)


if __name__ == "__main__":
    main()
