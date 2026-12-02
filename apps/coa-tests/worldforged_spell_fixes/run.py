CLI_DESCRIPTION = """Exercise the actual Worldforged item spell fixes and the native AP stat selector.

The harness compiles ApplyWorldforgedItemSpellFixes from SpellInfoCorrections.cpp and the selector expression from
Unit.cpp. With --dbc-dir it also checks that every listed spell still carries the family, damage class, aura, base
points, tick interval and duration the fixes expect to replace, and that the attack power overrides are needed.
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
GENERIC, PRIEST, DRUID, HUNTER, SHAMAN = 0, 6, 7, 9, 11
NONE, MELEE, RANGED_CLASS = 0, 2, 3
RANGED = {**{spell: (GENERIC, MELEE) for spell in (304243, 313439, 317439, 321439)},
          **{spell: (GENERIC, RANGED_CLASS) for spell in (304070, 313102, 317102, 321102, 304113, 313186, 317186,
                                                          321186, 202024, 312521, 316521, 320521)},
          **{spell: (GENERIC, NONE) for spell in (901964, 313894, 317894, 321894)}}
MELEE_AP = {**{spell: (GENERIC, RANGED_CLASS) for spell in (303065, 312881, 316881, 320881, 304238, 313428, 317428,
                                                           321428)},
            201063: (HUNTER, RANGED_CLASS)}
ATTRIBUTES = 4
DURATION_INDEX = 40
EQUIPPED_ITEM_SUBCLASS_MASK = 69
EFFECT = 71
DIE_SIDES = 74
REAL_POINTS_PER_LEVEL = 77
BASE_POINTS = 80
AURA = 95
AMPLITUDE = 98
MISC_VALUE = 110
SPELL_FAMILY_NAME = 208
SPELL_FAMILY_FLAGS_1 = 210
DAMAGE_CLASS = 213
RANGED_WEAPON_MASK = (1 << 2) | (1 << 3) | (1 << 16) | (1 << 18) | (1 << 19)
SPELL_ATTR0_USES_RANGED_SLOT = 0x2
APPLY_AURA = 6
HEAL = 10
SUMMON = 28
BRANCH = {312430: (PRIEST, 3, 50, 3000, 70), 316430: (PRIEST, 3, 58, 3000, 78), 320430: (PRIEST, 3, 65, 3000, 85)}
ELDARA = {312272: (SHAMAN, 189, 8000), 316272: (SHAMAN, 189, 8000), 320272: (SHAMAN, 189, 8000)}
MANA = {304176: (DRUID, 24, 49, 800, 200), 313313: (DRUID, 85, 250, 0, 252), 317313: (DRUID, 85, 288, 0, 288),
        321313: (DRUID, 85, 325, 0, 328)}
MOLTENFLOW_BASE = 201111
MOLTENFLOW = {312373: (SHAMAN, 44, 13, 73), 316373: (SHAMAN, 51, 15, 84), 320373: (SHAMAN, 57, 17, 97)}
MURLOC = {304184: 1, 313330: 8, 317330: 18, 321330: 63}
MANA_DURATION = 4000
TWELVE_SECONDS = 29


def records(path, wanted):
    raw = path.read_bytes()
    count, fields, size = struct.unpack_from("<3I", raw, 4)
    rows = {}
    for index in range(count):
        start = 20 + index * size
        key = struct.unpack_from("<I", raw, start)[0]
        if key in wanted:
            rows[key] = (struct.unpack_from(f"<{fields}i", raw, start), struct.unpack_from(f"<{fields}f", raw, start))
    return rows


def check_attack_power(rows):
    for spell, (family, damage_class) in {**RANGED, **MELEE_AP}.items():
        ints, _ = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[DAMAGE_CLASS]) == (family, damage_class), spell
        ranged_weapon = ((ints[SPELL_FAMILY_NAME] == HUNTER and not ints[SPELL_FAMILY_FLAGS_1] & 0x10000000)
                         or bool(ints[EQUIPPED_ITEM_SUBCLASS_MASK] & RANGED_WEAPON_MASK)
                         or bool(ints[ATTRIBUTES] & SPELL_ATTR0_USES_RANGED_SLOT))
        native_ranged = ranged_weapon and ints[DAMAGE_CLASS] != MELEE
        assert native_ranged == (spell in MELEE_AP), spell


def check_spell_values(rows, durations):
    assert durations[TWELVE_SECONDS] == 12000, durations.get(TWELVE_SECONDS)
    for spell, (family, aura, before, amplitude, tick) in BRANCH.items():
        ints, floats = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[EFFECT], ints[AURA]) == (family, APPLY_AURA, aura), spell
        assert (ints[BASE_POINTS], ints[DIE_SIDES], ints[AMPLITUDE]) == (before, 1, amplitude), spell
        assert floats[REAL_POINTS_PER_LEVEL] == 0.0, spell
        assert tick > before + 1, spell
    base_ints, base_floats = rows[MOLTENFLOW_BASE]
    base_low = base_ints[BASE_POINTS] + 1 + int(base_floats[REAL_POINTS_PER_LEVEL] * 10)
    assert base_low == 70, base_low
    for spell, (family, before, die, low) in MOLTENFLOW.items():
        ints, floats = rows[spell]
        values = (ints[SPELL_FAMILY_NAME], ints[EFFECT], ints[BASE_POINTS], ints[DIE_SIDES])
        assert values == (family, HEAL, before, die), spell
        assert floats[REAL_POINTS_PER_LEVEL] == 0.0, spell
        assert before + 1 < base_low < low, spell
    expected_seconds = 10
    for spell, entry in MURLOC.items():
        ints, _ = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[EFFECT], durations[ints[DURATION_INDEX]]) == (0, SUMMON, 30000), spell
        assert ints[MISC_VALUE] == 304184, spell
        assert durations[entry] == expected_seconds * 1000, (spell, entry)
        expected_seconds += 5
    for spell, (family, aura, before) in ELDARA.items():
        ints, _ = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[EFFECT], ints[AURA]) == (family, APPLY_AURA, aura), spell
        assert durations[ints[DURATION_INDEX]] == before, spell
    for spell, (family, aura, before, amplitude, total) in MANA.items():
        ints, floats = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[EFFECT], ints[AURA]) == (family, APPLY_AURA, aura), spell
        values = (ints[BASE_POINTS], ints[DIE_SIDES], ints[AMPLITUDE], ints[MISC_VALUE])
        assert values == (before, 1, amplitude, 0), spell
        assert floats[REAL_POINTS_PER_LEVEL] == 0.0, spell
        assert durations[ints[DURATION_INDEX]] == MANA_DURATION, spell
        native = (MANA_DURATION // amplitude) * (before + 1) if aura == 24 else None
        assert native != total, spell


def check_dbc(directory):
    durations = {key: ints[1] for key, (ints, _) in records(directory / "SpellDuration.dbc", range(1 << 16)).items()}
    wanted = (set(RANGED) | set(MELEE_AP) | set(BRANCH) | set(ELDARA) | set(MANA) | set(MOLTENFLOW) | set(MURLOC)
              | {MOLTENFLOW_BASE})
    rows = records(directory / "Spell.dbc", wanted)
    assert set(rows) == wanted, sorted(wanted - set(rows))
    check_attack_power(rows)
    check_spell_values(rows, durations)
    print("PASS: every listed spell carries the values the Worldforged item spell fixes replace")


def fixes():
    corrections = (ROOT / "src/server/game/Spells/SpellInfoCorrections.cpp").read_text(encoding="utf-8")
    matches = re.findall(r"^static void ApplyWorldforgedItemSpellFixes\(\)\n\{\n.*?^\}\n", corrections, re.S | re.M)
    assert len(matches) == 1, len(matches)
    assert corrections.count("    ApplyWorldforgedItemSpellFixes();\n") == 1
    return matches[0]


def selector():
    unit = (ROOT / "src/server/game/Entities/Unit/Unit.cpp").read_text(encoding="utf-8")
    matches = re.findall(r"WeaponAttackType attType = \(spellProto->UseRangedAttackPowerForDamage.*?;", unit, re.S)
    assert len(matches) == 1, len(matches)
    return matches[0]


def main():
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument("--dbc-dir", type=Path)
    args = parser.parse_args()
    if args.dbc_dir:
        check_dbc(args.dbc_dir)
    harness = (HERE / "harness.cpp").read_text(encoding="utf-8")
    harness = harness.replace("// ACTUAL_SOURCE", fixes()).replace("// ACTUAL_SELECTOR", selector())
    tools = os.environ.get("VCToolsInstallDir")
    compiler = (str(Path(tools) / "bin/Hostx64/x64/cl.exe") if tools else
                shutil.which(os.environ.get("CXX", "cl.exe" if os.name == "nt" else "c++")))
    if not compiler:
        raise RuntimeError("Enable a C++20 compiler")
    with tempfile.TemporaryDirectory(prefix="coa-worldforged-spell-fixes-") as directory:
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
