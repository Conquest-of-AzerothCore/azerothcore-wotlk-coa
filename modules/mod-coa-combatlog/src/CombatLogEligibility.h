#ifndef MOD_COA_COMBATLOG_ELIGIBILITY_H
#define MOD_COA_COMBATLOG_ELIGIBILITY_H

#include "CombatLogEvents.h"
#include "Define.h"

#include <algorithm>
#include <atomic>
#include <charconv>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>

namespace CoaCombatLog
{
    constexpr std::size_t REALM_SLUG_MAX_LENGTH = 32;
    constexpr std::size_t BOOT_ID_MAX_LENGTH = 32;
    constexpr std::size_t INSTANCE_UID_MAX_LENGTH = 128;
    inline constexpr uint32 WORLD_BOSS_TYPE_FLAG = 0x00000004U; // CREATURE_TYPE_FLAG_BOSS_MOB
    inline constexpr uint32 WORLD_BOSS_RANK = 3U;               // CREATURE_ELITE_WORLDBOSS
    inline constexpr int64 WORLD_BOSS_ROTATE_GRACE_MS = 2000;

    // Matches Creature::IsEngaged/WorldBoss detection on custom CoA bosses such as Kaldros (rank 3, type_flags 0).
    inline bool IsWorldBossTemplate(bool isPet, uint32 typeFlags, uint32 rank)
    {
        return !isPet && ((typeFlags & WORLD_BOSS_TYPE_FLAG) != 0 || rank == WORLD_BOSS_RANK);
    }

    struct UnitSnapshot
    {
        uint32 entry = 0;
        uint64 owner = 0;
        bool pet = false;
        bool boss = false;

        bool operator==(UnitSnapshot const&) const = default;
    };

    class UnitRegistry
    {
    public:
        bool NeedsEmit(uint64 guid, UnitSnapshot const& snapshot) const
        {
            auto const itr = _known.find(guid);
            return itr == _known.end() || itr->second != snapshot;
        }

        void MarkEmitted(uint64 guid, UnitSnapshot const& snapshot)
        {
            _known.insert_or_assign(guid, snapshot);
        }

        void Clear()
        {
            _known.clear();
        }

    private:
        std::unordered_map<uint64, UnitSnapshot> _known;
    };

    struct ActiveWorldBossPull
    {
        uint64 guid = 0;
        uint32 entry = 0;
        std::string name;
    };

    // At most one World Boss encounter window per map, as the decoder keeps only one open: the first boss to
    // start it owns it, and every other boss-flagged creature is ignored until the owner ends it.
    class WorldBossPullTracker
    {
    public:
        bool IsOpen() const { return _active.has_value(); }

        // Guid of the boss that owns the open window, 0 when none is open.
        uint64 OwnerGuid() const { return _active ? _active->guid : 0; }

        bool TryStart(uint64 guid, uint32 entry, std::string name)
        {
            if (_active)
                return false;
            _active = ActiveWorldBossPull{ guid, entry, std::move(name) };
            return true;
        }

        // Closes the window and returns it, only for the guid that owns it.
        std::optional<ActiveWorldBossPull> End(uint64 guid)
        {
            if (!_active || _active->guid != guid)
                return std::nullopt;
            std::optional<ActiveWorldBossPull> pull = std::move(_active);
            _active.reset();
            return pull;
        }

    private:
        std::optional<ActiveWorldBossPull> _active;
    };

    // Strictly increasing instance creation times: two instances (or a rotation) created within the same
    // millisecond still get distinct uids, so a new stream never reuses the file name of an older one.
    class CreatedMsSequence
    {
    public:
        int64 Next(int64 nowMs)
        {
            int64 last = _last.load(std::memory_order_relaxed);
            int64 next = 0;
            do
            {
                next = std::max(nowMs, last + 1);
            } while (!_last.compare_exchange_weak(last, next, std::memory_order_relaxed));
            return next;
        }

    private:
        std::atomic<int64> _last{ 0 };
    };

    struct Config
    {
        bool enabled = false;
        bool logDungeons = true;
        bool logRaids = true;
        bool logWorldBosses = true;
        uint8 dungeonMinSpawnMode = 1;
        std::string realmName = "Conquest of Azeroth";
        std::string spoolDir = "combatlogs";
        uint64 spoolMaxBytes = 5368709120ULL;
        uint32 flushIntervalMs = 2000;
        uint32 queueCapacity = 32768;
        std::set<uint32> worldBossMapIds = { 880, 881, 882, 883, 884, 889, 890 };
        std::set<uint32> raidMapIds = { 249, 309, 409, 469, 509, 531, 533 };
        uint32 minSignificantEvents = 1;
    };

