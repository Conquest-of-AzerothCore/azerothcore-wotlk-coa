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

method = runpy.run_path(str(HERE.parent / "client_compat/run.py"))["method"]


def normalize(text):
    return re.sub(r"\s+", " ", text).strip()


def check_invariants(source):
    sync_fn = normalize(method(source, "uint32 SynchronizeProgression("))
    set_rank_fn = normalize(method(source, "bool SetTalentRank("))
    reset_paid_fn = normalize(method(source, "uint32 ResetPaidTalents("))
    restore_fn = normalize(method(source, "uint32 RestoreBuilds("))
    switch_fn = normalize(method(source, "bool SwitchSpecialization("))
    upload_fn = normalize(method(source, "bool ApplyKnownEntriesUpload("))
    forget_fn = normalize(method(source, "uint32 ForgetAscensionClassTalents("))
    startup_fn = normalize(method(source, "void OnStartup("))
    forgot_fn = normalize(method(source, "void OnPlayerForgotSpell("))

    assert "ProgressionBatchScope batch(*this, player, false);" in sync_fn
    assert "batch.Flush();" in sync_fn
    assert "if (!inBatch) StorePurchasedRanks(player);" in set_rank_fn
    assert "if (!inBatch) SynchronizeProgression(player);" in set_rank_fn
    assert "ProgressionBatchScope batch(*this, player, true);" in reset_paid_fn
    assert "bool const nested = IsBatchActiveFor(player);" in restore_fn
    assert "if (!picks.empty() && !nested) StorePurchasedRanks(player);" in restore_fn
    assert "SetTalentRank(player, *entry, rank, error, true, true)" in restore_fn
    assert ("AscensionClassService::ProgressionBatchScope "
            "batch(AscensionClassService::Instance(), player, false);") in forget_fn
    assert startup_fn.index("LoadCoATalentData();") < startup_fn.index("WarmupProgressionTables();")

    assert "if (!previousSpecialization && restoreStoredBuild) StorePurchasedRanks(player);" in switch_fn
    assert "if (nestedBatch && deferredCompletion)" in switch_fn
    assert "deferredCompletion->hasFirstActivationLog = true;" in switch_fn
    assert "deferredCompletion->hasBarSpells = true;" in switch_fn

    assert "entry->SpecId != 0 ||" in upload_fn
    assert "SharedPaidEntries().contains(entry->EntryId)" in upload_fn
    assert "ownerItr->second != 1" in upload_fn
    noop_prefix = ("if (!switching && !activeSpecMissing && changes.empty() && removed.empty()) "
                   "{ if (player->GetLevel() == 1 || std::none_of(")
    assert noop_prefix in upload_fn
    assert "MissingAutomaticTalentSpell(player, *entry, activeSpecialization) != 0;" in upload_fn
    assert upload_fn.index(noop_prefix) < upload_fn.index(
        "if (!changes.empty() && (!switching || activeSpecMissing)) StorePurchasedRanks(player);")
    assert "if (!changes.empty() && (!switching || activeSpecMissing)) StorePurchasedRanks(player);" in upload_fn
    assert "batch.CancelProgressionSync();" in upload_fn
    assert "if (deferredCompletion.hasFirstActivationLog)" in upload_fn
    assert upload_fn.index("batch.Flush();") < upload_fn.index("AscensionRemovedSpellActionBars::Reconcile")
    assert upload_fn.index("AscensionRemovedSpellActionBars::Reconcile") < upload_fn.index("RestoreBarButtons")
    assert "if (batch && !service.IsReplacementOriginalSpell(spellId))" in forgot_fn


