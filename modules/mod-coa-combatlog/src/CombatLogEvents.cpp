#include "CombatLogEvents.h"

#include "SharedDefines.h"

#include <charconv>
#include <cmath>
#include <string_view>
#include <type_traits>

namespace CoaCombatLog
{
namespace
{
    class JsonWriter
    {
    public:
        JsonWriter()
        {
            _out.reserve(160);
            _out += '{';
        }

        std::string Finish()
        {
            _out += '}';
            return std::move(_out);
        }

        JsonWriter& Key(std::string_view key)
        {
            if (_out.size() > 1)
                _out += ',';
            _out += '"';
            _out += key;
            _out += "\":";
            return *this;
        }

        JsonWriter& Unsigned(std::string_view key, uint64 value)
        {
            Key(key);
            AppendUnsigned(value);
            return *this;
        }

        JsonWriter& Signed(std::string_view key, int64 value)
        {
            Key(key);
            char buffer[24];
            auto const result = std::to_chars(buffer, buffer + sizeof(buffer), value);
            _out.append(buffer, result.ptr);
            return *this;
        }

        JsonWriter& Bit(std::string_view key, bool value)
        {
            Key(key);
            _out += value ? '1' : '0';
            return *this;
        }

        JsonWriter& Boolean(std::string_view key, bool value)
        {
            Key(key);
            _out += value ? "true" : "false";
            return *this;
        }

        JsonWriter& Null(std::string_view key)
        {
            Key(key);
            _out += "null";
            return *this;
        }

        JsonWriter& String(std::string_view key, std::string_view value)
        {
            Key(key);
            AppendString(value);
            return *this;
        }

        JsonWriter& Guid(std::string_view key, uint64 guid)
        {
            Key(key);
            AppendGuid(guid);
            return *this;
        }

        JsonWriter& OptionalGuid(std::string_view key, uint64 guid)
        {
            return guid ? Guid(key, guid) : Null(key);
        }

        JsonWriter& OptionalUnsigned(std::string_view key, std::optional<uint64> value)
        {
            return value ? Unsigned(key, *value) : Null(key);
        }

        JsonWriter& Float(std::string_view key, float value)
        {
            Key(key);
            if (!std::isfinite(value) || value < 0.0f)
                value = 0.0f;
            char buffer[48];
            auto const result = std::to_chars(buffer, buffer + sizeof(buffer), value, std::chars_format::fixed, 2);
            if (result.ec == std::errc())
                _out.append(buffer, result.ptr);
            else
                _out += '0';
            return *this;
        }

        JsonWriter& Raw(std::string_view key)
        {
            return Key(key);
        }

        void AppendRaw(char c)
        {
            _out += c;
        }

        void AppendUnsigned(uint64 value)
        {
            char buffer[24];
            auto const result = std::to_chars(buffer, buffer + sizeof(buffer), value);
            _out.append(buffer, result.ptr);
        }

        void AppendString(std::string_view value)
        {
            _out += '"';
            std::size_t i = 0;
            while (i < value.size())
            {
                unsigned char const c = static_cast<unsigned char>(value[i]);
                if (c < 0x80)
                {
                    AppendAscii(c);
                    ++i;
                    continue;
                }
                std::size_t const length = Utf8SequenceLength(value, i);
                if (length)
                    _out.append(value.substr(i, length));
                else
                    _out += "\\ufffd";
                i += length ? length : 1;
            }
            _out += '"';
        }

    private:
        void AppendGuid(uint64 guid)
        {
            static constexpr char Digits[] = "0123456789ABCDEF";
            char buffer[20] = { '"', '0', 'x' };
            for (int nibble = 0; nibble < 16; ++nibble)
                buffer[3 + nibble] = Digits[(guid >> (60 - 4 * nibble)) & 0xF];
            buffer[19] = '"';
            _out.append(buffer, sizeof(buffer));
        }

        void AppendAscii(unsigned char c)
        {
            switch (c)
            {
                case '"':
                    _out += "\\\"";
                    return;
                case '\\':
                    _out += "\\\\";
                    return;
                case '\b':
                    _out += "\\b";
                    return;
                case '\f':
                    _out += "\\f";
                    return;
                case '\n':
                    _out += "\\n";
                    return;
                case '\r':
                    _out += "\\r";
                    return;
                case '\t':
                    _out += "\\t";
                    return;
                default:
                    break;
            }
            if (c < 0x20)
            {
                static constexpr char Digits[] = "0123456789abcdef";
                char const escaped[] = { '\\', 'u', '0', '0', Digits[c >> 4], Digits[c & 0xF] };
                _out.append(escaped, sizeof(escaped));
                return;
            }
            _out += char(c);
        }

