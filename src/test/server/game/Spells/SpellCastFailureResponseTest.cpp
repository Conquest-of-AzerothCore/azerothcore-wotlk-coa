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

#include "GameTime.h"
#include "Opcodes.h"
#include "ScriptDefines/AllSpellScript.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "IntegrationTestFixture.h"
#include "gtest/gtest.h"
#include <cstring>
#include <tuple>
#include <vector>

namespace
{
constexpr uint32 SPELL_ACTIVE = 995161;
constexpr uint32 SPELL_PASSIVE = 995162;
constexpr uint32 SPELL_UNLEARNED = 995163;
constexpr uint32 SPELL_ORIG = 995164;
constexpr uint32 SPELL_REP = 995165;
constexpr uint32 SPELL_CAN_PREPARE = 995166;
constexpr uint32 SPELL_WARP_THROW = 995167;
constexpr uint32 SPELL_WARP_RETURN = 995168;
constexpr uint32 GCD_CATEGORY_NORMAL = 133;
constexpr uint32 GCD_CATEGORY_WARPDAGGER = 233;

class TestRejectCanPrepareScript : public AllSpellScript
{
public:
    TestRejectCanPrepareScript()
        : AllSpellScript("TestRejectCanPrepareScript", { ALLSPELLHOOK_CAN_PREPARE }) { }

    bool CanPrepare(Spell* spell, SpellCastTargets const*, AuraEffect const*) override
    {
        return !spell || spell->GetSpellInfo()->Id != RejectedSpellId;
    }

    static void EnsureRegistered()
    {
        if (!Instance)
            Instance = new TestRejectCanPrepareScript();
    }

    inline static TestRejectCanPrepareScript* Instance = nullptr;
    inline static uint32 RejectedSpellId = 0;
};

struct ObservedCastFailure
{
    uint8 castCount = 0;
    uint32 spellId = 0;
    uint8 reason = 0;

    bool operator==(ObservedCastFailure const& other) const
    {
        return std::tie(castCount, spellId, reason) == std::tie(other.castCount, other.spellId, other.reason);
    }
};

class SpellCastFailureResponseTest : public IntegrationTestFixture
{
protected:
    void SetUp() override
    {
        IntegrationTestFixture::SetUp();

        GameTime::DisableSimulation();
        GameTime::UpdateGameTimers();
        GameTime::EnableSimulation();
        ASSERT_EQ(GameTime::TakeStep(0ms, 1ms), 0ms);
        GameTime::UpdateGameTimers();

        ON_CALL(*GetWorldMock(), getBoolConfig(CONFIG_SPELL_QUEUE_ENABLED)).WillByDefault(Return(true));
        ON_CALL(*GetWorldMock(), getIntConfig(CONFIG_SPELL_QUEUE_WINDOW)).WillByDefault(Return(400));

        EnsureTestSpell(SPELL_ACTIVE, 0, GCD_CATEGORY_NORMAL, 1500);
        EnsureTestSpell(SPELL_PASSIVE, SPELL_ATTR0_PASSIVE, 0, 0);
        EnsureTestSpell(SPELL_UNLEARNED, 0, 0, 0);
        EnsureTestSpell(SPELL_ORIG, 0, GCD_CATEGORY_NORMAL, 1500);
        EnsureTestSpell(SPELL_REP, 0, GCD_CATEGORY_NORMAL, 1500);
        EnsureTestSpell(SPELL_CAN_PREPARE, 0, 0, 0);
        EnsureTestSpell(SPELL_WARP_THROW, 0, GCD_CATEGORY_WARPDAGGER, 500);
        EnsureTestSpell(SPELL_WARP_RETURN, 0, GCD_CATEGORY_WARPDAGGER, 1000);

        TestRejectCanPrepareScript::EnsureRegistered();
        TestRejectCanPrepareScript::RejectedSpellId = 0;

        _player = CreateTestPlayer(1, "CastFailTest");
        _player->GetSession()->SetSocketlessPacketObserver([this](WorldPacket const& packet)
        {
            if (packet.GetOpcode() == SMSG_PET_CAST_FAILED)
            {
                ++_petCastFailedCount;
                return;
            }

            if (packet.GetOpcode() != SMSG_CAST_FAILED)
                return;

            WorldPacket copy(packet);
            ObservedCastFailure failure;
            copy >> failure.castCount >> failure.spellId >> failure.reason;
            _failures.push_back(failure);
        });
    }

