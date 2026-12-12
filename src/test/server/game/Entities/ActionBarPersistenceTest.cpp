/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "IntegrationTestFixture.h"
#include "Opcodes.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "WorldPacket.h"
#include <array>
#include <cstring>
#include <vector>

namespace
{
constexpr uint32 SPELL_BATCH_OLD = 996101;
constexpr uint32 SPELL_BATCH_NEW = 996102;
constexpr uint32 SPELL_RANK_1 = 996103;
constexpr uint32 SPELL_RANK_2 = 996104;
constexpr uint32 SPELL_ORIG_CLIENT_SWAP = 996105;
constexpr uint32 SPELL_REP_CLIENT_SWAP = 996106;
constexpr uint32 SPELL_ORIG_SERVER_ONLY = 996107;
constexpr uint32 SPELL_REP_SERVER_ONLY = 996108;
constexpr uint32 SPELL_SKULLPIERCER_R1 = 802036;
constexpr uint32 SPELL_CHAIN_1 = 996109;
constexpr uint32 SPELL_CHAIN_2 = 996110;
constexpr uint32 SPELL_CHAIN_3 = 996111;
constexpr uint32 SPELL_TEMP_SHARED_REP = 996112;
constexpr uint32 SPELL_DEFERRED = 996113;
constexpr uint32 SPELL_SKULLPIERCER_R2 = 996114;
constexpr uint32 SPELL_REP_UPGRADED = 996115;

struct RecordedActionButtonsPacket
{
    uint8 state = 0;
    std::array<uint32, MAX_ACTION_BUTTONS> buttons{};
};

class ActionBarTestPlayer : public TestPlayer
{
public:
    using TestPlayer::TestPlayer;

    void AddSpellForTest(uint32 spellId, PlayerSpellState state = PLAYERSPELL_UNCHANGED, bool active = true)
    {
        auto itr = m_spells.find(spellId);
        if (itr != m_spells.end())
        {
            delete itr->second;
            m_spells.erase(itr);
        }

        auto* spell = new PlayerSpell{};
        spell->State = state;
        spell->Active = active;
        spell->specMask = GetActiveSpecMask();
        m_spells[spellId] = spell;
    }

    void SetSpellActiveForTest(uint32 spellId, bool active)
    {
        auto itr = m_spells.find(spellId);
        if (itr != m_spells.end())
            itr->second->Active = active;
    }

    void SetDeferredActionButtonForTest(uint8 button, uint32 originalAction, uint8 type = ACTION_BUTTON_SPELL)
    {
        m_deferredActionButtons[button] = { originalAction, type };
    }

    bool HasDeferredActionButtonForTest(uint8 button) const
    {
        return m_deferredActionButtons.contains(button);
    }

    ActionButton const* GetRawActionButtonForTest(uint8 button) const
    {
        auto itr = m_actionButtons.find(button);
        return itr == m_actionButtons.end() ? nullptr : &itr->second;
    }
};

class ActionBarPersistenceTest : public IntegrationTestFixture
{
protected:
    void SetUp() override
    {
        IntegrationTestFixture::SetUp();

        EnsureTestSpell(SPELL_BATCH_OLD);
        EnsureTestSpell(SPELL_BATCH_NEW);
        EnsureTestSpell(SPELL_RANK_1);
        EnsureTestSpell(SPELL_RANK_2);
        EnsureTestSpell(SPELL_ORIG_CLIENT_SWAP);
        EnsureTestSpell(SPELL_REP_CLIENT_SWAP);
        EnsureTestSpell(SPELL_ORIG_SERVER_ONLY);
        EnsureTestSpell(SPELL_REP_SERVER_ONLY);
        EnsureTestSpell(SPELL_SKULLPIERCER_R1);
        EnsureTestSpell(SPELL_CHAIN_1);
        EnsureTestSpell(SPELL_CHAIN_2);
        EnsureTestSpell(SPELL_CHAIN_3);
        EnsureTestSpell(SPELL_TEMP_SHARED_REP);
        EnsureTestSpell(SPELL_DEFERRED);
        EnsureTestSpell(SPELL_SKULLPIERCER_R2);
        EnsureTestSpell(SPELL_REP_UPGRADED);
        EnsureTestChains();
    }

