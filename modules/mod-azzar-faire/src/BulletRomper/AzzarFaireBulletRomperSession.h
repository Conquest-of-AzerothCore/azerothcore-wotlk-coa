#ifndef AZZAR_FAIRE_BULLET_ROMPER_SESSION_H
#define AZZAR_FAIRE_BULLET_ROMPER_SESSION_H

#include "AzzarFaireBulletRomperRules.h"
#include "AzzarFaireGame.h"
#include "ChatCommand.h"
#include "Duration.h"
#include "ObjectGuid.h"
#include "TaskScheduler.h"
#include <array>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

class Creature;
class InstanceMap;
class Map;
class Player;
class Unit;

namespace AzzarFaire::BulletRomper
{
    constexpr uint32 RikkyEntry = 371921;
    constexpr uint32 BossEntry = 99508;
    constexpr uint32 MechaEntry = 99509;
    constexpr uint32 OrbEntry = 99519;
    constexpr uint32 SoakEntry = 99516;
    constexpr uint32 ZoneEntry = 99522;
    constexpr uint32 PillarEntry = 99520;
    constexpr uint32 ExitEntry = 9997810;
    constexpr uint32 CreditEntry = 372023;
    constexpr uint32 GoodOrbCredit = 379160;
    constexpr uint32 QuestBase = 1650227;
    constexpr uint32 QuestDaily = 1650266;
    constexpr uint32 TextGreet = 1200145;
    constexpr uint32 TextMore = 1200146;
    constexpr uint32 TextExit = 1200245;
    constexpr uint32 TicketItem = 558530;
    constexpr uint32 SpellHolyOrb = 255614;
    constexpr uint32 SpellOrbVisual = 255608;
    constexpr uint32 SpellFelCannon = 255612;
    constexpr uint32 SpellHitZone = 255611;
    constexpr uint32 SpellSlidePose = 255607;
    constexpr uint32 SpellFireZone = 255619;
    constexpr uint32 SpellRide = 46598;
    constexpr uint32 SpellSoakBoom = 255615;
    constexpr uint32 SpellStun = 255620;
    constexpr uint32 SpellHover = 255609;
    constexpr uint32 SpellReady = 257210;
    constexpr uint32 SpellPillar = 255610;
    constexpr uint32 SpellPillarGlow = 255621;
    constexpr uint32 SpellFlight = 255618;
    constexpr uint32 SpellFlyAura = 34873;
    constexpr uint32 SpellBolt = 40146;
    constexpr uint32 KitSlam = 162751;
    constexpr uint32 MusicIntro = 214917;
    constexpr uint32 MusicFight = 214913;
    constexpr uint32 PortalActionExit = 20;

    class Session final : public GameSession
    {
    public:
        Session(InstanceMap* map, PendingStart start);

        Game GetGame() const override { return Game::BulletRomper; }
        void Update(uint32 diff) override;
        void OnPlayerEnter(Player* player) override;
        void OnPlayerLeave(Player* player) override;
        bool IsMember(ObjectGuid player) const override;
        bool IsFinished() const override { return _finished; }
        bool OnPortalHello(Player* player, Creature* portal) override;
        bool OnPortalSelect(Player* player, Creature* portal, uint32 action) override;

        void OnBossDamage(Unit* attacker, uint32& damage);
        bool BoostRecharging(Unit* caster);
        void OnBoost(Unit* caster);
        void SetReady(Player* player);
        void Leave(Player* player);
        Phase GetPhase() const { return _phase; }

        bool SkipCountdown();
        bool SetTimeLeft(uint32 seconds);
        bool SetBossPercent(uint32 percent);
        bool KillBoss(Player* killer);
        bool Spawn(SpawnKind kind, Player* gm);
        std::string Describe(Player* viewer) const;
        void Stop();

