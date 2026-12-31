#include "AzzarFaireVerticalAscentSession.h"
#include "Chat.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "WorldSession.h"

using namespace AzzarFaire::VerticalAscent;

namespace
{
    constexpr uint32 SenderStart = 9997;
    constexpr uint32 ActionReady = 10;
    constexpr uint32 ActionTips = 11;
    constexpr uint32 ActionBack = 12;
}

class npc_azzar_belle_faire : public CreatureScript
{
public:
    npc_azzar_belle_faire() : CreatureScript("npc_azzar_belle_faire") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "Let's climb! (start Vertical Ascent with my group)",
            SenderStart, 0);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 /*action*/) override
    {
        if (sender != SenderStart)
            return false;

        CloseGossipMenuFor(player);
        if (!StartGame(player))
        {
            ChatHandler(player->GetSession()).SendSysMessage("|cffffd200Vertical Ascent:|r You are already in a game.");
            return true;
        }

        creature->Say("Suit up, sweetie! The gravity gear is waiting inside.", LANG_UNIVERSAL);
        return true;
    }
};

class npc_azzar_belle_lobby : public CreatureScript
{
public:
    npc_azzar_belle_lobby() : CreatureScript("npc_azzar_belle_lobby") { }

    static void SendMenu(Player* player, Creature* creature)
    {
        ClearGossipMenuFor(player);
        Session* session = FindSession(creature->GetMap());
        if (session && session->GetPhase() == Phase::Lobby && session->IsMember(player->GetGUID()) &&
            !session->IsReady(player->GetGUID()))
            AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "I'm ready!", GOSSIP_SENDER_MAIN, ActionReady);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Do you have any tips for overcoming the scenarios?",
            GOSSIP_SENDER_MAIN, ActionTips);
        SendGossipMenuFor(player, TextLobby, creature->GetGUID());
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        SendMenu(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        switch (action)
        {
            case ActionReady:
                CloseGossipMenuFor(player);
                if (Session* session = FindSession(creature->GetMap()))
                    session->SetReady(player);
                break;
            case ActionTips:
                ClearGossipMenuFor(player);
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ActionBack);
                SendGossipMenuFor(player, TextTips, creature->GetGUID());
                break;
            default:
                SendMenu(player, creature);
                break;
        }
        return true;
    }
};

class AzzarFaireVerticalAscentPlayer final : public PlayerScript
{
public:
    AzzarFaireVerticalAscentPlayer() : PlayerScript("AzzarFaireVerticalAscentPlayer",
        { PLAYERHOOK_ON_MAP_CHANGED }) { }

    void OnPlayerMapChanged(Player* player) override
    {
        if (player->GetMapId() != MapId)
            player->RemoveAurasDueToSpell(SpellCheckpointReached);
    }
};

void AddSC_azzar_faire_vertical_ascent()
{
    AzzarFaire::RegisterGame(AzzarFaire::Game::VerticalAscent, [](InstanceMap* map, AzzarFaire::PendingStart start)
        -> std::unique_ptr<AzzarFaire::GameSession>
    {
        return std::make_unique<AzzarFaire::VerticalAscent::Session>(map, std::move(start));
    });
    new npc_azzar_belle_faire();
    new npc_azzar_belle_lobby();
    new AzzarFaireVerticalAscentPlayer();
}
