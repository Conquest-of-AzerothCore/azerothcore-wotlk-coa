/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "CombatAI.h"
#include "DBCStores.h"
#include "GridDefines.h"
#include "Log.h"
#include "Map.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "WaypointMgr.h"
#include <algorithm>
#include <array>
#include <set>
#include <utility>
#include <vector>

namespace
{
constexpr std::array<uint32, 5> CaravanCartEntries = { 50470, 50473, 50474, 50475, 50476 };
constexpr uint32 SPELL_RUN_STATE = 992478;
constexpr uint32 SPELL_REINS = 43785;
constexpr uint32 NPC_CARAVAN_HARNESS = 9303000;
constexpr int8 DRIVER_SEAT = 1;

bool IsCaravanCartEntry(uint32 entry)
{
    return std::find(CaravanCartEntries.begin(), CaravanCartEntries.end(), entry) != CaravanCartEntries.end();
}

bool IsCaravanCart(CreatureData const& spawn)
{
    return IsCaravanCartEntry(spawn.id);
}

bool IsOnOpenWorldMap(CreatureData const& spawn)
{
    MapEntry const* mapEntry = sMapStore.LookupEntry(spawn.mapid);
    return mapEntry && !mapEntry->Instanceable() && Acore::IsValidMapCoord(spawn.posX, spawn.posY);
}

struct npc_coa_caravan_cart : public VehicleAI
{
    explicit npc_coa_caravan_cart(Creature* creature) : VehicleAI(creature) { }

    void PassengerBoarded(Unit*, int8, bool apply) override
    {
        if (apply)
            HarnessBeasts();
    }

    void WaypointReached(uint32 nodeId, uint32 pathId) override
    {
        if (StopsAt(nodeId, pathId))
            for (Creature* beast : Beasts())
                beast->RemoveAurasDueToSpell(SPELL_RUN_STATE);
    }

    void WaypointStarted(uint32, uint32) override
    {
        for (Creature* beast : Beasts())
            if (!beast->HasAura(SPELL_RUN_STATE))
                beast->AddAura(SPELL_RUN_STATE, beast);
    }

private:
    static bool StopsAt(uint32 nodeId, uint32 pathId)
    {
        WaypointPath const* path = sWaypointMgr->GetPath(pathId);
        if (!path)
            return false;
        auto node = std::find_if(path->Nodes.begin(), path->Nodes.end(),
            [nodeId](WaypointNode const& n) { return n.Id == nodeId; });
        return node != path->Nodes.end() && node->Delay > 0;
    }

    std::vector<Creature*> Beasts() const
    {
        std::vector<Creature*> beasts;
        Vehicle* kit = me->GetVehicleKit();
        if (!kit)
            return beasts;
        for (auto const& [seatId, seat] : kit->Seats)
        {
            if (seatId == DRIVER_SEAT)
                continue;
            if (Unit* passenger = kit->GetPassenger(seatId))
                if (Creature* beast = passenger->ToCreature())
                    if (beast->GetEntry() != NPC_CARAVAN_HARNESS)
                        beasts.push_back(beast);
        }
        return beasts;
    }

    void HarnessBeasts()
    {
        Vehicle* kit = me->GetVehicleKit();
        Unit* driver = kit ? kit->GetPassenger(DRIVER_SEAT) : nullptr;
        if (!driver || !driver->IsCreature())
            return;
        for (Creature* beast : Beasts())
            if (!beast->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                beast->CastSpell(driver, SPELL_REINS, true);
    }
};

class CaravanCartGrids : public WorldScript
{
public:
    CaravanCartGrids() : WorldScript("CoACaravanCartGrids", { WORLDHOOK_ON_BEFORE_WORLD_INITIALIZED }) { }