        // Length of the well-formed UTF-8 sequence starting at position, 0 when it is not well formed.
        static std::size_t Utf8SequenceLength(std::string_view text, std::size_t position)
        {
            auto const byte = [&](std::size_t offset)
            {
                return static_cast<unsigned char>(text[position + offset]);
            };
            auto const continuation = [&](std::size_t offset)
            {
                return position + offset < text.size() && (byte(offset) & 0xC0) == 0x80;
            };

            unsigned char const lead = byte(0);
            if (lead >= 0xC2 && lead <= 0xDF)
                return continuation(1) ? 2 : 0;
            if (lead >= 0xE0 && lead <= 0xEF)
            {
                if (!continuation(1) || !continuation(2))
                    return 0;
                unsigned char const second = byte(1);
                if ((lead == 0xE0 && second < 0xA0) || (lead == 0xED && second > 0x9F))
                    return 0;
                return 3;
            }
            if (lead >= 0xF0 && lead <= 0xF4)
            {
                if (!continuation(1) || !continuation(2) || !continuation(3))
                    return 0;
                unsigned char const second = byte(1);
                if ((lead == 0xF0 && second < 0x90) || (lead == 0xF4 && second > 0x8F))
                    return 0;
                return 4;
            }
            return 0;
        }

        std::string _out;
    };

    char const* InstanceKindName(InstanceKind kind)
    {
        switch (kind)
        {
            case InstanceKind::Raid:
                return "raid";
            case InstanceKind::WorldBoss:
                return "world_boss";
            default:
                return "dungeon";
        }
    }

    char const* RoleName(Role role)
    {
        switch (role)
        {
            case Role::Tank:
                return "tank";
            case Role::Healer:
                return "healer";
            default:
                return "dps";
        }
    }

    char const* DamageKindName(CombatLogDamageKind kind)
    {
        switch (kind)
        {
            case CombatLogDamageKind::Periodic:
                return "dot";
            case CombatLogDamageKind::Swing:
                return "swing";
            case CombatLogDamageKind::Shield:
                return "shield";
            case CombatLogDamageKind::Environment:
                return "env";
            default:
                return "spell";
        }
    }

    char const* AuraOpName(CombatLogAuraOp op)
    {
        switch (op)
        {
            case CombatLogAuraOp::Removed:
                return "rem";
            case CombatLogAuraOp::Refreshed:
                return "ref";
            case CombatLogAuraOp::Dose:
                return "dose";
            default:
                return "app";
        }
    }

    char const* DispelOpName(CombatLogDispelOp op)
    {
        switch (op)
        {
            case CombatLogDispelOp::Steal:
                return "steal";
            case CombatLogDispelOp::Interrupt:
                return "int";
            default:
                return "dispel";
        }
    }

    char const* EndReasonName(EndReason reason)
    {
        switch (reason)
        {
            case EndReason::Shutdown:
                return "shutdown";
            case EndReason::CrashRecovery:
                return "crash_recovery";
            default:
                return "destroy";
        }
    }

    void Write(JsonWriter& json, MetaEvent const& ev)
    {
        json.String("uid", ev.uid).String("realm", ev.realm).String("boot", ev.boot).Unsigned("map", ev.mapId)
            .Unsigned("inst", ev.instanceId).Unsigned("diff", ev.difficulty).String("kind", InstanceKindName(ev.kind))
            .Boolean("mp", ev.mythicPlus).OptionalUnsigned("ks", ev.keystoneLevel);
    }

    void Write(JsonWriter& json, RosterEvent const& ev)
    {
        json.Guid("g", ev.guid).String("n", ev.name).Unsigned("cls", ev.classId).Unsigned("spec", ev.specialization)
            .String("role", RoleName(ev.role)).Unsigned("lvl", ev.level).Float("ilvl", ev.itemLevel);

        if (ev.guild)
        {
            json.Raw("gld");
            json.AppendRaw('{');
            json.AppendString("id");
            json.AppendRaw(':');
            json.AppendUnsigned(ev.guild->id);
            json.AppendRaw(',');
            json.AppendString("n");
            json.AppendRaw(':');
            json.AppendString(ev.guild->name);
            json.AppendRaw(',');
            json.AppendString("f");
            json.AppendRaw(':');
            json.AppendString(ev.guild->faction);
            json.AppendRaw('}');
        }
        else
            json.Null("gld");

        json.Raw("tal");
        json.AppendRaw('[');
        for (std::size_t i = 0; i < ev.talents.size(); ++i)
        {
            if (i)
                json.AppendRaw(',');
            json.AppendRaw('[');
            json.AppendUnsigned(ev.talents[i].entryId);
            json.AppendRaw(',');
            json.AppendUnsigned(ev.talents[i].rank);
            json.AppendRaw(']');
        }
        json.AppendRaw(']');

        json.Raw("gear");
        json.AppendRaw('[');
        for (std::size_t i = 0; i < ev.gear.size(); ++i)
        {
            GearItem const& item = ev.gear[i];
            if (i)
                json.AppendRaw(',');
            json.AppendRaw('[');
            json.AppendUnsigned(item.slot);
            json.AppendRaw(',');
            json.AppendUnsigned(item.itemId);
            json.AppendRaw(',');
            json.AppendUnsigned(item.enchantId);
            json.AppendRaw(',');
            json.AppendRaw('[');
            for (std::size_t gem = 0; gem < item.gems.size(); ++gem)
            {
                if (gem)
                    json.AppendRaw(',');
                json.AppendUnsigned(item.gems[gem]);
            }
            json.AppendRaw(']');
            json.AppendRaw(']');
        }
        json.AppendRaw(']');
    }

