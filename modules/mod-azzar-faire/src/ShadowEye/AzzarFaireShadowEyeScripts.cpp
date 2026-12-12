#include "AzzarFaireShadowEyeSession.h"
#include "Chat.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "Player.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "WorldSession.h"

using namespace AzzarFaire::ShadowEye;

namespace
{
    constexpr uint32 SenderStart = 9997;
    constexpr uint32 ActionReady = 10;
    constexpr uint32 ActionHome = 11;
    std::string const VoidTag = "|cffb070ff[VOID]|r ";
}

class npc_azzar_snagg : public CreatureScript
{
public:
    npc_azzar_snagg() : CreatureScript("npc_azzar_snagg") { }

    static void SendArenaMenu(Player* player, Creature* creature)
    {
        ClearGossipMenuFor(player);
        Session* session = FindSession(creature->GetMap());
        if (session && session->GetState() == State::Lobby && session->IsMember(player->GetGUID()) &&
            !session->IsReady(player->GetGUID()))
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I'm ready!", GOSSIP_SENDER_MAIN, ActionReady);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back to the Faire.", GOSSIP_SENDER_MAIN, ActionHome);
        SendGossipMenuFor(player, TextGreet, creature->GetGUID());
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->GetMapId() == MapId)
        {
            SendArenaMenu(player, creature);
            return true;
        }

        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "Enter the Shadow Eye (with my group)", SenderStart, 0);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (creature->GetMapId() == MapId)
        {
            CloseGossipMenuFor(player);
            Session* session = FindSession(creature->GetMap());
            if (action == ActionReady)
            {
                if (session)
                    session->SetReady(player);
            }
            else if (action == ActionHome)
            {
                if (session)
                    session->Leave(player);
                else
                {
                    player->TeleportTo(FaireMap, FaireSpot.x, FaireSpot.y, FaireSpot.z, FaireSpot.o);
                    ChatHandler(player->GetSession()).SendSysMessage(VoidTag + "Back to the Faire you go!");
                }
            }
            return true;
        }

        if (sender != SenderStart)
            return false;

        CloseGossipMenuFor(player);
        if (!StartGame(player))
        {
            ChatHandler(player->GetSession()).SendSysMessage(VoidTag + "You are already in a game.");
            return true;
        }

        creature->Say("Run. Run until time itself fades.", LANG_UNIVERSAL);
        return true;
    }
};

void AddSC_azzar_faire_shadow_eye()
{
    AzzarFaire::RegisterGame(AzzarFaire::Game::ShadowEye, [](InstanceMap* map, AzzarFaire::PendingStart start)
        -> std::unique_ptr<AzzarFaire::GameSession>
    {
        return std::make_unique<AzzarFaire::ShadowEye::Session>(map, std::move(start));
    });
    new npc_azzar_snagg();
}
