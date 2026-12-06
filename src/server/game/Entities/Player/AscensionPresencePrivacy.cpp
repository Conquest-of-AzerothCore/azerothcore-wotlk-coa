#include "AscensionPresencePrivacy.h"
#include "Player.h"
#include "SocialMgr.h"
#include "WorldSession.h"

bool PresencePrivacy::InHighRisk(Player const* player)
{
    return player->HasAura(SPELL_HIGH_RISK);
}

bool PresencePrivacy::InMercenary(Player const* player)
{
    return player->HasAura(SPELL_MERCENARY);
}

bool PresencePrivacy::MutualFriends(Player* viewer, Player* target)
{
    PlayerSocial* viewerSocial = viewer->GetSocial();
    PlayerSocial* targetSocial = target->GetSocial();
    return viewerSocial && targetSocial && viewerSocial->HasFriend(target->GetGUID()) &&
        targetSocial->HasFriend(viewer->GetGUID());
}

bool PresencePrivacy::CanSee(Player* viewer, Player* target)
{
    if (!viewer || !target || viewer == target || viewer->GetSession()->IsGMAccount())
        return true;
    if (!Hidden(viewer->GetTeamId() == target->GetTeamId(), InHighRisk(target), InMercenary(target)))
        return true;
    return MutualFriends(viewer, target);
}
