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
#include <atomic>

namespace
{
    class RecordingCombatLogScript : public CombatLogScript
    {
    public:
        RecordingCombatLogScript()
            : CombatLogScript("RecordingCombatLogScript", { COMBATLOGHOOK_ON_DAMAGE, COMBATLOGHOOK_ON_HEAL,
                COMBATLOGHOOK_ON_AURA, COMBATLOGHOOK_ON_DISPEL, COMBATLOGHOOK_ON_ENERGIZE,
                COMBATLOGHOOK_ON_ENCOUNTER_STATE, COMBATLOGHOOK_ON_MYTHIC_PLUS_START,
                COMBATLOGHOOK_ON_MYTHIC_PLUS_END, COMBATLOGHOOK_ON_ABSORB,
                COMBATLOGHOOK_ON_OPEN_WORLD_ENCOUNTER_START, COMBATLOGHOOK_ON_OPEN_WORLD_ENCOUNTER_END }) { }

        void OnCombatLogDamage(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* /*target*/,
            uint32 spellId, uint32 schoolMask, CombatLogDamageKind kind, uint32 amount, uint32 overkill,
            uint32 absorbed, uint32 resisted, uint32 blocked, bool crit) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            ++damageCalls;
            damageSource = source;
            damageSourceGuid = sourceGuid;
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

        void OnCombatLogHeal(Map* /*map*/, Unit const* source, ObjectGuid sourceGuid, Unit const* /*target*/,
            uint32 spellId, bool /*isPeriodic*/, uint32 /*amount*/, uint32 /*overheal*/, uint32 /*absorbed*/,
            bool /*crit*/) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            healSource = source;
            healSourceGuid = sourceGuid;
            healSpellId = spellId;
        }