    void Write(JsonWriter& json, UnitEvent const& ev)
    {
        json.Guid("g", ev.guid).Unsigned("ent", ev.entry).String("n", ev.name).OptionalGuid("own", ev.owner)
            .Boolean("pet", ev.pet).Boolean("boss", ev.boss);
    }

    void Write(JsonWriter& json, MythicPlusStartEvent const& ev)
    {
        json.Unsigned("lfg", ev.lfgId).Unsigned("lvl", ev.level).Raw("aff");
        json.AppendRaw('[');
        for (std::size_t i = 0; i < ev.affixes.size(); ++i)
        {
            if (i)
                json.AppendRaw(',');
            json.AppendUnsigned(ev.affixes[i]);
        }
        json.AppendRaw(']');
        json.Unsigned("limit_ms", ev.timeLimitMs).Unsigned("forces_req", ev.forcesRequired);
    }

    void Write(JsonWriter& json, MythicPlusEndEvent const& ev)
    {
        json.Boolean("ok", ev.completed).Boolean("timed", ev.timed).Unsigned("elapsed_ms", ev.elapsedMs)
            .Unsigned("forces", ev.forces).Unsigned("forces_req", ev.forcesRequired);
    }

    void Write(JsonWriter& json, EncounterStartEvent const& ev)
    {
        json.Unsigned("id", ev.encounterId).OptionalUnsigned("ent", ev.entry).String("n", ev.name);
    }

    void Write(JsonWriter& json, EncounterEndEvent const& ev)
    {
        json.Unsigned("id", ev.encounterId).OptionalUnsigned("ent", ev.entry).String("n", ev.name)
            .Boolean("kill", ev.kill);
    }

    void Write(JsonWriter& json, DamageEvent const& ev)
    {
        json.OptionalGuid("s", ev.source).Guid("d", ev.target).Unsigned("sp", ev.spellId)
            .Unsigned("sch", ev.schoolMask).String("k", DamageKindName(ev.kind)).Unsigned("amt", ev.amount)
            .Unsigned("ok", ev.overkill).Unsigned("abs", ev.absorbed).Unsigned("res", ev.resisted)
            .Unsigned("blk", ev.blocked).Bit("crit", ev.crit);
    }

    void Write(JsonWriter& json, MissEvent const& ev)
    {
        json.OptionalGuid("s", ev.source).Guid("d", ev.target).Unsigned("sp", ev.spellId)
            .String("k", ev.isSpell ? "spell" : "swing").String("mt", MissTypeName(ev.missInfo))
            .Unsigned("amt", ev.absorbed);
    }

    void Write(JsonWriter& json, HealEvent const& ev)
    {
        json.OptionalGuid("s", ev.source).Guid("d", ev.target).Unsigned("sp", ev.spellId)
            .String("k", ev.periodic ? "hot" : "direct").Unsigned("amt", ev.amount).Unsigned("oh", ev.overheal)
            .Unsigned("abs", ev.absorbed).Bit("crit", ev.crit);
    }

    void Write(JsonWriter& json, AbsorbEvent const& ev)
    {
        json.OptionalGuid("s", ev.source).Guid("d", ev.target).Unsigned("sp", ev.spellId)
            .Unsigned("amt", ev.amount).OptionalGuid("src", ev.attacker).Unsigned("asp", ev.attackSpellId);
    }

    void Write(JsonWriter& json, AuraEvent const& ev)
    {
        json.OptionalGuid("s", ev.source).Guid("d", ev.target).Unsigned("sp", ev.spellId)
            .String("op", AuraOpName(ev.op)).Unsigned("stk", ev.stacks).Bit("debuff", ev.debuff);
    }