    void TearDown() override
    {
        for (ActionBarTestPlayer* player : _ownedPlayers)
        {
            if (player->GetSession())
                player->GetSession()->SetSocketlessPacketObserver(nullptr);
            if (player->IsInWorld())
                player->RemoveFromWorld();
        }
        _ownedPlayers.clear();
        IntegrationTestFixture::TearDown();
    }

    ActionBarTestPlayer* CreateActionBarPlayer(std::vector<RecordedActionButtonsPacket>& log)
    {
        ObjectGuid::LowType const guidLow = ++_guid;
        auto* session = new WorldSession(guidLow, "ActionBarTestPlayer", 0, nullptr, SEC_PLAYER,
            EXPANSION_WRATH_OF_THE_LICH_KING, 0, LOCALE_enUS, 0, false, false, 0, true);
        session->InitRBACDataForTest();
        session->SetSocketlessPacketObserver([&log](WorldPacket const& packet)
        {
            if (packet.GetOpcode() != SMSG_ACTION_BUTTONS)
                return;

            WorldPacket copy(packet);
            RecordedActionButtonsPacket recorded;
            copy >> recorded.state;
            if (recorded.state != 2)
                for (uint32& slot : recorded.buttons)
                    copy >> slot;
            log.push_back(recorded);
        });

        auto* player = new ActionBarTestPlayer(session);
        player->ForceInitValues(guidLow);
        session->SetPlayer(player);
        player->SetSession(session);
        player->SetMap(GetTestMap());
        player->AddToWorld();
        _ownedPlayers.push_back(player);
        return player;
    }

private:
    static void EnsureTestSpell(uint32 id)
    {
        if (sSpellMgr->GetSpellInfo(id))
            return;

        SpellEntry entry{};
        std::memset(&entry, 0, sizeof(entry));
        entry.Id = id;
        entry.EquippedItemClass = -1;
        entry.SchoolMask = SPELL_SCHOOL_MASK_NORMAL;
        entry.Effect[0] = SPELL_EFFECT_DUMMY;
        for (char const*& name : entry.SpellName)
            name = "";
        for (char const*& rank : entry.Rank)
            rank = "";

        SpellInfo* info = sSpellMgr->RegisterRuntimeSpell(entry);
        ASSERT_NE(info, nullptr);
        info->SetSpellValid(true);
    }

    static std::vector<std::vector<uint32>> BuildTestChains()
    {
        return {
            { SPELL_RANK_1, SPELL_RANK_2 },
            { SPELL_CHAIN_1, SPELL_CHAIN_2, SPELL_CHAIN_3 },
            { SPELL_SKULLPIERCER_R1, SPELL_SKULLPIERCER_R2 }
        };
    }

    static void EnsureTestChains()
    {
        sSpellMgr->SetAddedSpellRanks(&BuildTestChains);
        sSpellMgr->LoadAddedSpellRanks();
        sSpellMgr->SetAddedSpellRanks(nullptr);
    }

    ObjectGuid::LowType _guid = 200;
    std::vector<ActionBarTestPlayer*> _ownedPlayers;
};
}

TEST_F(ActionBarPersistenceTest, ActionButtonsBatchScopeCoalescesState2AndSingleState1)
{
    std::vector<RecordedActionButtonsPacket> log;
    ActionBarTestPlayer* player = CreateActionBarPlayer(log);
    player->AddSpellForTest(SPELL_BATCH_OLD, PLAYERSPELL_NEW, true);
    player->AddSpellForTest(SPELL_BATCH_NEW, PLAYERSPELL_UNCHANGED, true);

    ASSERT_NE(player->addActionButton(1, SPELL_BATCH_OLD, ACTION_BUTTON_SPELL), nullptr);
    log.clear();

    {
        Player::ActionButtonsBatchScope outer(player);
        {
            Player::ActionButtonsBatchScope inner(player);
            player->SendActionButtons(2);
            player->removeSpell(SPELL_BATCH_OLD, SPEC_MASK_ALL, false);
            player->SendInitialActionButtons();
            player->SendActionButtons(1);
            ASSERT_NE(player->addActionButton(2, SPELL_BATCH_NEW, ACTION_BUTTON_SPELL), nullptr);
        }
        EXPECT_EQ(log.size(), 1u);
    }

    ASSERT_EQ(log.size(), 2u);
    EXPECT_EQ(log[0].state, 2u);
    EXPECT_EQ(log[1].state, 1u);
    EXPECT_EQ(log[1].buttons[1], 0u);
    EXPECT_EQ(log[1].buttons[2], SPELL_BATCH_NEW | (uint32(ACTION_BUTTON_SPELL) << 24));
}

