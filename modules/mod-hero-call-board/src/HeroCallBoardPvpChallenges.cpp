/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AllBattlegroundScript.h"
#include "ArenaSeasonMgr.h"
#include "Battleground.h"
#include "HeroCallBoardPvpChallengesPolicy.h"
#include "Map.h"
#include "Player.h"
#include "PlayerScript.h"
#include "QuestDef.h"
#include "World.h"
#include "WorldSession.h"

#include <mutex>
#include <unordered_map>
#include <utility>

namespace
{
    using namespace CallboardPvp;

    std::mutex victimLedgersLock;
    std::unordered_map<ObjectGuid::LowType, VictimLedger> victimLedgers;

    struct HonorableKill
    {
        ObjectGuid killer;
        ObjectGuid victim;
    };

    thread_local HonorableKill pendingHonorableKill;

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

    bool CreditVictimOnce(Player const* killer, Player const* victim)
    {
        int64 const day = sWorld->GetNextDailyQuestsResetTime().count();
        std::lock_guard<std::mutex> guard(victimLedgersLock);
        return victimLedgers[killer->GetGUID().GetCounter()].TryCredit(VictimKeyOf(victim), day);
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

        if (!CreditVictimOnce(killer, victim))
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

    bool CountsTowardWinStreak(Battleground const* battleground)
    {
        return battleground->isBattleground() && !battleground->IsWargame();
    }

    void RecordMatchOutcome(Player* player, MatchOutcome outcome)
    {
        if (!QuestIncomplete(player, QUEST_WIN_STREAK))
            return;

        uint32 const current = player->GetPlayerSetting(SETTING_SOURCE, SETTING_WIN_STREAK).value;
        uint32 const streak = NextWinStreak(current, outcome);
        if (streak >= WIN_STREAK_TARGET)
        {
            player->KilledMonsterCredit(CREDIT_WIN_STREAK);
            player->UpdatePlayerSetting(SETTING_SOURCE, SETTING_WIN_STREAK, 0);
            return;
        }

        player->UpdatePlayerSetting(SETTING_SOURCE, SETTING_WIN_STREAK, streak);
    }

    bool RatedArenaQuest(uint32 questId)
    {
        return questId == QUEST_RATED_1V1 || questId == QUEST_RATED_2V2;
    }

    VictimSlots LoadVictimSlots(Player* player, uint32 firstIndex)
    {
        VictimSlots slots;
        for (uint32 i = 0; i < VICTIM_SLOTS; ++i)
            slots.Add(player->GetPlayerSetting(SETTING_SOURCE, firstIndex + i).value);

        return slots;
    }

    void StoreVictimSlots(Player* player, uint32 firstIndex, VictimSlots const& slots)
    {
        for (uint32 i = 0; i < VICTIM_SLOTS; ++i)
            player->UpdatePlayerSetting(SETTING_SOURCE, firstIndex + i, slots.keys[i]);
    }

    void CreditHighRiskKill(Player* killer, Player* victim)
    {
        bool const hunting = QuestIncomplete(killer, QUEST_HIGH_RISK_HUNTER);
        bool const rampaging = QuestIncomplete(killer, QUEST_HIGH_RISK_RAMPAGE);
        if (!hunting && !rampaging)
            return;

        if (!HighRiskKillCounts(killer->HasAura(HIGH_RISK_AURA), victim->HasAura(HIGH_RISK_AURA),
            !killer->GetMap()->Instanceable(), true, SameAccount(killer, victim)))
            return;

        uint32 const key = StoredKey(VictimKeyOf(victim));
        if (hunting)
        {
            VictimSlots slots = LoadVictimSlots(killer, SETTING_HIGH_RISK_VICTIMS);
            if (slots.Add(key))
            {
                StoreVictimSlots(killer, SETTING_HIGH_RISK_VICTIMS, slots);
                killer->KilledMonsterCredit(CREDIT_HIGH_RISK_VICTIM);
            }
        }

        if (!rampaging)
            return;

        VictimSlots slots = LoadVictimSlots(killer, SETTING_RAMPAGE_VICTIMS);
        if (!slots.Add(key))
            return;

        if (slots.count >= HIGH_RISK_STREAK_TARGET)
        {
            killer->KilledMonsterCredit(CREDIT_HIGH_RISK_STREAK);
            slots.Clear();
        }

        StoreVictimSlots(killer, SETTING_RAMPAGE_VICTIMS, slots);
    }

    void ClearVictimSlots(Player* player, uint32 firstIndex)
    {
        if (LoadVictimSlots(player, firstIndex).count)
            StoreVictimSlots(player, firstIndex, VictimSlots{});
    }
}

class HeroCallBoardPvpPlayers final : public PlayerScript
{
public:
    HeroCallBoardPvpPlayers() : PlayerScript("HeroCallBoardPvpPlayers",
        { PLAYERHOOK_ON_PVP_KILL, PLAYERHOOK_ON_HONORABLE_KILLING_BLOW, PLAYERHOOK_ON_PLAYER_JUST_DIED,
          PLAYERHOOK_ON_PLAYER_QUEST_ACCEPT, PLAYERHOOK_CAN_TAKE_QUEST }) { }