    void OnBeforeWorldInitialized() override
    {
        uint32 carts = 0;
        std::set<std::pair<uint32, uint32>> grids;
        for (auto const& [spawnId, spawn] : sObjectMgr->GetAllCreatureData())
        {
            if (!IsCaravanCart(spawn) || !IsOnOpenWorldMap(spawn))
                continue;

            ++carts;
            if (grids.emplace(spawn.mapid, Acore::ComputeGridCoord(spawn.posX, spawn.posY).GetId()).second)
                sMapMgr->CreateBaseMap(spawn.mapid)->LoadGrid(spawn.posX, spawn.posY);
        }

        LOG_INFO("server.loading", ">> Loaded {} grids for {} caravan cart spawns", grids.size(), carts);
    }
};

class CaravanCartPassengerSave : public PlayerScript
{
public:
    CaravanCartPassengerSave() : PlayerScript("CoACaravanCartPassengerSave", { PLAYERHOOK_ON_SAVE }) { }

    void OnPlayerSave(Player* player) override
    {
        Unit* cart = player->GetVehicleBase();
        if (!cart || !cart->IsCreature() || !IsCaravanCartEntry(cart->GetEntry()))
            return;

        player->Relocate(cart->GetPositionX(), cart->GetPositionY(), cart->GetPositionZ(), player->GetOrientation());
    }
};
}

namespace
{
constexpr uint32 SPELL_LEAVE_FERRY = 355658;
constexpr uint32 SPELL_VEHICLE_PARACHUTE = 45472;
constexpr int8 FERRY_RIDER_SEAT = 0;
constexpr uint32 DATA_FERRY_MOORED = 1;
constexpr float FERRY_BOARDING_RANGE = 30.0f;
constexpr float FERRY_LANDING_RANGE = 40.0f;
constexpr Milliseconds FERRY_CAST_OFF_DELAY = 1s;
constexpr Milliseconds FERRY_DESPAWN_DELAY = 2s;
constexpr Seconds FERRY_RESPAWN_DELAY = 10s;

struct FerryCrossing
{
    uint32 Boat;
    uint32 Path;
    float LandingX;
    float LandingY;
    float LandingZ;
};

constexpr std::array<FerryCrossing, 2> ThelsamarFerryCrossings = { {
    { 255397, 25539700, -5461.0f, -3694.5f, 300.311f },
    { 255398, 25539800, -5171.0f, -3166.0f, 303.296f }
} };

FerryCrossing const* FindFerryCrossing(uint32 boatEntry)
{
    auto crossing = std::find_if(ThelsamarFerryCrossings.begin(), ThelsamarFerryCrossings.end(),
        [boatEntry](FerryCrossing const& candidate) { return candidate.Boat == boatEntry; });
    return crossing != ThelsamarFerryCrossings.end() ? &*crossing : nullptr;
}

enum class FerryState
{
    Moored,
    Sailing,
    Finished
};

struct npc_coa_thelsamar_ferry : public VehicleAI
{
    explicit npc_coa_thelsamar_ferry(Creature* creature) : VehicleAI(creature),
        _crossing(FindFerryCrossing(creature->GetEntry())) { }

    void Reset() override
    {
        if (_state == FerryState::Sailing)
            return;

        _state = FerryState::Moored;
        _rider.Clear();
        scheduler.CancelAll();
        me->setActive(false);
    }

    void UpdateAI(uint32 diff) override
    {
        VehicleAI::UpdateAI(diff);
        scheduler.Update(diff);
    }

    uint32 GetData(uint32 type) const override
    {
        if (type != DATA_FERRY_MOORED || _state != FerryState::Moored || !me->IsAlive())
            return 0;

        Vehicle const* kit = me->GetVehicleKit();
        return kit && kit->HasEmptySeat(FERRY_RIDER_SEAT) ? 1 : 0;
    }

    void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
    {
        if (!_crossing)
            return;

        if (!apply)
        {
            passenger->RemoveAurasDueToSpell(SPELL_VEHICLE_PARACHUTE);
            if (_state == FerryState::Sailing && passenger->GetGUID() == _rider)
                scheduler.Schedule(0ms, [this](TaskContext) { EndIfRiderLeft(); });
            return;
        }

        if (_state != FerryState::Moored || seatId != FERRY_RIDER_SEAT)
            return;

        _state = FerryState::Sailing;
        _rider = passenger->GetGUID();
        me->setActive(true);
        scheduler.Schedule(FERRY_CAST_OFF_DELAY, [this](TaskContext) { CastOff(); });
    }

