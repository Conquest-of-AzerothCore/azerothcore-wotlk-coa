#include "DBCStores.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"

namespace
{
    struct QuestAchievement
    {
        uint32 Quest;
        uint32 Achievement;
    };

    constexpr QuestAchievement QuestAchievements[] = {
        { 1650205, 90084 },
        { 1650221, 90082 }
    };

    constexpr Milliseconds MissedAchievementDelay = 1s;

    bool MissedAchievement(Player const* player, QuestAchievement const& credit)
    {
        return !player->IsGameMaster() && player->GetQuestRewardStatus(credit.Quest)
            && !player->HasAchieved(credit.Achievement);
    }
}

class AzzarFaireQuestAchievements final : public PlayerScript
{
public:
    AzzarFaireQuestAchievements() : PlayerScript("AzzarFaireQuestAchievements", { PLAYERHOOK_ON_LOGIN }) { }

    void OnPlayerLogin(Player* player) override
    {
        for (QuestAchievement const& credit : QuestAchievements)
            if (MissedAchievement(player, credit))
                player->m_Events.AddEventAtOffset([guid = player->GetGUID(), credit]
                {
                    Player* current = ObjectAccessor::FindPlayer(guid);
                    if (!current || !MissedAchievement(current, credit))
                        return;

                    if (AchievementEntry const* achievement = sAchievementStore.LookupEntry(credit.Achievement))
                        current->CompletedAchievement(achievement);
                }, MissedAchievementDelay);
    }
};

void AddSC_azzar_faire_quest_achievements()
{
    new AzzarFaireQuestAchievements();
}
