/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionClassTuningConfig.h"
#include "AscensionBattlegroundCatchUp.h"
#include "AscensionClassTuning.h"
#include "Config.h"
#include "DataMap.h"
#include "Log.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <string_view>

namespace
{
    namespace Policy = AscensionClassTuningConfigPolicy;

    static_assert(Policy::ExpectedAuraName(Policy::TuningSlot::PvEDamage) ==
        SPELL_AURA_ASCENSION_MOD_PVE_DAMAGE_DONE_PCT);
    static_assert(Policy::ExpectedAuraName(Policy::TuningSlot::DamageTaken) == SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN);
    static_assert(Policy::ExpectedAuraName(Policy::TuningSlot::HealingDone) == SPELL_AURA_MOD_HEALING_DONE_PERCENT);
    static_assert(Policy::ExpectedAuraName(Policy::TuningSlot::PvPDamage) ==
        SPELL_AURA_ASCENSION_MOD_PVP_DAMAGE_DONE_PCT);
    static_assert(Policy::ExpectedAuraName(Policy::TuningSlot::PvPDamageTaken) == SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN);

    constexpr char TuningGenerationKey[] = "AscensionClassTuningConfig.Generation";

    struct PlayerTuningGeneration final : DataMap::Base
    {
        uint64 Generation = 0;
    };

    std::shared_mutex sLock;
    Policy::OverrideTable sTable;
    std::atomic<bool> sHasActiveOverrides{ false };
    std::atomic<uint64> sGeneration{ 1 };
    std::atomic<bool> sSpellStoreReady{ false };

    void ValidateTableAgainstSpellStore(Policy::OverrideTable const& table)
    {
        if (!table.enabled || table.activeCount == 0 || !sSpellStoreReady.load(std::memory_order_acquire))
            return;

        for (std::size_t entryIndex = 0; entryIndex < Policy::EntryCount; ++entryIndex)
        {
            for (Policy::TuningSlot slot : Policy::AllSlots)
            {
                if (!table.Get(entryIndex, slot))
                    continue;

                uint32 const spellId = Policy::SpellIdFor(entryIndex, slot);
                uint8 const effectIndex = Policy::EffectIndexFor(slot);
                SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
                if (!info)
                {
                    LOG_ERROR("server.loading", "Class tuning spell {} missing from SpellMgr store", spellId);
                    continue;
                }

                uint16 const expectedAura = Policy::ExpectedAuraName(slot);
                if (info->Effects[effectIndex].ApplyAuraName != expectedAura)
                    LOG_ERROR("server.loading",
                        "Class tuning spell {} effect {} has aura {} instead of expected {}",
                        spellId, uint32(effectIndex), uint32(info->Effects[effectIndex].ApplyAuraName),
                        uint32(expectedAura));
            }
        }
    }

    void PublishTable(Policy::OverrideTable next)
    {
        std::size_t const activeCount = next.activeCount;
        bool const enabled = next.enabled;
        ValidateTableAgainstSpellStore(next);

        {
            std::unique_lock lock(sLock);
            sTable = std::move(next);
            sHasActiveOverrides.store(enabled && activeCount > 0, std::memory_order_release);
            sGeneration.fetch_add(1, std::memory_order_release);
        }

        LOG_INFO("server.loading", ">> Loaded {} class tuning aura overrides (enabled: {})",
            activeCount, enabled ? "yes" : "no");
    }

