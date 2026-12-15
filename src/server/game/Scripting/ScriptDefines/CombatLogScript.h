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

#ifndef SCRIPT_OBJECT_COMBAT_LOG_SCRIPT_H_
#define SCRIPT_OBJECT_COMBAT_LOG_SCRIPT_H_

#include "ObjectGuid.h"
#include "ScriptObject.h"
#include <vector>

enum CombatLogHook
{
    COMBATLOGHOOK_ON_DAMAGE,
    COMBATLOGHOOK_ON_MISS,
    COMBATLOGHOOK_ON_HEAL,
    COMBATLOGHOOK_ON_AURA,
    COMBATLOGHOOK_ON_CAST,
    COMBATLOGHOOK_ON_DISPEL,
    COMBATLOGHOOK_ON_ENERGIZE,
    COMBATLOGHOOK_ON_DEATH,
    COMBATLOGHOOK_ON_ENCOUNTER_STATE,
    COMBATLOGHOOK_ON_MYTHIC_PLUS_START,
    COMBATLOGHOOK_ON_MYTHIC_PLUS_END,
    COMBATLOGHOOK_ON_ABSORB,
    COMBATLOGHOOK_ON_OPEN_WORLD_ENCOUNTER_START,
    COMBATLOGHOOK_ON_OPEN_WORLD_ENCOUNTER_END,
    COMBATLOGHOOK_END
};

enum class CombatLogDamageKind : uint8
{
    Spell,
    Periodic,
    Swing,
    Shield,
    Environment
};

enum class CombatLogAuraOp : uint8
{
    Applied,
    Removed,
    Refreshed,
    Dose
};

enum class CombatLogDispelOp : uint8
{
    Dispel,
    Steal,
    Interrupt
};

// Combat log producers must check Map::IsCombatLoggingEnabled() for the event's map before calling ScriptMgr.
class CombatLogScript : public ScriptObject
{
protected:
    CombatLogScript(char const* name, std::vector<uint16> enabledHooks = std::vector<uint16>());

public:
    /**
     * @brief Called for direct, periodic, melee, damage shield and environmental damage.
     *
     * @param source nullptr when the source is unknown or no longer on the map (periodic damage from a departed caster)
     * @param sourceGuid The source GUID carried by the client packet, set even when source is nullptr;
     *        ObjectGuid::Empty for environmental damage
     * @param amount Damage taken after absorb, resist and block, overkill included (3.3.5a combat log convention)
     * @param overkill Part of amount beyond the target's remaining health
     */
    virtual void OnCombatLogDamage(Map* /*map*/, Unit const* /*source*/, ObjectGuid /*sourceGuid*/,
        Unit const* /*target*/, uint32 /*spellId*/, uint32 /*schoolMask*/, CombatLogDamageKind /*kind*/,
        uint32 /*amount*/, uint32 /*overkill*/, uint32 /*absorbed*/, uint32 /*resisted*/, uint32 /*blocked*/,
        bool /*crit*/) { }

    /**
     * @param missInfo A SpellMissInfo value, melee outcomes included
     * @param absorbed Absorbed amount when missInfo is SPELL_MISS_ABSORB, 0 otherwise
     */
    virtual void OnCombatLogMiss(Map* /*map*/, Unit const* /*source*/, Unit const* /*target*/, uint32 /*spellId*/,
        bool /*isSpell*/, uint8 /*missInfo*/, uint32 /*absorbed*/) { }

    /**
     * @param sourceGuid The source GUID carried by the client packet, set even when source is nullptr
     * @param amount Healing after heal absorb, overheal included
     */
    virtual void OnCombatLogHeal(Map* /*map*/, Unit const* /*source*/, ObjectGuid /*sourceGuid*/,
        Unit const* /*target*/, uint32 /*spellId*/, bool /*isPeriodic*/, uint32 /*amount*/, uint32 /*overheal*/,
        uint32 /*absorbed*/, bool /*crit*/) { }