def build_cpp(source):
    script_body = method(source, "class AscensionCompatPlayerScript")
    learn_fn = method(script_body, "void OnPlayerLearnSpell(")
    forgot_fn = method(script_body, "void OnPlayerForgotSpell(")

    return "\n".join([
        "#include <algorithm>",
        "#include <array>",
        "#include <cassert>",
        "#include <cstdint>",
        "#include <exception>",
        "#include <map>",
        "#include <mutex>",
        "#include <set>",
        "#include <stdexcept>",
        "#include <unordered_map>",
        "#include <unordered_set>",
        "#include <vector>",
        "",
        "using uint8 = std::uint8_t;",
        "using uint32 = std::uint32_t;",
        "constexpr uint8 MAX_CLASSES = 33;",
        "#define LOG_ERROR(...) ((void)0)",
        "",
        "struct Guid { uint32 value = 0; uint32 GetCounter() const { return value; } };",
        "struct Player",
        "{",
        "    Guid guid{1};",
        "    uint8 cls = 20;",
        "    std::unordered_set<uint32> spells;",
        "    std::unordered_map<uint32, uint32> tempReplacements;",
        "    Guid GetGUID() const { return guid; }",
        "    uint8 getClass() const { return cls; }",
        "    bool HasSpell(uint32 id) const { return spells.contains(id); }",
        "    void SetTemporarySpellReplacement(uint32 a, uint32 b) { tempReplacements[a] = b; }",
        "};",
        "struct SpellMgr",
        "{",
        "    std::unordered_map<uint32, uint32> roots;",
        "    uint32 GetFirstSpellInChain(uint32 id) const",
        "    {",
        "        auto const itr = roots.find(id);",
        "        return itr != roots.end() ? itr->second : id;",
        "    }",
        "} spellMgr;",
        "SpellMgr* sSpellMgr = &spellMgr;",
        "bool IsAscensionCustomClass(Player const* p) { return p && p->cls >= 12 && p->cls < MAX_CLASSES; }",
        "namespace AscensionWildcard",
        "{",
        "    constexpr std::array<uint32, 1> SPECIALIZATION_SWAP_SPELLS = { 979993 };",
        "    bool IsWildcardHero(Player const*) { return false; }",
        "}",
        "namespace AscensionCompatConfig { constexpr uint32 ENABLED = 0; }",
        "struct CompatConfig",
        "{",
        "    bool enabled = true;",
        "    template<typename T> T GetConfigValue(uint32) const { return enabled; }",
        "} ascensionCompatConfig;",
        "",
        "namespace AscensionCompatData",
        "{",
        "    struct CoASelectableFreeEntry { uint32 EntryId; uint32 GroupId; };",
        "    struct CoATalentEntry",
        "    {",
        "        uint32 EntryId;",
        "        uint8 ClassId;",
        "        uint32 SpecId;",
        "        uint32 TabAEInvestment;",
        "        uint32 TabTEInvestment;",
        "        uint32 AECost;",
        "        uint32 TECost;",
        "        uint8 RequiredLevel;",
        "        uint32 SpellCount;",
        "        std::array<uint32, 3> SpellIds;",
        "        bool Talent;",
        "    };",
        "    struct ClassSpell { uint8 ClassId; uint32 SpellId; uint8 RequiredLevel; };",
        "    struct TaughtAbility { uint8 ClassId; uint32 SpecId; uint8 RequiredLevel;",
        "        uint32 ParentSpellId; uint32 SpellId; };",
        "    struct ReplacementRank { uint32 SpellId; uint8 RequiredLevel; };",
        "    struct TalentReplacement",
        "    {",
        "        uint8 ClassId;",
        "        uint32 SpecId;",
        "        uint32 ParentSpellId;",
        "        uint32 OriginalSpellId;",
        "        std::vector<ReplacementRank> Ranks;",
        "        bool RequiresAura;",
        "        uint8 MinAuraStacks;",
        "    };",
        "    struct ProficiencyDefinition { uint32 SpellId; bool ScalesWithLevel; uint16_t SkillId; };",
        "    struct TalentProficiency { uint8 ClassId; uint32 ProficiencySpellId; uint32 TalentSpellId; };",
        "    std::vector<CoASelectableFreeEntry> CoASelectableFreeEntries;",
        "    std::vector<CoATalentEntry> CoATalentEntries;",
        "    std::vector<ClassSpell> ClassSpells;",
        "    std::vector<ClassSpell> LegacyGeneratedClassSpells;",
        "    std::vector<ClassSpell> UnresolvedTrainerSpells;",
        "    std::vector<TaughtAbility> TaughtAbilities;",
        "    std::vector<TalentReplacement> TalentReplacements;",
        "    std::vector<ProficiencyDefinition> ProficiencyDefinitions;",
        "    std::vector<TalentProficiency> TalentProficiencies;",
        "}",
        "namespace AscensionLiveBaseline",
        "{",
        "    struct Spell { uint8 ClassId; uint8 RaceId; uint32 SpellId; };",
        "    struct Proficiency { uint8 ClassId; uint32 SpellId; };",
        "    std::vector<Spell> Spells;",
        "    std::vector<Proficiency> Proficiencies;",
        "}",
        "namespace AscensionProgression",
        "{",
        "    struct Rank { uint8 ClassId; uint8 RequiredLevel; uint32 FirstSpellId; uint32 SpellId; };",
        "    std::vector<Rank> Ranks;",
        "}",
        "",
        "struct TestCounters",
        "{",
        "    uint32 syncProg = 0;",
        "    uint32 taught = 0;",
        "    uint32 replacements = 0;",
        "    uint32 proficiencies = 0;",
        "    uint32 echoes = 0;",
        "    uint32 fists = 0;",
        "    uint32 primalist = 0;",
        "    uint32 swapSlots = 0;",
        "    uint32 recipes = 0;",
        "    bool throwOnSyncProg = false;",
        "    bool throwOnProficiency = false;",
        "} g_counters;",
        "",
        "void SynchronizeAscensionRunemasterEchoes(Player*, uint32) { ++g_counters.echoes; }",
        "void RemoveAscensionPrimalistWeapons(Player*) { ++g_counters.primalist; }",
        "struct AscensionDisplayPatchService",
        "{",
        "    static AscensionDisplayPatchService& Instance() { static AscensionDisplayPatchService s; return s; }",
        "    void SendLearnedRecipeItemRows(Player*, uint32) { ++g_counters.recipes; }",
        "};",
        "",
        "class AscensionClassService",
        "{",
        "public:",
        method(source, "struct ClassProgressionIndex\n") + ";",
        method(source, "struct ProgressionTables\n") + ";",
        method(source, "struct ActiveBatch\n") + ";",
        method(source, "struct DeferredSwitchCompletion\n") + ";",
        method(source, "class ProgressionBatchScope\n") + ";",
        method(source, "static AscensionClassService& Instance()"),
        method(source, "static ProgressionTables const& GetProgressionTables()"),
        method(source, "void WarmupProgressionTables() const"),
        method(source, "static ClassProgressionIndex const* ClassIndex("),
        method(source, "ActiveBatch* ActiveBatchFor("),
        method(source, "bool IsBatchActiveFor("),
        method(source, "bool AffectsTaughtAbilities("),
        method(source, "bool AffectsTalentReplacements("),
        method(source, "bool IsReplacementOriginalSpell("),
        method(source, "bool AffectsProficiencies("),
        "    uint32 GetActiveSpecialization(Player const*) const { return 1; }",
        "    void SendActiveSlot(Player*) { ++g_counters.swapSlots; }",
        "    static void ReconcileRunemasterFists(Player*, uint32) { ++g_counters.fists; }",
        "    uint32 SynchronizeProgression(Player*)",
        "    {",
        "        ++g_counters.syncProg;",
        "        if (g_counters.throwOnSyncProg)",
        "            throw std::runtime_error(\"boom in syncProg\");",
        "        return 3;",
        "    }",
        "    uint32 SynchronizeTaughtAbilities(Player*, bool = false) { ++g_counters.taught; return 1; }",
        "    uint32 SynchronizeTalentReplacements(Player*) { ++g_counters.replacements; return 1; }",
        "    void SynchronizeProficiencies(Player*)",
        "    {",
        "        ++g_counters.proficiencies;",
        "        if (g_counters.throwOnProficiency)",
        "            throw std::runtime_error(\"boom in proficiencies\");",
        "    }",
        "private:",
        method(source, "static ActiveBatch*& ActiveBatchSlot()"),
        method(source, "static ProgressionTables BuildProgressionTables()"),
        "};",
        method(source, "inline AscensionClassService::ProgressionBatchScope::ProgressionBatchScope("),
        method(source, "inline AscensionClassService::ProgressionBatchScope::~ProgressionBatchScope()"),
        method(source, "inline void AscensionClassService::ProgressionBatchScope::CancelProgressionSync()"),
        method(source, "inline uint32 AscensionClassService::ProgressionBatchScope::Flush()"),
        "",
        "struct PlayerScriptBase",
        "{",
        "    virtual ~PlayerScriptBase() = default;",
        "    virtual void OnPlayerLearnSpell(Player*, uint32) = 0;",
        "    virtual void OnPlayerForgotSpell(Player*, uint32) = 0;",
        "};",
        "struct ScriptHarness : public PlayerScriptBase",
        "{",
        learn_fn,
        forgot_fn,
        "};",
        "",
        "void PopulateTables()",
        "{",
        "    AscensionCompatData::CoASelectableFreeEntries = {",
        "        { 102, 7 },",
        "        { 102, 99 },",
        "    };",
        "    AscensionCompatData::CoATalentEntries = {",
        "        { 100, 20, 0, 0, 0, 1, 0, 1, 3, { 5001, 5002, 5001 }, true },",
        "        { 101, 20, 0, 0, 0, 0, 0, 10, 1, { 5003, 0, 0 }, false },",
        "        { 102, 20, 0, 0, 0, 0, 0, 1, 1, { 5004, 0, 0 }, true },",
        "        { 103, 20, 25, 0, 0, 1, 0, 10, 2, { 5001, 5005, 0 }, true },",
        "        { 999, MAX_CLASSES, 0, 0, 0, 1, 0, 1, 1, { 9001, 0, 0 }, true },",
        "        { 998, MAX_CLASSES, 0, 0, 0, 1, 0, 1, 1, { 9001, 0, 0 }, true },",
        "    };",
        "    AscensionProgression::Ranks = {",
        "        { 20, 14, 7000, 7001 },",
        "        { 20, 40, 7000, 7001 },",
        "        { MAX_CLASSES, 10, 9000, 9002 },",
        "    };",
        "    AscensionCompatData::TaughtAbilities = {",
        "        { 20, 25, 1, 6100, 6101 },",
        "    };",
        "    AscensionCompatData::TalentReplacements = {",
        "        { 20, 25, 6200, 6300, { { 6301, 1 } }, false, 0 },",
        "    };",
        "    spellMgr.roots[6300] = 6300;",
        "    spellMgr.roots[6302] = 6300;",
        "    AscensionCompatData::ProficiencyDefinitions = { { 6400, false, 0 } };",
        "    AscensionCompatData::TalentProficiencies = { { 20, 6400, 5005 } };",
        "    AscensionLiveBaseline::Proficiencies = { { 20, 6401 } };",
        "}",
        "",
        "int main()",
        "{",
        "    PopulateTables();",
        "    auto& service = AscensionClassService::Instance();",
        "    service.WarmupProgressionTables();",
        "    ScriptHarness hooks;",
        "",
        "    auto const& tables = AscensionClassService::GetProgressionTables();",
        "    auto const* cls = AscensionClassService::ClassIndex(20);",
        "    assert(cls != nullptr);",
        "    assert(AscensionClassService::ClassIndex(MAX_CLASSES) == nullptr);",
        "    assert(cls->allTalents.size() == 4);",
        "    assert(cls->paidTalents.size() == 2);",
        "    assert(cls->automaticTalents.size() == 1 && cls->automaticTalents[0]->EntryId == 101);",
        "    assert(cls->selectableFreeTalents.size() == 1 && cls->selectableFreeTalents[0]->EntryId == 102);",
        "    assert(cls->spellOwnerCount.at(5001) == 2);",
        "    assert(cls->spellOwnerCount.at(5002) == 1);",
        "    assert(cls->spellOwnerCount.at(5005) == 1);",
        "    assert(tables.sharedPaidEntries.contains(100) && tables.sharedPaidEntries.contains(103));",
        "    assert(tables.sharedPaidEntries.contains(998) && tables.sharedPaidEntries.contains(999));",
        "    assert(tables.selectableFreeGroupByEntry.at(102) == 7);",
        "    assert(tables.rankRequiredLevelBySpell.at(7001) == 14);",
        "    assert(tables.rankRequiredLevelBySpell.at(9002) == 10);",
        "    assert(cls->baselineProficiencies.contains(6401));",
        "    assert(cls->talentProficienciesByProficiency.at(6400).size() == 1);",
        "",
        "    Player p1;",
        "    p1.guid.value = 1;",
        "    Player p2;",
        "    p2.guid.value = 2;",
        "",
        "    hooks.OnPlayerLearnSpell(&p1, 6100);",
        "    hooks.OnPlayerLearnSpell(&p1, 6200);",
        "    hooks.OnPlayerLearnSpell(&p1, 6302);",
        "    hooks.OnPlayerLearnSpell(&p1, 6400);",
        "    hooks.OnPlayerLearnSpell(&p1, 521211);",
        "    hooks.OnPlayerForgotSpell(&p1, 537218);",
        "    hooks.OnPlayerForgotSpell(&p1, 712325);",
        "    assert(g_counters.taught == 1 && g_counters.replacements == 2 && g_counters.proficiencies == 1);",
        "    assert(g_counters.echoes == 2 && g_counters.fists == 1 && g_counters.primalist == 1);",
        "",
        "    g_counters = TestCounters{};",
        "    {",
        "        AscensionClassService::ProgressionBatchScope outer(service, &p1, true);",
        "        assert(service.IsBatchActiveFor(&p1));",
        "        assert(!service.IsBatchActiveFor(&p2));",
        "        hooks.OnPlayerLearnSpell(&p1, 6100);",
        "        hooks.OnPlayerLearnSpell(&p1, 6200);",
        "        hooks.OnPlayerLearnSpell(&p1, 6400);",
        "        hooks.OnPlayerLearnSpell(&p1, 712325);",
        "        hooks.OnPlayerForgotSpell(&p1, 6100);",
        "        hooks.OnPlayerForgotSpell(&p1, 6200);",
        "        hooks.OnPlayerForgotSpell(&p1, 537218);",
        "        hooks.OnPlayerForgotSpell(&p1, 712325);",
        "        assert(g_counters.taught == 0 && g_counters.replacements == 0 && g_counters.proficiencies == 0);",
        "        assert(g_counters.echoes == 0 && g_counters.fists == 0 && g_counters.primalist == 0);",
        "",
        "        hooks.OnPlayerLearnSpell(&p1, 6302);",
        "        assert(g_counters.replacements == 1);",
        "        {",
        "            AscensionClassService::ProgressionBatchScope inner(service, &p1, false);",
        "            assert(inner.Flush() == 0);",
        "            assert(service.IsBatchActiveFor(&p1));",
        "        }",
        "        {",
        "            AscensionClassService::ProgressionBatchScope other(service, &p2, false);",
        "            assert(service.IsBatchActiveFor(&p2));",
        "            assert(!service.IsBatchActiveFor(&p1));",
        "            hooks.OnPlayerLearnSpell(&p2, 6400);",
        "        }",
        "        assert(g_counters.proficiencies == 1);",
        "        assert(service.IsBatchActiveFor(&p1));",
        "    }",
        "    assert(!service.IsBatchActiveFor(&p1));",
        "    assert(g_counters.syncProg == 1);",
        "    assert(g_counters.taught == 1 && g_counters.replacements == 2 && g_counters.proficiencies == 2);",
        "    assert(g_counters.echoes == 1 && g_counters.fists == 1 && g_counters.primalist == 1);",
        "",
        "    g_counters = TestCounters{};",
        "    {",
        "        AscensionClassService::ProgressionBatchScope canceled(service, &p1, true);",
        "        hooks.OnPlayerLearnSpell(&p1, 6100);",
        "        canceled.CancelProgressionSync();",
        "    }",
        "    assert(g_counters.syncProg == 0 && g_counters.taught == 1);",
        "",
        "    g_counters = TestCounters{};",
        "    g_counters.throwOnProficiency = true;",
        "    bool caught = false;",
        "    {",
        "        AscensionClassService::ProgressionBatchScope outer(service, &p2, false);",
        "        hooks.OnPlayerLearnSpell(&p2, 6100);",
        "        try",
        "        {",
        "            AscensionClassService::ProgressionBatchScope throwing(service, &p1, true);",
        "            hooks.OnPlayerLearnSpell(&p1, 6400);",
        "            throwing.Flush();",
        "        }",
        "        catch (std::runtime_error const&)",
        "        {",
        "            caught = true;",
        "        }",
        "        assert(caught);",
        "        assert(service.IsBatchActiveFor(&p2));",
        "        assert(!service.IsBatchActiveFor(&p1));",
        "    }",
        "    assert(g_counters.taught == 1);",
        "    assert(service.ActiveBatchFor(&p1) == nullptr);",
        "    assert(service.ActiveBatchFor(&p2) == nullptr);",
        "",
        "    g_counters = TestCounters{};",
        "    {",
        "        AscensionClassService::ProgressionBatchScope outer(service, &p1, false);",
        "        {",
        "            AscensionClassService::ProgressionBatchScope inner(service, &p1, true);",
        "            assert(inner.Flush() == 0);",
        "        }",
        "        assert(g_counters.syncProg == 0);",
        "    }",
        "    assert(g_counters.syncProg == 1);",
        "",
        "    g_counters = TestCounters{};",
        "    {",
        "        AscensionClassService::ProgressionBatchScope batch(service, &p1, false);",
        "        hooks.OnPlayerForgotSpell(&p1, 6302);",
        "        assert(g_counters.replacements == 1);",
        "        hooks.OnPlayerLearnSpell(&p1, 6302);",
        "        assert(g_counters.replacements == 2);",
        "    }",
        "    assert(g_counters.replacements == 2);",
        "",
        "    g_counters = TestCounters{};",
        "    caught = false;",
        "    {",
        "        AscensionClassService::ProgressionBatchScope outer(service, &p2, false);",
        "        hooks.OnPlayerLearnSpell(&p2, 6100);",
        "        try",
        "        {",
        "            AscensionClassService::ProgressionBatchScope innerThrow(service, &p1, true);",
        "            hooks.OnPlayerLearnSpell(&p1, 6100);",
        "            throw std::runtime_error(\"unwind\");",
        "        }",
        "        catch (std::runtime_error const&)",
        "        {",
        "            caught = true;",
        "        }",
        "        assert(caught);",
        "        assert(service.IsBatchActiveFor(&p2));",
        "        assert(!service.IsBatchActiveFor(&p1));",
        "        assert(g_counters.syncProg == 0);",
        "        assert(g_counters.taught == 0);",
        "    }",
        "    assert(g_counters.taught == 1);",
        "    assert(g_counters.syncProg == 0);",
        "    assert(service.ActiveBatchFor(&p2) == nullptr);",
        "",
        "    g_counters = TestCounters{};",
        "    {",
        "        AscensionClassService::ProgressionBatchScope batch(service, &p1, true);",
        "        batch.CancelProgressionSync();",
        "        assert(batch.Flush() == 0);",
        "    }",
        "    assert(g_counters.syncProg == 0);",
        "    {",
        "        AscensionClassService::ProgressionBatchScope batch(service, &p1, true);",
        "        assert(batch.Flush() == 3);",
        "    }",
        "    assert(g_counters.syncProg == 1);",
        "    return 0;",
        "}",
    ])


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--source-ref")
    args = parser.parse_args()
    path = "src/server/coa/AscensionCompat.cpp"
    source = (git_source(["git", "show", f"{args.source_ref}:{path}"], cwd=ROOT).decode("utf-8")
              if args.source_ref else (ROOT / path).read_text(encoding="utf-8"))

    check_invariants(source)
    cpp_code = build_cpp(source)

    compiler = shutil.which(os.environ.get("CXX", "cl.exe" if os.name == "nt" else "g++"))
    assert compiler, "Enable a C++20 compiler."
    with tempfile.TemporaryDirectory(prefix="coa-ca-batch-") as directory:
        out = Path(directory)
        cpp = out / "test.cpp"
        exe = out / ("test.exe" if os.name == "nt" else "test")
        cpp.write_text(cpp_code, encoding="utf-8")
        if Path(compiler).stem.lower() == "cl":
            flags = ["/nologo", "/std:c++20", "/EHsc", "/W4", "/WX", "/utf-8", str(cpp), "/Fe" + str(exe)]
        else:
            flags = ["-std=c++20", "-Wall", "-Wextra", "-Werror", str(cpp), "-o", str(exe)]
        subprocess.run([compiler, *flags], cwd=out, check=True, timeout=60)
        subprocess.run([str(exe)], cwd=out, check=True, timeout=15)

    print("PASS: ca_batch_progression real source extraction, exception safety, and structural invariants")


if __name__ == "__main__":
    main()
