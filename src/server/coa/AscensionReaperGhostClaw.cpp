/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <array>

namespace
{
constexpr std::array<uint32, 2> GhostClawSpells = {{803985, 807234}};
constexpr uint32 GhostClawVisual = 803987;

class reaper_ghost_claw_kill_reset : public PlayerScript
{
public:
    reaper_ghost_claw_kill_reset() : PlayerScript("reaper_ghost_claw_kill_reset",
        {PLAYERHOOK_ON_CREATURE_KILL, PLAYERHOOK_ON_PVP_KILL}) { }

    void OnPlayerCreatureKill(Player* killer, Creature*) override { Reset(killer); }
    void OnPlayerPVPKill(Player* killer, Player*) override { Reset(killer); }

private:
    static void Reset(Player* player)
    {
        if (!player || player->getClass() != CLASS_REAPER)
            return;

        for (uint32 spellId : GhostClawSpells)
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
            if (!info || !player->HasSpell(spellId))
                continue;

            if (info->MaxCharges)
                player->RestoreSpellCharge(spellId);
            else if (player->HasSpellCooldown(spellId))
                player->RemoveSpellCooldown(spellId, true);
        }
    }
};

class reaper_ghost_claw_visual_cooldown : public AllSpellScript
{
public:
    reaper_ghost_claw_visual_cooldown() : AllSpellScript("reaper_ghost_claw_visual_cooldown",
        {ALLSPELLHOOK_ON_CAST}) { }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        if (info->Id != GhostClawVisual || !spell->IsTriggered())
            return;

        if (Player* player = caster->ToPlayer())
            player->SendClearCooldown(GhostClawVisual, player);
    }
};
}

void AddSC_AscensionReaperGhostClaw()
{
    new reaper_ghost_claw_kill_reset();
    new reaper_ghost_claw_visual_cooldown();
}
