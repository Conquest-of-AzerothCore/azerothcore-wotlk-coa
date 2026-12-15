/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "CombatLogScript.h"
#include "ScriptMgr.h"
#include "ScriptMgrMacros.h"

void ScriptMgr::OnCombatLogDamage(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* target,
    uint32 spellId, uint32 schoolMask, CombatLogDamageKind kind, uint32 amount, uint32 overkill, uint32 absorbed,
    uint32 resisted, uint32 blocked, bool crit)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_DAMAGE, script->OnCombatLogDamage(map, source, sourceGuid,
        target, spellId, schoolMask, kind, amount, overkill, absorbed, resisted, blocked, crit));
}

void ScriptMgr::OnCombatLogMiss(Map* map, Unit const* source, Unit const* target, uint32 spellId, bool isSpell,
    uint8 missInfo, uint32 absorbed)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_MISS, script->OnCombatLogMiss(map, source, target, spellId,
        isSpell, missInfo, absorbed));
}

void ScriptMgr::OnCombatLogHeal(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* target,
    uint32 spellId, bool isPeriodic, uint32 amount, uint32 overheal, uint32 absorbed, bool crit)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_HEAL, script->OnCombatLogHeal(map, source, sourceGuid,
        target, spellId, isPeriodic, amount, overheal, absorbed, crit));
}

void ScriptMgr::OnCombatLogAura(Map* map, Unit const* caster, ObjectGuid casterGuid, Unit const* target,
    uint32 spellId, CombatLogAuraOp op, uint16 stacks, bool isDebuff)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_AURA, script->OnCombatLogAura(map, caster, casterGuid,
        target, spellId, op, stacks, isDebuff));
}

void ScriptMgr::OnCombatLogCast(Map* map, Unit const* caster, Unit const* target, uint32 spellId, bool isGo)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_CAST, script->OnCombatLogCast(map, caster, target, spellId,
        isGo));
}

void ScriptMgr::OnCombatLogDispel(Map* map, Unit const* caster, Unit const* target, uint32 spellId,
    uint32 extraSpellId, CombatLogDispelOp op)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_DISPEL, script->OnCombatLogDispel(map, caster, target,
        spellId, extraSpellId, op));
}

void ScriptMgr::OnCombatLogEnergize(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* target,
    uint32 spellId, uint8 powerType, uint32 amount)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_ENERGIZE, script->OnCombatLogEnergize(map, source,
        sourceGuid, target, spellId, powerType, amount));
}

void ScriptMgr::OnCombatLogDeath(Map* map, Unit const* victim, Unit const* killer)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_DEATH, script->OnCombatLogDeath(map, victim, killer));
}

void ScriptMgr::OnCombatLogEncounterState(Map* map, uint32 encounterId, uint32 bossEntry, char const* bossName,
    uint8 state)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_ENCOUNTER_STATE, script->OnCombatLogEncounterState(map,
        encounterId, bossEntry, bossName, state));
}

void ScriptMgr::OnCombatLogMythicPlusStart(Map* map, uint32 lfgId, uint32 level, std::vector<uint32> const& affixes,
    uint32 timeLimitMs, uint32 forcesReq)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_MYTHIC_PLUS_START, script->OnCombatLogMythicPlusStart(map,
        lfgId, level, affixes, timeLimitMs, forcesReq));
}

void ScriptMgr::OnCombatLogMythicPlusEnd(Map* map, bool completed, bool timed, uint32 elapsedMs, uint32 forces,
    uint32 forcesReq)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_MYTHIC_PLUS_END, script->OnCombatLogMythicPlusEnd(map,
        completed, timed, elapsedMs, forces, forcesReq));
}

void ScriptMgr::OnCombatLogAbsorb(Map* map, Unit const* shieldCaster, ObjectGuid shieldCasterGuid, Unit const* victim,
    uint32 shieldSpellId, uint32 absorbed, Unit const* attacker, ObjectGuid attackerGuid, uint32 attackSpellId)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_ABSORB, script->OnCombatLogAbsorb(map, shieldCaster,
        shieldCasterGuid, victim, shieldSpellId, absorbed, attacker, attackerGuid, attackSpellId));
}

void ScriptMgr::OnCombatLogOpenWorldEncounterStart(Map* map, uint32 virtualMapId, Creature const* boss,
    float centerX, float centerY, float radius)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_OPEN_WORLD_ENCOUNTER_START,
        script->OnCombatLogOpenWorldEncounterStart(map, virtualMapId, boss, centerX, centerY, radius));
}

void ScriptMgr::OnCombatLogOpenWorldEncounterEnd(Map* map, uint32 virtualMapId, Creature const* boss, bool kill)
{
    CALL_ENABLED_HOOKS(CombatLogScript, COMBATLOGHOOK_ON_OPEN_WORLD_ENCOUNTER_END,
        script->OnCombatLogOpenWorldEncounterEnd(map, virtualMapId, boss, kill));
}

CombatLogScript::CombatLogScript(char const* name, std::vector<uint16> enabledHooks)
    : ScriptObject(name, COMBATLOGHOOK_END)
{
    // If empty - enable all available hooks.
    if (enabledHooks.empty())
        for (uint16 i = 0; i < COMBATLOGHOOK_END; ++i)
            enabledHooks.emplace_back(i);

    ScriptRegistry<CombatLogScript>::AddScript(this, std::move(enabledHooks));
}

template class AC_GAME_API ScriptRegistry<CombatLogScript>;
