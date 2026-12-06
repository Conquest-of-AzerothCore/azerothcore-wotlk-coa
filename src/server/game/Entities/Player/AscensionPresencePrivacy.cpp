#include "AscensionPresencePrivacy.h"
#include "Player.h"
#include "SocialMgr.h"
#include "WorldSession.h"

bool PresencePrivacy::HighRiskSuspended(Player const* player)
{
    PlayerSettingVector const* settings = player->FindPlayerSettings(HIGH_RISK_SUSPENDED_SETTING);
    return settings && !settings->empty() && settings->front().value;
}

bool PresencePrivacy::InHighRisk(Player const* player)
{
    return player->HasAura(SPELL_HIGH_RISK) || HighRiskSuspended(player);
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

bool PresencePrivacy::CanSee(Player* viewer, Player* target, bool highRisk, bool mercenary)
{
    if (!viewer || !target || viewer == target || viewer->GetSession()->IsGMAccount())
        return true;
    if (!Hidden(viewer->GetTeamId() == target->GetTeamId(), highRisk, mercenary))
        return true;
    return MutualFriends(viewer, target);
}

bool PresencePrivacy::CanSee(Player* viewer, Player* target)
{
    return !target || CanSee(viewer, target, InHighRisk(target), InMercenary(target));
}
