CLI_DESCRIPTION = """Exercise the actual Worldforged item proc rules.

The harness compiles AscensionWorldforgedItemProcRules.cpp. With --spell-dbc it also checks the rules against the
installed spell data: each proc aura that waits for its own item's use spell triggers the effect that spell's item
describes, each consumed mark is the debuff its tier's mark proc applies, each whetstone tier marker belongs to the
tier whose damage spell the rule casts, each whetstone trinket marker belongs to the trinket whose use spell
applies the enchant the rule removes, each whetstone passive is the equip spell of the enchant the rule clears,
each crystal buff stacks its own Corrupted Essence, each Niby's Training Collar rank buffs with its own collar
spell power aura, each Blaze Runners rank burns with its own Blaze Running damage, and Spirited Shard and Heart of the
Warpwood grant the next spell of the same name.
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
NAME = 136
DESCRIPTION = 170
EFFECT = 71
AURA = 95
TRIGGER = 116
APPLY_AURA = 6
PROC_TRIGGER_SPELL = 42
REQUIRED = {202044: 202042, 312558: 312555, 316558: 316555, 320558: 320555,
            304031: 304032, 313026: 313031, 317026: 317031, 321026: 321031,
            201144: 201142, 312425: 312421, 316425: 316421, 320425: 320421}
MARK_PROCS = {202118: (202115, 202116), 312678: (312675, 312676), 316678: (316675, 316676),
              320678: (320675, 320676)}
WHETSTONE = {320474: 320476, 316474: 316476}
WHETSTONE_ENCHANTS = {201176: (201173, 1005), 312474: (312471, 25189), 316474: (316471, 25189),
                      320474: (320471, 25189)}
MISC_VALUE = 110
ENCHANT_ITEM_TEMPORARY = 54
WHETSTONE_PASSIVES = {1005: 201174, 25189: 312475}
ENCHANT_EQUIP_SPELL = 3
ESSENCE = {901981: 901973, 313918: 313919, 317918: 317919, 321918: 321919}
STACK_AMOUNT = 49
ESSENCE_STACKS = 5
SPELL_POWER_FLAT = 345
SCHOOL_DAMAGE = 2
NIBY = {202070: 202071, 312599: 312600, 316599: 316600, 320599: 320600}
BLAZE = {321801: 321802, 317801: 317802, 313801: 313802, 985804: 985805, 985803: 985805}
FOLLOW_UP = (901954, 313878, 317878, 321878, 355092, 313572, 317572, 321572)


def records(path, wanted):
    raw = path.read_bytes()
    count, fields, size, string_size = struct.unpack_from("<4I", raw, 4)
    strings = raw[20 + count * size:]
    rows = {}
    for index in range(count):
        start = 20 + index * size
        key = struct.unpack_from("<I", raw, start)[0]
        if key in wanted:
            rows[key] = struct.unpack_from(f"<{fields}I", raw, start)

    def text(offset):
        return strings[offset:strings.index(b"\0", offset)].decode("utf-8", "replace")
    return rows, text


def is_proc_trigger(row):
    return row[EFFECT] == APPLY_AURA and row[AURA] == PROC_TRIGGER_SPELL


def check_dbc(path):
    wanted = set(REQUIRED) | set(REQUIRED.values()) | set(MARK_PROCS)
    wanted |= {spell for pair in MARK_PROCS.values() for spell in pair} | set(WHETSTONE) | set(WHETSTONE.values())
    wanted |= set(ESSENCE) | set(ESSENCE.values())
    wanted |= set(WHETSTONE_ENCHANTS) | {use for use, _ in WHETSTONE_ENCHANTS.values()}
    wanted |= set(NIBY) | set(NIBY.values()) | set(BLAZE) | set(BLAZE.values())
    wanted |= set(FOLLOW_UP) | {spell + 1 for spell in FOLLOW_UP}
    rows, text = records(path, wanted)
    assert set(rows) == wanted, sorted(wanted - set(rows))
    for aura, spell in REQUIRED.items():
        assert is_proc_trigger(rows[aura]), aura
        assert rows[spell][EFFECT] in (APPLY_AURA, 2), spell
    for proc, (mark_proc, mark) in MARK_PROCS.items():
        assert is_proc_trigger(rows[proc]) and is_proc_trigger(rows[mark_proc]), proc
        assert rows[mark_proc][TRIGGER] == mark, proc
    for marker, damage in WHETSTONE.items():
        assert is_proc_trigger(rows[marker]) and rows[marker][TRIGGER] == damage, marker
        assert "spellid_2" in text(rows[marker][NAME]), marker
    for marker, (use, enchant) in WHETSTONE_ENCHANTS.items():
        assert is_proc_trigger(rows[marker]) and "spellid_2" in text(rows[marker][NAME]), marker
        assert (rows[use][EFFECT], rows[use][MISC_VALUE]) == (ENCHANT_ITEM_TEMPORARY, enchant), use
    for use, essence in ESSENCE.items():
        assert (rows[use][EFFECT + 1], rows[use][AURA + 1], rows[use][TRIGGER + 1]) == (
            APPLY_AURA, PROC_TRIGGER_SPELL, essence), use
        assert rows[essence][STACK_AMOUNT] == ESSENCE_STACKS, essence
    for collar, buff in NIBY.items():
        assert text(rows[collar][NAME]).startswith("Niby's Training Collar"), collar
        assert (rows[buff][EFFECT], rows[buff][AURA]) == (APPLY_AURA, SPELL_POWER_FLAT), buff
    for boots, damage in BLAZE.items():
        assert text(rows[boots][NAME]) == "Blaze Runners", boots
        assert text(rows[damage][NAME]) == "Blaze Running" and rows[damage][EFFECT] == SCHOOL_DAMAGE, damage
    for spell in FOLLOW_UP:
        assert text(rows[spell][NAME]) == text(rows[spell + 1][NAME]), spell
    enchants = path.with_name("SpellItemEnchantment.dbc").read_bytes()
    count, fields, size = struct.unpack_from("<3I", enchants, 4)
    found = {}
    for index in range(count):
        row = struct.unpack_from(f"<{fields}I", enchants, 20 + index * size)
        if row[0] in WHETSTONE_PASSIVES:
            found[row[0]] = (row[2], row[11])
    assert found == {enchant: (ENCHANT_EQUIP_SPELL, passive) for enchant, passive in WHETSTONE_PASSIVES.items()}, found
    print("PASS: every Worldforged item proc rule matches the installed spell data")


def check_registration():
    loader = (ROOT / "src/server/coa/CoAScriptLoader.cpp").read_text(encoding="utf-8")
    assert loader.count("AddSC_AscensionWorldforgedItemProcs();") == 2


def main():
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument("--spell-dbc", type=Path)
    args = parser.parse_args()
    if args.spell_dbc:
        check_dbc(args.spell_dbc)
    check_registration()
    strip = re.compile(r"^#(include|ifndef|define|endif).*\n", re.M)
    header = strip.sub("", (ROOT / "src/server/coa/AscensionWorldforgedItemProcRules.h").read_text(encoding="utf-8"))
    source = strip.sub("", (ROOT / "src/server/coa/AscensionWorldforgedItemProcRules.cpp").read_text(encoding="utf-8"))
    harness = (HERE / "harness.cpp").read_text(encoding="utf-8")
    harness = harness.replace("// ACTUAL_HEADER", header).replace("// ACTUAL_SOURCE", source)
    tools = os.environ.get("VCToolsInstallDir")
    compiler = (str(Path(tools) / "bin/Hostx64/x64/cl.exe") if tools else
                shutil.which(os.environ.get("CXX", "cl.exe" if os.name == "nt" else "c++")))
    if not compiler:
        raise RuntimeError("Enable a C++20 compiler")
    with tempfile.TemporaryDirectory(prefix="coa-worldforged-item-procs-") as directory:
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
