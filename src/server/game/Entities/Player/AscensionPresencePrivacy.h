#ifndef ASCENSION_PRESENCE_PRIVACY_H
#define ASCENSION_PRESENCE_PRIVACY_H

#include "AscensionPresencePrivacyPolicy.h"

class Player;

namespace PresencePrivacy
{
    [[nodiscard]] bool HighRiskSuspended(Player const* player);
    [[nodiscard]] bool InHighRisk(Player const* player);
    [[nodiscard]] bool InMercenary(Player const* player);
    [[nodiscard]] bool MutualFriends(Player* viewer, Player* target);
    [[nodiscard]] bool CanSee(Player* viewer, Player* target, bool highRisk, bool mercenary);
    [[nodiscard]] bool CanSee(Player* viewer, Player* target);
}

#endif