    // Comma or whitespace separated map ids; tokens that are not decimal uint32 values are skipped.
    inline std::set<uint32> ParseMapIdList(std::string_view text)
    {
        std::set<uint32> ids;
        std::size_t position = 0;
        while (position < text.size())
        {
            std::size_t const end = text.find_first_of(", \t", position);
            std::size_t const length = end == std::string_view::npos ? text.npos : end - position;
            std::string_view const token = text.substr(position, length);
            uint32 id = 0;
            auto const [last, error] = std::from_chars(token.data(), token.data() + token.size(), id);
            if (!token.empty() && error == std::errc() && last == token.data() + token.size())
                ids.insert(id);
            if (end == std::string_view::npos)
                break;
            position = end + 1;
        }
        return ids;
    }

    inline std::optional<std::set<uint32>> ParseConfiguredMapIdList(std::string_view text)
    {
        std::set<uint32> ids = ParseMapIdList(text);
        if (ids.empty() && text.find_first_not_of(" \t\r\n") != text.npos)
            return std::nullopt;
        return ids;
    }

    inline bool IsWorldBossMap(uint32 mapId, Config const& cfg)
    {
        return cfg.worldBossMapIds.contains(mapId);
    }

    inline bool IsEligibleMap(uint32 mapId, bool isRaid, bool isNonRaidDungeon, uint8 spawnMode, Config const& cfg)
    {
        if (!cfg.enabled)
            return false;
        if (IsWorldBossMap(mapId, cfg))
            return cfg.logWorldBosses;
        if (isRaid && (cfg.raidMapIds.empty() || cfg.raidMapIds.contains(mapId)))
            return cfg.logRaids;
        if (isNonRaidDungeon && spawnMode >= cfg.dungeonMinSpawnMode)
            return cfg.logDungeons;
        return false;
    }

    inline InstanceKind ClassifyMap(uint32 mapId, bool isRaid, Config const& cfg)
    {
        if (IsWorldBossMap(mapId, cfg))
            return InstanceKind::WorldBoss;
        return isRaid ? InstanceKind::Raid : InstanceKind::Dungeon;
    }

    inline bool IsAsciiAlphanumeric(char c)
    {
        return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }

    inline char AsciiLower(char c)
    {
        return (c >= 'A' && c <= 'Z') ? char(c - 'A' + 'a') : c;
    }

    // ASCII [a-z0-9] runs joined by single '-', at most maxLength characters, never empty.
    inline std::string MakeRealmSlug(std::string_view realm, std::size_t maxLength = REALM_SLUG_MAX_LENGTH)
    {
        std::string slug;
        bool pendingSeparator = false;
        for (char const c : realm)
        {
            if (!IsAsciiAlphanumeric(c))
            {
                pendingSeparator = !slug.empty();
                continue;
            }
            if (pendingSeparator)
                slug += '-';
            pendingSeparator = false;
            slug += AsciiLower(c);
        }
        if (slug.size() > maxLength)
            slug.resize(maxLength);
        while (!slug.empty() && slug.back() == '-')
            slug.pop_back();
        return slug.empty() ? std::string("realm") : slug;
    }

    inline bool IsValidInstanceUid(std::string_view uid)
    {
        if (uid.empty() || uid.size() > INSTANCE_UID_MAX_LENGTH || uid == "." || uid.find("..") != uid.npos)
            return false;
        for (char const c : uid)
            if (!IsAsciiAlphanumeric(c) && c != '.' && c != '_' && c != '-')
                return false;
        return true;
    }

    // <realm_slug>-<boot>-<map>-<inst>-<created_ms>, shortening the realm slug when the result would not fit.
    inline std::string BuildInstanceUid(std::string_view realm, std::string_view boot, uint32 mapId, uint32 instanceId,
        uint64 createdMs)
    {
        std::string bootPart;
        for (char const c : boot)
            if (IsAsciiAlphanumeric(c) && bootPart.size() < BOOT_ID_MAX_LENGTH)
                bootPart += AsciiLower(c);
        if (bootPart.empty())
            bootPart = "0";

        std::string const suffix = "-" + bootPart + "-" + std::to_string(mapId) + "-" + std::to_string(instanceId) +
            "-" + std::to_string(createdMs);
        std::size_t const room = INSTANCE_UID_MAX_LENGTH - suffix.size();
        return MakeRealmSlug(realm, std::min(REALM_SLUG_MAX_LENGTH, room)) + suffix;
    }
}

#endif
