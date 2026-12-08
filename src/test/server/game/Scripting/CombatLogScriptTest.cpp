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

#include "ScriptMgr.h"
#include "ScriptDefines/CombatLogScript.h"
#include "IntegrationTestFixture.h"
#include "gtest/gtest.h"

namespace
{
    class RecordingCombatLogScript : public CombatLogScript
    {
    public:
        RecordingCombatLogScript()
            : CombatLogScript("RecordingCombatLogScript", { COMBATLOGHOOK_ON_DAMAGE, COMBATLOGHOOK_ON_AURA,
                COMBATLOGHOOK_ON_DISPEL, COMBATLOGHOOK_ON_ENCOUNTER_STATE, COMBATLOGHOOK_ON_MYTHIC_PLUS_START,
                COMBATLOGHOOK_ON_MYTHIC_PLUS_END }) { }

        void OnCombatLogDamage(Map* map, Unit const* /*source*/, Unit const* /*target*/, uint32 spellId,
            uint32 schoolMask, CombatLogDamageKind kind, uint32 amount, uint32 overkill, uint32 absorbed,
            uint32 resisted, uint32 blocked, bool crit) override
        {
            ++damageCalls;
            lastMap = map;
            damageSpellId = spellId;
            damageSchoolMask = schoolMask;
            damageKind = kind;
            damageAmount = amount;
            damageOverkill = overkill;
            damageAbsorbed = absorbed;
            damageResisted = resisted;
            damageBlocked = blocked;
            damageCrit = crit;
        }

        void OnCombatLogAura(Map* /*map*/, Unit const* /*caster*/, Unit const* /*target*/, uint32 spellId,
            CombatLogAuraOp op, uint16 stacks, bool isDebuff) override
        {
            auraSpellId = spellId;
            auraOp = op;
            auraStacks = stacks;
            auraDebuff = isDebuff;
        }

        void OnCombatLogDispel(Map* /*map*/, Unit const* /*caster*/, Unit const* /*target*/, uint32 spellId,
            uint32 extraSpellId, CombatLogDispelOp op) override
        {
            dispelSpellId = spellId;
            dispelExtraSpellId = extraSpellId;
            dispelOp = op;
        }

        void OnCombatLogEncounterState(Map* /*map*/, uint32 encounterId, uint32 bossEntry, char const* bossName,
            uint8 state) override
        {
            encounterIdSeen = encounterId;
            encounterBossEntry = bossEntry;
            encounterBossName = bossName;
            encounterState = state;
        }

        void OnCombatLogMythicPlusStart(Map* /*map*/, uint32 lfgId, uint32 level,
            std::vector<uint32> const& affixes, uint32 timeLimitMs, uint32 forcesReq) override
        {
            mythicLfgId = lfgId;
            mythicLevel = level;
            mythicAffixes = affixes;
            mythicTimeLimitMs = timeLimitMs;
            mythicForcesReq = forcesReq;
        }

        void OnCombatLogMythicPlusEnd(Map* /*map*/, bool completed, bool timed, uint32 elapsedMs, uint32 forces,
            uint32 forcesReq) override
        {
            mythicCompleted = completed;
            mythicTimed = timed;
            mythicElapsedMs = elapsedMs;
            mythicForces = forces;
            mythicForcesReq = forcesReq;
        }

        void OnCombatLogDeath(Map* /*map*/, Unit const* /*victim*/, Unit const* /*killer*/) override
        {
            ++deathCalls;
        }

        uint32 damageCalls = 0;
        Map* lastMap = nullptr;
        uint32 damageSpellId = 0;
        uint32 damageSchoolMask = 0;
        CombatLogDamageKind damageKind = CombatLogDamageKind::Spell;
        uint32 damageAmount = 0;
        uint32 damageOverkill = 0;
        uint32 damageAbsorbed = 0;
        uint32 damageResisted = 0;
        uint32 damageBlocked = 0;
        bool damageCrit = false;

        uint32 auraSpellId = 0;
        CombatLogAuraOp auraOp = CombatLogAuraOp::Removed;
        uint16 auraStacks = 0;
        bool auraDebuff = false;

        uint32 dispelSpellId = 0;
        uint32 dispelExtraSpellId = 0;
        CombatLogDispelOp dispelOp = CombatLogDispelOp::Dispel;

        uint32 encounterIdSeen = 0;
        uint32 encounterBossEntry = 0;
        char const* encounterBossName = "unset";
        uint8 encounterState = 0;

        uint32 mythicLfgId = 0;
        uint32 mythicLevel = 0;
        std::vector<uint32> mythicAffixes;
        uint32 mythicTimeLimitMs = 0;
        uint32 mythicForcesReq = 0;
        bool mythicCompleted = false;
        bool mythicTimed = false;
        uint32 mythicElapsedMs = 0;
        uint32 mythicForces = 0;

        uint32 deathCalls = 0;
    };

    RecordingCombatLogScript& Recorder()
    {
        static RecordingCombatLogScript* recorder = new RecordingCombatLogScript();
        return *recorder;
    }

