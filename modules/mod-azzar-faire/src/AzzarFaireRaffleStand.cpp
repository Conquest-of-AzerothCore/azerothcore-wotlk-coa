#include "Creature.h"
#include "Item.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"

namespace
{
    constexpr uint32 NixWinncket = 371925;
    constexpr uint32 LuckyBox = 559842;
    constexpr uint32 RaffleStandQuest = 1650234;
    constexpr uint32 LuckyBoxBoughtCredit = 372029;
}

class AzzarFaireRaffleStandPlayer final : public PlayerScript
{
public:
    AzzarFaireRaffleStandPlayer() : PlayerScript("AzzarFaireRaffleStandPlayer",
        { PLAYERHOOK_ON_AFTER_STORE_OR_EQUIP_NEW_ITEM }) { }

    void OnPlayerAfterStoreOrEquipNewItem(Player* player, uint32 /*vendorslot*/, Item* item, uint8 /*count*/,
        uint8 /*bag*/, uint8 /*slot*/, ItemTemplate const* /*proto*/, Creature* vendor, VendorItem const* /*offer*/,
        bool /*store*/) override
    {
        if (!item || item->GetEntry() != LuckyBox || !vendor || vendor->GetEntry() != NixWinncket)
            return;
        if (player->GetQuestStatus(RaffleStandQuest) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(LuckyBoxBoughtCredit);
    }
};

void AddSC_azzar_faire_raffle_stand()
{
    new AzzarFaireRaffleStandPlayer();
}
