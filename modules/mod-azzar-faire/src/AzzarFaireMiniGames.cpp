#include "AzzarFaireDuckHuntSession.h"
#include "Chat.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "WorldSession.h"
#include <memory>

class instance_azzar_faire_minigames final : public InstanceMapScript
{
public:
    instance_azzar_faire_minigames() : InstanceMapScript("instance_azzar_faire_minigames", AzzarFaire::DuckHunt::MapId) { }

    struct Instance final : public InstanceScript
    {
        explicit Instance(InstanceMap* map) : InstanceScript(map) { }

        AzzarFaire::DuckHunt::Session* DuckHunt() const
        {
            return _duckHunt.get();
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);
            if (_duckHunt && _duckHunt->IsMember(player->GetGUID()))
            {
                _duckHunt->OnPlayerEnter(player);
                return;
            }

            if (std::optional<AzzarFaire::DuckHunt::PendingStart> start = AzzarFaire::DuckHunt::ClaimStartFor(player->GetGUID()))
            {
                if (_duckHunt)
                {
                    ChatHandler(player->GetSession()).SendSysMessage("|cffffd200[Duck Hunt]|r A game is already running in this arena.");
                    _sendHome.push_back(player->GetGUID());
                    return;
                }

                _duckHunt = std::make_unique<AzzarFaire::DuckHunt::Session>(instance->ToInstanceMap(), std::move(*start));
                _duckHunt->OnPlayerEnter(player);
                return;
            }

            if (!player->IsGameMaster())
                _sendHome.push_back(player->GetGUID());
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);
            if (_duckHunt)
                _duckHunt->OnPlayerLeave(player);
        }

        void OnCreatureRemove(Creature* creature) override
        {
            InstanceScript::OnCreatureRemove(creature);
            if (_duckHunt)
                _duckHunt->OnCreatureRemove(creature);
        }

        void Update(uint32 diff) override
        {
            InstanceScript::Update(diff);
            for (ObjectGuid const& guid : std::exchange(_sendHome, {}))
                if (Player* player = ObjectAccessor::GetPlayer(instance, guid))
                    player->TeleportTo(AzzarFaire::DuckHunt::FaireMap, AzzarFaire::DuckHunt::TakkSpot[0],
                        AzzarFaire::DuckHunt::TakkSpot[1], AzzarFaire::DuckHunt::TakkSpot[2], AzzarFaire::DuckHunt::TakkSpot[3]);

            if (!_duckHunt)
                return;

            _duckHunt->Update(diff);
            if (_duckHunt->IsFinished())
                _duckHunt.reset();
        }

    private:
        std::unique_ptr<AzzarFaire::DuckHunt::Session> _duckHunt;
        std::vector<ObjectGuid> _sendHome;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new Instance(map);
    }
};

namespace AzzarFaire::DuckHunt
{
    Session* FindSession(Map* map)
    {
        if (!map || map->GetId() != MapId)
            return nullptr;

        InstanceMap* instanceMap = map->ToInstanceMap();
        auto* script = instanceMap ? dynamic_cast<instance_azzar_faire_minigames::Instance*>(instanceMap->GetInstanceScript()) : nullptr;
        return script ? script->DuckHunt() : nullptr;
    }
}

void AddSC_azzar_faire_minigames()
{
    new instance_azzar_faire_minigames();
}