    private:
        struct Member
        {
            ObjectGuid guid;
            std::string name;
            uint8 slot = 0;
            bool present = false;
            bool ready = false;
            bool out = false;
            bool rewarded = false;
            int32 hp = FullMecha;
            uint32 hits = 0;
            uint32 soaked = 0;
            uint32 dodged = 0;
            uint32 flyUntil = 0;
            uint32 flyReady = 0;
            uint32 landCheck = 0;
            uint32 busyUntil = 0;
            uint32 upSince = 0;
            uint32 reboardAt = 0;
            uint64 bossDamage = 0;
            ObjectGuid mecha;
            std::optional<Point> landAt;
        };

        struct Orb
        {
            ObjectGuid guid;
            Point start = {};
            Point end = {};
            uint32 born = 0;
            uint32 life = 0;
            std::optional<Point> last;
            std::vector<ObjectGuid> hit;
        };

        struct Blast
        {
            ObjectGuid guid;
            Point at = {};
            uint32 due = 0;
        };

        struct Vortex
        {
            ObjectGuid guid;
            Point at = {};
            uint32 due = 0;
            uint32 soak = 0;
            uint32 last = 0;
        };

        struct Shock
        {
            ObjectGuid guid;
            Point at = {};
            uint32 start = 0;
            bool shown = false;
            std::vector<ObjectGuid> hit;
        };

        struct LightOrb
        {
            ObjectGuid guid;
            Point at = {};
            uint32 till = 0;
        };

        struct SecondRing
        {
            uint32 due = 0;
            float offset = 0.0f;
            std::vector<Point> sources;
        };

        struct Slide
        {
            bool active = false;
            bool moved = false;
            Point target = {};
            float distance = 0.0f;
            uint32 ms = 0;
            uint32 startedAt = 0;
        };

        Member* FindMember(ObjectGuid player);
        Member const* FindMember(ObjectGuid player) const;
        Member* MemberOf(Unit* caster);
        Player* GetPlayer(Member const& member) const;
        Creature* GetCreature(ObjectGuid guid) const;
        Creature* Boss() const;
        Creature* MechaOf(Member const& member) const;
        uint32 Count() const;
        uint32 PresentCount() const;
        uint32 BossPercentNow() const;
        std::vector<ObjectGuid> Standing() const;
        std::optional<Point> RandomMechaSpot() const;

        void Tell(std::string const& text) const;
        void Tell(std::string const& text, std::string const& center) const;
        void PlayMusic(uint32 music) const;

        Creature* Summon(uint32 entry, Point at, float orientation, uint32 lifeMs);
        Creature* Helper(uint32 entry, Point at, uint32 lifeMs, uint32 aura = 0);
        void Despawn(ObjectGuid guid, Milliseconds delay = 0ms);
        void DespawnAll(std::vector<ObjectGuid>& guids);

        void OpenLobby();
        void DrawFelPortal();
        void TickLobby();
        Creature* SpawnBoss(Point at);
        void Rockets(Creature* boss, bool on);
        void WatchLanding();
        void TouchDown(Creature* boss);
        void StartSlide(Point target, uint32 ms);
        void WatchSlide();

        bool SetUp();
        void BeginCountdown();
        void TickIntro();
        void Stomp();
        void FlyInMecha(Member& member);
        bool Seat(Member& member, Player* player);
        bool Board(Member& member, Player* player);
        bool Enter(Member& member, Player* player, Creature* mecha);
        void Hold(Creature* mecha, bool on);
        void DropMecha(Member& member, Player* player, bool exploded);
        void EndBoost(Creature* mecha);
        bool Hurt(ObjectGuid memberGuid, uint32 percent, std::string const& what);

        void StartPlay();
        void TickPlaying();
        void TickMember(Member& member, Player* player);
        void SpawnOrb(Point from, float angle, float speed, float lead = 0.0f);
        void OrbRing(Point from, float offset, uint32 count);
        std::vector<Point> OrbSources() const;
        void TickOrbs();
        void TickPuddles();
        void TickVortices();
        void FloorWarn();
        void TickPillars();
        void FelShot(Point at);
        void TickRain();
        void TickFloor();
        void TickShock();
        void TickHoly();
        void TickEnergy();
        void GuardBossHealth();
        void RescaleBoss();

