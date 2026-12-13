#include "AzzarFaireWonkaWonkaSession.h"
#include "Chat.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "Player.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Vehicle.h"
#include "WorldSession.h"

using namespace AzzarFaire::WonkaWonka;

namespace
{
    constexpr uint32 SenderStart = 9997;
    constexpr uint32 ActionReady = 10;
    std::string const WonkaTag = "|cffffd200[WONKA]|r ";
}

class npc_azzar_otto_wonka : public CreatureScript
{
public:
    npc_azzar_otto_wonka() : CreatureScript("npc_azzar_otto_wonka") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->GetMapId() == MapId)
        {
            ClearGossipMenuFor(player);
            Session* session = FindSession(creature->GetMap());
            if (session && session->CanReady(player->GetGUID()))
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I'm ready!", GOSSIP_SENDER_MAIN, ActionReady);
            SendGossipMenuFor(player, TextTent, creature->GetGUID());
            return true;
        }

        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "Start Wonka Wonka! (with my group)", SenderStart, 0);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (creature->GetMapId() == MapId)
        {
            CloseGossipMenuFor(player);
            if (action == ActionReady)
                if (Session* session = FindSession(creature->GetMap()))
                    session->SetReady(player);
            return true;
        }

        if (sender != SenderStart)
            return false;

        CloseGossipMenuFor(player);
        if (!StartGame(player))
        {
            ChatHandler(player->GetSession()).SendSysMessage(WonkaTag + "You are already in a game.");
            return true;
        }

        creature->Say("In you go! Mind the little ones, they bite when they're hungry.", LANG_UNIVERSAL);
        return true;
    }
};

class spell_azzar_wonka_banana_landing : public SpellScript
{
    PrepareSpellScript(spell_azzar_wonka_banana_landing);

    void Feed()
    {
        Unit* caster = GetCaster();
        WorldLocation const* dest = GetExplTargetDest();
        if (!caster || !dest)
            return;

        if (Session* session = FindSession(caster->GetMap()))
            session->OnBananaLanded(caster, *dest);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_azzar_wonka_banana_landing::Feed);
    }
};

class spell_azzar_wonka_air_blast : public SpellScript
{
    PrepareSpellScript(spell_azzar_wonka_air_blast);

    void Blast()
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        if (Session* session = FindSession(caster->GetMap()))
            session->OnAirBlast(caster);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_azzar_wonka_air_blast::Blast);
    }
};

class spell_azzar_wonka_hand_grenade : public SpellScript
{
    PrepareSpellScript(spell_azzar_wonka_hand_grenade);

    SpellCastResult CheckGrenade()
    {
        Unit* caster = GetCaster();
        Session* session = caster ? FindSession(caster->GetMap()) : nullptr;
        if (!session || session->GetPhase() != Phase::Playing || session->HasGrenade(caster))
            return SPELL_CAST_OK;

        Unit* rider = caster->IsPlayer() ? caster : nullptr;
        if (Vehicle* kit = caster->GetVehicleKit())
            if (Unit* passenger = kit->GetPassenger(0))
                rider = passenger;
        if (rider && rider->IsPlayer())
            ChatHandler(rider->ToPlayer()->GetSession()).SendSysMessage(WonkaTag +
                "No hand grenade: ride over a Wonka Egg to get one.");
        return SPELL_FAILED_DONT_REPORT;
    }

    void Throw()
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        if (Session* session = FindSession(caster->GetMap()))
            session->OnGrenadeThrown(caster);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_azzar_wonka_hand_grenade::CheckGrenade);
        AfterCast += SpellCastFn(spell_azzar_wonka_hand_grenade::Throw);
    }
};

class spell_azzar_wonka_grenade_land : public SpellScript
{
    PrepareSpellScript(spell_azzar_wonka_grenade_land);

    void Land(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        WorldLocation const* dest = GetHitDest();
        if (!caster || !dest)
            return;

        if (Session* session = FindSession(caster->GetMap()))
            session->OnGrenadeLanded(caster, *dest);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_azzar_wonka_grenade_land::Land, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_azzar_faire_wonka_wonka()
{
    AzzarFaire::RegisterGame(AzzarFaire::Game::WonkaWonka, [](InstanceMap* map, AzzarFaire::PendingStart start)
        -> std::unique_ptr<AzzarFaire::GameSession>
    {
        return std::make_unique<AzzarFaire::WonkaWonka::Session>(map, std::move(start));
    });
    new npc_azzar_otto_wonka();
    RegisterSpellScript(spell_azzar_wonka_banana_landing);
    RegisterSpellScript(spell_azzar_wonka_air_blast);
    RegisterSpellScript(spell_azzar_wonka_hand_grenade);
    RegisterSpellScript(spell_azzar_wonka_grenade_land);
}