    void TearDown() override
    {
        TestRejectCanPrepareScript::RejectedSpellId = 0;
        if (_player)
            _player->GetSession()->SetSocketlessPacketObserver(nullptr);
        GameTime::DisableSimulation();
        IntegrationTestFixture::TearDown();
    }

    static void EnsureTestSpell(uint32 id, uint32 attributes, uint32 startRecCat, uint32 startRecTime)
    {
        if (sSpellMgr->GetSpellInfo(id))
            return;

        SpellEntry entry{};
        std::memset(&entry, 0, sizeof(entry));
        entry.Id = id;
        entry.EquippedItemClass = -1;
        entry.SchoolMask = SPELL_SCHOOL_MASK_NORMAL;
        entry.Attributes = attributes;
        entry.StartRecoveryCategory = startRecCat;
        entry.StartRecoveryTime = startRecTime;
        entry.Effect[0] = SPELL_EFFECT_DUMMY;
        for (char const*& name : entry.SpellName)
            name = "";
        for (char const*& rank : entry.Rank)
            rank = "";

        SpellInfo* info = sSpellMgr->RegisterRuntimeSpell(entry);
        ASSERT_NE(info, nullptr);
        info->SetSpellValid(true);
    }

    void SendCastSpell(uint8 castCount, uint32 spellId)
    {
        SpellCastTargets targets;
        targets.SetUnitTarget(_player);
        WorldPacket packet(CMSG_CAST_SPELL, 32);
        packet << castCount << spellId << uint8(0);
        targets.Write(packet);
        _player->GetSession()->HandleCastSpellOpcode(packet);
    }

    void SendCancelCast()
    {
        WorldPacket packet(CMSG_CANCEL_CAST, 5);
        packet << uint8(1) << uint32(0);
        _player->GetSession()->HandleCancelCastOpcode(packet);
    }

    TestPlayer* _player = nullptr;
    std::vector<ObservedCastFailure> _failures;
    uint32 _petCastFailedCount = 0;
};

TEST_F(SpellCastFailureResponseTest, CancelCastFlushesQueuedSpellWithDontReport)
{
    ASSERT_TRUE(_player->addSpell(SPELL_ACTIVE, SPEC_MASK_ALL, true));
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_ACTIVE);
    ASSERT_NE(spellInfo, nullptr);

    _player->GetGlobalCooldownMgr().AddGlobalCooldown(spellInfo, 200);
    SendCastSpell(7, SPELL_ACTIVE);
    ASSERT_EQ(_player->SpellQueue.size(), 1u);
    ASSERT_TRUE(_failures.empty());

    SendCancelCast();

    EXPECT_TRUE(_player->SpellQueue.empty());
    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 7, SPELL_ACTIVE, SPELL_FAILED_DONT_REPORT }));
}

TEST_F(SpellCastFailureResponseTest, DeathFlushesQueuedSpellWithDontReport)
{
    ASSERT_TRUE(_player->addSpell(SPELL_ACTIVE, SPEC_MASK_ALL, true));
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_ACTIVE);
    ASSERT_NE(spellInfo, nullptr);

    _player->GetGlobalCooldownMgr().AddGlobalCooldown(spellInfo, 200);
    SendCastSpell(8, SPELL_ACTIVE);
    ASSERT_EQ(_player->SpellQueue.size(), 1u);
    _failures.clear();

    _player->setDeathState(DeathState::JustDied);

    EXPECT_TRUE(_player->SpellQueue.empty());
    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 8, SPELL_ACTIVE, SPELL_FAILED_DONT_REPORT }));
}