TEST_F(ActionBarPersistenceTest, SendActionButtonsResolvesInactiveRankAndClientReplacement)
{
    std::vector<RecordedActionButtonsPacket> log;
    ActionBarTestPlayer* player = CreateActionBarPlayer(log);
    player->AddSpellForTest(SPELL_RANK_1, PLAYERSPELL_UNCHANGED, false);
    player->AddSpellForTest(SPELL_RANK_2, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_ORIG_CLIENT_SWAP, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_REP_CLIENT_SWAP, PLAYERSPELL_TEMPORARY, true);
    player->AddSpellForTest(SPELL_ORIG_SERVER_ONLY, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_REP_SERVER_ONLY, PLAYERSPELL_TEMPORARY, true);
    player->AddSpellForTest(SPELL_SKULLPIERCER_R1, PLAYERSPELL_UNCHANGED, false);
    player->AddSpellForTest(SPELL_SKULLPIERCER_R2, PLAYERSPELL_UNCHANGED, true);
    ASSERT_EQ(sSpellMgr->GetNextSpellInChain(SPELL_SKULLPIERCER_R1), SPELL_SKULLPIERCER_R2);

    player->SetTemporarySpellReplacements({
        { SPELL_ORIG_CLIENT_SWAP, SPELL_REP_CLIENT_SWAP, true, true },
        { SPELL_ORIG_SERVER_ONLY, SPELL_REP_SERVER_ONLY, true, false }
    });

    constexpr uint32 MACRO_ID = 42;
    ASSERT_NE(player->addActionButton(0, SPELL_RANK_1, ACTION_BUTTON_SPELL), nullptr);
    ASSERT_NE(player->addActionButton(1, SPELL_ORIG_CLIENT_SWAP, ACTION_BUTTON_SPELL), nullptr);
    ASSERT_NE(player->addActionButton(2, SPELL_ORIG_SERVER_ONLY, ACTION_BUTTON_SPELL), nullptr);
    ASSERT_NE(player->addActionButton(3, SPELL_SKULLPIERCER_R1, ACTION_BUTTON_SPELL), nullptr);
    ASSERT_NE(player->addActionButton(4, MACRO_ID, ACTION_BUTTON_MACRO), nullptr);

    log.clear();
    player->SendActionButtons(1);

    ASSERT_EQ(log.size(), 1u);
    EXPECT_EQ(log[0].state, 1u);
    EXPECT_EQ(log[0].buttons[0], SPELL_RANK_2 | (uint32(ACTION_BUTTON_SPELL) << 24));
    EXPECT_EQ(log[0].buttons[1], SPELL_REP_CLIENT_SWAP | (uint32(ACTION_BUTTON_SPELL) << 24));
    EXPECT_EQ(log[0].buttons[2], SPELL_ORIG_SERVER_ONLY | (uint32(ACTION_BUTTON_SPELL) << 24));
    EXPECT_EQ(log[0].buttons[3], SPELL_SKULLPIERCER_R1 | (uint32(ACTION_BUTTON_SPELL) << 24));
    EXPECT_EQ(log[0].buttons[4], MACRO_ID | (uint32(ACTION_BUTTON_MACRO) << 24));
}

TEST_F(ActionBarPersistenceTest, GetSavedActionButtonSpellPicksHighestActiveRankRegardlessOfOrder)
{
    std::vector<RecordedActionButtonsPacket> log;
    ActionBarTestPlayer* player = CreateActionBarPlayer(log);
    player->AddSpellForTest(SPELL_CHAIN_1, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_CHAIN_2, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_CHAIN_3, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_TEMP_SHARED_REP, PLAYERSPELL_TEMPORARY, true);

    player->SetTemporarySpellReplacement(SPELL_CHAIN_3, SPELL_TEMP_SHARED_REP);
    player->SetTemporarySpellReplacement(SPELL_CHAIN_1, SPELL_TEMP_SHARED_REP);

    EXPECT_EQ(player->GetSavedActionButtonSpell(SPELL_TEMP_SHARED_REP), SPELL_CHAIN_3);

    player->SetSpellActiveForTest(SPELL_CHAIN_1, false);
    player->SetTemporarySpellReplacement(SPELL_CHAIN_3, 0);
    player->SetTemporarySpellReplacement(SPELL_CHAIN_1, 0);

    EXPECT_EQ(player->GetSavedActionButtonSpell(SPELL_TEMP_SHARED_REP), SPELL_CHAIN_3);
}

