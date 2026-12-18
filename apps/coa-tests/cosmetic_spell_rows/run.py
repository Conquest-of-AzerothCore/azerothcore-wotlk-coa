CLI_DESCRIPTION = """Check the wardrobe cosmetic rows the server corrects at login.

Compiles the cosmetic spell methods of AscensionCompat.cpp against the client DBC set the server loads (--dbc-dir)
and checks that a row is re-sent only when its display spell does not exist, that it then names the spell the server
applies when the cosmetic is worn, and that every other field and the display type stay the client's own. Cuckoo's
spell is read from the world update that adds it.
No database, server build or game client is needed.
"""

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
from coa_talent_catalog import STUBS  # noqa: E402
from client_data import dbc_dir  # noqa: E402

method = runpy.run_path(str(HERE.parent / "client_compat/run.py"))["method"]
COMPAT = ROOT / "src/server/coa/AscensionCompat.cpp"
CUCKOO = ROOT / "data/sql/updates/pending_db_world/rev_20261217_10_coa_cuckoo_cosmetic_spell.sql"

MAIN = r"""
#include "Define.h"
#include "ClientDBC.h"
#include "DBCStores.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

enum { EFFECT_0, EFFECT_1, EFFECT_2 };
constexpr uint32 SPELL_EFFECT_APPLY_AURA = 6;
constexpr uint32 SPELL_EFFECT_TRIGGER_SPELL = 64;
constexpr uint32 SPELL_AURA_DUMMY = 4;
constexpr uint32 SPELL_AURA_PROC_TRIGGER_SPELL = 42;
constexpr uint32 SPELL_AURA_MOD_SCALE = 61;

struct SpellEffectInfo
{
    uint32 Effect = 0;
    uint32 ApplyAuraName = 0;
    uint32 TriggerSpell = 0;
    bool IsAura() const { return Effect == SPELL_EFFECT_APPLY_AURA; }
};

struct SpellInfo
{
    std::array<SpellEffectInfo, 3> Effects;
};

struct SpellMgr
{
    std::unordered_map<uint32, SpellInfo> Spells;
    SpellInfo const* GetSpellInfo(uint32 id) const
    {
        auto const spell = Spells.find(id);
        return spell == Spells.end() ? nullptr : &spell->second;
    }
} spellMgr;
SpellMgr* sSpellMgr = &spellMgr;

struct Player
{
    std::map<uint32, std::pair<std::array<uint32, 17>, std::string>> Rows;
};

struct Collection
{
    std::map<std::string, std::vector<std::array<uint32, 17>>> _cosmeticSpellPatches;

    static void SendAppearancePatches(Player* player, std::vector<std::array<uint32, 17>> const& rows,
        char const* displayType)
    {
        for (auto const& row : rows)
            player->Rows[row[0]] = {row, displayType};
    }

    // ACTUAL_METHODS
};

namespace
{
int failures = 0;
void Check(bool value, char const* name)
{
    failures += !value;
    std::printf("%s: %s\n", value ? "PASS" : "FAIL", name);
}
}

int main(int, char** argv)
{
    DbcDirectory = std::string(argv[1]) + "/";
    ClientDBC spells, appearances;
    Check(spells.Load(GetClientDBCPath("Spell.dbc"), 119) && appearances.Load(GetClientDBCPath("Appearances.dbc"), 17),
        "Spell and Appearances load");
    for (uint32 row = 0; row < spells.GetRecordCount(); ++row)
    {
        ClientDBC::Record const record = spells.GetRecord(row);
        SpellInfo& spell = spellMgr.Spells[record.GetUInt32(0)];
        for (uint32 effect = 0; effect < spell.Effects.size(); ++effect)
            spell.Effects[effect] = {record.GetUInt32(71 + effect), record.GetUInt32(95 + effect),
                record.GetUInt32(116 + effect)};
    }

    uint32 const cuckoo = std::strtoul(argv[2], nullptr, 10);
    Check(!spellMgr.GetSpellInfo(cuckoo), "the client has no record of Cuckoo's spell");
    spellMgr.Spells[cuckoo].Effects[0] = {uint32(std::strtoul(argv[3], nullptr, 10)),
        uint32(std::strtoul(argv[4], nullptr, 10)), 0};

    Collection collection;
    Player player;
    std::map<uint32, uint32> worn;
    std::map<uint32, uint32> clientRows;
    for (uint32 row = 0; row < appearances.GetRecordCount(); ++row)
    {
        ClientDBC::Record const record = appearances.GetRecord(row);
        if (!Collection::IsCosmeticCategory(record.GetUInt32(5)))
            continue;
        uint32 const id = record.GetUInt32(0);
        clientRows[id] = row;
        worn[id] = Collection::ResolveCosmeticSpell(id, record.GetUInt32(3), record.GetUInt32(8));
        collection.AddCosmeticSpellPatch(record, worn[id]);
    }
    collection.SendCosmeticSpellPatches(&player);

    std::map<uint32, uint32> sent;
    bool onlyTheSpell = true, ownType = true;
    for (auto const& [id, patch] : player.Rows)
    {
        sent[id] = patch.first[3];
        ClientDBC::Record const record = appearances.GetRecord(clientRows[id]);
        for (uint32 field = 0; field < patch.first.size(); ++field)
            if (field != 2 && field != 3)
                onlyTheSpell = onlyTheSpell && patch.first[field] == record.GetUInt32(field);
        ownType = ownType && patch.second == record.GetString(2);
        std::printf("  row %u: spell %u -> %u, %s\n", id, record.GetUInt32(3), patch.first[3], patch.second.c_str());
    }
    std::map<uint32, uint32> const expected = {{1801, 1131816}, {1802, 1131817}, {2714, 985235}, {42965, 935566}};
    Check(sent == expected, "only the four backpacks that name a missing spell are re-sent, with their item's spell");
    Check(onlyTheSpell, "every other field keeps the client's value");
    Check(ownType, "every row keeps its own display type");
    Check(worn[2992] == cuckoo, "Cuckoo wears its own spell");
    Check(!worn[51444] && !worn[52428], "the two appearances without a spell stay disabled");
    return failures ? 1 : 0;
}
"""