    void LoadFromConfig()
    {
        Policy::OverrideTable next;

        std::string const enableKey(Policy::EnableKey);
        std::string const enableRaw = sConfigMgr->GetOption<std::string>(enableKey, "1", false);
        if (std::optional<bool> const parsedEnable = Policy::ParseEnableValue(enableRaw))
            next.enabled = *parsedEnable;
        else
        {
            LOG_ERROR("server.loading", "Invalid value '{}' for '{}'; defaulting to enabled",
                enableRaw, Policy::EnableKey);
            next.enabled = true;
        }

        for (std::string const& key : sConfigMgr->GetKeysByString(std::string(Policy::KeyPrefix)))
        {
            Policy::ParsedKey const parsedKey = Policy::ParseConfigKey(key);
            if (parsedKey.status == Policy::KeyParseStatus::UnsupportedSlot)
                LOG_ERROR("server.loading",
                    "Class tuning key '{}' targets a non-tuning effect in Spell.dbc and is ignored", key);
            else if (parsedKey.status == Policy::KeyParseStatus::Unknown)
                LOG_ERROR("server.loading", "Unknown class tuning key '{}' ignored", key);
        }

        for (std::size_t entryIndex = 0; entryIndex < Policy::EntryCount; ++entryIndex)
        {
            for (Policy::TuningSlot slot : Policy::AllSlots)
            {
                if (!Policy::EntrySupported(entryIndex, slot))
                    continue;

                std::string const key = Policy::BuildConfigKey(entryIndex, slot);
                std::string const raw = sConfigMgr->GetOption<std::string>(key, "dbc", false);
                Policy::ParsedValue const parsed = Policy::ParseOverrideValue(raw);
                if (parsed.status == Policy::ValueParseStatus::UseDbc)
                    continue;
                if (parsed.status == Policy::ValueParseStatus::Invalid)
                {
                    LOG_ERROR("server.loading",
                        "Invalid class tuning value '{}' for '{}'; keeping Spell.dbc value", raw, key);
                    continue;
                }

                next.Set(entryIndex, slot, parsed.value);
            }
        }

        PublishTable(std::move(next));
    }

    void RefreshOnlinePlayerAuras(Player* player)
    {
        uint8 const playerClass = player->getClass();
        for (AscensionClassTuning::Entry const& entry : AscensionClassTuning::Entries)
        {
            if (entry.ClassId != playerClass)
                continue;

            for (uint32 spellId : { entry.SpellId, entry.SpellId + AscensionClassTuning::PvpSpellOffset })
                if (Aura* aura = player->GetAura(spellId))
                    aura->RecalculateAmountOfEffects();
        }
    }

    class ascension_class_tuning_config_world : public WorldScript
    {
    public:
        ascension_class_tuning_config_world()
            : WorldScript("ascension_class_tuning_config_world",
                { WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_STARTUP })
        { }

        void OnAfterConfigLoad(bool) override
        {
            LoadFromConfig();
        }

        void OnStartup() override
        {
            sSpellStoreReady.store(true, std::memory_order_release);
            std::shared_lock lock(sLock);
            ValidateTableAgainstSpellStore(sTable);
        }
    };

    class ascension_class_tuning_config_unit : public UnitScript
    {
    public:
        ascension_class_tuning_config_unit()
            : UnitScript("ascension_class_tuning_config_unit", true,
                { UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE })
        { }

        void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
        {
            if (!caster)
                return;

            std::optional<Policy::TuningOverride> const overrideValue =
                AscensionClassTuningConfig::GetOverride(info, index);
            if (!overrideValue)
                return;

            uint8 const effectiveLevel =
                AscensionBattlegroundCatchUp::EffectiveClassTuningLevel(caster, info, index);
            value = static_cast<float>(Policy::EvaluateOverride(*overrideValue, effectiveLevel));
        }
    };

    class ascension_class_tuning_config_player : public PlayerScript
    {
    public:
        ascension_class_tuning_config_player()
            : PlayerScript("ascension_class_tuning_config_player", { PLAYERHOOK_ON_UPDATE })
        { }

