#include "AzzarFaireGame.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "Player.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"

namespace
{
    constexpr uint32 ActionGoHome = 1;
}

class npc_azzar_faire_minigame_portal final : public CreatureScript
{
public:
    npc_azzar_faire_minigame_portal() : CreatureScript("npc_azzar_faire_minigame_portal") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (AzzarFaire::GameSession* session = AzzarFaire::FindGameSession(creature->GetMap()))
            if (session->OnPortalHello(player, creature))
                return true;

        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Take me back to the Azzar Faire.", GOSSIP_SENDER_MAIN, ActionGoHome);
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        if (AzzarFaire::GameSession* session = AzzarFaire::FindGameSession(creature->GetMap()))
            if (session->OnPortalSelect(player, creature, action))
                return true;

        CloseGossipMenuFor(player);
        if (action == ActionGoHome)
            AzzarFaire::SendHome(player);
        return true;
    }
};

class spell_azzar_faire_minigame_return : public SpellScript
{
    PrepareSpellScript(spell_azzar_faire_minigame_return);

    void HandleReturn()
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        if (AzzarFaire::GameSession* session = AzzarFaire::FindGameSession(caster->GetMap()))
            session->OnReturnSpell(caster);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_azzar_faire_minigame_return::HandleReturn);
    }
};

void AddSC_azzar_faire_minigame_portal()
{
    new npc_azzar_faire_minigame_portal();
    RegisterSpellScript(spell_azzar_faire_minigame_return);
}