    void Write(JsonWriter& json, CastEvent const& ev)
    {
        json.Guid("s", ev.source).OptionalGuid("d", ev.target).Unsigned("sp", ev.spellId)
            .String("op", ev.go ? "go" : "start");
    }

    void Write(JsonWriter& json, DispelEvent const& ev)
    {
        json.Guid("s", ev.source).Guid("d", ev.target).Unsigned("sp", ev.spellId).Unsigned("xsp", ev.extraSpellId)
            .String("op", DispelOpName(ev.op));
    }

    void Write(JsonWriter& json, PowerEvent const& ev)
    {
        json.OptionalGuid("s", ev.source).Guid("d", ev.target).Unsigned("sp", ev.spellId)
            .Unsigned("pt", ev.powerType).Unsigned("amt", ev.amount);
    }

    void Write(JsonWriter& json, DeathEvent const& ev)
    {
        json.Guid("d", ev.target).OptionalGuid("k", ev.killer);
    }

    void Write(JsonWriter& json, UnitStateEvent const& ev)
    {
        json.Guid("g", ev.guid).Unsigned("hp", ev.health).Unsigned("mhp", ev.maxHealth).Raw("pw");
        json.AppendRaw('[');
        for (std::size_t i = 0; i < ev.powerCount; ++i)
        {
            PowerValue const& power = ev.powers[i];
            if (i)
                json.AppendRaw(',');
            json.AppendRaw('[');
            json.AppendUnsigned(power.type);
            json.AppendRaw(',');
            json.AppendUnsigned(power.current);
            json.AppendRaw(',');
            json.AppendUnsigned(power.maximum);
            json.AppendRaw(']');
        }
        json.AppendRaw(']');
    }

    void Write(JsonWriter& json, EndEvent const& ev)
    {
        json.String("reason", EndReasonName(ev.reason)).Unsigned("events", ev.events).Unsigned("dropped", ev.dropped);
    }

    template<class T>
    constexpr char const* EventTypeName()
    {
        if constexpr (std::is_same_v<T, MetaEvent>)
            return "meta";
        else if constexpr (std::is_same_v<T, RosterEvent>)
            return "roster";
        else if constexpr (std::is_same_v<T, UnitEvent>)
            return "unit";
        else if constexpr (std::is_same_v<T, MythicPlusStartEvent>)
            return "mp_start";
        else if constexpr (std::is_same_v<T, MythicPlusEndEvent>)
            return "mp_end";
        else if constexpr (std::is_same_v<T, EncounterStartEvent>)
            return "enc_start";
        else if constexpr (std::is_same_v<T, EncounterEndEvent>)
            return "enc_end";
        else if constexpr (std::is_same_v<T, DamageEvent>)
            return "dmg";
        else if constexpr (std::is_same_v<T, MissEvent>)
            return "miss";
        else if constexpr (std::is_same_v<T, HealEvent>)
            return "heal";
        else if constexpr (std::is_same_v<T, AbsorbEvent>)
            return "abs";
        else if constexpr (std::is_same_v<T, AuraEvent>)
            return "aura";
        else if constexpr (std::is_same_v<T, CastEvent>)
            return "cast";
        else if constexpr (std::is_same_v<T, DispelEvent>)
            return "dispel";
        else if constexpr (std::is_same_v<T, PowerEvent>)
            return "pwr";
        else if constexpr (std::is_same_v<T, DeathEvent>)
            return "death";
        else if constexpr (std::is_same_v<T, UnitStateEvent>)
            return "state";
        else
            return "end";
    }
}

char const* MissTypeName(uint8 missInfo)
{
    switch (missInfo)
    {
        case SPELL_MISS_RESIST:
            return "RESIST";
        case SPELL_MISS_DODGE:
            return "DODGE";
        case SPELL_MISS_PARRY:
            return "PARRY";
        case SPELL_MISS_BLOCK:
            return "BLOCK";
        case SPELL_MISS_EVADE:
            return "EVADE";
        case SPELL_MISS_IMMUNE:
        case SPELL_MISS_IMMUNE2:
            return "IMMUNE";
        case SPELL_MISS_DEFLECT:
            return "DEFLECT";
        case SPELL_MISS_ABSORB:
            return "ABSORB";
        case SPELL_MISS_REFLECT:
            return "REFLECT";
        default:
            return "MISS";
    }
}

std::string FormatJsonLine(CombatLogEvent const& ev)
{
    JsonWriter json;
    std::visit([&](auto const& payload)
    {
        using T = std::decay_t<decltype(payload)>;
        if constexpr (std::is_same_v<T, MetaEvent>)
            json.Unsigned("v", NDJSON_VERSION);
        json.String("e", EventTypeName<T>()).Signed("t", ev.timeMs);
        Write(json, payload);
    }, ev.payload);
    return json.Finish();
}
}
