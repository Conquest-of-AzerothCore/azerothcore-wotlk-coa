#ifndef AZZAR_FAIRE_VERTICAL_ASCENT_SESSION_H
#define AZZAR_FAIRE_VERTICAL_ASCENT_SESSION_H

#include "AzzarFaireGame.h"
#include "AzzarFaireVerticalAscentRules.h"
#include "ChatCommand.h"
#include "ObjectGuid.h"
#include "Position.h"
#include <array>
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

namespace AzzarFaire::VerticalAscent
{
    constexpr uint32 BelleEntry = 371937;
    constexpr uint32 LobbyBelleEntry = 99640;
    constexpr uint32 CheckpointEntry = 99592;
    constexpr uint32 GoalEntry = 99593;
    constexpr uint32 PortalEntry = 99652;
    constexpr uint32 CreditEntry = 379180;
    constexpr uint32 SuitEntry = 99529;
    constexpr uint32 QuestBase = 1650231;
    constexpr uint32 QuestDaily = 1650270;
    constexpr uint32 TicketItem = 558530;
    constexpr uint32 TextGreet = 1200155;
    constexpr uint32 TextMore = 1200156;
    constexpr uint32 TextTips = 1200157;
    constexpr uint32 TextLobby = 9997230;
    constexpr uint32 SpellRide = 46598;
    constexpr uint32 SpellReturn = 255753;
    constexpr uint32 SpellReady = 257210;
    constexpr uint32 SpellLight = 255816;
    constexpr uint32 SpellDoor = 255827;
    constexpr uint32 SpellOpen = 255823;
    constexpr uint32 SpellCheckpointAura = 255816;
    constexpr uint32 SpellCheckpointReached = 992661;
    constexpr uint32 SpellFreezeAnim = 16245;

    class Session final : public GameSession
    {
    public:
        Session(InstanceMap* map, PendingStart start);

        Game GetGame() const override { return Game::VerticalAscent; }
        void Update(uint32 diff) override;
        void OnPlayerEnter(Player* player) override;
        void OnPlayerLeave(Player* player) override;
        bool IsMember(ObjectGuid player) const override;
        bool IsFinished() const override { return _finished; }
        bool OnPortalHello(Player* player, Creature* portal) override;
        bool OnPortalSelect(Player* player, Creature* portal, uint32 action) override;

        bool IsReady(ObjectGuid player) const;
        Phase GetPhase() const { return _phase; }
        void SetReady(Player* player);
        void OnReturnSpell(Unit* caster) override;

        bool PickCourse(std::size_t courseIndex);
        bool StartRound();
        bool SetTimeLeft(uint32 seconds);
        bool EndRound();
        bool ToggleTestMode(ObjectGuid player);
        std::optional<uint32> ToggleThemePreview();
        std::string Describe() const;
        void Stop();

    private:
        struct Member
        {
            ObjectGuid guid;
            std::string name;
            uint8 slot = 0;
            bool present = false;
            bool ready = false;
            bool inCourse = false;
            bool suited = false;
            bool vehicle = false;
            bool fallback = false;
            bool hadReturn = false;
            bool finished = false;
            bool dying = false;
            bool climbed = false;
            bool respawning = false;
            bool boarded = false;
            uint32 checkpoint = 0;
            uint32 falls = 0;
            uint32 boardFails = 0;
            uint32 finishedAt = 0;
            uint32 ownMoveUntil = 0;
            uint32 boardAt = 0;
            uint32 reviveAt = 0;
            uint32 readyAuraAt = 0;
            Point respawn;
            ObjectGuid suit;
        };

        struct DelayedMove
        {
            ObjectGuid player;
            uint32 dueAt = 0;
            Spot to;
        };

        struct Freeze
        {
            ObjectGuid creature;
            uint32 dueAt = 0;
        };

        struct Parrot
        {
            ObjectGuid guid;
            float angle = 0.0f;
            float radius = 0.0f;
            float height = 0.0f;
            float step = 0.0f;
        };

        struct CannonShot
        {
            ObjectGuid gun;
            ObjectGuid ball;
            uint32 dueAt = 0;
            uint8 stage = 0;
            Spot muzzle;
            Point aim;
            float distance = 0.0f;
        };

