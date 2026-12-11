#ifndef AZZAR_FAIRE_RAINBOW_RACE_SESSION_H
#define AZZAR_FAIRE_RAINBOW_RACE_SESSION_H

#include "AzzarFaireGame.h"
#include "AzzarFaireRainbowRaceRules.h"
#include "ChatCommand.h"
#include "ObjectGuid.h"
#include "Position.h"
#include <functional>
#include <optional>
#include <string>
#include <vector>

class Creature;
class GameObject;
class InstanceMap;
class Map;
class Player;
class Unit;

namespace AzzarFaire::RainbowRace
{
    class Session final : public GameSession
    {
    public:
        Session(InstanceMap* map, PendingStart start);

        Game GetGame() const override { return Game::RainbowRace; }
        void Update(uint32 diff) override;
        void OnPlayerEnter(Player* player) override;
        void OnPlayerLeave(Player* player) override;
        void OnCreatureRemove(Creature* creature) override;
        bool IsMember(ObjectGuid player) const override;
        bool IsFinished() const override { return _finished; }
        bool OnPortalHello(Player* player, Creature* portal) override;
        bool OnPortalSelect(Player* player, Creature* portal, uint32 action) override;

        Phase GetPhase() const { return _phase; }
        bool IsReady(ObjectGuid player) const;
        void SetReady(Player* player, Creature* host);
        void Leave(Player* player);
        void OnBarSpell(Unit* kart, uint32 spell, std::optional<Position> dest);
        void OnReturnSpell(Unit* caster) override;

        bool ReadyAll();
        bool SkipCountdown();
        bool ForceEnd();
        bool SkipPodium();
        bool GiveItem(Player* player, ItemKind kind);
        bool SetCoins(Player* player, uint32 coins);
        bool UseItem(Player* player);
        bool Horn(Player* player);
        bool Return(Player* player);
        bool Finish(Player* player);
        std::string Describe() const;
        void Stop();

    private:
        struct Roll
        {
            uint32 until = 0;
            uint32 step = 0;
            uint32 ticks = 0;
            ItemKind item = ItemKind::Oil;
        };

        struct Member
        {
            ObjectGuid guid;
            std::string name;
            uint8 slot = 0;
            bool present = false;
            bool ready = false;
            ObjectGuid kart;
            int32 point = 1;
            int32 total = 0;
            float progress = 0.0f;
            int32 laps = 0;
            uint32 falls = 0;
            uint32 coins = 0;
            std::vector<ItemKind> items;
            std::optional<Roll> roll;
            uint32 itemReadyAt = 0;
            uint32 hornAt = 0;
            uint32 busyUntil = 0;
            uint32 putBacks = 0;
            bool finished = false;
            uint32 place = 0;
            uint32 lapStart = 0;
            std::optional<Point> position;
            std::optional<Point> previous;
            std::optional<float> sentRate;
            uint32 sentRateAt = 0;
            uint32 coinIcon = 0;
            uint32 coinSpeedUntil = 0;
            uint32 padUntil = 0;
            uint32 nitroUntil = 0;
            float nitroBonus = 0.0f;
            uint32 slipUntil = 0;
            std::optional<uint32> slipSince;
            uint32 drafts = 0;
            uint32 stickyUntil = 0;
            uint32 shrinkUntil = 0;
            bool shrunk = false;
            std::optional<uint32> stunUntil;
            uint32 immuneUntil = 0;
            uint32 furyUntil = 0;
            bool fury = false;
        };

        struct BoxState
        {
            Box box;
            ObjectGuid guid;
            ObjectGuid faller;
            uint32 upAt = 0;
            bool falling = false;
            std::optional<uint32> dropAt;
            uint32 landAt = 0;
        };

        struct CoinState
        {
            Coin coin;
            ObjectGuid guid;
            uint32 upAt = 0;
        };

        enum class HazardKind : uint8
        {
            Tar,
            Grenade
        };

        struct Hazard
        {
            HazardKind kind = HazardKind::Tar;
            ObjectGuid guid;
            ObjectGuid owner;
            Point at = {};
            uint32 armAt = 0;
            uint32 until = 0;
            bool dead = false;
        };

        struct Timer
        {
            uint32 at = 0;
            std::function<void()> run;
        };

