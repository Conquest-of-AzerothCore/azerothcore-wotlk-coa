/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionPresencePrivacy.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SocialMgr.h"
#include "SpellAuras.h"
#include "WorldSession.h"

#include <mutex>
#include <unordered_map>

namespace
{
struct PresenceBefore
{
    bool highRisk;
    bool mercenary;
};

std::mutex PendingMutex;
std::unordered_map<ObjectGuid, PresenceBefore> Pending;

void QueuePresenceChange(Unit* unit, uint32 spellId, bool applied)
{
    if (spellId != PresencePrivacy::SPELL_HIGH_RISK && spellId != PresencePrivacy::SPELL_MERCENARY)
        return;

    Player* player = unit ? unit->ToPlayer() : nullptr;
    if (!player || !player->IsInWorld() || player->GetSession()->PlayerLogout())
        return;

    PresenceBefore before{PresencePrivacy::InHighRisk(player), PresencePrivacy::InMercenary(player)};
    if (spellId == PresencePrivacy::SPELL_HIGH_RISK)
        before.highRisk = applied ? PresencePrivacy::HighRiskSuspended(player) : true;
    else
        before.mercenary = !applied;

    std::lock_guard lock(PendingMutex);
    Pending.try_emplace(player->GetGUID(), before);
}

class ascension_presence_privacy_auras : public UnitScript
{
public:
    ascension_presence_privacy_auras()
        : UnitScript("ascension_presence_privacy_auras", true, {UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (aura)
            QueuePresenceChange(unit, aura->GetId(), true);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        if (application)
            QueuePresenceChange(unit, application->GetBase()->GetId(), false);
    }
};

class ascension_presence_privacy_world : public WorldScript
{
public:
    ascension_presence_privacy_world() : WorldScript("ascension_presence_privacy_world", {WORLDHOOK_ON_UPDATE}) { }

    void OnUpdate(uint32) override
    {
        std::unordered_map<ObjectGuid, PresenceBefore> changes;
        {
            std::lock_guard lock(PendingMutex);
            changes.swap(Pending);
        }

        for (auto const& [guid, before] : changes)
            if (Player* player = ObjectAccessor::FindPlayer(guid))
                if (player->IsInWorld() && !player->GetSession()->PlayerLogout())
                    sSocialMgr->SendPresenceChange(player, before.highRisk, before.mercenary);
    }
};
}

void AddSC_AscensionPresencePrivacy()
{
    new ascension_presence_privacy_auras();
    new ascension_presence_privacy_world();
}