        void OnCombatLogEnergize(Map* /*map*/, Unit const* source, ObjectGuid sourceGuid, Unit const* /*target*/,
            uint32 spellId, uint8 /*powerType*/, uint32 /*amount*/) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            energizeSource = source;
            energizeSourceGuid = sourceGuid;
            energizeSpellId = spellId;
        }

        void OnCombatLogAura(Map* /*map*/, Unit const* caster, ObjectGuid casterGuid, Unit const* /*target*/,
            uint32 spellId, CombatLogAuraOp op, uint16 stacks, bool isDebuff) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            auraCaster = caster;
            auraCasterGuid = casterGuid;
            auraSpellId = spellId;
            auraOp = op;
            auraStacks = stacks;
            auraDebuff = isDebuff;
        }

        void OnCombatLogDispel(Map* /*map*/, Unit const* /*caster*/, Unit const* /*target*/, uint32 spellId,
            uint32 extraSpellId, CombatLogDispelOp op) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            dispelSpellId = spellId;
            dispelExtraSpellId = extraSpellId;
            dispelOp = op;
        }

        void OnCombatLogEncounterState(Map* /*map*/, uint32 encounterId, uint32 bossEntry, char const* bossName,
            uint8 state) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            encounterIdSeen = encounterId;
            encounterBossEntry = bossEntry;
            encounterBossName = bossName;
            encounterState = state;
        }

        void OnCombatLogMythicPlusStart(Map* /*map*/, uint32 lfgId, uint32 level,
            std::vector<uint32> const& affixes, uint32 timeLimitMs, uint32 forcesReq) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            mythicLfgId = lfgId;
            mythicLevel = level;
            mythicAffixes = affixes;
            mythicTimeLimitMs = timeLimitMs;
            mythicForcesReq = forcesReq;
        }

        void OnCombatLogMythicPlusEnd(Map* /*map*/, bool completed, bool timed, uint32 elapsedMs, uint32 forces,
            uint32 forcesReq) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            mythicCompleted = completed;
            mythicTimed = timed;
            mythicElapsedMs = elapsedMs;
            mythicForces = forces;
            mythicForcesReq = forcesReq;
        }

        void OnCombatLogAbsorb(Map* /*map*/, Unit const* shieldCaster, ObjectGuid shieldCasterGuid, Unit const* victim,
            uint32 shieldSpellId, uint32 absorbed, Unit const* attacker, ObjectGuid attackerGuid,
            uint32 attackSpellId) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            ++absorbCalls;
            absorbShieldCaster = shieldCaster;
            absorbShieldCasterGuid = shieldCasterGuid;
            absorbVictim = victim;
            absorbShieldSpellId = shieldSpellId;
            absorbAmount = absorbed;
            absorbAttacker = attacker;
            absorbAttackerGuid = attackerGuid;
            absorbAttackSpellId = attackSpellId;
        }

        void OnCombatLogDeath(Map* /*map*/, Unit const* /*victim*/, Unit const* /*killer*/) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            ++deathCalls;
        }

        void OnCombatLogOpenWorldEncounterStart(Map* map, uint32 virtualMapId, Creature const* boss, float centerX,
            float centerY, float radius) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            ++openWorldStartCalls;
            openWorldMap = map;
            openWorldVirtualMapId = virtualMapId;
            openWorldBoss = boss;
            openWorldCenterX = centerX;
            openWorldCenterY = centerY;
            openWorldRadius = radius;
        }

        void OnCombatLogOpenWorldEncounterEnd(Map* map, uint32 virtualMapId, Creature const* boss, bool kill) override
        {
            if (!active.load(std::memory_order_acquire))
                return;
            ++openWorldEndCalls;
            openWorldMap = map;
            openWorldVirtualMapId = virtualMapId;
            openWorldBoss = boss;
            openWorldKill = kill;
        }

        std::atomic<bool> active{ false };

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
        Unit const* damageSource = nullptr;
        ObjectGuid damageSourceGuid;

        Unit const* healSource = nullptr;
        ObjectGuid healSourceGuid;
        uint32 healSpellId = 0;

        Unit const* energizeSource = nullptr;
        ObjectGuid energizeSourceGuid;
        uint32 energizeSpellId = 0;

        Unit const* auraCaster = nullptr;
        ObjectGuid auraCasterGuid;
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

        uint32 absorbCalls = 0;
        Unit const* absorbShieldCaster = nullptr;
        ObjectGuid absorbShieldCasterGuid;
        Unit const* absorbVictim = nullptr;
        uint32 absorbShieldSpellId = 0;
        uint32 absorbAmount = 0;
        Unit const* absorbAttacker = nullptr;
        ObjectGuid absorbAttackerGuid;
        uint32 absorbAttackSpellId = 0;

        uint32 deathCalls = 0;

        uint32 openWorldStartCalls = 0;
        uint32 openWorldEndCalls = 0;
        Map* openWorldMap = nullptr;
        uint32 openWorldVirtualMapId = 0;
        Creature const* openWorldBoss = nullptr;
        float openWorldCenterX = 0.0f;
        float openWorldCenterY = 0.0f;
        float openWorldRadius = 0.0f;
        bool openWorldKill = false;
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
            Recorder().active.store(true, std::memory_order_release);
        }

        void TearDown() override
        {
            Recorder().active.store(false, std::memory_order_release);
            IntegrationTestFixture::TearDown();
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

    sScriptMgr->OnCombatLogDamage(GetTestMap(), nullptr, ObjectGuid::Empty, nullptr, 133, SPELL_SCHOOL_MASK_FIRE,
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

    sScriptMgr->OnCombatLogAura(GetTestMap(), nullptr, ObjectGuid::Empty, nullptr, 774, CombatLogAuraOp::Dose, 3, true);
    EXPECT_EQ(recorder.auraSpellId, 774u);
    EXPECT_EQ(recorder.auraOp, CombatLogAuraOp::Dose);
    EXPECT_EQ(recorder.auraStacks, 3);
    EXPECT_TRUE(recorder.auraDebuff);

    sScriptMgr->OnCombatLogDispel(GetTestMap(), nullptr, nullptr, 2139, 118, CombatLogDispelOp::Interrupt);
    EXPECT_EQ(recorder.dispelSpellId, 2139u);
    EXPECT_EQ(recorder.dispelExtraSpellId, 118u);
    EXPECT_EQ(recorder.dispelOp, CombatLogDispelOp::Interrupt);
}

TEST_F(CombatLogScriptTest, SourceGuidSurvivesDepartedSource)
{
    RecordingCombatLogScript& recorder = Recorder();
    // A periodic or aura caster that left the map: no Unit pointer, but the packet GUID is still known.
    ObjectGuid const departedGuid = ObjectGuid::Create<HighGuid::Player>(4242);

    sScriptMgr->OnCombatLogDamage(GetTestMap(), nullptr, departedGuid, nullptr, 589, SPELL_SCHOOL_MASK_SHADOW,
        CombatLogDamageKind::Periodic, 500, 0, 0, 0, 0, false);
    EXPECT_EQ(recorder.damageSource, nullptr);
    EXPECT_EQ(recorder.damageSourceGuid, departedGuid);

    sScriptMgr->OnCombatLogHeal(GetTestMap(), nullptr, departedGuid, nullptr, 774, true, 300, 50, 0, false);
    EXPECT_EQ(recorder.healSource, nullptr);
    EXPECT_EQ(recorder.healSourceGuid, departedGuid);
    EXPECT_EQ(recorder.healSpellId, 774u);

    sScriptMgr->OnCombatLogEnergize(GetTestMap(), nullptr, departedGuid, nullptr, 29166, uint8(POWER_MANA), 900);
    EXPECT_EQ(recorder.energizeSource, nullptr);
    EXPECT_EQ(recorder.energizeSourceGuid, departedGuid);
    EXPECT_EQ(recorder.energizeSpellId, 29166u);

    sScriptMgr->OnCombatLogAura(GetTestMap(), nullptr, departedGuid, nullptr, 589, CombatLogAuraOp::Removed, 0,
        true);
    EXPECT_EQ(recorder.auraCaster, nullptr);
    EXPECT_EQ(recorder.auraCasterGuid, departedGuid);
}

TEST_F(CombatLogScriptTest, SourcePointerAndGuidForwardTogether)
{
    RecordingCombatLogScript& recorder = Recorder();
    TestPlayer* source = CreateTestPlayer(7);
    ObjectGuid const sourceGuid = source->GetGUID();
    ASSERT_FALSE(sourceGuid.IsEmpty());

    sScriptMgr->OnCombatLogDamage(GetTestMap(), source, sourceGuid, nullptr, 133, SPELL_SCHOOL_MASK_FIRE,
        CombatLogDamageKind::Spell, 1000, 0, 0, 0, 0, false);
    EXPECT_EQ(recorder.damageSource, source);
    EXPECT_EQ(recorder.damageSourceGuid, sourceGuid);

    sScriptMgr->OnCombatLogHeal(GetTestMap(), source, sourceGuid, nullptr, 2061, false, 2000, 0, 0, true);
    EXPECT_EQ(recorder.healSource, source);
    EXPECT_EQ(recorder.healSourceGuid, sourceGuid);

    sScriptMgr->OnCombatLogEnergize(GetTestMap(), source, sourceGuid, nullptr, 29166, uint8(POWER_MANA), 900);
    EXPECT_EQ(recorder.energizeSource, source);
    EXPECT_EQ(recorder.energizeSourceGuid, sourceGuid);

    sScriptMgr->OnCombatLogAura(GetTestMap(), source, sourceGuid, nullptr, 774, CombatLogAuraOp::Applied, 1, false);
    EXPECT_EQ(recorder.auraCaster, source);
    EXPECT_EQ(recorder.auraCasterGuid, sourceGuid);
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

TEST_F(CombatLogScriptTest, AbsorbHookForwardsEveryFieldIncludingDepartedCaster)
{
    RecordingCombatLogScript& recorder = Recorder();
    TestPlayer* shieldCaster = CreateTestPlayer(7);
    TestPlayer* victim = CreateTestPlayer(8);
    ObjectGuid const shieldCasterGuid = shieldCaster->GetGUID();
    ObjectGuid const attackerGuid = ObjectGuid::Create<HighGuid::Unit>(11502, 5);
    uint32 const callsBefore = recorder.absorbCalls;

    sScriptMgr->OnCombatLogAbsorb(GetTestMap(), shieldCaster, shieldCasterGuid, victim, 48066, 1250, nullptr,
        attackerGuid, 20475);
    EXPECT_EQ(recorder.absorbCalls, callsBefore + 1);
    EXPECT_EQ(recorder.absorbShieldCaster, shieldCaster);
    EXPECT_EQ(recorder.absorbShieldCasterGuid, shieldCasterGuid);
    EXPECT_EQ(recorder.absorbVictim, victim);
    EXPECT_EQ(recorder.absorbShieldSpellId, 48066u);
    EXPECT_EQ(recorder.absorbAmount, 1250u);
    EXPECT_EQ(recorder.absorbAttacker, nullptr);
    EXPECT_EQ(recorder.absorbAttackerGuid, attackerGuid);
    EXPECT_EQ(recorder.absorbAttackSpellId, 20475u);

    ObjectGuid const departedCasterGuid = ObjectGuid::Create<HighGuid::Player>(4242);
    sScriptMgr->OnCombatLogAbsorb(GetTestMap(), nullptr, departedCasterGuid, victim, 17, 410, shieldCaster,
        shieldCasterGuid, 0);
    EXPECT_EQ(recorder.absorbCalls, callsBefore + 2);
    EXPECT_EQ(recorder.absorbShieldCaster, nullptr);
    EXPECT_EQ(recorder.absorbShieldCasterGuid, departedCasterGuid);
    EXPECT_EQ(recorder.absorbVictim, victim);
    EXPECT_EQ(recorder.absorbShieldSpellId, 17u);
    EXPECT_EQ(recorder.absorbAmount, 410u);
    EXPECT_EQ(recorder.absorbAttacker, shieldCaster);
    EXPECT_EQ(recorder.absorbAttackerGuid, shieldCasterGuid);
    EXPECT_EQ(recorder.absorbAttackSpellId, 0u);
}

TEST_F(CombatLogScriptTest, OpenWorldEncounterHooksForwardEveryField)
{
    RecordingCombatLogScript& recorder = Recorder();
    TestCreature* boss = CreateTestCreature(55, 9426000, TEST_FACTION_HOSTILE_TO_ALL);
    uint32 const startsBefore = recorder.openWorldStartCalls;
    uint32 const endsBefore = recorder.openWorldEndCalls;

    sScriptMgr->OnCombatLogOpenWorldEncounterStart(GetTestMap(), 892, boss, 6514.18f, -3990.95f, 130.0f);
    EXPECT_EQ(recorder.openWorldStartCalls, startsBefore + 1);
    EXPECT_EQ(recorder.openWorldMap, GetTestMap());
    EXPECT_EQ(recorder.openWorldVirtualMapId, 892u);
    EXPECT_EQ(recorder.openWorldBoss, boss);
    EXPECT_FLOAT_EQ(recorder.openWorldCenterX, 6514.18f);
    EXPECT_FLOAT_EQ(recorder.openWorldCenterY, -3990.95f);
    EXPECT_FLOAT_EQ(recorder.openWorldRadius, 130.0f);

    sScriptMgr->OnCombatLogOpenWorldEncounterEnd(GetTestMap(), 892, boss, true);
    EXPECT_EQ(recorder.openWorldEndCalls, endsBefore + 1);
    EXPECT_EQ(recorder.openWorldMap, GetTestMap());
    EXPECT_EQ(recorder.openWorldVirtualMapId, 892u);
    EXPECT_EQ(recorder.openWorldBoss, boss);
    EXPECT_TRUE(recorder.openWorldKill);
}
