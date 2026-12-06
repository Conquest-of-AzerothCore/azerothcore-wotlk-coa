/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_BATTLEGROUND_AKHEN_CITY_RUINS_H
#define COA_BATTLEGROUND_AKHEN_CITY_RUINS_H

#include "Battleground.h"
#include "BattlegroundScore.h"
#include "EventMap.h"

namespace AkhenCityRuins
{
    enum Events : uint8
    {
        EVENT_UPDATE_GAME_TIME    = 1,
        EVENT_NO_TIME_LEFT        = 2,
        EVENT_RESPAWN_BOTH_FLAGS  = 3,
        EVENT_ALLIANCE_DROP_FLAG  = 4,
        EVENT_HORDE_DROP_FLAG     = 5,
        EVENT_BOTH_FLAGS_KEPT10   = 6,
        EVENT_BOTH_FLAGS_KEPT15   = 7,
        EVENT_DESPAWN_GATES       = 8
    };

    constexpr uint32 MaxTeamScore = 2;
    constexpr uint32 TotalGameTime = 27 * MINUTE * IN_MILLISECONDS;
    constexpr uint32 FlagRespawnTime = 10 * IN_MILLISECONDS;
    constexpr Milliseconds FlagDropTime = 10s;
    constexpr Milliseconds FocusedAssaultTime = 600s;
    constexpr Milliseconds BrutalAssaultTime = 900s;
    constexpr Milliseconds GateDespawnTime = 5s;
    constexpr float CaptureRadius = 5.0f;

    enum BroadcastTexts : uint32
    {
        TEXT_START_ONE_MINUTE         = 10015,
        TEXT_START_HALF_MINUTE        = 10016,
        TEXT_BATTLE_HAS_BEGUN         = 10014,
        TEXT_CAPTURED_HORDE_FLAG      = 9801,
        TEXT_CAPTURED_ALLIANCE_FLAG   = 9802,
        TEXT_FLAGS_PLACED             = 9803,
        TEXT_ALLIANCE_FLAG_PICKED_UP  = 9804,
        TEXT_ALLIANCE_FLAG_DROPPED    = 9805,
        TEXT_HORDE_FLAG_DROPPED       = 9806,
        TEXT_HORDE_FLAG_PICKED_UP     = 9807,
        TEXT_ALLIANCE_FLAG_RETURNED   = 9808,
        TEXT_HORDE_FLAG_RETURNED      = 9809
    };

    enum Sounds : uint32
    {
        SOUND_FLAG_CAPTURED_ALLIANCE  = 8173,
        SOUND_FLAG_CAPTURED_HORDE     = 8213,
        SOUND_FLAG_PLACED             = 8232,
        SOUND_FLAG_RETURNED           = 8192,
        SOUND_HORDE_FLAG_PICKED_UP    = 8212,
        SOUND_ALLIANCE_FLAG_PICKED_UP = 8174
    };

    enum Spells : uint32
    {
        SPELL_HORDE_FLAG              = 23333,
        SPELL_HORDE_FLAG_DROPPED      = 23334,
        SPELL_HORDE_FLAG_PICKED       = 61266,
        SPELL_ALLIANCE_FLAG           = 23335,
        SPELL_ALLIANCE_FLAG_DROPPED   = 23336,
        SPELL_ALLIANCE_FLAG_PICKED    = 61265,
        SPELL_FOCUSED_ASSAULT         = 46392,
        SPELL_BRUTAL_ASSAULT          = 46393
    };

    enum ObjectSlots : uint32
    {
        OBJECT_GATE_ALLIANCE  = 0,
        OBJECT_GATE_HORDE     = 1,
        OBJECT_FLAG_ALLIANCE  = 2,
        OBJECT_FLAG_HORDE     = 3,
        OBJECT_MAX            = 4
    };

    enum ObjectEntries : uint32
    {
        GO_GATE_ALLIANCE          = 400100,
        GO_GATE_HORDE             = 400101,
        GO_FLAG_STAND_ALLIANCE    = 400102,
        GO_FLAG_STAND_HORDE       = 400103,
        GO_FLAG_DROPPED_ALLIANCE  = 179785,
        GO_FLAG_DROPPED_HORDE     = 179786
    };

