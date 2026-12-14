/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_CLASS_TUNING_CONFIG_POLICY_H
#define ASCENSION_CLASS_TUNING_CONFIG_POLICY_H

#include "AscensionClassTuningData.h"
#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace AscensionClassTuningConfigPolicy
{
    enum class TuningSlot : std::uint8_t
    {
        PvEDamage = 0,
        DamageTaken = 1,
        HealingDone = 2,
        PvPDamage = 3,
        PvPDamageTaken = 4
    };

    inline constexpr std::size_t SlotCount = 5;
    inline constexpr std::size_t EntryCount = AscensionClassTuning::Entries.size();
    inline constexpr std::uint8_t AllSlotsMask = static_cast<std::uint8_t>((1u << SlotCount) - 1u);

    inline constexpr std::int32_t MinPercent = -100;
    inline constexpr std::int32_t MaxPercent = 1000;
    inline constexpr std::uint32_t MinRampLevel = 10;
    inline constexpr std::uint32_t MaxRampLevel = 60;
    inline constexpr std::int64_t RampSpan = 50;

    inline constexpr std::string_view KeyPrefix = "ClassTuning.";
    inline constexpr std::string_view EnableKey = "ClassTuning.Config.Enable";

    constexpr std::uint8_t SlotMask(TuningSlot slot)
    {
        return static_cast<std::uint8_t>(1u << static_cast<std::uint8_t>(slot));
    }

    constexpr std::uint8_t WithoutSlot(TuningSlot slot)
    {
        return static_cast<std::uint8_t>(AllSlotsMask ^ SlotMask(slot));
    }

    inline constexpr std::array<TuningSlot, SlotCount> AllSlots = {{
        TuningSlot::PvEDamage,
        TuningSlot::DamageTaken,
        TuningSlot::HealingDone,
        TuningSlot::PvPDamage,
        TuningSlot::PvPDamageTaken
    }};

    constexpr std::uint16_t ExpectedAuraName(TuningSlot slot)
    {
        switch (slot)
        {
            case TuningSlot::PvEDamage:
                return 341;
            case TuningSlot::DamageTaken:
                return 87;
            case TuningSlot::HealingDone:
                return 136;
            case TuningSlot::PvPDamage:
                return 322;
            case TuningSlot::PvPDamageTaken:
                return 87;
            default:
                return 0;
        }
    }

    constexpr std::uint8_t EffectIndexFor(TuningSlot slot)
    {
        switch (slot)
        {
            case TuningSlot::PvEDamage:
            case TuningSlot::PvPDamage:
                return 0;
            case TuningSlot::DamageTaken:
            case TuningSlot::PvPDamageTaken:
                return 1;
            case TuningSlot::HealingDone:
                return 2;
            default:
                return 0;
        }
    }

    constexpr bool IsPvpSlot(TuningSlot slot)
    {
        return slot == TuningSlot::PvPDamage || slot == TuningSlot::PvPDamageTaken;
    }

    constexpr std::string_view SlotKeyName(TuningSlot slot)
    {
        switch (slot)
        {
            case TuningSlot::PvEDamage:
                return "PvEDamage";
            case TuningSlot::DamageTaken:
                return "DamageTaken";
            case TuningSlot::HealingDone:
                return "HealingDone";
            case TuningSlot::PvPDamage:
                return "PvPDamage";
            case TuningSlot::PvPDamageTaken:
                return "PvPDamageTaken";
            default:
                return "";
        }
    }

    struct EntryDescriptor
    {
        std::uint32_t SpellId;
        std::string_view ClassKey;
        std::string_view SpecKey;
        std::uint8_t SupportedSlots;
    };

    inline constexpr std::array<EntryDescriptor, EntryCount> EntryDescriptors = {{
        { 887000, "Barbarian", "Class", WithoutSlot(TuningSlot::DamageTaken) },
        { 887001, "WitchDoctor", "Class", AllSlotsMask },
        { 887002, "Felsworn", "Class", AllSlotsMask },
        { 887003, "WitchHunter", "Class", AllSlotsMask },
        { 887004, "Stormbringer", "Class", WithoutSlot(TuningSlot::HealingDone) },
        { 887005, "KnightOfXoroth", "Class", AllSlotsMask },
        { 887006, "Guardian", "Class", AllSlotsMask },
        { 887007, "Templar", "Class", AllSlotsMask },
        { 887008, "Bloodmage", "Class", AllSlotsMask },
        { 887009, "Ranger", "Class", AllSlotsMask },
        { 887010, "Chronomancer", "Class", AllSlotsMask },
        { 887011, "Necromancer", "Class", AllSlotsMask },
        { 887012, "Pyromancer", "Class", AllSlotsMask },
        { 887013, "Cultist", "Class", AllSlotsMask },
        { 887014, "Starcaller", "Class", AllSlotsMask },
        { 887015, "SunCleric", "Class", AllSlotsMask },
        { 887016, "Tinker", "Class", AllSlotsMask },
        { 887017, "Venomancer", "Class", AllSlotsMask },
        { 887018, "Reaper", "Class", AllSlotsMask },
        { 887019, "Primalist", "Class", AllSlotsMask },
        { 887020, "Runemaster", "Class", AllSlotsMask },
        { 887021, "Barbarian", "Brutality", AllSlotsMask },
        { 887022, "Barbarian", "Headhunting", AllSlotsMask },
        { 887023, "Barbarian", "Ancestry", AllSlotsMask },
        { 887024, "WitchDoctor", "Voodoo", AllSlotsMask },
        { 887025, "WitchDoctor", "Brewing", AllSlotsMask },
        { 887026, "WitchDoctor", "Shadowhunting", AllSlotsMask },
        { 887027, "Felsworn", "Slayer", AllSlotsMask },
        { 887028, "Felsworn", "Infernal", AllSlotsMask },
        { 887029, "Felsworn", "Tyrant", AllSlotsMask },
        { 887030, "WitchHunter", "Boltslinger", AllSlotsMask },
        { 887031, "WitchHunter", "Houndmaster", AllSlotsMask },
        { 887032, "WitchHunter", "BlackKnight", AllSlotsMask },
        { 887033, "WitchHunter", "Inquisition", AllSlotsMask },
        { 887034, "Stormbringer", "Lightning", AllSlotsMask },
        { 887035, "Stormbringer", "Wind", AllSlotsMask },
        { 887036, "Stormbringer", "Maelstrom", AllSlotsMask },
        { 887037, "KnightOfXoroth", "War", AllSlotsMask },
        { 887038, "KnightOfXoroth", "Hellfire", AllSlotsMask },
        { 887039, "KnightOfXoroth", "Defiance", AllSlotsMask },
        { 887040, "Guardian", "Vanguard", AllSlotsMask },
        { 887041, "Guardian", "Inspiration", AllSlotsMask },
        { 887042, "Guardian", "Gladiator", AllSlotsMask },
        { 887043, "Templar", "Zealot", AllSlotsMask },
        { 887044, "Templar", "Oathkeeper", AllSlotsMask },
        { 887045, "Templar", "Crusader", AllSlotsMask },
        { 887046, "Bloodmage", "Sanguine", AllSlotsMask },
        { 887047, "Bloodmage", "Accursed", AllSlotsMask },
        { 887048, "Bloodmage", "Fleshweaver", AllSlotsMask },
        { 887049, "Bloodmage", "Eternal", AllSlotsMask },
        { 887050, "Ranger", "Archery", AllSlotsMask },
        { 887051, "Ranger", "Brigand", AllSlotsMask },
        { 887052, "Ranger", "Farstrider", AllSlotsMask },
        { 887053, "Chronomancer", "Infinite", AllSlotsMask },
        { 887054, "Chronomancer", "Time", AllSlotsMask },
        { 887055, "Chronomancer", "Artificer", AllSlotsMask },
        { 887056, "Necromancer", "Death", AllSlotsMask },
        { 887057, "Necromancer", "Rime", AllSlotsMask },
        { 887058, "Necromancer", "Animation", AllSlotsMask },
        { 887059, "Pyromancer", "Incineration", AllSlotsMask },
        { 887060, "Pyromancer", "Flameweaving", AllSlotsMask },
        { 887061, "Pyromancer", "Draconic", AllSlotsMask },
        { 887062, "Cultist", "Godblade", AllSlotsMask },
        { 887063, "Cultist", "Corruption", AllSlotsMask },
        { 887064, "Cultist", "Dreadnought", AllSlotsMask },
        { 887065, "Cultist", "Heretic", AllSlotsMask },
        { 887066, "Starcaller", "MoonGuard", AllSlotsMask },
        { 887067, "Starcaller", "Sentinel", AllSlotsMask },
        { 887068, "Starcaller", "MoonPriest", AllSlotsMask },
        { 887069, "Starcaller", "Warden", AllSlotsMask },
        { 887070, "SunCleric", "Piety", AllSlotsMask },
        { 887071, "SunCleric", "Valkyrie", AllSlotsMask },
        { 887072, "SunCleric", "Blessings", AllSlotsMask },
        { 887073, "SunCleric", "Seraphim", AllSlotsMask },
        { 887074, "Tinker", "Demolition", AllSlotsMask },
        { 887075, "Tinker", "Invention", AllSlotsMask },
        { 887076, "Tinker", "Mechanics", AllSlotsMask },
        { 887077, "Venomancer", "Rot", AllSlotsMask },
        { 887078, "Venomancer", "Stalking", AllSlotsMask },
        { 887079, "Venomancer", "Fortitude", AllSlotsMask },
        { 887080, "Venomancer", "Vizier", AllSlotsMask },
        { 887081, "Reaper", "Harvest", AllSlotsMask },
        { 887082, "Reaper", "Soul", AllSlotsMask },
        { 887083, "Reaper", "Domination", AllSlotsMask },
        { 887084, "Primalist", "Wildwalker", AllSlotsMask },
        { 887085, "Primalist", "MountainKing", AllSlotsMask },
        { 887086, "Primalist", "Geomancy", AllSlotsMask },
        { 887087, "Primalist", "Grovekeeper", WithoutSlot(TuningSlot::HealingDone) },
        { 887088, "Runemaster", "Glyphic", AllSlotsMask },
        { 887089, "Runemaster", "Engravement", AllSlotsMask },
        { 887090, "Runemaster", "Riftblade", AllSlotsMask }
    }};

    constexpr bool DescriptorsMatchEntries()
    {
        std::uint32_t const firstSpellId = AscensionClassTuning::Entries.front().SpellId;
        for (std::size_t i = 0; i < EntryCount; ++i)
        {
            if (EntryDescriptors[i].SpellId != AscensionClassTuning::Entries[i].SpellId)
                return false;
            if (EntryDescriptors[i].SpellId != firstSpellId + static_cast<std::uint32_t>(i))
                return false;
            if (EntryDescriptors[i].ClassKey.empty() || EntryDescriptors[i].SpecKey.empty())
                return false;
            if ((EntryDescriptors[i].SupportedSlots & AllSlotsMask) == 0)
                return false;
            for (std::size_t j = i + 1; j < EntryCount; ++j)
                if (EntryDescriptors[i].ClassKey == EntryDescriptors[j].ClassKey &&
                    EntryDescriptors[i].SpecKey == EntryDescriptors[j].SpecKey)
                    return false;
        }
        return true;
    }

    static_assert(DescriptorsMatchEntries());

    constexpr std::uint32_t SpellIdFor(std::size_t entryIndex, TuningSlot slot)
    {
        return EntryDescriptors[entryIndex].SpellId + (IsPvpSlot(slot) ? AscensionClassTuning::PvpSpellOffset : 0u);
    }

    constexpr bool EntrySupported(std::size_t entryIndex, TuningSlot slot)
    {
        return entryIndex < EntryCount && (EntryDescriptors[entryIndex].SupportedSlots & SlotMask(slot)) != 0;
    }

    struct SlotRef
    {
        std::size_t entryIndex = 0;
        TuningSlot slot = TuningSlot::PvEDamage;
        bool operator==(SlotRef const&) const = default;
    };

    constexpr std::optional<SlotRef> FindSlotForSpellEffect(std::uint32_t spellId, std::uint8_t effectIndex)
    {
        std::uint32_t const firstNormal = EntryDescriptors.front().SpellId;
        std::uint32_t const lastNormal = EntryDescriptors.back().SpellId;
        std::uint32_t const firstPvp = firstNormal + AscensionClassTuning::PvpSpellOffset;
        std::uint32_t const lastPvp = lastNormal + AscensionClassTuning::PvpSpellOffset;

        bool isPvp = false;
        std::size_t entryIndex = 0;
        if (spellId >= firstNormal && spellId <= lastNormal)
            entryIndex = static_cast<std::size_t>(spellId - firstNormal);
        else if (spellId >= firstPvp && spellId <= lastPvp)
        {
            isPvp = true;
            entryIndex = static_cast<std::size_t>(spellId - firstPvp);
        }
        else
            return std::nullopt;

        TuningSlot slot = TuningSlot::PvEDamage;
        if (!isPvp)
        {
            switch (effectIndex)
            {
                case 0:
                    slot = TuningSlot::PvEDamage;
                    break;
                case 1:
                    slot = TuningSlot::DamageTaken;
                    break;
                case 2:
                    slot = TuningSlot::HealingDone;
                    break;
                default:
                    return std::nullopt;
            }
        }
        else
        {
            switch (effectIndex)
            {
                case 0:
                    slot = TuningSlot::PvPDamage;
                    break;
                case 1:
                    slot = TuningSlot::PvPDamageTaken;
                    break;
                default:
                    return std::nullopt;
            }
        }

        if (!EntrySupported(entryIndex, slot))
            return std::nullopt;

        return SlotRef{ entryIndex, slot };
    }

    inline std::string BuildConfigKey(std::size_t entryIndex, TuningSlot slot)
    {
        EntryDescriptor const& entry = EntryDescriptors[entryIndex];
        std::string_view const slotName = SlotKeyName(slot);
        std::string key;
        key.reserve(KeyPrefix.size() + entry.ClassKey.size() + 1u + entry.SpecKey.size() + 1u + slotName.size());
        key.append(KeyPrefix);
        key.append(entry.ClassKey);
        key.push_back('.');
        key.append(entry.SpecKey);
        key.push_back('.');
        key.append(slotName);
        return key;
    }

    enum class KeyParseStatus : std::uint8_t
    {
        EnableToggle,
        Slot,
        UnsupportedSlot,
        Unknown
    };

    struct ParsedKey
    {
        KeyParseStatus status = KeyParseStatus::Unknown;
        std::optional<SlotRef> ref;
    };

    constexpr std::optional<TuningSlot> ParseSlotName(std::string_view name)
    {
        for (TuningSlot slot : AllSlots)
            if (SlotKeyName(slot) == name)
                return slot;
        return std::nullopt;
    }

    constexpr ParsedKey ParseConfigKey(std::string_view key)
    {
        if (key == EnableKey)
            return { KeyParseStatus::EnableToggle, std::nullopt };

        if (!key.starts_with(KeyPrefix))
            return { KeyParseStatus::Unknown, std::nullopt };

        std::string_view rest = key.substr(KeyPrefix.size());
        std::size_t const firstDot = rest.find('.');
        if (firstDot == std::string_view::npos)
            return { KeyParseStatus::Unknown, std::nullopt };

        std::string_view const classKey = rest.substr(0, firstDot);
        rest.remove_prefix(firstDot + 1);
        std::size_t const secondDot = rest.find('.');
        if (secondDot == std::string_view::npos)
            return { KeyParseStatus::Unknown, std::nullopt };

        std::string_view const specKey = rest.substr(0, secondDot);
        std::string_view const slotKey = rest.substr(secondDot + 1);
        if (slotKey.find('.') != std::string_view::npos)
            return { KeyParseStatus::Unknown, std::nullopt };

        std::optional<TuningSlot> const slot = ParseSlotName(slotKey);
        if (!slot)
            return { KeyParseStatus::Unknown, std::nullopt };

        for (std::size_t i = 0; i < EntryCount; ++i)
        {
            if (EntryDescriptors[i].ClassKey == classKey && EntryDescriptors[i].SpecKey == specKey)
            {
                SlotRef const ref{ i, *slot };
                if (!EntrySupported(i, *slot))
                    return { KeyParseStatus::UnsupportedSlot, ref };
                return { KeyParseStatus::Slot, ref };
            }
        }

        return { KeyParseStatus::Unknown, std::nullopt };
    }

    constexpr std::string_view TrimAscii(std::string_view text)
    {
        auto const isSpace = [](char ch)
        {
            return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
        };
        while (!text.empty() && isSpace(text.front()))
            text.remove_prefix(1);
        while (!text.empty() && isSpace(text.back()))
            text.remove_suffix(1);
        return text;
    }

    constexpr char ToLowerAscii(char ch)
    {
        return (ch >= 'A' && ch <= 'Z') ? static_cast<char>(ch - 'A' + 'a') : ch;
    }

    constexpr bool EqualsIgnoreCaseAscii(std::string_view a, std::string_view b)
    {
        if (a.size() != b.size())
            return false;
        for (std::size_t i = 0; i < a.size(); ++i)
            if (ToLowerAscii(a[i]) != ToLowerAscii(b[i]))
                return false;
        return true;
    }

    inline std::optional<std::int32_t> ParseSignedPercent(std::string_view raw)
    {
        std::string_view text = TrimAscii(raw);
        if (text.empty())
            return std::nullopt;

        if (text.front() == '+')
        {
            text.remove_prefix(1);
            if (text.empty() || text.front() < '0' || text.front() > '9')
                return std::nullopt;
        }
        else if (text.front() == '-')
        {
            if (text.size() < 2 || text[1] < '0' || text[1] > '9')
                return std::nullopt;
        }
        else if (text.front() < '0' || text.front() > '9')
            return std::nullopt;

        std::int32_t parsed = 0;
        auto const [end, error] = std::from_chars(text.data(), text.data() + text.size(), parsed);
        if (error != std::errc() || end != text.data() + text.size())
            return std::nullopt;

        if (parsed < MinPercent || parsed > MaxPercent)
            return std::nullopt;

        return parsed;
    }

    struct TuningOverride
    {
        std::int32_t level10 = 0;
        std::int32_t level60 = 0;

        constexpr bool IsFlat() const
        {
            return level10 == level60;
        }

        constexpr bool ScalesWithLevel() const
        {
            return level10 != level60;
        }

        bool operator==(TuningOverride const&) const = default;
    };

    enum class ValueParseStatus : std::uint8_t
    {
        UseDbc,
        Override,
        Invalid
    };

    struct ParsedValue
    {
        ValueParseStatus status = ValueParseStatus::Invalid;
        TuningOverride value{};
    };

    inline ParsedValue ParseOverrideValue(std::string_view raw)
    {
        std::string_view const text = TrimAscii(raw);
        if (text.empty())
            return {};

        if (EqualsIgnoreCaseAscii(text, "dbc"))
            return { ValueParseStatus::UseDbc, {} };

        std::size_t const colon = text.find(':');
        if (colon == std::string_view::npos)
        {
            if (std::optional<std::int32_t> const flat = ParseSignedPercent(text))
                return { ValueParseStatus::Override, TuningOverride{ *flat, *flat } };
            return {};
        }

        if (text.find(':', colon + 1) != std::string_view::npos)
            return {};

        std::optional<std::int32_t> const level10 = ParseSignedPercent(text.substr(0, colon));
        std::optional<std::int32_t> const level60 = ParseSignedPercent(text.substr(colon + 1));
        if (!level10 || !level60)
            return {};

        return { ValueParseStatus::Override, TuningOverride{ *level10, *level60 } };
    }

    inline std::optional<bool> ParseEnableValue(std::string_view raw)
    {
        std::string_view const text = TrimAscii(raw);
        if (EqualsIgnoreCaseAscii(text, "1") || EqualsIgnoreCaseAscii(text, "true") ||
            EqualsIgnoreCaseAscii(text, "yes") || EqualsIgnoreCaseAscii(text, "on"))
            return true;

        if (EqualsIgnoreCaseAscii(text, "0") || EqualsIgnoreCaseAscii(text, "false") ||
            EqualsIgnoreCaseAscii(text, "no") || EqualsIgnoreCaseAscii(text, "off"))
            return false;

        return std::nullopt;
    }

    constexpr std::int32_t EvaluateOverride(TuningOverride const& overrideValue, std::uint32_t level)
    {
        if (overrideValue.IsFlat() || level <= MinRampLevel)
            return overrideValue.level10;
        if (level >= MaxRampLevel)
            return overrideValue.level60;

        std::int64_t const delta = static_cast<std::int64_t>(overrideValue.level60) -
            static_cast<std::int64_t>(overrideValue.level10);
        std::int64_t const offset = (delta * static_cast<std::int64_t>(level - MinRampLevel)) / RampSpan;
        return overrideValue.level10 + static_cast<std::int32_t>(offset);
    }

    struct OverrideTable
    {
        bool enabled = true;
        std::size_t activeCount = 0;
        std::array<std::optional<TuningOverride>, EntryCount * SlotCount> slots{};

        static constexpr std::size_t FlatIndex(std::size_t entryIndex, TuningSlot slot)
        {
            return entryIndex * SlotCount + static_cast<std::size_t>(slot);
        }

        std::optional<TuningOverride> Get(std::size_t entryIndex, TuningSlot slot) const
        {
            if (entryIndex >= EntryCount)
                return std::nullopt;
            return slots[FlatIndex(entryIndex, slot)];
        }

        void Set(std::size_t entryIndex, TuningSlot slot, TuningOverride value)
        {
            if (!EntrySupported(entryIndex, slot))
                return;
            std::optional<TuningOverride>& target = slots[FlatIndex(entryIndex, slot)];
            if (!target)
                ++activeCount;
            target = value;
        }

        void ClearSlot(std::size_t entryIndex, TuningSlot slot)
        {
            if (entryIndex >= EntryCount)
                return;
            std::optional<TuningOverride>& target = slots[FlatIndex(entryIndex, slot)];
            if (target)
            {
                target.reset();
                --activeCount;
            }
        }

        void Clear()
        {
            slots.fill(std::nullopt);
            activeCount = 0;
            enabled = true;
        }

        std::optional<TuningOverride> ActiveOverride(std::uint32_t spellId, std::uint8_t effectIndex) const
        {
            if (!enabled || activeCount == 0)
                return std::nullopt;
            std::optional<SlotRef> const ref = FindSlotForSpellEffect(spellId, effectIndex);
            if (!ref)
                return std::nullopt;
            return slots[FlatIndex(ref->entryIndex, ref->slot)];
        }
    };
}

#endif
