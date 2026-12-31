#ifndef AZZAR_FAIRE_ABYSS_SESSION_H
#define AZZAR_FAIRE_ABYSS_SESSION_H

#include "AzzarFaireAbyssRules.h"
#include "AzzarFaireGame.h"
#include "ChatCommand.h"
#include "ObjectGuid.h"
#include "Position.h"
#include <optional>
#include <string>
#include <vector>

class Creature;
class InstanceMap;
class Map;
class Player;

namespace AzzarFaire::Abyss
{
    class Session final : public GameSession
    {
    public:
        Session(InstanceMap* map, PendingStart start);
        ~Session() override;

        Game GetGame() const override { return Game::Abyss; }
        void Update(uint32 diff) override;
        void OnPlayerEnter(Player* player) override;
        void OnPlayerLeave(Player* player) override;
        bool IsMember(ObjectGuid player) const override;
        bool IsFinished() const override { return _finished; }
        bool OnPortalHello(Player* player, Creature* portal) override;
        bool OnPortalSelect(Player* player, Creature* portal, uint32 action) override;
        void OnAbility(Player* player, uint32 spell);

        bool SkipLobby();
        bool SetTimeLeft(uint32 seconds);
        bool SetLives(std::string const& name, uint32 lives);
        bool RunPhaseNow(PhaseKind kind);
        std::string Describe() const;
        void Stop();

    private:
        struct Member
        {
            ObjectGuid guid;
            std::string name;
            uint8 slot = 0;
            WorldLocation home;
            uint32 lives = Lives;
            uint32 falls = 0;
            uint32 safeUntil = 0;
            uint32 pushUntil = 0;
            std::optional<float> originalScale;
            std::optional<std::size_t> landing;
            uint32 landAt = 0;
            SupportLoss support;
            bool awaitingLanding = false;
            bool present = false;
            bool timerStarted = false;
            bool movementDisabled = false;
            bool countdownRoot = false;
            bool out = false;
            uint32 playedMs = 0;
            uint32 jumps = 0;
        };

        struct Tile
        {
            int32 row = 0;
            int32 column = 0;
            uint32 path = 0;
            Point at = {};
            TileState state = TileState::Down;
            uint32 respawnAt = 0;
            uint32 settleAt = 0;
            bool falling = false;
            ObjectGuid creature;
            ObjectGuid collision;
            ObjectGuid mark;
        };

        struct TileRef
        {
            bool path = false;
            std::size_t index = 0;
        };

        struct Strike
        {
            std::size_t tile = 0;
            uint32 at = 0;
            bool shot = false;
        };

        struct Orb
        {
            std::size_t tile = 0;
            ObjectGuid guid;
            ObjectGuid marker;
            Point origin = {};
            Point previous = {};
        };

        struct Portal
        {
            Point at = {};
            ObjectGuid guid;
        };

        struct Pursuit
        {
            uint32 startedAt = 0;
            std::vector<Tile> tiles;
            Point head = {};
            uint32 dropped = 0;
            int32 sweepRow = 0;
            uint32 nextSweep = 0;
            uint32 chaseAt = 0;
            uint32 nextDrop = 0;
            uint32 step = ChaseStepMs;
            bool rebuilt = false;
            bool portalsOpen = false;
            std::vector<Portal> portals;
        };

        Member* FindMember(ObjectGuid player);
        Member const* FindMember(ObjectGuid player) const;
        Player* GetPlayer(Member const& member) const;
        Creature* GetCreature(ObjectGuid guid) const;
        bool IsActive(Member const& member) const;
        uint32 Remaining() const;
        template <typename Action>
        void ForEachActive(Action action);

        void Tell(std::string const& text, bool center = false) const;
        void TellCenter(std::string const& text, std::string const& center) const;
        void Announce(std::string const& text) const;

