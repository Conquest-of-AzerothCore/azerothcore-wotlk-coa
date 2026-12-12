#ifndef AZZAR_FAIRE_WONKA_WONKA_SESSION_H
#define AZZAR_FAIRE_WONKA_WONKA_SESSION_H

#include "AzzarFaireGame.h"
#include "AzzarFaireWonkaWonkaRules.h"
#include "ChatCommand.h"
#include "ObjectGuid.h"
#include "Position.h"
#include <functional>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

class Creature;
class InstanceMap;
class Map;
class Player;
class Unit;

namespace AzzarFaire::WonkaWonka
{
    class Session final : public GameSession
    {
    public:
        Session(InstanceMap* map, PendingStart start);

        Game GetGame() const override { return Game::WonkaWonka; }
        void Update(uint32 diff) override;
        void OnPlayerEnter(Player* player) override;
        void OnPlayerLeave(Player* player) override;
        void OnCreatureRemove(Creature* creature) override;
        bool IsMember(ObjectGuid player) const override;
        bool IsFinished() const override { return _finished; }
        bool OnPortalHello(Player* player, Creature* portal) override;
        bool OnPortalSelect(Player* player, Creature* portal, uint32 action) override;

        bool CanReady(ObjectGuid player) const;
        void SetReady(Player* player);
        void OnBananaLanded(Unit* caster, Position const& dest);
        void OnAirBlast(Unit* caster);
        bool HasGrenade(Unit* caster) const;
        void OnGrenadeThrown(Unit* caster);
        void OnGrenadeLanded(Unit* caster, Position const& dest);

        Phase GetPhase() const { return _phase; }
        bool SetTimeLeft(uint32 seconds);
        bool SkipCountdown();
        bool ForceEnd();
        bool Spawn(SpawnKind kind, Player* gm);
        bool GiveGrenades(Player* gm);
        std::string Describe() const;
        void Stop();

    private:
        struct Member
        {
            ObjectGuid guid;
            std::string name;
            uint8 slot = 0;
            uint32 score = 0;
            uint32 grenades = 0;
            uint32 busyUntil = 0;
            uint32 shockUntil = 0;
            bool present = false;
            bool ready = false;
            bool onFoot = false;
            bool sprinting = false;
            bool followAura = false;
            bool struck = false;
            bool bombed = false;
            bool hydraHit = false;
            ObjectGuid mount;
        };

        struct Wonka
        {
            uint32 need = 1;
            ObjectGuid owner;
            std::unordered_map<ObjectGuid, uint32> trust;
        };

        struct Bolt
        {
            ObjectGuid marker;
            float x = 0.0f;
            float y = 0.0f;
            uint32 at = 0;
        };

        struct Hydra
        {
            ObjectGuid guid;
            std::size_t route = 0;
            std::size_t index = 0;
            int32 direction = 1;
            uint32 armAt = 0;
            uint32 moveBy = 0;
        };

        struct Plant
        {
            Point at = {};
            uint32 upUntil = 0;
            uint32 readyAt = 0;
        };

        struct Bomb
        {
            ObjectGuid guid;
            float x = 0.0f;
            float y = 0.0f;
            uint32 born = 0;
            std::optional<std::pair<float, float>> goal;
            std::optional<std::pair<float, float>> leg;
            uint32 legBy = 0;
            bool started = false;
            ObjectGuid pushedBy;
            uint32 pushedAt = 0;
        };

        struct Delayed
        {
            uint32 at = 0;
            std::function<void()> action;
        };

        Member* FindMember(ObjectGuid player);
        Member const* FindMember(ObjectGuid player) const;
        Member* MemberForCaster(Unit* caster);
        Player* GetPlayer(Member const& member) const;
        Player* GetPlayer(ObjectGuid guid) const;
        Creature* GetCreature(ObjectGuid guid) const;
        Creature* GetMount(Member const& member) const;
        uint32 PresentCount() const;
        std::vector<ObjectGuid> Followers(ObjectGuid owner) const;