        Member* FindMember(ObjectGuid player);
        Member const* FindMember(ObjectGuid player) const;
        Player* GetPlayer(Member const& member) const;
        Creature* GetCreature(ObjectGuid guid) const;
        Course const& CurrentCourse() const;
        uint32 PresentCount() const;
        uint32 RacerCount() const;

        void Tell(std::string const& text, bool center = false) const;
        void BelleSay(std::string const& text) const;

        Creature* Summon(uint32 entry, Point at, float orientation, std::vector<ObjectGuid>& store);
        void Despawn(std::vector<ObjectGuid>& guids);
        void Calm(Creature* creature) const;

        void BuildLobby();
        void LightPortal(std::size_t index, bool on);
        void SpawnTheme(std::size_t index, std::vector<ObjectGuid>& store);
        void OpenPortal(std::size_t index);
        void ClosePortal(std::size_t index);
        void SetReadyFlag(Member& member, bool on);

        void BuildCourse();
        void SpawnLife();
        void TickLife();
        void TickCannonShots();
        void TickCheckpointMarkers();

        bool InSuit(Member const& member, Player const* player) const;
        uint32 SuitDisplay(Player const* player) const;
        void DropSuit(Member& member, Player* player, std::optional<Point> target = std::nullopt);
        bool Board(Member& member, Player* player);
        void FallbackSuit(Member& member, Player* player);
        void Suit(Member& member, Player* player);
        void Unsuit(Member& member, Player* player);
        void RespawnAt(Member& member, Player* player);
        void LavaDeath(Member& member, Player* player);
        void Revive(Member& member, Player* player);
        void Finish(Member& member, Player* player);
        void Award(Member const& member, Player* player, uint32 place);
        void GiveAchievement(Player* player, uint32 achievementId) const;

        void SendToLobby(Member& member);
        void LeaveCourse(Member& member);
        void SendHome(Member& member);
        void GoHome(ObjectGuid player);
        void RemoveMember(ObjectGuid player, Player* leaving);
        void EnterCourse(Member& member);

        void StartSelecting();
        void TickRoulette();
        void StartRun();
        void EndRun(bool timeUp);
        void BackToLobby();
        void FinalCleanup();

        void TickTimers();
        void TickMember(Member& member);
        void Tick();

        InstanceMap* _map;
        PendingStart _start;
        std::vector<Member> _members;
        std::unordered_map<ObjectGuid, ObjectGuid> _suitOwners;
        std::unordered_set<ObjectGuid> _testMode;
        std::vector<ObjectGuid> _fixed;
        std::vector<ObjectGuid> _themes;
        std::vector<ObjectGuid> _preview;
        std::vector<ObjectGuid> _roundSpawns;
        std::array<ObjectGuid, Courses.size()> _portals = {};
        std::array<ObjectGuid, 4> _checkpoints = {};
        std::array<ObjectGuid, 4> _checkpointMarkers = {};
        std::vector<DelayedMove> _moves;
        std::vector<Freeze> _freezes;
        std::vector<Parrot> _parrots;
        std::vector<ObjectGuid> _duelists;
        ObjectGuid _mage;
        std::vector<std::pair<ObjectGuid, Spot>> _guns;
        std::vector<CannonShot> _shots;
        ObjectGuid _belle;
        Phase _phase = Phase::Lobby;
        bool _built = false;
        bool _finished = false;
        uint32 _now = 0;
        uint32 _tickAccumulator = 0;
        uint32 _round = 0;
        std::optional<std::size_t> _pick;
        std::optional<std::size_t> _forcedPick;
        std::optional<std::size_t> _rouletteLit;
        uint32 _rouletteStart = 0;
        uint32 _rouletteSteps = 0;
        uint32 _rouletteStep = 0;
        uint32 _rouletteNext = 0;
        uint32 _lobbySince = 0;
        uint32 _portalUntil = 0;
        uint32 _startedAt = 0;
        uint32 _endAt = 0;
        uint32 _nextStatus = 0;
        uint32 _overUntil = 0;
        uint32 _finishedCount = 0;
        uint32 _nextMarker = 0;
        uint32 _nextParrot = 0;
        uint32 _nextDuel = 0;
        uint32 _nextShot = 0;
        bool _timerThree = false;
        bool _timerTwo = false;
    };

    Session* FindSession(Map* map);
    bool StartGame(Player* starter);
    Acore::ChatCommands::ChatCommandTable const& CommandTable();
}

#endif