    enum FlagState : uint8
    {
        FLAG_STATE_ON_BASE    = 1,
        FLAG_STATE_ON_PLAYER  = 2,
        FLAG_STATE_ON_GROUND  = 3
    };

    enum Graveyards : uint32
    {
        GRAVEYARD_START_ALLIANCE  = 7100,
        GRAVEYARD_START_HORDE     = 7101,
        GRAVEYARD_FIELD_ALLIANCE  = 7102,
        GRAVEYARD_FIELD_HORDE     = 7103
    };

    enum CreatureSlots : uint32
    {
        SPIRIT_ALLIANCE  = 0,
        SPIRIT_HORDE     = 1,
        CREATURE_MAX     = 2
    };

    enum Objectives : uint32
    {
        OBJECTIVE_CAPTURE_FLAG  = 42,
        OBJECTIVE_RETURN_FLAG   = 44
    };

    constexpr uint32 ZoneId = 15015;
    constexpr uint32 StartBattleEvent = 8563;
}

struct BattlegroundAkhenCityRuinsScore final : public BattlegroundScore
{
    explicit BattlegroundAkhenCityRuinsScore(ObjectGuid playerGuid) : BattlegroundScore(playerGuid) { }

    void UpdateScore(uint32 type, uint32 value) override;
    void BuildObjectivesBlock(WorldPacket& data) override;

    uint32 GetAttr1() const override { return FlagCaptures; }
    uint32 GetAttr2() const override { return FlagReturns; }

    uint32 FlagCaptures = 0;
    uint32 FlagReturns = 0;
};

class BattlegroundAkhenCityRuins : public Battleground
{
public:
    BattlegroundAkhenCityRuins();

    void AddPlayer(Player* player) override;
    void StartingEventCloseDoors() override;
    void StartingEventOpenDoors() override;

    ObjectGuid GetFlagPickerGUID(TeamId teamId) const override { return _flagKeepers[teamId]; }
    uint8 GetFlagState(TeamId teamId) const { return _flagState[teamId]; }

    void EventPlayerDroppedFlag(Player* player) override;
    void EventPlayerClickedOnFlag(Player* player, GameObject* gameObject) override;

    void RemovePlayer(Player* player) override;
    void HandleAreaTrigger(Player* player, uint32 trigger) override;
    void HandleKillPlayer(Player* player, Player* killer) override;
    bool SetupBattleground() override;
    void Init() override;
    void EndBattleground(TeamId winnerTeamId) override;
    GraveyardStruct const* GetClosestGraveyard(Player* player) override;

    bool UpdatePlayerScore(Player* player, uint32 type, uint32 value, bool doAddHonor = true) override;
    void SetDroppedFlagGUID(ObjectGuid guid, TeamId teamId) override { _droppedFlagGUID[teamId] = guid; }
    void FillInitialWorldStates(WorldPackets::WorldState::InitWorldStates& packet) override;
    TeamId GetPrematureWinner() override;

private:
    void PostUpdateImpl(uint32 diff) override;

    void SetFlagPicker(ObjectGuid guid, TeamId teamId) { _flagKeepers[teamId] = guid; }
    void UpdateFlagState(TeamId teamId, uint8 value);
    void RespawnFlagAfterDrop(TeamId teamId);
    void CheckCapture(TeamId teamId);
    void EventPlayerCapturedFlag(Player* player);
    void PickUpFlag(Player* player, TeamId flagTeam);
    void ReturnFlag(Player* player, TeamId flagTeam);
    uint32 GetMatchTime() const;
    uint32 GetAssaultSpellId() const;
    void RemoveAssaultAuras();

    EventMap _bgEvents;
    ObjectGuid _flagKeepers[PVP_TEAMS_COUNT];
    ObjectGuid _droppedFlagGUID[PVP_TEAMS_COUNT];
    uint8 _flagState[PVP_TEAMS_COUNT];
    TeamId _lastFlagCaptureTeam;
    uint32 _honorWinKills;
    uint32 _honorEndKills;
};

bool IsCaptureTheFlagType(BattlegroundTypeId typeId);
bool CanCaptureFlag(float distanceToOwnStand, bool ownFlagAtStand);
TeamId TimeoutWinner(uint32 allianceScore, uint32 hordeScore, TeamId lastCapturer);
void AddSC_BattlegroundAkhenCityRuins();

#endif
