#ifndef AZZAR_FAIRE_SHADOW_EYE_SESSION_H
#define AZZAR_FAIRE_SHADOW_EYE_SESSION_H

#include "AzzarFaireGame.h"
#include "AzzarFaireShadowEyeRules.h"
#include "ChatCommand.h"
#include "ObjectGuid.h"
#include "Position.h"
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Creature;
class InstanceMap;
class Map;
class Player;
class Unit;

namespace AzzarFaire::ShadowEye
{
    class Session final : public GameSession
    {
    public:
        Session(InstanceMap* map, PendingStart start);

        Game GetGame() const override { return Game::ShadowEye; }
        void Update(uint32 diff) override;
        void OnPlayerEnter(Player* player) override;
        void OnPlayerLeave(Player* player) override;
        void OnCreatureRemove(Creature* creature) override;
        bool IsMember(ObjectGuid player) const override;
        bool IsFinished() const override { return _finished; }
        bool OnPortalHello(Player* player, Creature* portal) override;
        bool OnPortalSelect(Player* player, Creature* portal, uint32 action) override;

        State GetState() const { return _state; }
        bool IsReady(ObjectGuid player) const;
        void SetReady(Player* player);
        void Leave(Player* player);

        bool SetRound(uint32 round);
        bool SkipCountdown();
        bool SetTimeLeft(uint32 seconds);
        bool ForceEnd(bool win);
        bool Spawn(SpawnKind kind);
        std::string Describe() const;
        void Stop();

    private:
        struct Member
        {
            ObjectGuid guid;
            std::string name;
            uint8 slot = 0;
            std::optional<WorldLocation> home;
            bool present = false;
            bool ready = false;
            bool down = false;
            bool out = false;
            bool lateSaid = false;
            bool rewarded = false;
            uint32 downAt = 0;
            uint32 aegisUntil = 0;
            uint32 score = 0;
            uint32 hits = 0;
            uint32 revived = 0;
            uint32 visit = 0;
            std::vector<uint32> reviveTimes;
            std::vector<Pickup> pickups;
            ObjectGuid ride;
            uint32 busyUntil = 0;
            uint32 nextChaser = 0;
            uint32 launchAt = 0;
            uint32 swirlOffAt = 0;
            uint32 placeAt = 0;
            uint32 boardAt = 0;
            bool seated = false;
            bool announceBoard = true;
            Spot startSpot = {};
            std::optional<Point> collectedAt;
        };

        struct Runner
        {
            Member* member;
            Player* player;
            Point at;
            float orientation;
        };

        struct Crystal
        {
            Point at = {};
            uint32 worth = 0;
            uint32 readyAt = 0;
            bool falling = false;
        };

        struct Halo
        {
            ObjectGuid guid;
            uint32 at = 0;
        };

        struct Chaser
        {
            ObjectGuid guid;
            ObjectGuid owner;
            Point at = {};
            bool chasing = true;
            uint32 chaseUntil = 0;
            uint32 nextMove = 0;
            uint32 throwAt = 0;
            bool thrown = false;
            uint32 armAt = 0;
            uint32 until = 0;
        };

        struct Tentacle
        {
            ObjectGuid guid;
            Point at = {};
            uint32 armAt = 0;
            uint32 until = 0;
            bool struck = false;
        };

        struct Cone
        {
            ObjectGuid guid;
            float angle = 0.0f;
            uint32 hitAt = 0;
            uint32 until = 0;
            bool struck = false;
        };

        struct VoidWave
        {
            ObjectGuid guid;
            float dx = 0.0f;
            float dy = 0.0f;
            uint32 movesAt = 0;
            bool moving = false;
        };

        struct Orb
        {
            ObjectGuid guid;
            float speed = 0.0f;
            float heading = 0.0f;
            uint32 nextMove = 0;
            uint32 armAt = 0;
        };

        struct EndStep
        {
            uint32 at = 0;
            std::vector<std::string> lines;
            bool done = false;
        };

        struct HomeTrip
        {
            ObjectGuid guid;
            std::optional<WorldLocation> home;
            uint32 at = 0;
        };

        Member* FindMember(ObjectGuid player);
        Member const* FindMember(ObjectGuid player) const;
        Player* GetPlayer(Member const& member) const;
        Creature* GetCreature(ObjectGuid guid) const;
        Player* Anchor() const;
        uint32 PresentCount() const;
        uint32 Total() const;
        std::vector<Runner> Runners();
        std::optional<Runner> RandomRunner();