TEST_F(ActionBarPersistenceTest, DeferredActionButtonsSurviveEmptyRemoveAndRestoreOnceLearned)
{
    std::vector<RecordedActionButtonsPacket> log;
    ActionBarTestPlayer* player = CreateActionBarPlayer(log);

    player->SetDeferredActionButtonForTest(5, SPELL_DEFERRED, ACTION_BUTTON_SPELL);
    player->SetDeferredActionButtonForTest(6, SPELL_DEFERRED, ACTION_BUTTON_SPELL);

    player->removeActionButton(5);
    EXPECT_TRUE(player->HasDeferredActionButtonForTest(5));
    EXPECT_FALSE(player->RestoreDeferredActionButtons(false));

    player->AddSpellForTest(SPELL_DEFERRED, PLAYERSPELL_UNCHANGED, true);
    EXPECT_TRUE(player->RestoreDeferredActionButtons(false));
    EXPECT_FALSE(player->HasDeferredActionButtonForTest(5));

    ActionButton const* restored = player->GetActionButton(5);
    ASSERT_NE(restored, nullptr);
    EXPECT_EQ(restored->GetAction(), SPELL_DEFERRED);
    EXPECT_EQ(restored->uState, ACTIONBUTTON_UNCHANGED);

    player->removeActionButton(6);
    player->SetDeferredActionButtonForTest(7, SPELL_BATCH_OLD, ACTION_BUTTON_SPELL);
    player->ClearDeferredActionButtons(true);
    EXPECT_FALSE(player->HasDeferredActionButtonForTest(7));

    ActionButton const* deleted = player->GetRawActionButtonForTest(7);
    ASSERT_NE(deleted, nullptr);
    EXPECT_EQ(deleted->uState, ACTIONBUTTON_DELETED);
}

TEST_F(ActionBarPersistenceTest, ResolveClientActionButtonSpellUnwrapsExpiredAndUpgradedReplacements)
{
    std::vector<RecordedActionButtonsPacket> log;
    ActionBarTestPlayer* player = CreateActionBarPlayer(log);
    player->AddSpellForTest(SPELL_ORIG_CLIENT_SWAP, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_REP_CLIENT_SWAP, PLAYERSPELL_TEMPORARY, true);
    player->AddSpellForTest(SPELL_RANK_1, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_REP_SERVER_ONLY, PLAYERSPELL_TEMPORARY, true);

    player->SetTemporarySpellReplacement(SPELL_ORIG_CLIENT_SWAP, SPELL_REP_CLIENT_SWAP);
    player->SetTemporarySpellReplacement(SPELL_RANK_1, SPELL_REP_SERVER_ONLY);
    player->AddSpellForTest(SPELL_RANK_2, PLAYERSPELL_UNCHANGED, true);
    player->SetSpellActiveForTest(SPELL_RANK_1, false);
    ASSERT_NE(player->addActionButton(1, SPELL_REP_CLIENT_SWAP, ACTION_BUTTON_SPELL), nullptr);
    ASSERT_NE(player->addActionButton(2, SPELL_REP_SERVER_ONLY, ACTION_BUTTON_SPELL), nullptr);

    player->SetTemporarySpellReplacement(SPELL_ORIG_CLIENT_SWAP, 0);
    player->removeSpell(SPELL_REP_CLIENT_SWAP, SPEC_MASK_ALL, true);
    player->SetTemporarySpellReplacement(SPELL_RANK_1, 0);
    player->removeSpell(SPELL_REP_SERVER_ONLY, SPEC_MASK_ALL, true);

    ASSERT_NE(player->GetActionButton(1), nullptr);
    EXPECT_EQ(player->GetActionButton(1)->GetAction(), SPELL_REP_CLIENT_SWAP);
    ASSERT_NE(player->GetActionButton(2), nullptr);
    EXPECT_EQ(player->GetActionButton(2)->GetAction(), SPELL_REP_SERVER_ONLY);

    log.clear();
    player->SendActionButtons(1);
    ASSERT_EQ(log.size(), 1u);
    EXPECT_EQ(log[0].buttons[1], SPELL_ORIG_CLIENT_SWAP | (uint32(ACTION_BUTTON_SPELL) << 24));
    EXPECT_EQ(log[0].buttons[2], SPELL_RANK_2 | (uint32(ACTION_BUTTON_SPELL) << 24));

    player->AddSpellForTest(SPELL_REP_UPGRADED, PLAYERSPELL_TEMPORARY, true);
    player->SetTemporarySpellReplacement(SPELL_ORIG_CLIENT_SWAP, SPELL_REP_UPGRADED);

    log.clear();
    player->SendActionButtons(1);
    ASSERT_EQ(log.size(), 1u);
    EXPECT_EQ(log[0].buttons[1], SPELL_REP_UPGRADED | (uint32(ACTION_BUTTON_SPELL) << 24));
}

