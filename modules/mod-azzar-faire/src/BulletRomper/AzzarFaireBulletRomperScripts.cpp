#include "AzzarFaireBulletRomperSession.h"
#include "Chat.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "PassiveAI.h"
#include "Player.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "WorldSession.h"
#include <memory>
#include <string>

using namespace AzzarFaire::BulletRomper;

namespace
{
    constexpr uint32 SenderStart = 9997;
    constexpr uint32 ActionMore = 2;
    constexpr uint32 ActionBack = 4;
    constexpr uint32 ActionReady = 10;
    constexpr uint32 ActionHome = 11;
    std::string const RomperTag = "|cff7fff00[BULLET ROMPER]|r ";
}

class npc_azzar_rikky : public CreatureScript
{
public:
    npc_azzar_rikky() : CreatureScript("npc_azzar_rikky") { }

    static void SendArenaMenu(Player* player, Creature* creature)
    {
        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I'm ready!", GOSSIP_SENDER_MAIN, ActionReady);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Can you tell me more about Bullet Romper?", GOSSIP_SENDER_MAIN,
            ActionMore);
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
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "Get in the mech! (Bullet Romper, with my group)", SenderStart, 0);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (creature->GetMapId() != MapId)
        {
            if (sender != SenderStart)
                return false;

            CloseGossipMenuFor(player);
            if (!StartGame(player))
                ChatHandler(player->GetSession()).SendSysMessage(RomperTag + "You are already in a game.");
            return true;
        }

        Session* session = FindSession(creature->GetMap());
        switch (action)
        {
            case ActionReady:
                CloseGossipMenuFor(player);
                if (session)
                    session->SetReady(player);
                break;
            case ActionMore:
                ClearGossipMenuFor(player);
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", GOSSIP_SENDER_MAIN, ActionBack);
                SendGossipMenuFor(player, TextMore, creature->GetGUID());
                break;
            case ActionHome:
                CloseGossipMenuFor(player);
                if (session)
                    session->Leave(player);
                else
                {
                    player->TeleportTo(FaireMap, FaireSpot[0], FaireSpot[1], FaireSpot[2], FaireSpot[3]);
                    ChatHandler(player->GetSession()).SendSysMessage(RomperTag + "Back to the Faire you go!");
                }
                break;
            default:
                SendArenaMenu(player, creature);
                break;
        }
        return true;
    }
};

struct npc_azzar_bullet_romper_fel_reaver : public NullCreatureAI
{
    explicit npc_azzar_bullet_romper_fel_reaver(Creature* creature) : NullCreatureAI(creature) { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/,
        SpellSchoolMask /*schoolMask*/) override
    {
        if (Session* session = FindSession(me->GetMap()))
            session->OnBossDamage(attacker, damage);
    }
};

class spell_azzar_bullet_romper_golden_flight : public SpellScript
{
    PrepareSpellScript(spell_azzar_bullet_romper_golden_flight);

    SpellCastResult CheckRecharge()
    {
        Unit* caster = GetCaster();
        Session* session = caster ? FindSession(caster->GetMap()) : nullptr;
        return session && session->BoostRecharging(caster) ? SPELL_FAILED_DONT_REPORT : SPELL_CAST_OK;
    }

    void StartBoost()
    {
        Unit* caster = GetCaster();
        if (Session* session = caster ? FindSession(caster->GetMap()) : nullptr)
            session->OnBoost(caster);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_azzar_bullet_romper_golden_flight::CheckRecharge);
        AfterCast += SpellCastFn(spell_azzar_bullet_romper_golden_flight::StartBoost);
    }
};

void AddSC_azzar_faire_bullet_romper()
{
    AzzarFaire::RegisterGame(AzzarFaire::Game::BulletRomper, [](InstanceMap* map, AzzarFaire::PendingStart start)
        -> std::unique_ptr<AzzarFaire::GameSession>
    {
        return std::make_unique<Session>(map, std::move(start));
    });
    new npc_azzar_rikky();
    RegisterCreatureAI(npc_azzar_bullet_romper_fel_reaver);
    RegisterSpellScript(spell_azzar_bullet_romper_golden_flight);
}