    void WaypointPathEnded(uint32, uint32 pathId) override
    {
        if (!_crossing || pathId != _crossing->Path || _state != FerryState::Sailing)
            return;

        _state = FerryState::Finished;
        if (Player* rider = SeatedRider())
        {
            rider->ExitVehicle();
            rider->CastSpell(rider, SPELL_LEAVE_FERRY, true);
        }
        Despawn();
    }

private:
    Player* SeatedRider() const
    {
        Player* rider = ObjectAccessor::GetPlayer(*me, _rider);
        return rider && rider->GetVehicleBase() == me ? rider : nullptr;
    }

    void CastOff()
    {
        if (_state == FerryState::Sailing)
            me->GetMotionMaster()->MoveWaypoint(_crossing->Path, false);
    }

    void EndIfRiderLeft()
    {
        if (_state != FerryState::Sailing || SeatedRider())
            return;

        _state = FerryState::Finished;
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        Despawn();
    }

    void Despawn()
    {
        me->DespawnOrUnsummon(FERRY_DESPAWN_DELAY, FERRY_RESPAWN_DELAY);
    }

    FerryCrossing const* _crossing;
    FerryState _state = FerryState::Moored;
    ObjectGuid _rider;
};

class spell_coa_ride_ferry : public SpellScript
{
    PrepareSpellScript(spell_coa_ride_ferry);

    void SelectMooredBoat(WorldObject*& target)
    {
        Unit* rider = GetCaster();
        Creature* boat = target ? target->ToCreature() : nullptr;
        if (!rider || !boat || !CanBoard(rider, boat))
            target = nullptr;
    }

    static bool CanBoard(Unit const* rider, Creature const* boat)
    {
        return rider->IsPlayer() && !rider->IsInCombat() && !rider->GetVehicle() && !rider->IsInFlight() &&
            FindFerryCrossing(boat->GetEntry()) && rider->IsWithinDist(boat, FERRY_BOARDING_RANGE) &&
            boat->IsAIEnabled && boat->AI()->GetData(DATA_FERRY_MOORED);
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_coa_ride_ferry::SelectMooredBoat, EFFECT_0,
            TARGET_UNIT_NEARBY_ENTRY);
    }
};

class spell_coa_leave_ferry : public SpellScript
{
    PrepareSpellScript(spell_coa_leave_ferry);

    void SelectNearestLanding(SpellDestination& dest)
    {
        Unit* rider = GetCaster();
        if (!rider)
            return;

        auto nearest = std::min_element(ThelsamarFerryCrossings.begin(), ThelsamarFerryCrossings.end(),
            [rider](FerryCrossing const& a, FerryCrossing const& b)
            {
                return rider->GetExactDist2dSq(a.LandingX, a.LandingY) <
                    rider->GetExactDist2dSq(b.LandingX, b.LandingY);
            });
        if (rider->GetExactDist2d(nearest->LandingX, nearest->LandingY) > FERRY_LANDING_RANGE)
            return;

        dest.Relocate({ nearest->LandingX, nearest->LandingY, nearest->LandingZ, rider->GetOrientation() });
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_coa_leave_ferry::SelectNearestLanding,
            EFFECT_0, TARGET_DEST_DB);
    }
};
}

void AddSC_AscensionCaravanCarts()
{
    new CaravanCartGrids();
    new CaravanCartPassengerSave();
    RegisterCreatureAI(npc_coa_caravan_cart);
    RegisterCreatureAI(npc_coa_thelsamar_ferry);
    RegisterSpellScript(spell_coa_ride_ferry);
    RegisterSpellScript(spell_coa_leave_ferry);
}