TEST_F(ActionBarPersistenceTest, GetSavedActionButtonSpellPrefersLiveReplacementOverStaleOrigin)
{
    std::vector<RecordedActionButtonsPacket> log;
    ActionBarTestPlayer* player = CreateActionBarPlayer(log);
    player->AddSpellForTest(SPELL_ORIG_CLIENT_SWAP, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_ORIG_SERVER_ONLY, PLAYERSPELL_UNCHANGED, true);
    player->AddSpellForTest(SPELL_TEMP_SHARED_REP, PLAYERSPELL_TEMPORARY, true);

    player->SetTemporarySpellReplacement(SPELL_ORIG_CLIENT_SWAP, SPELL_TEMP_SHARED_REP);
    player->SetTemporarySpellReplacement(SPELL_ORIG_CLIENT_SWAP, 0);

    player->SetTemporarySpellReplacements({
        { SPELL_ORIG_SERVER_ONLY, SPELL_TEMP_SHARED_REP, true, false }
    });

    EXPECT_EQ(player->GetSavedActionButtonSpell(SPELL_TEMP_SHARED_REP), SPELL_ORIG_SERVER_ONLY);
}

TEST_F(ActionBarPersistenceTest, DeferredActionButtonsFinalizeMarksUnresolvableDeleted)
{
    std::vector<RecordedActionButtonsPacket> log;
    ActionBarTestPlayer* player = CreateActionBarPlayer(log);
    player->AddSpellForTest(SPELL_DEFERRED, PLAYERSPELL_UNCHANGED, true);

    player->SetDeferredActionButtonForTest(8, SPELL_BATCH_OLD, ACTION_BUTTON_SPELL);
    player->SetDeferredActionButtonForTest(9, SPELL_DEFERRED, ACTION_BUTTON_SPELL);
    player->SetDeferActionButtonFinalization(true);
    EXPECT_EQ(player->GetDeferredActionButtonPacked(8), SPELL_BATCH_OLD | (uint32(ACTION_BUTTON_SPELL) << 24));

    EXPECT_TRUE(player->RestoreDeferredActionButtons(true));
    EXPECT_FALSE(player->IsActionButtonFinalizationDeferred());
    EXPECT_EQ(player->GetDeferredActionButtonPacked(8), 0u);
    EXPECT_FALSE(player->HasDeferredActionButtonForTest(9));
    ActionButton const* live = player->GetActionButton(9);
    ASSERT_NE(live, nullptr);
    EXPECT_EQ(live->GetAction(), SPELL_DEFERRED);

    EXPECT_FALSE(player->HasDeferredActionButtonForTest(8));
    ActionButton const* deleted = player->GetRawActionButtonForTest(8);
    ASSERT_NE(deleted, nullptr);
    EXPECT_EQ(deleted->uState, ACTIONBUTTON_DELETED);

    player->AddSpellForTest(SPELL_BATCH_OLD, PLAYERSPELL_UNCHANGED, true);
    EXPECT_FALSE(player->RestoreDeferredActionButtons(false));
    EXPECT_EQ(player->GetActionButton(8), nullptr);
}