TEST_F(SpellCastFailureResponseTest, QueuedSpellAcquiringLongCooldownDoesNotStallQueue)
{
    ASSERT_TRUE(_player->addSpell(SPELL_ACTIVE, SPEC_MASK_ALL, true));
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_ACTIVE);
    ASSERT_NE(spellInfo, nullptr);

    _player->GetGlobalCooldownMgr().AddGlobalCooldown(spellInfo, 200);
    SendCastSpell(11, SPELL_ACTIVE);
    ASSERT_EQ(_player->SpellQueue.size(), 1u);

    _player->AddSpellCooldown(SPELL_ACTIVE, 0, 5000);
    _player->GetGlobalCooldownMgr().CancelGlobalCooldown(spellInfo);
    _failures.clear();

    _player->ProcessSpellQueue();

    EXPECT_TRUE(_player->SpellQueue.empty());
    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 11, SPELL_ACTIVE, SPELL_FAILED_NOT_READY }));
}

TEST_F(SpellCastFailureResponseTest, PassiveSpellCastRepliesWithDontReport)
{
    ASSERT_TRUE(_player->addSpell(SPELL_PASSIVE, SPEC_MASK_ALL, true));
    _failures.clear();

    SendCastSpell(12, SPELL_PASSIVE);

    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 12, SPELL_PASSIVE, SPELL_FAILED_DONT_REPORT }));
}

TEST_F(SpellCastFailureResponseTest, UnlearnedAndInactiveSpellCastRepliesWithNotKnown)
{
    SendCastSpell(13, SPELL_UNLEARNED);
    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 13, SPELL_UNLEARNED, SPELL_FAILED_NOT_KNOWN }));

    ASSERT_TRUE(_player->addSpell(SPELL_ACTIVE, SPEC_MASK_ALL, true));
    auto const itr = _player->GetSpellMap().find(SPELL_ACTIVE);
    ASSERT_NE(itr, _player->GetSpellMap().end());
    itr->second->Active = false;
    _failures.clear();

    SendCastSpell(14, SPELL_ACTIVE);

    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 14, SPELL_ACTIVE, SPELL_FAILED_NOT_KNOWN }));
}

TEST_F(SpellCastFailureResponseTest, CastReplacementFailureRepliesWithOriginalSpellId)
{
    ASSERT_TRUE(_player->addSpell(SPELL_ORIG, SPEC_MASK_ALL, true));
    ASSERT_TRUE(_player->addSpell(SPELL_REP, SPEC_MASK_ALL, true));
    _player->SetTemporarySpellReplacement(SPELL_ORIG, SPELL_REP, true);

    SpellInfo const* repInfo = sSpellMgr->GetSpellInfo(SPELL_REP);
    ASSERT_NE(repInfo, nullptr);
    _player->GetGlobalCooldownMgr().AddGlobalCooldown(repInfo, 200);

    SendCastSpell(15, SPELL_ORIG);
    ASSERT_EQ(_player->SpellQueue.size(), 1u);
    _failures.clear();

    SendCancelCast();

    EXPECT_TRUE(_player->SpellQueue.empty());
    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 15, SPELL_ORIG, SPELL_FAILED_DONT_REPORT }));
}

TEST_F(SpellCastFailureResponseTest, CanPrepareRejectionNotifiesClientOnlyForPlayerInitiatedCast)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_CAN_PREPARE);
    ASSERT_NE(spellInfo, nullptr);

    TestRejectCanPrepareScript::RejectedSpellId = SPELL_CAN_PREPARE;
    SpellCastTargets targets;
    targets.SetUnitTarget(_player);

    auto* playerSpell = new Spell(_player, spellInfo, TRIGGERED_NONE);
    playerSpell->m_cast_count = 16;
    EXPECT_EQ(playerSpell->prepare(&targets), SPELL_FAILED_UNKNOWN);

    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 16, SPELL_CAN_PREPARE, SPELL_FAILED_DONT_REPORT }));

    _failures.clear();
    auto* triggeredSpell = new Spell(_player, spellInfo, TRIGGERED_FULL_MASK);
    EXPECT_EQ(triggeredSpell->prepare(&targets), SPELL_FAILED_UNKNOWN);

    EXPECT_TRUE(_failures.empty());
}

