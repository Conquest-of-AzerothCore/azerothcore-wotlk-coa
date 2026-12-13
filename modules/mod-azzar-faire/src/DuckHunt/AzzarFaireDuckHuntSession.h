#ifndef AZZAR_FAIRE_DUCK_HUNT_SESSION_H
#define AZZAR_FAIRE_DUCK_HUNT_SESSION_H

#include "AzzarFaireDuckHuntRules.h"
#include "AzzarFaireGame.h"
#include "ChatCommand.h"
#include "ObjectGuid.h"
#include "Position.h"
#include <string>
#include <unordered_map>
#include <vector>

class Creature;
class InstanceMap;
class Map;
class Player;
class Unit;

namespace AzzarFaire::DuckHunt
{
    constexpr uint32 TakkEntry = 371936;
    constexpr uint32 ArenaTakkEntry = 99532;
    constexpr uint32 CannonEntry = 99530;
    constexpr uint32 DuckEntry = 99531;
    constexpr uint32 DuckEntryAlt = 99547;
    constexpr uint32 BombEntry = 99549;
    constexpr uint32 FrogEntry = 99546;
    constexpr uint32 BearEntry = 99548;
    constexpr std::array<uint32, 5> BushEntries = { 99534, 99535, 99536, 99537, 99538 };
    constexpr uint32 CreditEntry = 372026;
    constexpr uint32 QuestBase = 1650230;
    constexpr uint32 QuestDaily = 1650269;
    constexpr uint32 TextGreet = 1200153;
    constexpr uint32 TextRules = 1200154;
    constexpr uint32 SpellShot = 255638;
    constexpr uint32 SpellShotHit = 255639;
    constexpr uint32 SpellShotAlt = 256462;
    constexpr uint32 SpellShotAltHit = 256463;
    constexpr uint32 SpellStun = 255620;
    constexpr uint32 SpellFrogSpit = 255641;
    constexpr float FrogSpitSpeed = 25.0f;
    constexpr uint32 SpellGolden = 255643;
    constexpr uint32 SpellScoreOne = 255647;
    constexpr uint32 SpellScoreFifty = 255648;
    constexpr uint32 SpellScoreMinusTwenty = 255653;
    constexpr uint32 SpellBombBoom = 256470;
    constexpr uint32 SpellRide = 46598;
    constexpr uint32 EmoteBearThrow = 35;

    class Session final : public GameSession
    {
    public:
        Session(InstanceMap* map, PendingStart start);

        Game GetGame() const override { return Game::DuckHunt; }
        void Update(uint32 diff) override;
        void OnPlayerEnter(Player* player) override;
        void OnPlayerLeave(Player* player) override;
        void OnCreatureRemove(Creature* creature) override;
        void OnShotHit(Creature* target, Unit* caster);
        void OnPlayerShot(Unit* caster, Position const& dest, uint32 flightMs);
        void SetReady(Player* player);
        void Leave(Player* player);

        bool IsMember(ObjectGuid player) const override;
        bool IsReady(ObjectGuid player) const;
        Phase GetPhase() const { return _phase; }
        bool IsFinished() const override { return _finished; }

        bool SkipCountdown();
        bool SetTimeLeft(uint32 seconds);
        bool SetRound(uint32 round);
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
            int32 earned = 0;
            int32 lost = 0;
            bool present = false;
            bool ready = false;
            bool seated = false;
            bool wantSeat = false;
            ObjectGuid cannon;
        };

        struct Cannon
        {
            ObjectGuid guid;
            ObjectGuid owner;
            uint8 slot = 0;
            uint32 stunUntil = 0;
            bool dead = false;
        };

        struct Target
        {
            TargetKind kind = TargetKind::Duck;
            bool golden = false;
            bool dead = false;
            bool counted = false;
            bool arrived = false;
            uint32 born = 0;
            uint32 hp = 0;
            ObjectGuid cannon;
            Point home = {};
            float lastX = 0.0f;
            float lastY = 0.0f;
            bool hopped = false;
            uint32 nextHop = 0;
            uint32 nextSpit = 0;
            uint32 nextMaul = 0;
            uint32 nextThrow = 0;
            uint32 hitAt = 0;
            ObjectGuid hitCannon;
        };

        struct Shot
        {
            ObjectGuid cannon;
            Point muzzle = {};
            Point aim = {};
            uint32 landsAt = 0;
        };

        void ResolveShot(Shot const& shot);
        void LandShots();

        Member* FindMember(ObjectGuid player);
        Member const* FindMember(ObjectGuid player) const;
        Player* GetPlayer(Member const& member) const;
        Creature* GetCreature(ObjectGuid guid) const;
        Creature* GetTakk() const;
        std::vector<Score> Scores() const;
        uint32 PresentCount() const;
        uint32 CurrentTarget() const;
        int32 CurrentScore() const;
        std::vector<Cannon*> AliveCannons();

        void Tell(std::string const& text, bool center = false) const;
        void Yell(std::string const& text) const;
        void Say(std::string const& text) const;

        void Build(Player* anchor);
        Creature* Summon(uint32 entry, Point at, float orientation, uint32 lifeMs);
        void SpawnCannon(Member& member);
        void AddTarget(Creature* creature, Target target);
        void Award(ObjectGuid shooter, int32 points);
        ObjectGuid Shooter(Unit* caster) const;
        void Kill(Creature* creature, Unit* killer);
        void RemoveMember(ObjectGuid player, bool announce);

        void SeatAll();
        void Seat(Member& member);
        void Unseat(Member const& member);
        void SendHome(Player* player) const;

        void SpawnDucks(uint32 count, bool forceBomb = false);
        void SpawnGolden();
        void SpawnFrogs();
        void SpawnBears();
        void Fly(Creature* creature, Point from, float bushAngle);

        void TickCannons();
        void TickGround();
        void TickFrog(Creature* frog, Target& target, Creature* cannon);
        void TickBear(Creature* bear, Target& target, Creature* cannon);

        void ResetCannons();
        void ClearSky();
        void StartCountdown();
        void StartPlay();
        void EndGame(std::string const& reason, std::optional<bool> forcedWin = std::nullopt);
        void BeginLeaving();
        void FinalCleanup();
        void Tick();

        InstanceMap* _map;
        PendingStart _start;
        std::vector<Member> _members;
        std::unordered_map<ObjectGuid, Cannon> _cannons;
        std::unordered_map<ObjectGuid, Target> _targets;
        std::vector<ObjectGuid> _fixed;
        std::vector<Shot> _shots;
        std::vector<std::pair<Point, float>> _bushes;
        ObjectGuid _takk;
        Phase _phase = Phase::Lobby;
        bool _built = false;
        bool _finished = false;
        uint32 _now = 0;
        uint32 _tickAccumulator = 0;
        uint32 _nextSeat = 0;
        uint32 _round = 0;
        uint32 _ducksAlive = 0;
        uint32 _ducksKilled = 0;
        uint32 _spawnedCount = 0;
        uint32 _phaseEnd = 0;
        uint32 _lastCount = 0;
        uint32 _lobbyUntil = 0;
        uint32 _leavingAt = 0;
        uint32 _goldenAt = 0;
        uint32 _frogAt = 0;
        uint32 _bearAt = 0;
        uint32 _nextStatus = 0;
        bool _timerThree = false;
        bool _timerOne = false;
    };

    Session* FindSession(Map* map);
    bool StartGame(Player* starter);
    Acore::ChatCommands::ChatCommandTable const& CommandTable();
}

#endif
