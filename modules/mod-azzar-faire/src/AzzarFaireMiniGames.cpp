#include "AzzarFaireGame.h"
#include "Chat.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "WorldSession.h"
#include <memory>

namespace
{
    struct MiniGamesInstance final : public InstanceScript
    {
        explicit MiniGamesInstance(InstanceMap* map) : InstanceScript(map) { }

        AzzarFaire::GameSession* Session() const
        {
            return _session.get();
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);
            if (_session && _session->IsMember(player->GetGUID()))
            {
                _session->OnPlayerEnter(player);
                return;
            }

            if (std::optional<AzzarFaire::PendingStart> start = AzzarFaire::ClaimStartFor(player->GetGUID(), instance->GetId()))
            {
                if (!_session)
                {
                    _session = AzzarFaire::CreateSession(instance->ToInstanceMap(), std::move(*start));
                    if (_session)
                        _session->SetPhaseMask(player->GetPhaseMask());
                }
                if (_session && _session->IsMember(player->GetGUID()))
                {
                    _session->OnPlayerEnter(player);
                    return;
                }

                ChatHandler(player->GetSession()).SendSysMessage("|cffffd200[Azzar Faire]|r A game is already running here.");
                _sendHome.push_back(player->GetGUID());
                return;
            }

            if (!player->IsGameMaster())
                _sendHome.push_back(player->GetGUID());
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);
            if (_session)
                _session->OnPlayerLeave(player);
        }

        void OnCreatureRemove(Creature* creature) override
        {
            InstanceScript::OnCreatureRemove(creature);
            if (_session)
                _session->OnCreatureRemove(creature);
        }

        void OnGameObjectRemove(GameObject* gameObject) override
        {
            InstanceScript::OnGameObjectRemove(gameObject);
            if (_session)
                _session->OnGameObjectRemove(gameObject);
        }

        void Update(uint32 diff) override
        {
            InstanceScript::Update(diff);
            for (ObjectGuid const& guid : std::exchange(_sendHome, {}))
                if (Player* player = ObjectAccessor::GetPlayer(instance, guid))
                    AzzarFaire::SendHome(player);

            if (!_session)
                return;

            _session->Update(diff);
            if (_session->IsFinished())
                _session.reset();
        }

    private:
        std::unique_ptr<AzzarFaire::GameSession> _session;
        std::vector<ObjectGuid> _sendHome;
    };

    class instance_azzar_faire_minigames final : public InstanceMapScript
    {
    public:
        instance_azzar_faire_minigames(char const* name, uint32 mapId) : InstanceMapScript(name, mapId) { }

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new MiniGamesInstance(map);
        }
    };
}

namespace AzzarFaire
{
    GameSession* FindGameSession(Map* map)
    {
        InstanceMap* instanceMap = map ? map->ToInstanceMap() : nullptr;
        auto* script = instanceMap ? dynamic_cast<MiniGamesInstance*>(instanceMap->GetInstanceScript()) : nullptr;
        return script ? script->Session() : nullptr;
    }
}

void AddSC_azzar_faire_minigames()
{
    new instance_azzar_faire_minigames("instance_azzar_faire_minigames", AzzarFaire::MiniGamesMapId);
    new instance_azzar_faire_minigames("instance_azzar_faire_abyss", AzzarFaire::AbyssMapId);
}