TEST_F(SpellCastFailureResponseTest, CanPrepareRejectionFreesTheSpellOnTheNextUpdate)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_CAN_PREPARE);
    ASSERT_NE(spellInfo, nullptr);

    TestRejectCanPrepareScript::RejectedSpellId = SPELL_CAN_PREPARE;
    SpellCastTargets targets;
    targets.SetUnitTarget(_player);

    for (TriggerCastFlags flags : { TRIGGERED_NONE, TRIGGERED_FULL_MASK })
    {
        auto* spell = new Spell(_player, spellInfo, flags);
        ASSERT_EQ(spell->prepare(&targets), SPELL_FAILED_UNKNOWN);
        EXPECT_EQ(spell->getState(), uint32(SPELL_STATE_FINISHED));

        // the spell's destructor is what clears this pointer
        _player->SetSpellModTakingSpell(spell, true);
        ASSERT_EQ(_player->m_spellModTakingSpell, spell);
        _player->m_Events.Update(1);
        EXPECT_EQ(_player->m_spellModTakingSpell, nullptr);
        _player->m_spellModTakingSpell = nullptr;
    }
}

TEST_F(SpellCastFailureResponseTest, CharmedCreatureMoverCastSpellRepliesWithCastFailed)
{
    TestCreature* charmed = CreateTestCreature(100, 99001, TEST_FACTION_HOSTILE_TO_ALL);
    _player->SetGuidValue(UNIT_FIELD_CHARM, charmed->GetGUID());
    _player->m_mover = charmed;
    _failures.clear();
    _petCastFailedCount = 0;

    SendCastSpell(17, SPELL_ACTIVE);

    _player->m_mover = _player;
    _player->SetGuidValue(UNIT_FIELD_CHARM, ObjectGuid::Empty);

    EXPECT_EQ(_petCastFailedCount, 0u);
    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 17, SPELL_ACTIVE, SPELL_FAILED_DONT_REPORT }));
}

TEST_F(SpellCastFailureResponseTest, UseItemWhileRemoteControlledRepliesWithDontReportAndConsumesPacket)
{
    TestCreature* remote = CreateTestCreature(101, 99002, TEST_FACTION_HOSTILE_TO_ALL);
    _player->m_mover = remote;
    _failures.clear();

    WorldPacket packet(CMSG_USE_ITEM, 32);
    packet << uint8(255) << uint8(23) << uint8(18) << uint32(SPELL_ACTIVE)
           << ObjectGuid::Empty << uint32(0) << uint8(0) << uint32(0);
    _player->GetSession()->HandleUseItemOpcode(packet);

    _player->m_mover = _player;

    EXPECT_EQ(packet.rpos(), packet.wpos());
    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 18, SPELL_ACTIVE, SPELL_FAILED_DONT_REPORT }));
}

TEST_F(SpellCastFailureResponseTest, WarpdaggerCategoryGcdIsNotQueuedForAutoReactivation)
{
    ASSERT_TRUE(_player->addSpell(SPELL_WARP_THROW, SPEC_MASK_ALL, true));
    ASSERT_TRUE(_player->addSpell(SPELL_WARP_RETURN, SPEC_MASK_ALL, true));
    _player->SetTemporarySpellReplacement(SPELL_WARP_THROW, SPELL_WARP_RETURN, true);

    SpellInfo const* returnInfo = sSpellMgr->GetSpellInfo(SPELL_WARP_RETURN);
    ASSERT_NE(returnInfo, nullptr);
    _player->GetGlobalCooldownMgr().AddGlobalCooldown(returnInfo, 300);
    _failures.clear();

    SendCastSpell(20, SPELL_WARP_RETURN);

    EXPECT_TRUE(_player->SpellQueue.empty());
    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 20, SPELL_WARP_RETURN, SPELL_FAILED_NOT_READY }));

    _failures.clear();
    SendCastSpell(21, SPELL_WARP_THROW);

    EXPECT_TRUE(_player->SpellQueue.empty());
    ASSERT_EQ(_failures.size(), 1u);
    EXPECT_EQ(_failures[0], (ObservedCastFailure{ 21, SPELL_WARP_RETURN, SPELL_FAILED_NOT_READY }));

    ASSERT_EQ(GameTime::TakeStep(600ms, 1ms), 600ms);
    GameTime::UpdateGameTimers();
    _player->ProcessSpellQueue();

    EXPECT_TRUE(_player->SpellQueue.empty());
    EXPECT_TRUE(_player->CanRequestSpellCast(returnInfo));
}
}
