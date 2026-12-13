#include "AzzarFaireDuckHuntSession.h"
#include "Chat.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "Player.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "WorldSession.h"

using namespace AzzarFaire::DuckHunt;

namespace
{
    constexpr uint32 SenderStart = 9997;
    constexpr uint32 ActionReady = 10;
    constexpr uint32 ActionRules = 11;
    constexpr uint32 ActionHome = 12;
    constexpr uint32 ActionBack = 13;
}

class npc_azzar_takk_faire : public CreatureScript
{
public:
    npc_azzar_takk_faire() : CreatureScript("npc_azzar_takk_faire") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "Let's blast some ducks! (start Duck Hunt with my group)", SenderStart, 0);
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
            ChatHandler(player->GetSession()).SendSysMessage("|cffffd200[Duck Hunt]|r You are already in a game.");
            return true;
        }

        creature->Say("To the cannons! And remember: no duck is innocent.", LANG_UNIVERSAL);
        return true;
    }
};

class npc_azzar_takk_arena : public CreatureScript
{
public:
    npc_azzar_takk_arena() : CreatureScript("npc_azzar_takk_arena") { }

    static void SendMenu(Player* player, Creature* creature)
    {
        ClearGossipMenuFor(player);
        Session* session = FindSession(creature->GetMap());
        if (session && session->GetPhase() == Phase::Lobby && session->IsMember(player->GetGUID()))
        {
            if (!session->IsReady(player->GetGUID()))
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "I'm ready!", GOSSIP_SENDER_MAIN, ActionReady);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Can you tell me more about The Duck Hunt?", GOSSIP_SENDER_MAIN, ActionRules);
        }
        AddGossipItemFor(player, GOSSIP_ICON_TAXI, "Take me back to the Azzar Faire.", GOSSIP_SENDER_MAIN, ActionHome);
        SendGossipMenuFor(player, TextGreet, creature->GetGUID());
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        SendMenu(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        Session* session = FindSession(creature->GetMap());
        switch (action)
        {
            case ActionReady:
                CloseGossipMenuFor(player);
                if (session)
                    session->SetReady(player);
                break;
            case ActionRules:
                ClearGossipMenuFor(player);
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ActionBack);
                SendGossipMenuFor(player, TextRules, creature->GetGUID());
                break;
            case ActionHome:
                CloseGossipMenuFor(player);
                if (session)
                    session->Leave(player);
                else
                    player->TeleportTo(FaireMap, TakkSpot[0], TakkSpot[1], TakkSpot[2], TakkSpot[3]);
                break;
            default:
                SendMenu(player, creature);
                break;
        }
        return true;
    }
};

class spell_azzar_duck_hunt_shot : public SpellScript
{
    PrepareSpellScript(spell_azzar_duck_hunt_shot);

    void CorrectAim()
    {
        Unit* caster = GetCaster();
        WorldLocation const* dest = GetExplTargetDest();
        if (!caster || !dest)
            return;

        if (Session* session = FindSession(caster->GetMap()))
            session->OnPlayerShot(caster, *dest, uint32(GetSpell()->GetDelayMoment()));
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_azzar_duck_hunt_shot::CorrectAim);
    }
};

class spell_azzar_duck_hunt_shot_hit : public SpellScript
{
    PrepareSpellScript(spell_azzar_duck_hunt_shot_hit);

    void ScoreHit(SpellEffIndex /*effIndex*/)
    {
        Creature* target = GetHitCreature();
        if (!target)
            return;

        if (Session* session = FindSession(target->GetMap()))
            session->OnShotHit(target, GetCaster());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_azzar_duck_hunt_shot_hit::ScoreHit, EFFECT_ALL, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_azzar_faire_duck_hunt()
{
    AzzarFaire::RegisterGame(AzzarFaire::Game::DuckHunt, [](InstanceMap* map, AzzarFaire::PendingStart start)
        -> std::unique_ptr<AzzarFaire::GameSession>
    {
        return std::make_unique<AzzarFaire::DuckHunt::Session>(map, std::move(start));
    });
    new npc_azzar_takk_faire();
    new npc_azzar_takk_arena();
    RegisterSpellScript(spell_azzar_duck_hunt_shot);
    RegisterSpellScript(spell_azzar_duck_hunt_shot_hit);
}
