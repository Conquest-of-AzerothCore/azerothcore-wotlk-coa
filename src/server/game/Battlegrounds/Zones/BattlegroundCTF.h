#ifndef ACORE_BATTLEGROUND_CTF_H
#define ACORE_BATTLEGROUND_CTF_H

#include "BattlegroundWS.h"
#include "CtfBattlegroundData.h"
#include <utility>
#include <vector>

class AC_GAME_API BattlegroundCTF : public BattlegroundWS
{
public:
    explicit BattlegroundCTF(Ctf::MapData const* data);

    static void RegisterLoadedMaps();

    bool SetupBattleground() override;
    void Init() override;
    void StartingEventCloseDoors() override;
    void StartingEventOpenDoors() override;
    GraveyardStruct const* GetClosestGraveyard(Player* player) override;
    bool UpdatePlayerScore(Player* player, uint32 type, uint32 value, bool doAddHonor = true) override;
    [[nodiscard]] bool CountsAsWarsong() const;

protected:
    void PostUpdateImpl(uint32 diff) override;
    void UpdateEveryTick() override;

private:
    uint32 ObjectSlot(std::size_t index) const { return BG_WS_OBJECT_MAX + uint32(index); }
    void SpawnObjectsOfKind(Ctf::ObjectKind kind, uint32 respawnTime);
    void AddStandFlags();
    void CaptureFlagsAtStands();

    Ctf::MapData const* _data;
    std::vector<std::pair<uint32, uint32>> _pendingGateDespawns;
};

#endif
