CLI_DESCRIPTION = """Exercise the actual Worldforged item spell fixes and the native AP stat selector.

The harness compiles AscensionWorldforgedSpellContracts.cpp, which the Worldforged item proc script applies from the
spell custom attribute hook, and the selector expression from Unit.cpp. With --dbc-dir it also checks that every
listed spell still carries the family, damage class, aura, base points, tick interval and duration the contracts
expect to replace, that the attack power overrides are needed, and that each spell ends on the attack power its
tooltip names ($RAP ranged, $AP melee) unless it is a listed ranged-weapon override.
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
          **{spell: (GENERIC, NONE) for spell in (901964, 313894, 317894, 321894, 313289, 317289, 321289)}}
NATIVE_RANGED = {spell: (GENERIC, RANGED_CLASS) for spell in (304238, 313428, 317428, 321428)}
FIERY_CHARGE = {201063: (HUNTER, RANGED_CLASS)}
FIERY_CHARGE_TIERS = {spell: (HUNTER, MELEE) for spell in (312303, 316303, 320303)}
CLOAK_THORNS = {spell: (GENERIC, RANGED_CLASS) for spell in (303065, 312881, 316881, 320881)}
EQUIPPED_ITEM_CLASS = 68
TOOLTIP_SOURCE = {313289: 313288, 317289: 317288, 321289: 321288, 304113: 304116, 313186: 313185, 317186: 317185,
                  321186: 321185, 201063: 201062}
RANGED_DESPITE_AP_TOOLTIP = {304243, 313439, 317439, 321439, 304113, 304238}
DESCRIPTION = 170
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
SCHOOL_DAMAGE = 2
HEAL = 10
ARCANE_BOLT = {901964: 29, 313894: 29, 317894: 29, 321894: 29}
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
    strings = raw[20 + count * size:]
    rows = {}
    for index in range(count):
        start = 20 + index * size
        key = struct.unpack_from("<I", raw, start)[0]
        if key in wanted:
            ints = struct.unpack_from(f"<{fields}i", raw, start)
            offset = ints[DESCRIPTION] if fields > DESCRIPTION else 0
            text = strings[offset:strings.index(b"\0", offset)].decode("utf-8", "replace") if offset else ""
            rows[key] = (ints, struct.unpack_from(f"<{fields}f", raw, start), text)
    return rows


def tooltip_attack_power(text):
    return {token.upper() for token in re.findall(r"\$(rap|ap)(?![a-z])", text, re.I)}


def check_attack_power(rows):
    for spell, (family, damage_class) in FIERY_CHARGE_TIERS.items():
        ints, _, _ = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[DAMAGE_CLASS]) == (family, damage_class), spell
    for spell, (family, damage_class) in {**RANGED, **NATIVE_RANGED, **CLOAK_THORNS, **FIERY_CHARGE}.items():
        ints, _, _ = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[DAMAGE_CLASS]) == (family, damage_class), spell
        ranged_weapon = ((ints[SPELL_FAMILY_NAME] == HUNTER and not ints[SPELL_FAMILY_FLAGS_1] & 0x10000000)
                         or bool(ints[EQUIPPED_ITEM_SUBCLASS_MASK] & RANGED_WEAPON_MASK)
                         or bool(ints[ATTRIBUTES] & SPELL_ATTR0_USES_RANGED_SLOT))
        native_ranged = ranged_weapon and ints[DAMAGE_CLASS] != MELEE
        assert native_ranged == (spell not in RANGED), spell
        if spell in CLOAK_THORNS:
            assert ints[EQUIPPED_ITEM_CLASS] == -1 and not ints[ATTRIBUTES] & SPELL_ATTR0_USES_RANGED_SLOT, spell
            assert ints[EQUIPPED_ITEM_SUBCLASS_MASK] & RANGED_WEAPON_MASK, spell
        tokens = tooltip_attack_power(rows[TOOLTIP_SOURCE.get(spell, spell)][2])
        if spell in RANGED_DESPITE_AP_TOOLTIP:
            assert tokens == {"AP"}, (spell, tokens)
        elif tokens:
            assert tokens == ({"AP"} if spell in CLOAK_THORNS or spell in FIERY_CHARGE else {"RAP"}), (spell, tokens)


def check_spell_values(rows, durations):
    assert durations[TWELVE_SECONDS] == 12000, durations.get(TWELVE_SECONDS)
    for spell, before in ARCANE_BOLT.items():
        ints, floats, _ = rows[spell]
        values = (ints[SPELL_FAMILY_NAME], ints[EFFECT], ints[BASE_POINTS], ints[DIE_SIDES])
        assert values == (GENERIC, SCHOOL_DAMAGE, before, 1), spell
        assert floats[REAL_POINTS_PER_LEVEL] == 0.0, spell
    for spell, (family, aura, before, amplitude, tick) in BRANCH.items():
        ints, floats, _ = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[EFFECT], ints[AURA]) == (family, APPLY_AURA, aura), spell
        assert (ints[BASE_POINTS], ints[DIE_SIDES], ints[AMPLITUDE]) == (before, 1, amplitude), spell
        assert floats[REAL_POINTS_PER_LEVEL] == 0.0, spell
        assert tick > before + 1, spell
    base_ints, base_floats, _ = rows[MOLTENFLOW_BASE]
    base_low = base_ints[BASE_POINTS] + 1 + int(base_floats[REAL_POINTS_PER_LEVEL] * 10)
    assert base_low == 70, base_low
    for spell, (family, before, die, low) in MOLTENFLOW.items():
        ints, floats, _ = rows[spell]
        values = (ints[SPELL_FAMILY_NAME], ints[EFFECT], ints[BASE_POINTS], ints[DIE_SIDES])
        assert values == (family, HEAL, before, die), spell
        assert floats[REAL_POINTS_PER_LEVEL] == 0.0, spell
        assert before + 1 < base_low < low, spell
    expected_seconds = 10
    for spell, entry in MURLOC.items():
        ints, _, _ = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[EFFECT], durations[ints[DURATION_INDEX]]) == (0, SUMMON, 30000), spell
        assert ints[MISC_VALUE] == 304184, spell
        assert durations[entry] == expected_seconds * 1000, (spell, entry)
        expected_seconds += 5
    for spell, (family, aura, before) in ELDARA.items():
        ints, _, _ = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[EFFECT], ints[AURA]) == (family, APPLY_AURA, aura), spell
        assert durations[ints[DURATION_INDEX]] == before, spell
    for spell, (family, aura, before, amplitude, total) in MANA.items():
        ints, floats, _ = rows[spell]
        assert (ints[SPELL_FAMILY_NAME], ints[EFFECT], ints[AURA]) == (family, APPLY_AURA, aura), spell
        values = (ints[BASE_POINTS], ints[DIE_SIDES], ints[AMPLITUDE], ints[MISC_VALUE])
        assert values == (before, 1, amplitude, 0), spell
        assert floats[REAL_POINTS_PER_LEVEL] == 0.0, spell
        assert durations[ints[DURATION_INDEX]] == MANA_DURATION, spell
        native = (MANA_DURATION // amplitude) * (before + 1) if aura == 24 else None
        assert native != total, spell


def check_dbc(directory):
    durations = {key: ints[1]
                 for key, (ints, _, _) in records(directory / "SpellDuration.dbc", range(1 << 16)).items()}
    wanted = (set(RANGED) | set(NATIVE_RANGED) | set(CLOAK_THORNS) | set(FIERY_CHARGE) | set(FIERY_CHARGE_TIERS)
              | set(TOOLTIP_SOURCE.values()) | set(BRANCH)
              | set(ELDARA) | set(MANA) | set(MOLTENFLOW) | set(MURLOC) | set(ARCANE_BOLT) | {MOLTENFLOW_BASE})
    rows = records(directory / "Spell.dbc", wanted)
    assert set(rows) == wanted, sorted(wanted - set(rows))
    check_attack_power(rows)
    check_spell_values(rows, durations)
    print("PASS: every listed spell carries the values the Worldforged item spell fixes replace")


def fixes():
    procs = (ROOT / "src/server/coa/AscensionWorldforgedItemProcs.cpp").read_text(encoding="utf-8")
    assert procs.count("ApplyWorldforgedItemSpellContracts(spellInfo);") == 1
    assert "GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR" in procs and "new worldforged_item_spell_contracts();" in procs
    source = (ROOT / "src/server/coa/AscensionWorldforgedSpellContracts.cpp").read_text(encoding="utf-8")
    return re.sub(r"^#include.*\n", "", source, flags=re.M)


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