def cuckoo_spell():
    text = CUCKOO.read_text(encoding="utf-8")
    columns, values = re.search(r"INSERT INTO `spell_dbc` \(([^)]+)\)\s*VALUES\s*\((.+)\);", text, re.S).groups()
    row = dict(zip(re.findall(r"`(\w+)`", columns), (value.strip() for value in values.split(",")), strict=True))
    return [row["ID"], row["Effect_1"], row["EffectAura_1"]]


def main():
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument("--dbc-dir", type=Path)
    args = parser.parse_args()
    args.dbc_dir = args.dbc_dir or dbc_dir()

    service = method(COMPAT.read_text(encoding="utf-8"), "class AscensionCollectionService")
    assert "AddCosmeticSpellPatch(record, appearance.CosmeticSpell);" in method(service, "bool LoadClientData()")
    assert "SendCosmeticSpellPatches(player);" in method(service, "void OnPlayerLogin(")
    methods = "\n\n".join(method(service, signature) for signature in (
        "static bool IsCosmeticCategory(", "static uint32 ResolveCosmeticSpell(", "void AddCosmeticSpellPatch(",
        "void SendCosmeticSpellPatches("))

    compiler = shutil.which(os.environ.get("CXX", "cl.exe" if os.name == "nt" else "c++"))
    assert compiler, "Enable a C++20 compiler (VS Developer PowerShell on Windows)."
    with tempfile.TemporaryDirectory(prefix="coa-cosmetic-spell-rows-") as directory:
        out = Path(directory)
        for name, text in STUBS.items():
            (out / name).write_text(text, encoding="utf-8")
        (out / "main.cpp").write_text(MAIN.replace("// ACTUAL_METHODS", methods), encoding="utf-8")
        includes = [out, ROOT / "src/server/shared/DataStores", ROOT / "src/common"]
        sources = [out / "main.cpp", ROOT / "src/server/shared/DataStores/ClientDBC.cpp"]
        executable = out / ("rows.exe" if os.name == "nt" else "rows")
        if Path(compiler).stem.lower() == "cl":
            flags = ["/nologo", "/std:c++20", "/EHsc", "/utf-8", "/D_CRT_SECURE_NO_WARNINGS",
                     *["/I" + str(p) for p in includes], *map(str, sources), "/Fe" + str(executable)]
        else:
            flags = ["-std=c++20", "-Wall", "-Wextra", *["-I" + str(p) for p in includes], *map(str, sources),
                     "-o", str(executable)]
        build = subprocess.run([compiler, *flags], cwd=out, capture_output=True, text=True, errors="replace")
        if build.returncode:
            raise SystemExit("Cosmetic spell row harness did not compile:\n" + build.stdout + build.stderr)
        result = subprocess.run([str(executable), str(args.dbc_dir.resolve()), *cuckoo_spell()], text=True)
        raise SystemExit(result.returncode)


if __name__ == "__main__":
    main()
