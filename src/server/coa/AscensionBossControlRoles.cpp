/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBossControlRolesPolicy.h"
#include "AscensionSpecialization.h"
#include "BossControlTargeting.h"
#include "DatabaseEnv.h"
#include "DungeonMode.h"
#include "Log.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "WorldScript.h"

class AscensionBossControlRole : public PlayerScript
{
public:
    AscensionBossControlRole() : PlayerScript("AscensionBossControlRole",
        { PLAYERHOOK_ON_HOLDS_TANK_OR_HEALER_ROLE }) { }

    bool OnPlayerHoldsTankOrHealerRole(Player const* player) override
    {
        return player && BossControlRoles::TanksOrHeals(GetAscensionActiveSpecialization(player));
    }
};

class AscensionBossControlGuard : public AllSpellScript
{
public:
    AscensionBossControlGuard() : AllSpellScript("AscensionBossControlGuard",
        { ALLSPELLHOOK_ON_SPELL_CHECK_CAST }) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& res) override
    {
        if (res != SPELL_CAST_OK || !spell)
            return;

        if (BossControl::ForbidsCast(spell->GetCaster(), spell->m_targets.GetUnitTarget(),
            spell->GetSpellInfo()))
            res = SPELL_FAILED_BAD_TARGETS;
    }
};

class AscensionBossControlRules : public WorldScript
{
public:
    AscensionBossControlRules() : WorldScript("AscensionBossControlRules", { WORLDHOOK_ON_STARTUP }) { }

    void OnStartup() override
    {
        BossControl::ClearRules();
        uint32 count = 0;
        if (QueryResult result = WorldDatabase.Query(
                "SELECT entry, rules, modes FROM coa_dungeon_boss_control ORDER BY entry, modes"))
        {
            do
            {
                Field* fields = result->Fetch();
                uint32 const entry = fields[0].Get<uint32>();
                BossControl::Rules rules{ fields[1].Get<uint8>(), fields[2].Get<uint8>() };
                if (rules.flags & ~BossControl::RULE_ALL)
                {
                    LOG_ERROR("sql.sql",
                        "coa_dungeon_boss_control entry {} has unknown rules {}, ignoring the extra bits", entry,
                        rules.flags);
                    rules.flags &= BossControl::RULE_ALL;
                }
                if (!DungeonMode::IsValid(rules.modes))
                {
                    LOG_ERROR("sql.sql", "coa_dungeon_boss_control entry {} has invalid modes {}, using all modes", entry,
                        rules.modes);
                    rules.modes = DungeonMode::All;
                }
                if (!BossControl::AddRules(entry, rules))
                {
                    LOG_ERROR("sql.sql",
                        "coa_dungeon_boss_control entry {} modes {} overlap another row of the entry, ignoring it",
                        entry, rules.modes);
                    continue;
                }
                ++count;
            } while (result->NextRow());
        }
        LOG_INFO("server.loading", ">> Loaded {} CoA dungeon boss control rules", count);
    }
};

void AddSC_AscensionBossControlRoles()
{
    new AscensionBossControlRole();
    new AscensionBossControlGuard();
    new AscensionBossControlRules();
}
