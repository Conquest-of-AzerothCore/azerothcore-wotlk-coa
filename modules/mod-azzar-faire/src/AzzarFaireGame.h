#ifndef AZZAR_FAIRE_GAME_H
#define AZZAR_FAIRE_GAME_H

#include "ObjectGuid.h"
#include "Position.h"
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class Creature;
class GameObject;
class InstanceMap;
class Map;
class Player;
class Unit;

namespace AzzarFaire
{
    constexpr uint32 FaireMapId = 909;
    constexpr uint32 MiniGamesMapId = 960;
    constexpr uint32 AbyssMapId = 968;
    inline Position const FaireHome = { -1795.91f, -11999.08f, 61.68f, 2.90f };

    enum class Game : uint8
    {
        DuckHunt,
        VerticalAscent,
        WonkaWonka,
        RainbowRace,
        BulletRomper,
        ShadowEye,
        Abyss
    };

    struct PendingStart
    {
        Game game = Game::DuckHunt;
        uint32 mapId = 0;
        ObjectGuid starter;
        std::vector<std::pair<ObjectGuid, std::string>> members;
        uint32 createdMs = 0;
        uint32 timeoutMs = 0;
    };

    struct StartOptions
    {
        Game game = Game::DuckHunt;
        uint32 mapId = 0;
        uint32 maxPlayers = 0;
        float joinRange = 0.0f;
        uint32 timeoutMs = 0;
        std::function<Position(uint8 slot)> arrival;
    };

    class GameSession
    {
    public:
        virtual ~GameSession() = default;

        virtual Game GetGame() const = 0;
        virtual void Update(uint32 diff) = 0;
        virtual void OnPlayerEnter(Player* player) = 0;
        virtual void OnPlayerLeave(Player* player) = 0;
        virtual void OnCreatureRemove(Creature* /*creature*/) { }
        virtual void OnGameObjectRemove(GameObject* /*gameObject*/) { }
        virtual bool IsMember(ObjectGuid player) const = 0;
        virtual bool IsFinished() const = 0;
        virtual bool OnPortalHello(Player* /*player*/, Creature* /*portal*/) { return false; }
        virtual bool OnPortalSelect(Player* /*player*/, Creature* /*portal*/, uint32 /*action*/) { return false; }
        virtual void OnReturnSpell(Unit* /*caster*/) { }

        void SetPhaseMask(uint32 phaseMask) { _phaseMask = phaseMask; }

    protected:
        template <typename T>
        T* InSessionPhase(T* object) const
        {
            if (object)
                object->SetPhaseMask(_phaseMask, true);
            return object;
        }

    private:
        uint32 _phaseMask = 1;
    };

    using SessionFactory = std::unique_ptr<GameSession> (*)(InstanceMap* map, PendingStart start);

    void RegisterGame(Game game, SessionFactory factory);
    std::unique_ptr<GameSession> CreateSession(InstanceMap* map, PendingStart start);

    bool HasPendingStart(ObjectGuid player);
    bool RegisterStart(Player* starter, StartOptions const& options);
    std::optional<PendingStart> ClaimStartFor(ObjectGuid player, uint32 mapId);

    GameSession* FindGameSession(Map* map);

    template <typename SessionType>
    SessionType* FindSession(Map* map)
    {
        return dynamic_cast<SessionType*>(FindGameSession(map));
    }

    void SendHome(Player* player);
    void GiveItem(Player* player, uint32 itemId, uint32 count);
}

#endif
