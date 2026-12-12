#include "CombatLogEligibility.h"
#include "CombatLogEvents.h"
#include "CombatLogSpool.h"

#include "gtest/gtest.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
#include <zlib.h>

namespace fs = std::filesystem;

namespace
{
using namespace CoaCombatLog;

constexpr char const* REALM = "Conquest of Azeroth";
constexpr int64 BASE_MS = 1796000000000;
constexpr uint64 LUCIFRON_GUID = 0xF130002F56000001ULL;
constexpr uint64 BOSS_ADD_GUID = 0xF130002F57000002ULL;
constexpr uint64 PET_GUID = 0xF140000000000101ULL;

uint64 PlayerGuid(uint32 index)
{
    return 0x100 + index;
}

std::vector<std::string> ReadGzipLines(fs::path const& path)
{
    std::vector<std::string> lines;
    std::ifstream input(path, std::ios::binary);
    std::string const compressed((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    if (compressed.empty())
        return lines;

    z_stream stream = { };
    if (inflateInit2(&stream, MAX_WBITS + 16) != Z_OK)
        return lines;
    stream.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(compressed.data()));
    stream.avail_in = uInt(compressed.size());
    std::string text;
    std::vector<char> buffer(16 * 1024);
    int status = Z_OK;
    while (status == Z_OK)
    {
        stream.next_out = reinterpret_cast<Bytef*>(buffer.data());
        stream.avail_out = uInt(buffer.size());
        status = inflate(&stream, Z_NO_FLUSH);
        text.append(buffer.data(), buffer.size() - stream.avail_out);
    }
    inflateEnd(&stream);
    EXPECT_EQ(status, Z_STREAM_END) << path;
    EXPECT_EQ(stream.avail_in, 0u) << path;
    EXPECT_FALSE(text.empty() || text.back() != '\n') << "every line must end with '\\n': " << path;

    std::size_t start = 0;
    while (start < text.size())
    {
        std::size_t const end = text.find('\n', start);
        if (end == std::string::npos)
        {
            lines.push_back(text.substr(start));
            break;
        }
        lines.push_back(text.substr(start, end - start));
        start = end + 1;
    }
    return lines;
}

bool Contains(std::string const& line, std::string const& fragment)
{
    return line.find(fragment) != std::string::npos;
}

std::size_t CountType(std::vector<std::string> const& lines, std::string const& type)
{
    return std::size_t(std::count_if(lines.begin(), lines.end(),
        [&](std::string const& line) { return Contains(line, "\"e\":\"" + type + "\""); }));
}

std::vector<fs::path> ListFiles(fs::path const& directory)
{
    std::vector<fs::path> files;
    std::error_code error;
    for (fs::directory_iterator itr(directory, error), end; !error && itr != end; itr.increment(error))
        files.push_back(itr->path());
    std::sort(files.begin(), files.end());
    return files;
}

uint64 SpoolBytes(fs::path const& root)
{
    uint64 total = 0;
    for (char const* name : { "active", "ready", "failed" })
        for (fs::path const& file : ListFiles(root / name))
            if (file.filename().string().rfind(".tmp-", 0) != 0)
                total += fs::file_size(file);
    return total;
}

std::string DescribeSpoolState(fs::path const& root, uint64 limit)
{
    std::ostringstream out;
    std::ostringstream dirs;
    uint64 total = 0;
    for (char const* name : { "active", "ready", "failed" })
    {
        uint64 dirBytes = 0;
        std::ostringstream files;
        bool first = true;
        for (fs::path const& file : ListFiles(root / name))
        {
            std::string const fileName = file.filename().string();
            std::error_code error;
            bool const symlink = fs::is_symlink(file, error);
            uint64 const size = !error && !symlink && fs::is_regular_file(file, error)
                ? fs::file_size(file, error)
                : 0;
            if (!error && !symlink && fileName.rfind(".tmp-", 0) != 0)
                dirBytes += size;
            if (!first)
                files << ", ";
            first = false;
            files << fileName << '('
                  << (symlink ? "symlink" : (error ? error.message() : std::to_string(size))) << ')';
        }
        total += dirBytes;
        dirs << ' ' << name << '=' << dirBytes << " [" << files.str() << ']';
    }
    out << "limit=" << limit << " total=" << total << dirs.str();
    return out.str();
}

void WriteFile(fs::path const& path, std::string const& content)
{
    fs::create_directories(path.parent_path());
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    output << content;
}

MetaEvent MakeMeta(std::string const& boot, uint32 mapId, uint32 instanceId, uint8 difficulty, InstanceKind kind,
    int64 createdMs)
{
    MetaEvent meta;
    meta.realm = REALM;
    meta.boot = boot;
    meta.mapId = mapId;
    meta.instanceId = instanceId;
    meta.difficulty = difficulty;
    meta.kind = kind;
    meta.uid = BuildInstanceUid(meta.realm, meta.boot, mapId, instanceId, uint64(createdMs));
    return meta;
}

RosterEvent MakeRoster(uint32 index, uint8 classId, uint32 specialization, Role role, bool guilded)
{
    RosterEvent roster;
    roster.guid = PlayerGuid(index);
    roster.name = "Player" + std::to_string(index);
    roster.classId = classId;
    roster.specialization = specialization;
    roster.role = role;
    roster.level = 60;
    roster.itemLevel = 60.5f + float(index);
    if (guilded)
        roster.guild = GuildInfo{ 77, "Guild Seventy Seven", "Horde" };
    roster.talents = { { 1000 + index, 3 }, { 2000 + index, 1 } };
    roster.gear = { { GearSlotNumber(0), 16800 + index, 2583, { 0, 0, 0 } },
        { GearSlotNumber(15), 17100 + index, 2504, { 3001, 0, 0 } } };
    return roster;
}

DamageEvent MakeDamage(uint64 source, uint64 target, uint32 spellId, uint32 amount)
{
    DamageEvent damage;
    damage.source = source;
    damage.target = target;
    damage.spellId = spellId;
    damage.schoolMask = spellId ? 4 : 1;
    damage.kind = spellId ? CombatLogDamageKind::Spell : CombatLogDamageKind::Swing;
    damage.amount = amount;
    return damage;
}

Config SpoolConfig(uint32 queueCapacity = 32768)
{
    Config cfg;
    cfg.enabled = true;
    cfg.queueCapacity = queueCapacity;
    return cfg;
}

// The NDJSON lines of one Molten Core Lucifron kill by five players of guild 77 (one hunter with a pet).
std::vector<CombatLogEvent> LucifronKill(MetaEvent const& meta, int64 startMs)
{
    std::vector<CombatLogEvent> events;
    events.push_back({ startMs, meta });
    events.push_back({ startMs + 10, MakeRoster(1, 14, 9, Role::Tank, true) });
    events.push_back({ startMs + 11, MakeRoster(2, 13, 6, Role::Healer, true) });
    events.push_back({ startMs + 12, MakeRoster(3, 12, 1, Role::Dps, true) });
    events.push_back({ startMs + 13, MakeRoster(4, 15, 11, Role::Dps, true) });
    events.push_back({ startMs + 14, MakeRoster(5, 16, 13, Role::Dps, true) });
    events.push_back({ startMs + 20, UnitEvent{ PET_GUID, 7380, "Fang", PlayerGuid(5), true, false } });
    events.push_back({ startMs + 21, UnitEvent{ LUCIFRON_GUID, 12118, "Lucifron", 0, false, true } });
    events.push_back({ startMs + 1000, EncounterStartEvent{ 0, 12118, "Lucifron" } });

    int64 t = startMs + 1100;
    for (uint32 round = 0; round < 20; ++round)
    {
        events.push_back({ t, MakeDamage(PlayerGuid(1), LUCIFRON_GUID, 0, 400) });
        events.push_back({ t + 50, MakeDamage(PlayerGuid(3), LUCIFRON_GUID, 133, 1200) });
        events.push_back({ t + 100, MakeDamage(PlayerGuid(4), LUCIFRON_GUID, 116, 1100) });
        events.push_back({ t + 150, MakeDamage(PlayerGuid(5), LUCIFRON_GUID, 75, 900) });
        events.push_back({ t + 200, MakeDamage(PET_GUID, LUCIFRON_GUID, 0, 150) });
        events.push_back({ t + 250, MakeDamage(LUCIFRON_GUID, PlayerGuid(1), 0, 700) });
        events.push_back({ t + 300,
            HealEvent{ PlayerGuid(2), PlayerGuid(1), 2060, false, 900, 200, 0, round % 4 == 0 } });
        t += 1000;
    }
    DamageEvent killingBlow = MakeDamage(PlayerGuid(3), LUCIFRON_GUID, 133, 1500);
    killingBlow.overkill = 300;
    events.push_back({ t, killingBlow });
    events.push_back({ t + 1, DeathEvent{ LUCIFRON_GUID, PlayerGuid(3) } });
    events.push_back({ t + 2, EncounterEndEvent{ 0, 12118, "Lucifron", true } });
    return events;
}

std::string ToNdjson(std::vector<CombatLogEvent> const& events)
{
    std::string text;
    for (CombatLogEvent const& ev : events)
        text += FormatJsonLine(ev) + '\n';
    return text;
}

class CombatLogSpoolTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        std::random_device device;
        _root = fs::temp_directory_path() / ("coa-combatlog-spool-" + std::to_string(device()) + "-" +
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
        fs::create_directories(_root);
    }

    void TearDown() override
    {
        std::error_code error;
        fs::remove_all(_root, error);
    }

    SpoolSettings Settings(std::string const& bootId, fs::path const& directory = { }) const
    {
        SpoolSettings settings;
        settings.directory = directory.empty() ? _root : directory;
        settings.bootId = bootId;
        settings.maxBytes = 1ULL << 30;
        settings.flushIntervalMs = 20;
        settings.minSignificantEvents = 1;
        return settings;
    }

    fs::path _root;
};

TEST_F(CombatLogSpoolTest, RecoversCrashedActiveLogByTruncatingIncompleteLastLine)
{
    MetaEvent const meta = MakeMeta("0ldb00t", 409, 1, 2, InstanceKind::Raid, BASE_MS);
    std::vector<CombatLogEvent> events;
    events.push_back({ BASE_MS, meta });
    events.push_back({ BASE_MS + 1, MakeRoster(1, 12, 1, Role::Dps, true) });
    events.push_back({ BASE_MS + 2, UnitEvent{ LUCIFRON_GUID, 12118, "Lucifron", 0, false, true } });
    events.push_back({ BASE_MS + 3, EncounterStartEvent{ 0, 12118, "Lucifron" } });
    events.push_back({ BASE_MS + 4, MakeDamage(PlayerGuid(1), LUCIFRON_GUID, 133, 5000) });
    events.push_back({ BASE_MS + 5, EncounterEndEvent{ 0, 12118, "Lucifron", true } });
    std::string const truncated = "{\"e\":\"dmg\",\"amt\":12";
    fs::path const crashed = _root / "active" / ("0ldb00t_" + meta.uid + ".jsonl");
    WriteFile(crashed, ToNdjson(events) + truncated);

    // A stream of the running boot is never touched.
    fs::path const current = _root / "active" / "newb00t_realm-newb00t-409-2-1.jsonl";
    WriteFile(current, ToNdjson({ events[0] }) + truncated);

    SpoolManager spool(Settings("newb00t"));
    EXPECT_EQ(spool.RecoverCrashedActiveFiles("newb00t"), 1u);

    EXPECT_FALSE(fs::exists(crashed));
    EXPECT_TRUE(fs::exists(current));
    fs::path const archive = _root / "ready" / (meta.uid + ".jsonl.gz");
    ASSERT_TRUE(fs::exists(archive));
    ASSERT_EQ(ListFiles(_root / "ready").size(), 1u);

    std::vector<std::string> const lines = ReadGzipLines(archive);
    ASSERT_EQ(lines.size(), events.size() + 1);
    for (std::size_t i = 0; i < events.size(); ++i)
        EXPECT_EQ(lines[i], FormatJsonLine(events[i]));
    for (std::string const& line : lines)
        EXPECT_FALSE(Contains(line, truncated)) << line;
    EXPECT_EQ(lines.back().rfind("{\"e\":\"end\",", 0), 0u) << "the end line starts on a line of its own";
    EXPECT_TRUE(Contains(lines[events.size() - 1], "\"e\":\"enc_end\"") &&
        Contains(lines[events.size() - 1], "\"kill\":true"));
    EXPECT_TRUE(Contains(lines.back(), "\"e\":\"end\""));
    EXPECT_TRUE(Contains(lines.back(), "\"reason\":\"crash_recovery\""));
    EXPECT_TRUE(Contains(lines.back(), "\"events\":6,\"dropped\":0"));
}

TEST_F(CombatLogSpoolTest, RecoversPlayerAndPetDamageWithoutRoster)
{
    MetaEvent const meta = MakeMeta("0ldb00t", 409, 1, 2, InstanceKind::Raid, BASE_MS);
    fs::path const crashed = _root / "active" / ("0ldb00t_" + meta.uid + ".jsonl");
    WriteFile(crashed, ToNdjson({ { BASE_MS, meta },
        { BASE_MS + 1, UnitEvent{ PET_GUID, 7380, "Fang", PlayerGuid(1), true, false } },
        { BASE_MS + 2, MakeDamage(PlayerGuid(1), LUCIFRON_GUID, 133, 100) },
        { BASE_MS + 3, MakeDamage(PET_GUID, LUCIFRON_GUID, 0, 50) },
        { BASE_MS + 4, MakeDamage(PlayerGuid(1), PlayerGuid(2), 133, 100) },
        { BASE_MS + 5, MakeDamage(PlayerGuid(1), PET_GUID, 133, 100) } }));

    SpoolSettings settings = Settings("newb00t");
    settings.minSignificantEvents = 2;
    SpoolManager spool(settings);
    EXPECT_EQ(spool.RecoverCrashedActiveFiles("newb00t"), 1u);
    EXPECT_TRUE(fs::exists(spool.ReadyDir() / (meta.uid + ".jsonl.gz")));
}

TEST_F(CombatLogSpoolTest, RecoversDamageToReleasedCharmedCreature)
{
    MetaEvent const droppedMeta = MakeMeta("0ldb00t", 409, 11, 2, InstanceKind::Raid, BASE_MS);
    fs::path const dropped = _root / "active" / ("0ldb00t_" + droppedMeta.uid + ".jsonl");
    WriteFile(dropped, ToNdjson({ { BASE_MS, droppedMeta },
        { BASE_MS + 1, UnitEvent{ BOSS_ADD_GUID, 12119, "Flamewaker", 0, false, false } },
        { BASE_MS + 2, UnitEvent{ BOSS_ADD_GUID, 12119, "Flamewaker", PlayerGuid(1), false, false } },
        { BASE_MS + 3, MakeDamage(PlayerGuid(1), BOSS_ADD_GUID, 133, 100) },
        { BASE_MS + 4, UnitEvent{ BOSS_ADD_GUID, 12119, "Flamewaker", 0, false, false } },
        { BASE_MS + 5, MakeDamage(BOSS_ADD_GUID, LUCIFRON_GUID, 0, 50) } }));

    MetaEvent const keptMeta = MakeMeta("0ldb00t", 409, 12, 2, InstanceKind::Raid, BASE_MS + 100);
    fs::path const kept = _root / "active" / ("0ldb00t_" + keptMeta.uid + ".jsonl");
    WriteFile(kept, ToNdjson({ { BASE_MS + 100, keptMeta },
        { BASE_MS + 101, UnitEvent{ BOSS_ADD_GUID, 12119, "Flamewaker", 0, false, false } },
        { BASE_MS + 102, UnitEvent{ BOSS_ADD_GUID, 12119, "Flamewaker", PlayerGuid(1), false, false } },
        { BASE_MS + 103, MakeDamage(PlayerGuid(1), BOSS_ADD_GUID, 133, 100) },
        { BASE_MS + 104, UnitEvent{ BOSS_ADD_GUID, 12119, "Flamewaker", 0, false, false } },
        { BASE_MS + 105, MakeDamage(PlayerGuid(1), BOSS_ADD_GUID, 133, 100) } }));

    SpoolSettings settings = Settings("newb00t");
    settings.minSignificantEvents = 1;
    SpoolManager spool(settings);
    EXPECT_EQ(spool.RecoverCrashedActiveFiles("newb00t"), 1u);
    EXPECT_FALSE(fs::exists(dropped));
    EXPECT_FALSE(fs::exists(spool.ReadyDir() / (droppedMeta.uid + ".jsonl.gz")));
    EXPECT_TRUE(fs::exists(spool.ReadyDir() / (keptMeta.uid + ".jsonl.gz")));
}

TEST_F(CombatLogSpoolTest, RecoveryDeletesCrashedLogsWithoutCombatOrCompleteLine)
{
    MetaEvent const meta = MakeMeta("0ldb00t", 409, 3, 2, InstanceKind::Raid, BASE_MS);
    fs::path const quiet = _root / "active" / ("0ldb00t_" + meta.uid + ".jsonl");
    WriteFile(quiet, ToNdjson({ { BASE_MS, meta }, { BASE_MS + 1, MakeRoster(1, 12, 1, Role::Dps, true) } }));
    fs::path const empty = _root / "active" / "0ldb00t_realm-0ldb00t-409-4-1.jsonl";
    WriteFile(empty, "{\"v\":1,\"e\":\"meta\"");

    SpoolManager spool(Settings("newb00t"));
    EXPECT_EQ(spool.RecoverCrashedActiveFiles("newb00t"), 0u);
    EXPECT_FALSE(fs::exists(quiet));
    EXPECT_FALSE(fs::exists(empty));
    EXPECT_TRUE(ListFiles(_root / "ready").empty());
}

TEST_F(CombatLogSpoolTest, DropsZeroCombatInstanceWithoutWritingToReady)
{
    SpoolSettings settings = Settings("b00t");
    SpoolManager spool(settings);
    spool.Start();
    MetaEvent const meta = MakeMeta("b00t", 33, 5, 1, InstanceKind::Dungeon, BASE_MS);
    std::unique_ptr<ICombatLogSink> sink = spool.OpenInstance(meta, SpoolConfig());
    ASSERT_TRUE(sink);
    sink->Push({ BASE_MS, meta });
    sink->Push({ BASE_MS + 1, MakeRoster(1, 12, 1, Role::Dps, false) });

    fs::path const active = _root / "active" / ("b00t_" + meta.uid + ".jsonl");
    for (int attempt = 0; attempt < 200 && !fs::exists(active); ++attempt)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    EXPECT_TRUE(fs::exists(active)) << "the writer streams the instance to active/ before it closes ("
        << DescribeSpoolState(_root, settings.maxBytes) << ")";

    sink->Close(EndReason::Destroy, true);
    spool.FlushAndShutdown();

    EXPECT_FALSE(fs::exists(active)) << DescribeSpoolState(_root, settings.maxBytes);
    EXPECT_TRUE(ListFiles(_root / "active").empty()) << DescribeSpoolState(_root, settings.maxBytes);
    EXPECT_TRUE(ListFiles(_root / "ready").empty()) << DescribeSpoolState(_root, settings.maxBytes);
}

TEST_F(CombatLogSpoolTest, EvictsOldestReadyFilesWhenSpoolExceedsMaxBytes)
{
    fs::path const ready = _root / "ready";
    auto const now = fs::file_time_type::clock::now();
    std::vector<fs::path> archives;
    for (int i = 0; i < 3; ++i)
    {
        fs::path const archive = ready / ("realm-b00t-409-1-" + std::to_string(i) + ".jsonl.gz");
        WriteFile(archive, std::string(1000, char('a' + i)));
        fs::last_write_time(archive, now - std::chrono::hours(3 - i));
        archives.push_back(archive);
    }
    fs::path const temporary = ready / ".tmp-realm-b00t-409-1-9.jsonl.gz";
    WriteFile(temporary, std::string(5000, 't'));
    fs::last_write_time(temporary, now - std::chrono::hours(10));

    SpoolSettings settings = Settings("b00t");
    settings.maxBytes = 2500;
    SpoolManager spool(settings);
    spool.EnforceQuota();

    EXPECT_FALSE(fs::exists(archives[0])) << "the oldest archive is evicted first";
    EXPECT_TRUE(fs::exists(archives[1]));
    EXPECT_TRUE(fs::exists(archives[2]));
    EXPECT_TRUE(fs::exists(temporary)) << ".tmp-* files are neither counted nor evicted";
    EXPECT_LE(SpoolBytes(_root), settings.maxBytes);
}

TEST_F(CombatLogSpoolTest, EnforcesQuotaOnReloadAndWhileAnOpenStreamGrows)
{
    SpoolSettings settings = Settings("b00t");
    SpoolManager spool(settings);
    fs::path const oldest = spool.ReadyDir() / "oldest.jsonl.gz";
    fs::path const newer = spool.ReadyDir() / "newer.jsonl.gz";
    WriteFile(oldest, std::string(1000, 'a'));
    WriteFile(newer, std::string(1000, 'b'));
    fs::last_write_time(oldest, fs::last_write_time(newer) - std::chrono::hours(1));

    auto const waitForEviction = [](fs::path const& path)
    {
        for (int attempt = 0; attempt < 200 && fs::exists(path); ++attempt)
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        return !fs::exists(path);
    };

    spool.Start();
    Config cfg = SpoolConfig();
    cfg.spoolMaxBytes = 1100;
    cfg.flushIntervalMs = settings.flushIntervalMs;
    spool.UpdateLimits(cfg);
    ASSERT_TRUE(waitForEviction(oldest)) << DescribeSpoolState(_root, cfg.spoolMaxBytes);
    ASSERT_TRUE(fs::exists(newer)) << DescribeSpoolState(_root, cfg.spoolMaxBytes);

    MetaEvent const meta = MakeMeta("b00t", 409, 1, 2, InstanceKind::Raid, BASE_MS);
    auto sink = spool.OpenInstance(meta, cfg);
    ASSERT_TRUE(sink);
    ASSERT_TRUE(sink->Push({ BASE_MS, meta }));
    for (int i = 0; i < 5; ++i)
        ASSERT_TRUE(sink->Push({ BASE_MS + i + 1, MakeDamage(PlayerGuid(1), LUCIFRON_GUID, 133, 100) }));

    EXPECT_TRUE(waitForEviction(newer)) << DescribeSpoolState(_root, cfg.spoolMaxBytes);
    EXPECT_TRUE(fs::exists(spool.ActiveDir() / ("b00t_" + meta.uid + ".jsonl")))
        << DescribeSpoolState(_root, cfg.spoolMaxBytes);
}

TEST_F(CombatLogSpoolTest, DiscardedOpenStreamDoesNotInflateFutureQuota)
{
    SpoolSettings settings = Settings("b00t");
    settings.maxBytes = 1500;
    SpoolManager spool(settings);
    spool.Start();

    MetaEvent const meta = MakeMeta("b00t", 409, 2, 2, InstanceKind::Raid, BASE_MS);
    auto sink = spool.OpenInstance(meta, SpoolConfig());
    ASSERT_TRUE(sink);
    ASSERT_TRUE(sink->Push({ BASE_MS, meta }));
    for (int i = 0; i < 15; ++i)
        ASSERT_TRUE(sink->Push({ BASE_MS + i + 1, MakeDamage(PlayerGuid(1), LUCIFRON_GUID, 133, 100) }));

    fs::path const active = spool.ActiveDir() / ("b00t_" + meta.uid + ".jsonl");
    for (int attempt = 0; attempt < 200 && !fs::exists(active); ++attempt)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    ASSERT_TRUE(fs::exists(active)) << DescribeSpoolState(_root, settings.maxBytes);

    sink->Close(EndReason::Destroy, true);
    for (int attempt = 0; attempt < 200 && fs::exists(active); ++attempt)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    ASSERT_FALSE(fs::exists(active)) << DescribeSpoolState(_root, settings.maxBytes);

    fs::path const kept = spool.ReadyDir() / "kept.jsonl.gz";
    WriteFile(kept, std::string(1000, 'k'));
    spool.EnforceQuota();
    EXPECT_TRUE(fs::exists(kept)) << DescribeSpoolState(_root, settings.maxBytes);

    spool.FlushAndShutdown();
}

#if defined(__linux__)
TEST_F(CombatLogSpoolTest, QuarantinesAStreamThatCannotFlush)
{
    if (!fs::exists("/dev/full"))
        GTEST_SKIP() << "/dev/full is required to simulate a flush failure";

    SpoolSettings settings = Settings("b00t");
    SpoolManager spool(settings);
    MetaEvent const meta = MakeMeta("b00t", 409, 1, 2, InstanceKind::Raid, BASE_MS);
    std::string const fileName = "b00t_" + meta.uid + ".jsonl";
    fs::create_directories(spool.ActiveDir());
    fs::create_symlink("/dev/full", spool.ActiveDir() / fileName);

    auto sink = spool.OpenInstance(meta, SpoolConfig());
    ASSERT_TRUE(sink);
    ASSERT_TRUE(sink->Push({ BASE_MS, meta }));
    spool.Start();

    fs::path const failed = spool.FailedDir() / fileName;
    for (int attempt = 0; attempt < 200 && !fs::is_symlink(failed); ++attempt)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    ASSERT_TRUE(fs::is_symlink(failed)) << DescribeSpoolState(_root, settings.maxBytes);
    EXPECT_FALSE(sink->Push({ BASE_MS + 1, MakeDamage(PlayerGuid(1), LUCIFRON_GUID, 133, 100) }));
    sink->Close(EndReason::Destroy, false);
    spool.FlushAndShutdown();

    EXPECT_TRUE(ListFiles(spool.ActiveDir()).empty()) << DescribeSpoolState(_root, settings.maxBytes);
    EXPECT_TRUE(ListFiles(spool.ReadyDir()).empty()) << DescribeSpoolState(_root, settings.maxBytes);
}
#endif

TEST_F(CombatLogSpoolTest, DropsEventsNonBlockinglyWhenQueueIsFull)
{
    constexpr uint32 Capacity = 8;
    constexpr uint32 Pushed = 5000;
    SpoolManager spool(Settings("b00t"));
    MetaEvent const meta = MakeMeta("b00t", 409, 6, 2, InstanceKind::Raid, BASE_MS);
    // No writer runs yet, so nothing drains the queue.
    std::unique_ptr<ICombatLogSink> sink = spool.OpenInstance(meta, SpoolConfig(Capacity));
    ASSERT_TRUE(sink);

    auto const start = std::chrono::steady_clock::now();
    ASSERT_TRUE(sink->Push({ BASE_MS, meta }));
    uint32 accepted = 1;
    for (uint32 i = 1; i < Pushed; ++i)
        if (sink->Push({ BASE_MS + i, MakeDamage(PlayerGuid(1), LUCIFRON_GUID, 133, 100) }))
            ++accepted;
    EXPECT_EQ(accepted, Capacity);
    auto const elapsed = std::chrono::steady_clock::now() - start;
    EXPECT_LT(elapsed, std::chrono::seconds(1)) << "a full queue drops events instead of blocking";

    sink->Close(EndReason::Destroy, false);
    spool.Start();
    spool.FlushAndShutdown();

    std::vector<std::string> const lines = ReadGzipLines(_root / "ready" / (meta.uid + ".jsonl.gz"));
    ASSERT_EQ(lines.size(), Capacity + 1);
    EXPECT_TRUE(Contains(lines.front(), "\"e\":\"meta\""));
    EXPECT_TRUE(Contains(lines.back(), "\"reason\":\"destroy\",\"events\":8,\"dropped\":4992"));
}

TEST_F(CombatLogSpoolTest, HotDisableFlushesActiveInstancesCleanly)
{
    SpoolManager spool(Settings("b00t"));
    spool.Start();
    MetaEvent const closedMeta = MakeMeta("b00t", 409, 7, 2, InstanceKind::Raid, BASE_MS);
    MetaEvent const openMeta = MakeMeta("b00t", 409, 8, 2, InstanceKind::Raid, BASE_MS + 1);
    std::unique_ptr<ICombatLogSink> closed = spool.OpenInstance(closedMeta, SpoolConfig());
    std::unique_ptr<ICombatLogSink> open = spool.OpenInstance(openMeta, SpoolConfig());
    ASSERT_TRUE(closed && open);
    for (ICombatLogSink* sink : { closed.get(), open.get() })
    {
        MetaEvent const& meta = sink == closed.get() ? closedMeta : openMeta;
        sink->Push({ BASE_MS, meta });
        sink->Push({ BASE_MS + 1, MakeRoster(1, 12, 1, Role::Dps, true) });
        sink->Push({ BASE_MS + 2, EncounterStartEvent{ 0, 12118, "Lucifron" } });
        for (uint32 i = 0; i < 2000; ++i)
            sink->Push({ BASE_MS + 3 + i, MakeDamage(PlayerGuid(1), LUCIFRON_GUID, 133, 100 + i) });
    }

    // Enable 1 -> 0: the collector closes its instances, then the spool is flushed and stopped.
    closed->Close(EndReason::Destroy, false);
    spool.FlushAndShutdown();
    EXPECT_FALSE(spool.OpenInstance(MakeMeta("b00t", 409, 9, 2, InstanceKind::Raid, BASE_MS), SpoolConfig()));
    open->Push({ BASE_MS + 9000, MakeDamage(PlayerGuid(1), LUCIFRON_GUID, 133, 1) });
    open->Close(EndReason::Destroy, false);

    EXPECT_TRUE(ListFiles(_root / "active").empty());
    std::vector<std::string> const closedLines = ReadGzipLines(_root / "ready" / (closedMeta.uid + ".jsonl.gz"));
    ASSERT_EQ(closedLines.size(), 2004u);
    EXPECT_TRUE(Contains(closedLines.back(), "\"reason\":\"destroy\",\"events\":2003,\"dropped\":0"));
    std::vector<std::string> const openLines = ReadGzipLines(_root / "ready" / (openMeta.uid + ".jsonl.gz"));
    ASSERT_EQ(openLines.size(), 2004u);
    EXPECT_TRUE(Contains(openLines.back(), "\"reason\":\"shutdown\",\"events\":2003,\"dropped\":0"));
}

TEST_F(CombatLogSpoolTest, RotationProducesIndependentSelfContainedLogs)
{
    // Map 884 is never destroyed: after each world boss encounter the collector closes the stream and opens a new one
    // created in the same millisecond at worst, which must still get its own uid.
    CreatedMsSequence sequence;
    int64 const firstMs = sequence.Next(BASE_MS);
    int64 const secondMs = sequence.Next(BASE_MS);
    EXPECT_EQ(secondMs, firstMs + 1);
    MetaEvent const first = MakeMeta("b00t", 884, 0, 0, InstanceKind::WorldBoss, firstMs);
    MetaEvent const second = MakeMeta("b00t", 884, 0, 0, InstanceKind::WorldBoss, secondMs);
    ASSERT_NE(first.uid, second.uid);

    SpoolManager spool(Settings("b00t"));
    spool.Start();
    std::unique_ptr<ICombatLogSink> before = spool.OpenInstance(first, SpoolConfig());
    ASSERT_TRUE(before);
    before->Push({ firstMs, first });
    before->Push({ firstMs + 1, MakeRoster(1, 14, 9, Role::Tank, true) });
    before->Push({ firstMs + 2, MakeRoster(2, 12, 1, Role::Dps, false) });
    before->Push({ firstMs + 3, UnitEvent{ LUCIFRON_GUID, 978080, "Kaldros", 0, false, true } });
    before->Push({ firstMs + 4, EncounterStartEvent{ 978080, 978080, "Kaldros" } });
    before->Push({ firstMs + 5, MakeDamage(PlayerGuid(2), LUCIFRON_GUID, 133, 9000) });
    before->Push({ firstMs + 6, DeathEvent{ LUCIFRON_GUID, PlayerGuid(2) } });
    before->Push({ firstMs + 7, EncounterEndEvent{ 978080, 978080, "Kaldros", true } });

    // Rotation: new sink and meta, rosters of the players present pushed again, then the old stream is closed.
    std::unique_ptr<ICombatLogSink> after = spool.OpenInstance(second, SpoolConfig());
    ASSERT_TRUE(after);
    after->Push({ secondMs, second });
    after->Push({ secondMs, MakeRoster(1, 14, 9, Role::Tank, true) });
    after->Push({ secondMs, MakeRoster(2, 12, 1, Role::Dps, false) });
    before->Close(EndReason::Destroy, false);
    after->Push({ secondMs + 10, UnitEvent{ BOSS_ADD_GUID, 978081, "Kaldros Reborn", 0, false, true } });
    after->Push({ secondMs + 11, EncounterStartEvent{ 978081, 978081, "Kaldros Reborn" } });
    after->Push({ secondMs + 12, MakeDamage(PlayerGuid(1), BOSS_ADD_GUID, 0, 300) });
    after->Push({ secondMs + 13, EncounterEndEvent{ 978081, 978081, "Kaldros Reborn", false } });
    after->Close(EndReason::Destroy, false);
    spool.FlushAndShutdown();

    ASSERT_EQ(ListFiles(_root / "ready").size(), 2u);
    for (MetaEvent const* meta : { &first, &second })
    {
        std::vector<std::string> const lines = ReadGzipLines(_root / "ready" / (meta->uid + ".jsonl.gz"));
        ASSERT_FALSE(lines.empty());
        EXPECT_TRUE(Contains(lines.front(), "\"e\":\"meta\"") && Contains(lines.front(), "\"uid\":\"" + meta->uid));
        EXPECT_EQ(CountType(lines, "meta"), 1u);
        EXPECT_EQ(CountType(lines, "roster"), 2u);
        EXPECT_EQ(CountType(lines, "unit"), 1u);
        EXPECT_EQ(CountType(lines, "enc_start"), 1u);
        EXPECT_EQ(CountType(lines, "enc_end"), 1u);
        EXPECT_EQ(CountType(lines, "end"), 1u);
        EXPECT_TRUE(Contains(lines.back(), "\"reason\":\"destroy\",\"events\":" +
            std::to_string(lines.size() - 1) + ",\"dropped\":0"));
    }
}

// Real archives produced by SpoolManager, consumed by the coa-logs end-to-end test (Task 10) when
// COA_COMBATLOG_GOLDEN_OUT_DIR names a directory: <dir>/ready/ receives a normal Molten Core Lucifron kill and a
// second kill 40 s later recovered from a crashed active/ stream.
TEST_F(CombatLogSpoolTest, ExportsGoldenSpoolFixtures)
{
    char const* outDir = std::getenv("COA_COMBATLOG_GOLDEN_OUT_DIR");
    fs::path const root = outDir && *outDir ? fs::path(outDir) : _root;
    std::string const currentBoot = "a1b2c3d4e5f60718";
    std::string const crashedBoot = "0f1e2d3c4b5a6978";
    // Pinned end line times keep both archives byte-for-byte reproducible (the gzip header carries no mtime).
    auto const pinned = [](int64 timeMs)
    {
        return [timeMs] { return timeMs; };
    };

    MetaEvent const normal = MakeMeta(currentBoot, 409, 1, 2, InstanceKind::Raid, BASE_MS);
    {
        SpoolSettings settings = Settings(currentBoot, root);
        settings.clock = pinned(BASE_MS + 30000);
        SpoolManager spool(settings);
        spool.Start();
        std::unique_ptr<ICombatLogSink> sink = spool.OpenInstance(normal, SpoolConfig());
        ASSERT_TRUE(sink);
        for (CombatLogEvent& ev : LucifronKill(normal, BASE_MS))
            sink->Push(std::move(ev));
        sink->Close(EndReason::Destroy, false);
        spool.FlushAndShutdown();
    }

    int64 const crashedMs = BASE_MS + 40000;
    MetaEvent const crashed = MakeMeta(crashedBoot, 409, 2, 2, InstanceKind::Raid, crashedMs);
    WriteFile(root / "active" / (crashedBoot + "_" + crashed.uid + ".jsonl"),
        ToNdjson(LucifronKill(crashed, crashedMs)) + "{\"e\":\"heal\",\"t\":" + std::to_string(crashedMs + 60000));
    {
        SpoolSettings settings = Settings(currentBoot, root);
        settings.clock = pinned(crashedMs + 90000);
        SpoolManager spool(settings);
        EXPECT_EQ(spool.RecoverCrashedActiveFiles(currentBoot), 1u);
    }

    std::vector<std::string> const normalLines = ReadGzipLines(root / "ready" / (normal.uid + ".jsonl.gz"));
    std::vector<std::string> const crashedLines = ReadGzipLines(root / "ready" / (crashed.uid + ".jsonl.gz"));
    ASSERT_FALSE(normalLines.empty());
    ASSERT_FALSE(crashedLines.empty());
    EXPECT_TRUE(Contains(normalLines.front(), "\"map\":409,\"inst\":1,\"diff\":2,\"kind\":\"raid\""));
    EXPECT_EQ(CountType(normalLines, "roster"), 5u);
    EXPECT_TRUE(Contains(normalLines[1], "\"gld\":{\"id\":77,\"n\":\"Guild Seventy Seven\",\"f\":\"Horde\"}"));
    EXPECT_EQ(normalLines.back(), FormatJsonLine({ BASE_MS + 30000, EndEvent{ EndReason::Destroy,
        normalLines.size() - 1, 0 } }));
    EXPECT_EQ(normalLines.size(), crashedLines.size());
    EXPECT_TRUE(Contains(crashedLines[crashedLines.size() - 2], "\"kill\":true"));
    EXPECT_EQ(crashedLines.back(), FormatJsonLine({ crashedMs + 90000, EndEvent{ EndReason::CrashRecovery,
        crashedLines.size() - 1, 0 } }));
    EXPECT_FALSE(fs::exists(root / "active" / (crashedBoot + "_" + crashed.uid + ".jsonl")));
}
}
