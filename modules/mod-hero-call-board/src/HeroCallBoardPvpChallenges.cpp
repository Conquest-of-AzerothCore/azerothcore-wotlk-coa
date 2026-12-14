/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Battleground.h"
#include "HeroCallBoardPvpChallengesPolicy.h"
#include "Player.h"
#include "PlayerScript.h"
#include "QuestDef.h"
#include "World.h"
#include "WorldSession.h"

#include <unordered_map>

namespace
{
    using namespace CallboardPvp;

    std::unordered_map<ObjectGuid::LowType, VictimLedger> victimLedgers;

    bool QuestIncomplete(Player const* player, uint32 questId)
    {
        return player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE;
    }

    bool SameAccount(Player const* first, Player const* second)
    {
        return !first->GetSession()->IsBot() && !second->GetSession()->IsBot()
            && first->GetSession()->GetAccountId() == second->GetSession()->GetAccountId();
    }

    uint64 VictimKeyOf(Player const* victim)
    {
        return VictimKey(victim->GetSession()->IsBot(), victim->GetSession()->GetAccountId(),
            victim->GetGUID().GetCounter());
    }

    MatchContext MatchOf(Battleground const* battleground)
    {
        MatchContext match;
        match.arena = battleground->isArena();
        match.arenaType = battleground->GetArenaType();
        match.rated = battleground->isRated();
        match.wargame = battleground->IsWargame();
        return match;
    }

    void CreditBattlegroundKill(Player* killer, Player* victim)
    {
        Battleground* battleground = killer->GetBattleground();
        Battleground* victimBattleground = victim->GetBattleground();
        if (!battleground || !victimBattleground || SameAccount(killer, victim))
            return;

        bool const sameInstance = battleground->GetInstanceID() == victimBattleground->GetInstanceID();
        bool const opposingTeams = killer->GetBgTeamId() != victim->GetBgTeamId();
        if (!MatchKillCounts(MatchOf(battleground), sameInstance, opposingTeams))
            return;

        bool const wantsKillingBlow = QuestIncomplete(killer, QUEST_KILLING_BLOWS);
        bool const wantsClass = QuestIncomplete(killer, QUEST_CLASSES);
        if (!wantsKillingBlow && !wantsClass)
            return;

        int64 const day = sWorld->GetNextDailyQuestsResetTime().count();
        if (!victimLedgers[killer->GetGUID().GetCounter()].TryCredit(VictimKeyOf(victim), day))
            return;

        if (wantsKillingBlow)
            killer->KilledMonsterCredit(CREDIT_KILLING_BLOW);

        uint8 const victimClass = victim->getClass();
        if (!wantsClass || ClassBit(victimClass) == 0)
            return;

        uint32 const mask = killer->GetPlayerSetting(SETTING_SOURCE, SETTING_CLASS_MASK).value;
        if (HasClass(mask, victimClass))
            return;

        killer->UpdatePlayerSetting(SETTING_SOURCE, SETTING_CLASS_MASK, AddClass(mask, victimClass));
        killer->KilledMonsterCredit(CREDIT_CLASS);
    }
}

class HeroCallBoardPvpPlayers final : public PlayerScript
{
public:
    HeroCallBoardPvpPlayers() : PlayerScript("HeroCallBoardPvpPlayers",
        { PLAYERHOOK_ON_PVP_KILL, PLAYERHOOK_ON_PLAYER_QUEST_ACCEPT }) { }

    void OnPlayerPVPKill(Player* killer, Player* killed) override
    {
        if (killer && killed && killer != killed)
            CreditBattlegroundKill(killer, killed);
    }

    void OnPlayerQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_CLASSES)
            player->UpdatePlayerSetting(SETTING_SOURCE, SETTING_CLASS_MASK, 0);
    }
};

void AddHeroCallBoardPvpChallengeScripts()
{
    new HeroCallBoardPvpPlayers();
}
