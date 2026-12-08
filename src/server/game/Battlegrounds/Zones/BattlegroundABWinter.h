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
constexpr std::array<float, BG_AB_DYNAMIC_NODES_COUNT> BG_AB_WINTER_NODE_Z = {-56.347f, -44.456f, -54.814f, 11.185f,
    -108.08f};
constexpr std::array<float, BG_AB_DYNAMIC_NODES_COUNT> BG_AB_WINTER_BUFF_Z = {-56.36f, -42.536f, -56.24f, 15.151f,
    -98.224f};

class AC_GAME_API BattlegroundABWinter : public BattlegroundAB
{
public:
    static void Register();

    GraveyardStruct const* GetClosestGraveyard(Player* player) override;

protected:
    void UpdateEveryTick() override;
    [[nodiscard]] float NodeZ(uint8 node) const override { return BG_AB_WINTER_NODE_Z[node]; }
    [[nodiscard]] float BuffZ(uint8 node) const override { return BG_AB_WINTER_BUFF_Z[node]; }

private:
    std::unordered_map<ObjectGuid, uint32> _inExit;
};

#endif