        Member* FindMember(ObjectGuid player);
        Member const* FindMember(ObjectGuid player) const;
        Member* FindMemberByKart(ObjectGuid kart);
        Player* GetPlayer(Member const& member) const;
        Creature* GetCreature(ObjectGuid guid) const;
        Creature* GetKart(Member const& member) const;
        Player* Anchor() const;
        Creature* Summon(uint32 entry, float x, float y, float z, float o, uint32 lifeMs);
        void After(uint32 delayMs, std::function<void()> run);
        void RunTimers();

        void Tell(std::string const& text, std::optional<std::string> center = std::nullopt) const;
        void Race(std::string const& text) const;
        void Sound(Player* player, uint32 sound) const;
        void Music(Player* player, uint32 music) const;
        void GiveAchievement(Player* player, uint32 achievement) const;

        std::vector<Standing> Standings() const;
        std::vector<Member*> Ranking();
        uint32 RankOf(Member const& member);

        void Hold(Creature* kart, bool on, bool grid = false);
        void ApplySpeed(Member& member, Creature* kart);
        void SendBar(Member& member);
        void DressKart(ObjectGuid player);
        void HoldIcon(Creature* kart, ItemKind kind, bool on);
        void AddItem(Member& member, ItemKind kind);
        void ClearItems(Member& member);
        void RefreshCoinIcon(Member& member, Creature* kart);
        void GainCoin(Member& member, Creature* kart);
        void LoseCoins(Member& member, Creature* kart);
        bool Board(Member& member, Player* player, Spot spot, bool park, bool fall);
        void DropKart(Member& member, Player* player);
        void PutBack(Member& member, Player* player, int32 point);
        void SendHome(Member& member, Player* player);
        void RemoveMember(ObjectGuid player);

        bool Hit(Member& member);
        bool UseItem(Member& member, std::optional<Point> aim);
        bool Horn(Member& member);
        void DropHazard(Member& member, Creature* kart, HazardKind kind);
        void Explode(Hazard& hazard);
        void Rocket(Member& from, ObjectGuid target, uint32 missile, std::function<void()> onHit);

        void SpawnHost(Player* anchor);
        void DropHost();
        void MakeBox(BoxState& box);
        void SpawnPickups();
        void DropProps();
        void TickProps();
        void TickPickups(Member& member, Creature* kart, int32 point, Point at);
        void TickEffects(Member& member, Player* player, Creature* kart, int32 point, Point at);
        void TickRacer(Member& member);
        void TickOrder();
        void TickFireworks();
        void Standings(std::vector<Member*> const& order) const;
        void EnsurePodium();
        void FinishRacer(Member& member, Player* player);
        void EndRace(uint32 waitMs);
        void ToPodiumEnd();
        void StartRacing();
        void SeatRacers();
        void CloseLobby();
        void Cleanup();
        void Tick();

        InstanceMap* _map;
        PendingStart _start;
        std::vector<Member> _members;
        std::vector<BoxState> _boxes;
        std::vector<CoinState> _coins;
        std::vector<Hazard> _hazards;
        std::vector<ObjectGuid> _launchers;
        std::vector<Timer> _timers;
        std::vector<ObjectGuid> _order;
        std::array<int32, Pads.size()> _padPoints = {};
        ObjectGuid _host;
        ObjectGuid _portal;
        ObjectGuid _podium;
        Phase _phase = Phase::Arriving;
        bool _finished = false;
        bool _orderStarted = false;
        bool _podiumTried = false;
        bool _beamOff = false;
        bool _countdownSkipped = false;
        uint32 _now = 0;
        uint32 _tickAccumulator = 0;
        std::optional<uint32> _arrivedAt;
        uint32 _lobbyAt = 0;
        uint32 _nagAt = 0;
        uint32 _seatAt = 0;
        uint32 _gridAt = 0;
        std::optional<int32> _lastCount;
        uint32 _startedAt = 0;
        std::optional<uint32> _firstBlockAt;
        uint32 _blockAt = 0;
        uint32 _finishedCount = 0;
        std::optional<uint32> _firstAt;
        std::optional<uint32> _bestLap;
        uint32 _podiumEnd = 0;
        uint32 _afterAt = 0;
        uint32 _fireAt = 0;
    };

    Session* FindSession(Map* map);
    bool StartGame(Player* starter);
    Acore::ChatCommands::ChatCommandTable const& CommandTable();
}

#endif