    void OnPlayerPVPKill(Player* killer, Player* killed) override
    {
        HonorableKill const honorable = std::exchange(pendingHonorableKill, HonorableKill{});
        if (!killer || !killed || killer == killed)
            return;

        CreditBattlegroundKill(killer, killed);
        if (honorable.killer == killer->GetGUID() && honorable.victim == killed->GetGUID())
            CreditHighRiskKill(killer, killed);
    }

    void OnPlayerHonorableKillingBlow(Player* killer, Player* victim) override
    {
        if (killer && victim)
            pendingHonorableKill = { killer->GetGUID(), victim->GetGUID() };
    }

    void OnPlayerJustDied(Player* player) override
    {
        if (QuestIncomplete(player, QUEST_HIGH_RISK_RAMPAGE))
            ClearVictimSlots(player, SETTING_RAMPAGE_VICTIMS);
    }

    void OnPlayerQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_CLASSES)
            player->UpdatePlayerSetting(SETTING_SOURCE, SETTING_CLASS_MASK, 0);
        else if (quest->GetQuestId() == QUEST_WIN_STREAK)
            player->UpdatePlayerSetting(SETTING_SOURCE, SETTING_WIN_STREAK, 0);
        else if (quest->GetQuestId() == QUEST_HIGH_RISK_HUNTER)
            ClearVictimSlots(player, SETTING_HIGH_RISK_VICTIMS);
        else if (quest->GetQuestId() == QUEST_HIGH_RISK_RAMPAGE)
            ClearVictimSlots(player, SETTING_RAMPAGE_VICTIMS);
    }

    bool OnPlayerCanTakeQuest(Player const* /*player*/, Quest const* quest) override
    {
        return !RatedArenaQuest(quest->GetQuestId())
            || sArenaSeasonMgr->GetSeasonState() != ARENA_SEASON_STATE_DISABLED;
    }
};

class HeroCallBoardPvpBattlegrounds final : public AllBattlegroundScript
{
public:
    HeroCallBoardPvpBattlegrounds() : AllBattlegroundScript("HeroCallBoardPvpBattlegrounds",
        { ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_END_REWARD,
          ALLBATTLEGROUNDHOOK_ON_BATTLEGROUND_REMOVE_PLAYER_AT_LEAVE }) { }

    void OnBattlegroundEndReward(Battleground* battleground, Player* player, TeamId winner) override
    {
        if (uint32 const credit = ArenaParticipationCredit(MatchOf(battleground)))
        {
            player->KilledMonsterCredit(credit);
            return;
        }

        if (!CountsTowardWinStreak(battleground) || winner == TEAM_NEUTRAL)
            return;

        RecordMatchOutcome(player, player->GetBgTeamId() == winner ? MatchOutcome::Won : MatchOutcome::Lost);
    }

    void OnBattlegroundRemovePlayerAtLeave(Battleground* battleground, Player* player) override
    {
        if (CountsTowardWinStreak(battleground) && battleground->GetStatus() != STATUS_WAIT_LEAVE)
            RecordMatchOutcome(player, MatchOutcome::LeftEarly);
    }
};

void AddHeroCallBoardPvpChallengeScripts()
{
    new HeroCallBoardPvpPlayers();
    new HeroCallBoardPvpBattlegrounds();
}
