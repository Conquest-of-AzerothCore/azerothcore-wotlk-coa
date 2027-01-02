#ifndef COA_ASCENSION_ITEM_POWER_POLICY_H
#define COA_ASCENSION_ITEM_POWER_POLICY_H

#include "AscensionItemScalingPolicy.h"
#include <string_view>

namespace AscensionItemPower
{
constexpr std::string_view BloodforgedMarker = "Bloodforged";

inline bool NeverGives(std::string_view description, bool pvp)
{
    return pvp ? ItemScaling::IsWorldforgedDescription(description)
        : description.find(BloodforgedMarker) != std::string_view::npos;
}
}

#endif