    /**
     * @brief Called from the client update of a visible aura.
     *
     * @param caster nullptr when the caster is no longer on the map
     * @param casterGuid The aura caster GUID, set even when caster is nullptr
     * @param stacks The count shown to the client: stack amount for stacking auras, charges otherwise
     */
    virtual void OnCombatLogAura(Map* /*map*/, Unit const* /*caster*/, ObjectGuid /*casterGuid*/,
        Unit const* /*target*/, uint32 /*spellId*/, CombatLogAuraOp /*op*/, uint16 /*stacks*/, bool /*isDebuff*/) { }

    virtual void OnCombatLogCast(Map* /*map*/, Unit const* /*caster*/, Unit const* /*target*/, uint32 /*spellId*/,
        bool /*isGo*/) { }

    /**
     * @param extraSpellId The dispelled, stolen or interrupted spell
     */
    virtual void OnCombatLogDispel(Map* /*map*/, Unit const* /*caster*/, Unit const* /*target*/, uint32 /*spellId*/,
        uint32 /*extraSpellId*/, CombatLogDispelOp /*op*/) { }

    /**
     * @param sourceGuid The source GUID carried by the client packet, set even when source is nullptr
     * @param powerType A Powers value
     */
    virtual void OnCombatLogEnergize(Map* /*map*/, Unit const* /*source*/, ObjectGuid /*sourceGuid*/,
        Unit const* /*target*/, uint32 /*spellId*/, uint8 /*powerType*/, uint32 /*amount*/) { }

    virtual void OnCombatLogDeath(Map* /*map*/, Unit const* /*victim*/, Unit const* /*killer*/) { }

    /**
     * @brief Called when a boss state enters IN_PROGRESS or DONE, or leaves IN_PROGRESS for FAIL or NOT_STARTED.
     *
     * BossAI reports a wipe as NOT_STARTED rather than FAIL.
     *
     * @param encounterId The InstanceScript boss id
     * @param bossEntry 0 when the instance script does not map the boss id to a creature
     * @param bossName nullptr when unknown
     * @param state The new EncounterState
     */
    virtual void OnCombatLogEncounterState(Map* /*map*/, uint32 /*encounterId*/, uint32 /*bossEntry*/,
        char const* /*bossName*/, uint8 /*state*/) { }

    virtual void OnCombatLogMythicPlusStart(Map* /*map*/, uint32 /*lfgId*/, uint32 /*level*/,
        std::vector<uint32> const& /*affixes*/, uint32 /*timeLimitMs*/, uint32 /*forcesReq*/) { }

    virtual void OnCombatLogMythicPlusEnd(Map* /*map*/, bool /*completed*/, bool /*timed*/, uint32 /*elapsedMs*/,
        uint32 /*forces*/, uint32 /*forcesReq*/) { }

    virtual void OnCombatLogAbsorb(Map* /*map*/, Unit const* /*shieldCaster*/, ObjectGuid /*shieldCasterGuid*/,
        Unit const* /*victim*/, uint32 /*shieldSpellId*/, uint32 /*absorbed*/, Unit const* /*attacker*/,
        ObjectGuid /*attackerGuid*/, uint32 /*attackSpellId*/) { }

    /**
     * @brief Called when a scripted open-world boss pull starts on a continent map.
     *
     * Unlike per-event hooks, open-world lifecycle hooks are invoked without gating on
     * Map::IsCombatLoggingEnabled(), because Start activates spatially scoped logging on the map.
     * At most one scoped open-world encounter can be active per Map* at a time; starting another
     * retires the previous one as a wipe (kill = false).
     */
    virtual void OnCombatLogOpenWorldEncounterStart(Map* /*map*/, uint32 /*virtualMapId*/,
        Creature const* /*boss*/, float /*centerX*/, float /*centerY*/, float /*radius*/) { }

    /**
     * @brief Called when a scripted open-world boss pull ends on a continent map.
     */
    virtual void OnCombatLogOpenWorldEncounterEnd(Map* /*map*/, uint32 /*virtualMapId*/,
        Creature const* /*boss*/, bool /*kill*/) { }
};

#endif
