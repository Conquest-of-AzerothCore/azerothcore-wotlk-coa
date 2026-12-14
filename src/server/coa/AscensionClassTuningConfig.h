/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_CLASS_TUNING_CONFIG_H
#define ASCENSION_CLASS_TUNING_CONFIG_H

#include "AscensionClassTuningConfigPolicy.h"
#include "Define.h"
#include <optional>
#include <string>
#include <utility>
#include <vector>

class SpellInfo;

namespace AscensionClassTuningConfig
{
    struct TestSnapshot
    {
        AscensionClassTuningConfigPolicy::OverrideTable Table;
    };

    bool HasActiveOverrides();
    bool HasOverride(SpellInfo const* info, uint8 effectIndex);
    std::optional<AscensionClassTuningConfigPolicy::TuningOverride> GetOverride(SpellInfo const* info,
        uint8 effectIndex);

    TestSnapshot ApplyOverridesForTest(std::vector<std::pair<std::string, std::string>> const& entries,
        std::string& errorOut);
    void RestoreOverridesForTest(TestSnapshot snapshot);
}

void AddSC_AscensionClassTuningConfig();

#endif
