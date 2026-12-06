#ifndef ASCENSION_PRESENCE_PRIVACY_H
#define ASCENSION_PRESENCE_PRIVACY_H

#include "AscensionPresencePrivacyPolicy.h"

class Player;

namespace PresencePrivacy
{
    [[nodiscard]] bool InHighRisk(Player const* player);
    [[nodiscard]] bool InMercenary(Player const* player);
    [[nodiscard]] bool MutualFriends(Player* viewer, Player* target);
    [[nodiscard]] bool CanSee(Player* viewer, Player* target);
}

#endif
