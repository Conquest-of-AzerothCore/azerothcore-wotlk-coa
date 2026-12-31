#include "AzzarFaireAbyssSession.h"
#include "AllSpellScript.h"
#include "Chat.h"
#include "Creature.h"
#include "CreatureScript.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "WorldSession.h"

using namespace AzzarFaire::Abyss;

namespace
{
    constexpr uint32 SenderMizzle = 9998;
    constexpr uint32 ActionEnter = 1;
    constexpr uint32 ActionRules = 2;
    constexpr uint32 ActionBack = 4;
}

class npc_azzar_mizzle : public CreatureScript
{
public:
    npc_azzar_mizzle() : CreatureScript("npc_azzar_mizzle") { }

    static void SendMenu(Player* player, Creature* creature)
    {
        player->PrepareGossipMenu(creature, creature->GetCreatureTemplate()->GossipMenuId, true);
        AddGossipItemFor(player, GOSSIP_ICON_BATTLE, "Enter A.B.Y.S.S. (with my group)", SenderMizzle, ActionEnter);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Can you tell me more about A.B.Y.S.S.?", SenderMizzle, ActionRules);
        SendGossipMenuFor(player, TextGreet, creature->GetGUID());
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        SendMenu(player, creature);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (sender != SenderMizzle)
            return false;

        switch (action)
        {
            case ActionEnter:
                CloseGossipMenuFor(player);
                if (!StartGame(player))
                    ChatHandler(player->GetSession()).SendSysMessage(Tag + "You are already in a match.");
                break;
            case ActionRules:
                ClearGossipMenuFor(player);
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Back", SenderMizzle, ActionBack);
                SendGossipMenuFor(player, TextRules, creature->GetGUID());
                break;
            default:
                SendMenu(player, creature);
                break;
        }
        return true;
    }
};

class AzzarFaireAbyssPlayer final : public PlayerScript
{
public:
    AzzarFaireAbyssPlayer() : PlayerScript("AzzarFaireAbyssPlayer",
        { PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_MAP_CHANGED }) { }

    void OnPlayerUpdate(Player* player, uint32 /*diff*/) override
    {
        FollowStarter(player);
    }

    void OnPlayerLogin(Player* player) override
    {
        StripOutsideAbyss(player);
    }

    void OnPlayerMapChanged(Player* player) override
    {
        StripOutsideAbyss(player);
    }
};

class AzzarFaireAbyssMounts final : public AllSpellScript
{
public:
    AzzarFaireAbyssMounts() : AllSpellScript("AzzarFaireAbyssMounts", { ALLSPELLHOOK_ON_SPELL_CHECK_CAST }) { }

    void OnSpellCheckCast(Spell* spell, bool /*strict*/, SpellCastResult& result) override
    {
        Player* player = spell->GetCaster() ? spell->GetCaster()->ToPlayer() : nullptr;
        if (result != SPELL_CAST_OK || !player || !player->IsInWorld() ||
            player->GetMapId() != AzzarFaire::AbyssMapId ||
            !spell->GetSpellInfo()->HasAura(SPELL_AURA_MOUNTED))
            return;

        Session* session = FindSession(player->GetMap());
        if (session && session->IsMember(player->GetGUID()))
            result = SPELL_FAILED_NO_MOUNTS_ALLOWED;
    }
};

class spell_azzar_abyss_ability : public SpellScript
{
    PrepareSpellScript(spell_azzar_abyss_ability);

    void CountUse()
    {
        Unit* caster = GetCaster();
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (Session* session = player ? FindSession(player->GetMap()) : nullptr)
            session->OnAbility(player, GetSpellInfo()->Id);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_azzar_abyss_ability::CountUse);
    }
};

void AddSC_azzar_faire_abyss()
{
    AzzarFaire::RegisterGame(AzzarFaire::Game::Abyss, [](InstanceMap* map, AzzarFaire::PendingStart start)
        -> std::unique_ptr<AzzarFaire::GameSession>
    {
        return std::make_unique<AzzarFaire::Abyss::Session>(map, std::move(start));
    });
    new npc_azzar_mizzle();
    new AzzarFaireAbyssPlayer();
    new AzzarFaireAbyssMounts();
    RegisterSpellScript(spell_azzar_abyss_ability);
}