        void Tell(std::string const& text, std::optional<std::string> center = std::nullopt) const;
        void TellCentered(std::string const& text) const;
        void Award(Player* player, uint32 achievement) const;
        void Count(Player* player, uint32 credit, uint32 amount) const;
        void Music(Player* player, uint32 musicId) const;

        Creature* Summon(uint32 entry, Point at, float orientation, uint32 lifeMs);
        Creature* SummonHelper(uint32 entry, Point at, uint32 lifeMs, uint32 aura);
        void Despawn(ObjectGuid& guid);
        static void SetMoverSpeed(Creature* creature, float yardsPerSecond);

        void Hold(Creature* ride, bool held) const;
        bool Board(Member& member, Player* player);
        void DropRide(Member& member, Player* player);

        void HudShow(uint32 secondsLeft);
        void HudOff(Player* player) const;
        void HudAfter(Player* player) const;

        void SpawnCrystalAt(Point at, bool big);
        void SpawnCrystal(std::optional<bool> big = std::nullopt);
        void LandCrystals();
        void Collect(Runner const& runner);

        void Eliminate(Member& member);
        void Revive(Member& member, Member* by);
        void TickRevives();

        void StartMark();
        void SpawnChaser(Runner const& runner);
        void TickChasers();
        void TickEye();
        void SpawnTentacles();
        void TickTentacles();
        void SpawnCones();
        void TickCones();
        void SpawnVoidWave();
        void TickVoidWaves();
        void SpawnOrbs();
        void WanderOrb(Orb& orb, Creature* creature);
        void TickOrbs();
        void TickAmbience();

        void SpawnSnagg();
        void SpawnPortal();
        void SkyOn();
        void VoidOn();
        void EyeOff();
        void VoidOff();
        void ClearRound();

        void RemoveMember(ObjectGuid guid, Player* player);
        void SendHomeLater(ObjectGuid guid, std::optional<WorldLocation> home);
        void SendTripsHome();

        void FinishArrival();
        void OpenLobby();
        void StartCountdown();
        void StartPlay();
        void EndRound(bool survived);
        void Close();

        void TickArriving();
        void TickLobby();
        void TickCountdown();
        void TickMembers();
        void TickSeats();
        void TickPlaying();
        void TickRoundEnd();
        void TickStarts();
        void Tick();

        InstanceMap* _map;
        PendingStart _start;
        std::vector<Member> _members;
        std::unordered_map<ObjectGuid, Crystal> _crystals;
        std::vector<Halo> _halos;
        std::vector<Chaser> _chasers;
        std::vector<Tentacle> _tentacles;
        std::vector<Cone> _cones;
        std::vector<VoidWave> _voidWaves;
        std::vector<Orb> _orbs;
        std::unordered_set<ObjectGuid> _helpers;
        std::unordered_set<ObjectGuid> _rides;
        std::vector<ObjectGuid> _wall;
        std::vector<EndStep> _endSteps;
        std::vector<HomeTrip> _trips;
        std::vector<float> _lastWaveAngles;
        std::unordered_set<uint32> _timerSaid;
        ObjectGuid _snagg;
        ObjectGuid _portal;
        ObjectGuid _eye;
        ObjectGuid _pit;
        ObjectGuid _skirt;
        ObjectGuid _sky;
        ObjectGuid _rim;
        State _state = State::Arriving;
        bool _finished = false;
        bool _skyUp = false;
        bool _voidUp = false;
        bool _completeSaid = false;
        bool _countdownSkipped = false;
        bool _last = false;
        uint32 _now = 0;
        uint32 _tickAccumulator = 0;
        uint32 _round = 0;
        uint32 _revives = RevivesPerRound;
        uint32 _lobbyAt = 0;
        uint32 _countAt = 0;
        int32 _lastCount = -1;
        uint32 _startedAt = 0;
        uint32 _endAt = 0;
        uint32 _doneAt = 0;
        uint32 _nextMark = 0;
        uint32 _markUntil = 0;
        uint32 _coneAt = 0;
        uint32 _nextCrystal = 0;
        uint32 _nextTentacle = 0;
        uint32 _nextAmbience = 0;
        uint32 _nextVoidWave = 0;
        uint32 _eyeMoveAt = 0;
        uint32 _skirtAt = 0;
        float _rimScale = SkyScale;
        std::string _hudKey;
    };

    Session* FindSession(Map* map);
    bool StartGame(Player* starter);
    Acore::ChatCommands::ChatCommandTable const& CommandTable();
}

#endif
