#include "AzzarFaireRainbowRaceSession.h"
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

using namespace AzzarFaire::RainbowRace;

namespace
{
    constexpr uint32 SenderStart = 9997;
    constexpr uint32 ActionReady = 10;
    constexpr uint32 ActionFaire = 11;
}

class npc_azzar_brumm : public CreatureScript
{
public:
    npc_azzar_brumm() : CreatureScript("npc_azzar_brumm") { }

    static void SendGridMenu(Player* player, Creature* creature)
    {
        ClearGossipMenuFor(player);
        Session* session = FindSession(creature->GetMap());
        if (session && session->GetPhase() == Phase::Lobby && session->IsMember(player->GetGUID()))
        {
            if (!session->IsReady(player->GetGUID()))
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "I'm ready! Let's race!", GOSSIP_SENDER_MAIN, ActionReady);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back to the Faire.", GOSSIP_SENDER_MAIN, ActionFaire);
        }
        SendGossipMenuFor(player, TextGreet, creature->GetGUID());
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->GetMapId() == MapId)
        {
            SendGridMenu(player, creature);
            return true;
        }

        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "Start a Rainbow Race (with my group)", SenderStart, 0);
        SendGossipMenuFor(player, player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (creature->GetMapId() == MapId)
        {
            CloseGossipMenuFor(player);
            Session* session = FindSession(creature->GetMap());
            if (!session)
                return true;
            if (action == ActionFaire)
                session->Leave(player);
            else if (action == ActionReady)
                session->SetReady(player, creature);
            return true;
        }

        if (sender != SenderStart)
            return false;

        CloseGossipMenuFor(player);
        if (AzzarFaire::HasPendingStart(player->GetGUID()))
        {
            ChatHandler(player->GetSession()).SendSysMessage("|cffffd200[RACE]|r You are already in a race.");
            return true;
        }

        creature->Say("Step on the gas, kid! Your kart's waiting on the grid.", LANG_UNIVERSAL);
        if (!StartGame(player))
            ChatHandler(player->GetSession()).SendSysMessage("|cffffd200[RACE]|r You are already in a race.");
        return true;
    }
};

class spell_azzar_rainbow_race_bar : public SpellScript
{
    PrepareSpellScript(spell_azzar_rainbow_race_bar);

    SpellCastResult HandleClick()
    {
        Unit* caster = GetCaster();
        if (GetSpell()->IsTriggered() || !caster || caster->GetEntry() != KartEntry)
            return SPELL_CAST_OK;

        Session* session = FindSession(caster->GetMap());
        if (!session)
            return SPELL_CAST_OK;

        std::optional<Position> dest;
        if (WorldLocation const* target = GetExplTargetDest())
            dest = Position(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ());
        session->OnBarSpell(caster, GetSpellInfo()->Id, dest);
        return SPELL_FAILED_DONT_REPORT;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_azzar_rainbow_race_bar::HandleClick);
    }
};

void AddSC_azzar_faire_rainbow_race()
{
    AzzarFaire::RegisterGame(AzzarFaire::Game::RainbowRace, [](InstanceMap* map, AzzarFaire::PendingStart start)
        -> std::unique_ptr<AzzarFaire::GameSession>
    {
        return std::make_unique<AzzarFaire::RainbowRace::Session>(map, std::move(start));
    });
    new npc_azzar_brumm();
    RegisterSpellScript(spell_azzar_rainbow_race_bar);
}