        void Tell(std::string const& text, std::string const& center = {}) const;
        void SoundAll(uint32 sound) const;
        void MusicAll(uint32 music) const;
        void HudScores() const;
        void HudTime(uint32 secondsLeft) const;
        void HudOff(Player* player) const;
        void Later(uint32 delayMs, std::function<void()> action);
        void GiveAchievement(Player* player, uint32 achievement) const;
        void Credit(Player* player, uint32 entry, uint32 count = 1) const;

        float GroundZ(float x, float y, float fallback) const;
        Point RingSpot(float rMin, float rMax) const;
        Point SpotNear(float x, float y, float rMin, float rMax) const;
        Creature* Summon(uint32 entry, Point at, float orientation, uint32 lifeMs, uint32 aura = 0);

        void SetStage();
        void SpawnWonka();
        void Follow(ObjectGuid wonka, ObjectGuid owner);
        void Release(ObjectGuid wonka, bool scared);
        void RemoveWonka(ObjectGuid wonka, uint32 delayMs);
        void SetFollowAura(ObjectGuid owner);
        void Pace(Member const& member);

        Creature* SpawnMount(Member& member, Point at, float orientation);
        void Hold(Creature* mount, bool on) const;
        bool Seat(Member& member, Player* player);
        void DropMount(Member& member, Player* player);
        void Launch(Creature* creature, float fromX, float fromY, float back, float up) const;
        uint32 Shock(Member& member, uint32 ms, bool scatter, uint32 delayMs = 0);
        template <typename Function>
        void EachRider(Function function);

        void Score(Member& member, Player* player);
        void RemoveMember(ObjectGuid player);
        void Strip(Member& member, Player* player);

        void StartStageTwo();
        void ClearStageTwo();
        void TickStorm();
        void SpawnHydras();
        void TickHydras();
        void TickPlants();
        void SpawnBomb(Point at);
        void PickBombGoal(Bomb& bomb);
        void StepBomb(Bomb& bomb, Creature* creature);
        void TickBombs();
        void TickEggs();

        void Arrive();
        void StartCountdown();
        void StartPlay();
        void TickMembers();
        void TickClock();
        void EndGame();
        void Party();
        void OfferNextRound();
        void Cleanup();
        void Tick();

        InstanceMap* _map;
        PendingStart _start;
        std::vector<Member> _members;
        std::unordered_map<ObjectGuid, Wonka> _wonkas;
        std::unordered_map<ObjectGuid, ObjectGuid> _mountOwners;
        std::vector<Bolt> _bolts;
        std::vector<Hydra> _hydras;
        std::vector<Plant> _plants;
        std::vector<Bomb> _bombs;
        std::unordered_map<ObjectGuid, std::pair<float, float>> _eggs;
        std::vector<Delayed> _delayed;
        std::vector<std::vector<Point>> _routes;
        std::vector<Standing> _partyOrder;
        ObjectGuid _controller;
        ObjectGuid _otto;
        ObjectGuid _portal;
        ObjectGuid _storm;
        Phase _phase = Phase::Arriving;
        bool _finished = false;
        bool _stormOn = false;
        bool _hydrasOut = false;
        uint32 _now = 0;
        uint32 _tickAccumulator = 0;
        uint32 _round = 0;
        uint32 _readyAt = 0;
        uint32 _countAt = 0;
        uint32 _lastCount = 0;
        uint32 _endAt = 0;
        uint32 _doneAt = 0;
        uint32 _partyAt = 0;
        uint32 _footAt = 0;
        uint32 _musicAt = 0;
        uint32 _nextStorm = 0;
        uint32 _nextBolt = 0;
        uint32 _nextThunder = 0;
        uint32 _nextHydra = 0;
        uint32 _nextBomb = 0;
        uint32 _nextEgg = 0;
        std::optional<uint32> _lastLeft;
    };

    Session* FindSession(Map* map);
    bool StartGame(Player* starter);
    Acore::ChatCommands::ChatCommandTable const& CommandTable();
}

#endif