    class CombatLogScriptTest : public IntegrationTestFixture
    {
    protected:
        void SetUp() override
        {
            IntegrationTestFixture::SetUp();
            Recorder();
        }
    };
}

TEST_F(CombatLogScriptTest, MapLoggingFlagDefaultsOffAndToggles)
{
    Map* map = GetTestMap();
    EXPECT_FALSE(map->IsCombatLoggingEnabled());
    map->SetCombatLoggingEnabled(true);
    EXPECT_TRUE(map->IsCombatLoggingEnabled());
    map->SetCombatLoggingEnabled(false);
    EXPECT_FALSE(map->IsCombatLoggingEnabled());
}

TEST_F(CombatLogScriptTest, DamageHookForwardsEveryField)
{
    RecordingCombatLogScript& recorder = Recorder();
    uint32 const callsBefore = recorder.damageCalls;

    sScriptMgr->OnCombatLogDamage(GetTestMap(), nullptr, nullptr, 133, SPELL_SCHOOL_MASK_FIRE,
        CombatLogDamageKind::Periodic, 1200, 200, 30, 40, 50, true);

    EXPECT_EQ(recorder.damageCalls, callsBefore + 1);
    EXPECT_EQ(recorder.lastMap, GetTestMap());
    EXPECT_EQ(recorder.damageSpellId, 133u);
    EXPECT_EQ(recorder.damageSchoolMask, uint32(SPELL_SCHOOL_MASK_FIRE));
    EXPECT_EQ(recorder.damageKind, CombatLogDamageKind::Periodic);
    EXPECT_EQ(recorder.damageAmount, 1200u);
    EXPECT_EQ(recorder.damageOverkill, 200u);
    EXPECT_EQ(recorder.damageAbsorbed, 30u);
    EXPECT_EQ(recorder.damageResisted, 40u);
    EXPECT_EQ(recorder.damageBlocked, 50u);
    EXPECT_TRUE(recorder.damageCrit);
}

TEST_F(CombatLogScriptTest, AuraAndDispelHooksForwardOperations)
{
    RecordingCombatLogScript& recorder = Recorder();

    sScriptMgr->OnCombatLogAura(GetTestMap(), nullptr, nullptr, 774, CombatLogAuraOp::Dose, 3, true);
    EXPECT_EQ(recorder.auraSpellId, 774u);
    EXPECT_EQ(recorder.auraOp, CombatLogAuraOp::Dose);
    EXPECT_EQ(recorder.auraStacks, 3);
    EXPECT_TRUE(recorder.auraDebuff);

    sScriptMgr->OnCombatLogDispel(GetTestMap(), nullptr, nullptr, 2139, 118, CombatLogDispelOp::Interrupt);
    EXPECT_EQ(recorder.dispelSpellId, 2139u);
    EXPECT_EQ(recorder.dispelExtraSpellId, 118u);
    EXPECT_EQ(recorder.dispelOp, CombatLogDispelOp::Interrupt);
}

TEST_F(CombatLogScriptTest, EncounterAndMythicPlusHooksForwardRunData)
{
    RecordingCombatLogScript& recorder = Recorder();

    sScriptMgr->OnCombatLogEncounterState(GetTestMap(), 4, 0, nullptr, uint8(DONE));
    EXPECT_EQ(recorder.encounterIdSeen, 4u);
    EXPECT_EQ(recorder.encounterBossEntry, 0u);
    EXPECT_EQ(recorder.encounterBossName, nullptr);
    EXPECT_EQ(recorder.encounterState, uint8(DONE));

    sScriptMgr->OnCombatLogMythicPlusStart(GetTestMap(), 285, 7, { 80044, 80054 }, 1800000, 260);
    EXPECT_EQ(recorder.mythicLfgId, 285u);
    EXPECT_EQ(recorder.mythicLevel, 7u);
    EXPECT_EQ(recorder.mythicAffixes, (std::vector<uint32>{ 80044, 80054 }));
    EXPECT_EQ(recorder.mythicTimeLimitMs, 1800000u);
    EXPECT_EQ(recorder.mythicForcesReq, 260u);

    sScriptMgr->OnCombatLogMythicPlusEnd(GetTestMap(), true, false, 1900000, 255, 260);
    EXPECT_TRUE(recorder.mythicCompleted);
    EXPECT_FALSE(recorder.mythicTimed);
    EXPECT_EQ(recorder.mythicElapsedMs, 1900000u);
    EXPECT_EQ(recorder.mythicForces, 255u);
    EXPECT_EQ(recorder.mythicForcesReq, 260u);
}

TEST_F(CombatLogScriptTest, HookOutsideEnabledListIsNotDispatched)
{
    RecordingCombatLogScript& recorder = Recorder();
    uint32 const deathsBefore = recorder.deathCalls;

    sScriptMgr->OnCombatLogDeath(GetTestMap(), nullptr, nullptr);

    EXPECT_EQ(recorder.deathCalls, deathsBefore);
}