        Creature* Summon(uint32 entry, Point at, uint32 lifeMs);
        Tile& TileAt(TileRef ref);
        bool SpawnTile(Tile& tile);
        void Descend(Tile& tile);
        void ShowPlatform(Creature* creature);
        void SettleTiles(std::vector<Tile>& tiles);
        void DropTile(Tile& tile, bool comesBack);
        void CrackTile(Tile& tile);
        void HealTile(Tile& tile);
        void Unmark(Tile& tile);
        void Mark(Tile& tile, uint32 lifeMs);
        void RemoveTile(Tile& tile);
        bool PushOccupants(Tile const& tile);
        void Push(Member& member, Player* player, Point origin);
        void HitTile(std::size_t index);
        void BuildField();
        void RebuildField();
        void ClearField();
        std::optional<TileRef> TileUnder(Player const* player) const;
        std::optional<std::size_t> RandomTile(bool wantSafe) const;
        std::optional<std::size_t> PlayerTile();
        std::optional<std::size_t> PickTile(uint32 playerChance, uint32 outOf);

        void MoveSerpent(Point to, uint32 travelMs = SerpentStepMs);
        void TickSerpent();
        void StrikeLater(std::size_t tile, uint32 delayMs);
        void MeteorCross();
        void Starfall(bool announce);
        void StartOrbs();
        void SpawnOrbWave();
        bool CheckOrbContact(Orb const& orb, Point current);
        void TickStrikes();
        void TickOrbs();
        void AddPathTile();
        void StartPursuit();
        uint32 Leading();
        void OpenPortals();
        void EndPursuit();
        void TickPursuit();
        void RunPhase(PhaseKind kind, uint32 scheduledAt);

        void Land(Player* player, TileRef ref, float orientation);
        std::optional<TileRef> SafeSpot() const;
        void PutOut(Player* player, Member& member);
        void Fell(Player* player, Member& member);
        void Recover(Player* player, Member& member);
        void CheckFall(Player* player, Member& member);
        void SendHome(Player* player, WorldLocation const& home) const;
        void RemoveMember(ObjectGuid player);
        void Leave(Player* player);

        void ShowHud();
        void HideHud(Player* player) const;
        void FinishArriving();
        void StartCountdown();
        void LaunchPlayers();
        void ReleaseLaunch(Member& member, Player* player);
        void RestoreDiver(Member& member, Player* player);
        void StartPlaying();
        void Finish();
        void Cleanup();
        void Tick();
        void TickCountdown();
        void TickPlaying();

        InstanceMap* _map;
        std::vector<ObjectGuid> _invited;
        std::vector<Member> _members;
        std::vector<Tile> _tiles;
        std::vector<Strike> _strikes;
        std::vector<Orb> _orbs;
        std::optional<Pursuit> _pursuit;
        Style _style = Styles[0];
        uint32 _pattern = 1;
        ObjectGuid _serpent;
        ObjectGuid _portal;
        State _state = State::Arriving;
        bool _finished = false;
        bool _skipLobby = false;
        uint32 _now = 0;
        uint32 _tickAccumulator = 0;
        uint32 _arrivedAt = 0;
        uint32 _startAt = 0;
        uint32 _countAt = 0;
        uint32 _endAt = 0;
        uint32 _playStartedAt = 0;
        uint32 _doneAt = 0;
        uint32 _cycle = 1;
        uint32 _cycleAt = 0;
        std::size_t _phase = 0;
        bool _spawningOrbs = false;
        uint32 _nextOrb = 0;
        uint32 _nextVolley = 0;
        uint32 _nextSerpent = 0;
        float _serpentAngle = 0.0f;
        std::string _hudKey;
    };

    Session* FindSession(Map* map);
    bool StartGame(Player* starter);
    void SetField(uint32 style, uint32 pattern);
    void FollowStarter(Player* player);
    void StripOutsideAbyss(Player* player);
    Acore::ChatCommands::ChatCommandTable const& CommandTable();
}

#endif