        void EndGame(bool won, std::string const& why = {});
        void TickDone();
        void ClearHazards();
        void ClearField();
        void RemoveMember(ObjectGuid player);
        void Cleanup();
        void SendHome(Player* player) const;
        void Tick();

        InstanceMap* _map;
        PendingStart _start;
        TaskScheduler _scheduler;
        std::vector<Member> _members;
        std::unordered_map<ObjectGuid, ObjectGuid> _mechaOwner;
        Phase _phase = Phase::Arriving;
        bool _finished = false;
        uint32 _now = 0;
        uint32 _tickAccumulator = 0;
        uint32 _round = 1;
        uint32 _readyAt = 0;
        bool _lobbyOpen = false;
        uint32 _lobbyAt = 0;
        bool _felPortal = false;
        uint32 _portalAt = 0;
        bool _bossOut = false;
        std::optional<uint32> _landingFrom;
        Slide _slide;
        ObjectGuid _rikky;
        ObjectGuid _exit;
        ObjectGuid _boss;
        ObjectGuid _felPortalGuid;
        ObjectGuid _beamOrigin;
        std::vector<ObjectGuid> _beamTargets;
        std::vector<std::vector<ObjectGuid>> _strikeSpots;
        std::vector<uint32> _strikeBusy;
        uint32 _nextBeam = 0;
        uint32 _nextStrike = 0;
        uint32 _bossMax = 0;
        uint32 _bossGuard = 0;
        uint32 _countAt = 0;
        int32 _lastCount = -1;
        uint32 _mechaIndex = 0;
        bool _introRush = false;
        bool _introLand = false;
        bool _introSeat = false;
        uint32 _startedAt = 0;
        uint32 _endAt = 0;
        uint32 _musicAt = 0;
        bool _warned = false;
        uint32 _doneAt = 0;
        std::optional<uint32> _emptySince;
        uint32 _nextRing = 0;
        uint32 _nextFan = 0;
        uint32 _nextPuddle = 0;
        uint32 _nextCarpet = 0;
        uint32 _nextVortex = 0;
        uint32 _nextPillar = 0;
        uint32 _nextSpiral = 0;
        uint32 _spiralStart = 0;
        std::optional<uint32> _spiralEnd;
        uint32 _spiralNext = 0;
        float _spiralAngle = 0.0f;
        float _spiralDirection = 1.0f;
        uint32 _waveFor = 0;
        uint32 _waveLeft = 0;
        uint32 _waveNext = 0;
        std::optional<SecondRing> _secondRing;
        bool _airPhase = false;
        uint32 _airEnd = 0;
        std::optional<uint32> _pillarAt;
        uint32 _pillarsDown = 0;
        bool _pillarsCleared = false;
        std::optional<uint32> _floorAt;
        uint32 _floorDamage = FloorDamage;
        std::optional<uint32> _crashedAt;
        uint32 _quietUntil = 0;
        bool _edge = false;
        bool _beamsOn = false;
        uint32 _nextShock = 0;
        uint32 _nextRain = 0;
        uint32 _nextHoly = 0;
        uint32 _nextEnergy = 0;
        std::vector<Orb> _orbs;
        std::vector<Blast> _puddles;
        std::vector<Vortex> _vortices;
        std::vector<ObjectGuid> _pillars;
        std::vector<Blast> _rain;
        std::vector<Shock> _shocks;
        std::vector<LightOrb> _lightOrbs;
        std::vector<ObjectGuid> _effects;
    };

    Session* FindSession(Map* map);
    bool StartGame(Player* starter);
    Acore::ChatCommands::ChatCommandTable const& CommandTable();
}

#endif
