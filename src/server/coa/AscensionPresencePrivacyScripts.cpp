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
#include <unordered_set>

namespace
{
struct Presence
{
    bool highRisk;
    bool mercenary;

    bool operator==(Presence const&) const = default;
};

std::mutex PendingMutex;
std::unordered_set<ObjectGuid> Pending;
std::unordered_map<ObjectGuid, Presence> Published;

Presence CurrentPresence(Player const* player)
{
    return {PresencePrivacy::InHighRisk(player), PresencePrivacy::InMercenary(player)};
}

void QueuePresenceChange(Unit* unit, uint32 spellId)
{
    if (spellId != PresencePrivacy::SPELL_HIGH_RISK && spellId != PresencePrivacy::SPELL_MERCENARY)
        return;

    Player* player = unit ? unit->ToPlayer() : nullptr;
    if (!player || !player->IsInWorld() || player->GetSession()->PlayerLogout())
        return;

    std::lock_guard lock(PendingMutex);
    Pending.insert(player->GetGUID());
}

class ascension_presence_privacy_auras : public UnitScript
{
public:
    ascension_presence_privacy_auras()
        : UnitScript("ascension_presence_privacy_auras", true, {UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (aura)
            QueuePresenceChange(unit, aura->GetId());
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        if (application)
            QueuePresenceChange(unit, application->GetBase()->GetId());
    }
};

class ascension_presence_privacy_player : public PlayerScript
{
public:
    ascension_presence_privacy_player()
        : PlayerScript("ascension_presence_privacy_player", {PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT}) { }

    void OnPlayerLogin(Player* player) override { Published[player->GetGUID()] = CurrentPresence(player); }

    void OnPlayerLogout(Player* player) override { Published.erase(player->GetGUID()); }
};

class ascension_presence_privacy_world : public WorldScript
{
public:
    ascension_presence_privacy_world() : WorldScript("ascension_presence_privacy_world", {WORLDHOOK_ON_UPDATE}) { }

    void OnUpdate(uint32) override
    {
        std::unordered_set<ObjectGuid> changed;
        {
            std::lock_guard lock(PendingMutex);
            changed.swap(Pending);
        }

        for (ObjectGuid const& guid : changed)
        {
            Player* player = ObjectAccessor::FindPlayer(guid);
            if (!player || !player->IsInWorld() || player->GetSession()->PlayerLogout())
                continue;

            Presence const current = CurrentPresence(player);
            auto const [published, inserted] = Published.try_emplace(guid, current);
            if (inserted || published->second == current)
                continue;

            sSocialMgr->SendPresenceChange(player, published->second.highRisk, published->second.mercenary);
            published->second = current;
        }
    }
};
}

void AddSC_AscensionPresencePrivacy()
{
    new ascension_presence_privacy_auras();
    new ascension_presence_privacy_player();
    new ascension_presence_privacy_world();
}