        void OnPlayerUpdate(Player* player, uint32) override
        {
            if (!player || !player->IsInWorld() || !player->FindMap())
                return;

            uint8 const playerClass = player->getClass();
            if (playerClass < AscensionClassTuning::Entries.front().ClassId ||
                playerClass > AscensionClassTuning::Entries.back().ClassId)
                return;

            uint64 const generation = sGeneration.load(std::memory_order_acquire);
            PlayerTuningGeneration* state = player->CustomData.Get<PlayerTuningGeneration>(TuningGenerationKey);
            if (state && state->Generation == generation)
                return;

            player->CustomData.GetDefault<PlayerTuningGeneration>(TuningGenerationKey)->Generation = generation;
            RefreshOnlinePlayerAuras(player);
        }
    };
}

namespace AscensionClassTuningConfig
{
    bool HasActiveOverrides()
    {
        return sHasActiveOverrides.load(std::memory_order_acquire);
    }

    bool HasOverride(SpellInfo const* info, uint8 effectIndex)
    {
        return GetOverride(info, effectIndex).has_value();
    }

    std::optional<Policy::TuningOverride> GetOverride(SpellInfo const* info, uint8 effectIndex)
    {
        if (!info || effectIndex >= MAX_SPELL_EFFECTS || !HasActiveOverrides())
            return std::nullopt;

        std::optional<Policy::SlotRef> const slotRef = Policy::FindSlotForSpellEffect(info->Id, effectIndex);
        if (!slotRef || info->Effects[effectIndex].ApplyAuraName != Policy::ExpectedAuraName(slotRef->slot))
            return std::nullopt;

        std::shared_lock lock(sLock);
        return sTable.enabled ? sTable.Get(slotRef->entryIndex, slotRef->slot) : std::nullopt;
    }

    TestSnapshot ApplyOverridesForTest(std::vector<std::pair<std::string, std::string>> const& entries,
        std::string& errorOut)
    {
        errorOut.clear();
        Policy::OverrideTable next;
        for (auto const& [key, rawValue] : entries)
        {
            Policy::ParsedKey const parsedKey = Policy::ParseConfigKey(key);
            if (parsedKey.status == Policy::KeyParseStatus::EnableToggle)
            {
                std::optional<bool> const parsedEnable = Policy::ParseEnableValue(rawValue);
                if (!parsedEnable)
                {
                    errorOut = "Invalid enable value for " + key;
                    return {};
                }
                next.enabled = *parsedEnable;
                continue;
            }

            if (parsedKey.status != Policy::KeyParseStatus::Slot || !parsedKey.ref)
            {
                errorOut = "Unsupported or unknown class tuning key: " + key;
                return {};
            }

            Policy::ParsedValue const parsedValue = Policy::ParseOverrideValue(rawValue);
            if (parsedValue.status == Policy::ValueParseStatus::Invalid)
            {
                errorOut = "Invalid override value for " + key + ": " + rawValue;
                return {};
            }

            if (parsedValue.status == Policy::ValueParseStatus::UseDbc)
                next.ClearSlot(parsedKey.ref->entryIndex, parsedKey.ref->slot);
            else
                next.Set(parsedKey.ref->entryIndex, parsedKey.ref->slot, parsedValue.value);
        }

        TestSnapshot previous;
        {
            std::unique_lock lock(sLock);
            previous.Table = std::move(sTable);
            sTable = std::move(next);
            sHasActiveOverrides.store(sTable.enabled && sTable.activeCount > 0, std::memory_order_release);
            sGeneration.fetch_add(1, std::memory_order_release);
        }
        return previous;
    }

    void RestoreOverridesForTest(TestSnapshot snapshot)
    {
        {
            std::unique_lock lock(sLock);
            sTable = std::move(snapshot.Table);
            sHasActiveOverrides.store(sTable.enabled && sTable.activeCount > 0, std::memory_order_release);
            sGeneration.fetch_add(1, std::memory_order_release);
        }
    }
}

void AddSC_AscensionClassTuningConfig()
{
    new ascension_class_tuning_config_world();
    new ascension_class_tuning_config_unit();
    new ascension_class_tuning_config_player();
}
