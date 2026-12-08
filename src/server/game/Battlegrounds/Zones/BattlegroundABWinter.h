#ifndef ACORE_BATTLEGROUND_AB_WINTER_H
#define ACORE_BATTLEGROUND_AB_WINTER_H

#include "BattlegroundAB.h"
#include "ObjectGuid.h"
#include <array>
#include <unordered_map>

constexpr BattlegroundTypeId BATTLEGROUND_AB_WINTER = BattlegroundTypeId(34);
constexpr uint32 AREA_AB_WINTER_UNLISTED = 8508;
constexpr std::array<uint32, BG_AB_ALL_NODES_COUNT> BG_AB_WINTER_GRAVEYARD_IDS = {5969, 5971, 5970, 5967, 5968, 5973,
    5972};

class AC_GAME_API BattlegroundABWinter : public BattlegroundAB
{
public:
    static void Register();

    GraveyardStruct const* GetClosestGraveyard(Player* player) override;

protected:
    void UpdateEveryTick() override;

private:
    std::unordered_map<ObjectGuid, uint32> _inExit;
};

#endif
