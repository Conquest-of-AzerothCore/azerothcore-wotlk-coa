#ifndef MOD_COA_COMBATLOG_EVENTS_H
#define MOD_COA_COMBATLOG_EVENTS_H

#include "CombatLogScript.h"
#include "Define.h"

#include <array>
#include <optional>
#include <string>
#include <variant>
#include <vector>

// NDJSON v1 ("coaclog" v1) records: one CombatLogEvent per line. GUIDs are raw ObjectGuid values, 0 meaning null
// where the contract allows it, and every time is a UTC Unix timestamp in milliseconds.
namespace CoaCombatLog
{
    constexpr uint32 NDJSON_VERSION = 1;

    enum class InstanceKind : uint8
    {
        Dungeon,
        Raid,
        WorldBoss
    };

    enum class Role : uint8
    {
        Tank,
        Healer,
        Dps
    };

    enum class EndReason : uint8
    {
        Destroy,
        Shutdown,
        CrashRecovery
    };

    struct MetaEvent
    {
        std::string uid;
        std::string realm;
        std::string boot;
        uint32 mapId = 0;
        uint32 instanceId = 0;
        uint8 difficulty = 0;
        InstanceKind kind = InstanceKind::Dungeon;
        bool mythicPlus = false;
        std::optional<uint16> keystoneLevel;
    };

    struct GuildInfo
    {
        uint32 id = 0;
        std::string name;
        std::string faction;
    };

    struct TalentEntry
    {
        uint32 entryId = 0;
        uint32 rank = 0;
    };

    struct GearItem
    {
        uint8 slot = 0;
        uint32 itemId = 0;
        uint32 enchantId = 0;
        std::array<uint32, 3> gems = { };
    };

    struct RosterEvent
    {
        uint64 guid = 0;
        std::string name;
        uint8 classId = 0;
        uint32 specialization = 0;
        Role role = Role::Dps;
        uint8 level = 0;
        float itemLevel = 0.0f;
        std::optional<GuildInfo> guild;
        std::vector<TalentEntry> talents;
        std::vector<GearItem> gear;
    };

    struct UnitEvent
    {
        uint64 guid = 0;
        uint32 entry = 0;
        std::string name;
        uint64 owner = 0;
        bool pet = false;
        bool boss = false;
    };

    struct MythicPlusStartEvent
    {
        uint32 lfgId = 0;
        uint16 level = 0;
        std::vector<uint32> affixes;
        uint32 timeLimitMs = 0;
        uint32 forcesRequired = 0;
    };

    struct MythicPlusEndEvent
    {
        bool completed = false;
        bool timed = false;
        uint32 elapsedMs = 0;
        uint32 forces = 0;
        uint32 forcesRequired = 0;
    };

    struct EncounterStartEvent
    {
        uint32 encounterId = 0;
        std::optional<uint32> entry;
        std::string name;
    };

    struct EncounterEndEvent
    {
        uint32 encounterId = 0;
        std::optional<uint32> entry;
        std::string name;
        bool kill = false;
    };

    struct DamageEvent
    {
        uint64 source = 0;
        uint64 target = 0;
        uint32 spellId = 0;
        uint32 schoolMask = 0;
        CombatLogDamageKind kind = CombatLogDamageKind::Spell;
        uint32 amount = 0;
        uint32 overkill = 0;
        uint32 absorbed = 0;
        uint32 resisted = 0;
        uint32 blocked = 0;
        bool crit = false;
    };

    struct MissEvent
    {
        uint64 source = 0;
        uint64 target = 0;
        uint32 spellId = 0;
        bool isSpell = false;
        uint8 missInfo = 0;
        uint32 absorbed = 0;
    };

    struct HealEvent
    {
        uint64 source = 0;
        uint64 target = 0;
        uint32 spellId = 0;
        bool periodic = false;
        uint32 amount = 0;
        uint32 overheal = 0;
        uint32 absorbed = 0;
        bool crit = false;
    };

    struct AbsorbEvent
    {
        uint64 source = 0;
        uint64 target = 0;
        uint32 spellId = 0;
        uint32 amount = 0;
        uint64 attacker = 0;
        uint32 attackSpellId = 0;
    };

    struct AuraEvent
    {
        uint64 source = 0;
        uint64 target = 0;
        uint32 spellId = 0;
        CombatLogAuraOp op = CombatLogAuraOp::Applied;
        uint16 stacks = 0;
        bool debuff = false;
    };

    struct CastEvent
    {
        uint64 source = 0;
        uint64 target = 0;
        uint32 spellId = 0;
        bool go = false;
    };

    struct DispelEvent
    {
        uint64 source = 0;
        uint64 target = 0;
        uint32 spellId = 0;
        uint32 extraSpellId = 0;
        CombatLogDispelOp op = CombatLogDispelOp::Dispel;
    };

    struct PowerEvent
    {
        uint64 source = 0;
        uint64 target = 0;
        uint32 spellId = 0;
        uint8 powerType = 0;
        uint32 amount = 0;
    };

    struct DeathEvent
    {
        uint64 target = 0;
        uint64 killer = 0;
    };

    constexpr std::size_t UNIT_STATE_MAX_POWERS = 7;

    // Raw server values of one power type: rage and runic power are stored in tenths of a point.
    struct PowerValue
    {
        uint8 type = 0;
        uint32 current = 0;
        uint32 maximum = 0;

        bool operator==(PowerValue const&) const = default;
    };

    // Health and powers of one unit, sampled while an encounter is open. The first line of a unit in an encounter
    // lists every power type it has; later lines list only the power types whose current or maximum value changed.
    struct UnitStateEvent
    {
        uint64 guid = 0;
        uint32 health = 0;
        uint32 maxHealth = 0;
        std::array<PowerValue, UNIT_STATE_MAX_POWERS> powers = { };
        uint8 powerCount = 0;
    };

    struct EndEvent
    {
        EndReason reason = EndReason::Destroy;
        uint64 events = 0;
        uint64 dropped = 0;
    };

    using CombatLogPayload = std::variant<MetaEvent, RosterEvent, UnitEvent, MythicPlusStartEvent, MythicPlusEndEvent,
        EncounterStartEvent, EncounterEndEvent, DamageEvent, MissEvent, HealEvent, AbsorbEvent, AuraEvent,
        CastEvent, DispelEvent, PowerEvent, DeathEvent, UnitStateEvent, EndEvent>;

    struct CombatLogEvent
    {
        int64 timeMs = 0;
        CombatLogPayload payload;
    };

    // Gear slots are 1-based client inventory slots (1..19): EQUIPMENT_SLOT_HEAD is slot 1.
    constexpr uint8 GearSlotNumber(uint8 equipmentSlot)
    {
        return uint8(equipmentSlot + 1);
    }

    // Compact UTF-8 JSON object for one NDJSON line, without the trailing '\n'. Invalid UTF-8 sequences in strings
    // are replaced by U+FFFD so that every line stays decodable.
    std::string FormatJsonLine(CombatLogEvent const& ev);

    char const* MissTypeName(uint8 missInfo);

    // Receives the events of one logged instance. Push and Close run on map update threads and must neither block
    // nor perform I/O; Close is the last call the collector makes on a sink.
    class ICombatLogSink
    {
    public:
        virtual ~ICombatLogSink() = default;

        // Returns true if the event was accepted.
        virtual bool Push(CombatLogEvent&& ev) = 0;

        // discard is true when the instance recorded fewer significant events than MinSignificantEvents.
        virtual void Close(EndReason reason, bool discard) = 0;
    };
}

#endif
