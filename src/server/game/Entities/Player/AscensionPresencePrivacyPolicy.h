#ifndef ASCENSION_PRESENCE_PRIVACY_POLICY_H
#define ASCENSION_PRESENCE_PRIVACY_POLICY_H

#include "Define.h"

namespace PresencePrivacy
{
    constexpr uint32 SPELL_HIGH_RISK = 1004019;
    constexpr uint32 SPELL_MERCENARY = 9930874;
    constexpr char HIGH_RISK_SUSPENDED_SETTING[] = "core.ruleset.high_risk_suspended";

    [[nodiscard]] constexpr bool Hidden(bool sameTeam, bool highRisk, bool mercenary)
    {
        return mercenary || (highRisk && !sameTeam);
    }

    // Real ID friends: same rule as Hidden, kept separate so the normal friend list is untouched.
    [[nodiscard]] constexpr bool RealIdHidden(bool sameTeam, bool highRisk, bool mercenary)
    {
        return mercenary || (highRisk && !sameTeam);
    }
}

#endif
