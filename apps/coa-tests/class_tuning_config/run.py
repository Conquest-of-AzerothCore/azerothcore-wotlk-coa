import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def parse_conf_dist(path):
    entries = {}
    for line_no, raw_line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        line = raw_line.strip()
        if not line or line.startswith("#") or line.startswith("["):
            continue
        assert "=" in line, f"{path}:{line_no}: expected key = value"
        key, value = (part.strip() for part in line.split("=", 1))
        assert key not in entries, f"{path}:{line_no}: duplicate key {key}"
        entries[key] = value
    return entries


def verify_conf_and_dbc(dump_output):
    lines = dump_output.strip().splitlines()
    enable_key = lines[0]
    slots = []
    for line in lines[1:]:
        key, spell_id, effect_index, expected_aura = line.split("\t")
        slots.append((key, int(spell_id), int(effect_index), int(expected_aura)))

    conf_entries = parse_conf_dist(ROOT / "src/server/coa/conf/coa_class_tuning.conf.dist")
    expected_keys = {enable_key} | {key for key, _, _, _ in slots}
    assert set(conf_entries) == expected_keys, (
        f"conf.dist key mismatch: missing={sorted(expected_keys - set(conf_entries))}, "
        f"extra={sorted(set(conf_entries) - expected_keys)}"
    )
    assert conf_entries[enable_key] == "1", f"unexpected default for {enable_key}: {conf_entries[enable_key]}"
    for key, _, _, _ in slots:
        assert conf_entries[key] == "dbc", f"unexpected default for {key}: {conf_entries[key]}"

    dbc_dir = os.environ.get("COA_DBC_DIR")
    if not dbc_dir:
        return False

    spell_dbc = Path(dbc_dir) / "Spell.dbc"
    if not spell_dbc.is_file():
        raise SystemExit(f"COA_DBC_DIR is set but missing Spell.dbc: {spell_dbc}")

    sys.path.insert(0, str(ROOT / "apps/coa-dbc"))
    import inspect_dbc

    dataset = inspect_dbc.DataSet(Path(dbc_dir))
    supported_effects = {
        (spell_id, effect_index): expected_aura for _, spell_id, effect_index, expected_aura in slots
    }
    for _, spell_id, effect_index, expected_aura in slots:
        record = dataset.record("Spell", spell_id)
        fields = {item["name"]: item["value"] for item in record["fields"]}
        actual_aura = fields[f"EffectApplyAuraName[{effect_index}]"]
        assert actual_aura == expected_aura, (
            f"Spell {spell_id} E{effect_index}: expected aura {expected_aura}, got {actual_aura}"
        )
    for base in range(887000, 887091):
        for offset, expected_auras in ((0, (341, 87, 136)), (100, (322, 87))):
            spell_id = base + offset
            record = dataset.record("Spell", spell_id)
            fields = {item["name"]: item["value"] for item in record["fields"]}
            for idx, expected_aura in enumerate(expected_auras):
                if (spell_id, idx) not in supported_effects:
                    assert fields[f"EffectApplyAuraName[{idx}]"] != expected_aura, (
                        f"Spell {spell_id} E{idx} unexpectedly matches tuning aura {expected_aura}"
                    )
    return True


def main():
    compiler = shutil.which(os.environ.get("CXX", "cl.exe" if os.name == "nt" else "c++"))
    assert compiler, "A C++20 compiler is required"
    msvc = Path(compiler).name.lower() == "cl.exe"
    with tempfile.TemporaryDirectory(prefix="coa-class-tuning-config-") as directory:
        out = Path(directory)
        exe = out / "test_class_tuning_config.exe"
        source = str(HERE / "test_class_tuning_config.cpp")
        command = (
            [compiler, "/nologo", "/std:c++20", "/EHsc", "/W4", "/WX", source, "/Fe" + str(exe)]
            if msvc
            else [compiler, "-std=c++20", "-Wall", "-Wextra", "-Werror", source, "-o", str(exe)]
        )
        subprocess.run(command, cwd=out, check=True, timeout=120)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=30)
        dump = subprocess.run(
            [str(exe), "--dump-keys"], cwd=out, check=True, capture_output=True, text=True, timeout=30
        )
        dbc_checked = verify_conf_and_dbc(dump.stdout)
    if dbc_checked:
        print("PASS: class tuning config parsing, evaluation, slot mapping, conf.dist and Spell.dbc checks")
    else:
        print("PASS (policy-only, COA_DBC_DIR unset): class tuning config parsing, evaluation and conf.dist checks")


if __name__ == "__main__":
    main()
