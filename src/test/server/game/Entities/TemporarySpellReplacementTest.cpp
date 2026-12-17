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

#include "IntegrationTestFixture.h"
#include "Opcodes.h"
#include "WorldPacket.h"
#include <array>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
class ReplacementTestPlayer : public TestPlayer
{
public:
    using TestPlayer::TestPlayer;

    void AddActiveSpellForTest(uint32 spellId)
    {
        auto* spell = new PlayerSpell{};
        spell->State = PLAYERSPELL_UNCHANGED;
        spell->Active = true;
        spell->specMask = GetActiveSpecMask();
        m_spells[spellId] = spell;
    }

    void SetSpellActiveForTest(uint32 spellId, bool active)
    {
        auto itr = m_spells.find(spellId);
        if (itr != m_spells.end())
            itr->second->Active = active;
    }
};

struct RecordedPackets
{
    std::vector<std::pair<uint32, uint32>> superseded;
    std::vector<uint32> learned;
    std::vector<std::pair<uint32, uint8>> removed;
    std::vector<uint32> initialSpells;

    void Clear()
    {
        superseded.clear();
        learned.clear();
        removed.clear();
        initialSpells.clear();
    }

    void Observe(WorldPacket const& packet)
    {
        WorldPacket copy(packet);
        switch (packet.GetOpcode())
        {
            case SMSG_SUPERCEDED_SPELL:
            {
                uint32 prev = 0;
                uint32 next = 0;
                copy >> prev >> next;
                superseded.emplace_back(prev, next);
                break;
            }
            case SMSG_LEARNED_SPELL:
            {
                uint32 spellId = 0;
                copy >> spellId;
                learned.push_back(spellId);
                break;
            }
            case SMSG_REMOVED_SPELL:
            {
                uint32 spellId = 0;
                uint8 flags = 1;
                copy >> spellId;
                if (copy.rpos() < copy.size())
                    copy >> flags;
                removed.emplace_back(spellId, flags);
                break;
            }
            case SMSG_INITIAL_SPELLS:
            {
                initialSpells.clear();
                uint8 spec = 0;
                uint16 count = 0;
                copy >> spec >> count;
                for (uint16 i = 0; i < count; ++i)
                {
                    uint32 spellId = 0;
                    uint16 slot = 0;
                    copy >> spellId >> slot;
                    initialSpells.push_back(spellId);
                }
                break;
            }
            default:
                break;
        }
    }
};

class TemporarySpellReplacementTest : public IntegrationTestFixture
{
protected:
    void TearDown() override
    {
        for (ReplacementTestPlayer* player : _ownedPlayers)
        {
            if (player->GetSession())
                player->GetSession()->SetSocketlessPacketObserver(nullptr);
            if (player->IsInWorld())
                player->RemoveFromWorld();
        }
        _ownedPlayers.clear();
        IntegrationTestFixture::TearDown();
    }

    ReplacementTestPlayer* CreateReplacementPlayer(RecordedPackets& log)
    {
        ObjectGuid::LowType const guidLow = ++_guid;
        auto* session = new WorldSession(guidLow, "ReplTestPlayer", 0, nullptr, SEC_PLAYER,
            EXPANSION_WRATH_OF_THE_LICH_KING, 0, LOCALE_enUS, 0, false, false, 0, true);
        session->InitRBACDataForTest();
        session->SetSocketlessPacketObserver([&log](WorldPacket const& packet)
        {
            log.Observe(packet);
        });

        auto* player = new ReplacementTestPlayer(session);
        player->ForceInitValues(guidLow);
        session->SetPlayer(player);
        player->SetSession(session);
        player->SetMap(GetTestMap());
        player->AddToWorld();
        _ownedPlayers.push_back(player);
        return player;
    }

private:
    ObjectGuid::LowType _guid = 100;
    std::vector<ReplacementTestPlayer*> _ownedPlayers;
};

constexpr std::array<uint32, 8> REAP_RANKS = {
    500357, 504056, 504057, 504058, 504557, 505151, 573302, 573303
};
constexpr uint32 SPELL_THRESH = 505170;
constexpr uint32 SPELL_BLOODSHATTER = 505326;
constexpr std::array<uint32, 6> PRIMORDIAL_BLAST_RANKS = {
    800732, 502823, 502824, 502825, 502826, 502827
};
constexpr uint32 SPELL_RUNIC_OBLITERATION = 805794;
}

TEST_F(TemporarySpellReplacementTest, BatchDeduplicatesIdenticalMultiRankTransitions)
{
    RecordedPackets log;
    ReplacementTestPlayer* player = CreateReplacementPlayer(log);
    for (uint32 rank : REAP_RANKS)
        player->AddActiveSpellForTest(rank);
    player->AddActiveSpellForTest(SPELL_THRESH);
    player->AddActiveSpellForTest(SPELL_BLOODSHATTER);

    std::vector<Player::TemporarySpellReplacementChange> toThresh;
    for (uint32 rank : REAP_RANKS)
        toThresh.push_back({ rank, SPELL_THRESH, true, true });
    player->SetTemporarySpellReplacements(toThresh);

    log.Clear();

    std::vector<Player::TemporarySpellReplacementChange> toBloodshatter;
    for (uint32 rank : REAP_RANKS)
        toBloodshatter.push_back({ rank, SPELL_BLOODSHATTER, true, true });
    player->SetTemporarySpellReplacements(toBloodshatter);

    ASSERT_EQ(log.superseded.size(), 1u);
    EXPECT_EQ(log.superseded[0], std::make_pair(SPELL_THRESH, SPELL_BLOODSHATTER));
    EXPECT_TRUE(log.learned.empty());
    EXPECT_TRUE(log.removed.empty());
}

TEST_F(TemporarySpellReplacementTest, ServerOnlyLowerRanksKeepClientSpellbookAndInitialSpellsClean)
{
    RecordedPackets log;
    ReplacementTestPlayer* player = CreateReplacementPlayer(log);
    for (uint32 rank : REAP_RANKS)
        player->AddActiveSpellForTest(rank);
    player->AddActiveSpellForTest(SPELL_THRESH);

    std::vector<Player::TemporarySpellReplacementChange> applyBatch;
    for (uint32 rank : REAP_RANKS)
        applyBatch.push_back({ rank, SPELL_THRESH, true, rank == REAP_RANKS.back() });
    player->SetTemporarySpellReplacements(applyBatch);

    ASSERT_EQ(log.superseded.size(), 1u);
    EXPECT_EQ(log.superseded[0], std::make_pair(REAP_RANKS.back(), SPELL_THRESH));
    EXPECT_TRUE(log.learned.empty());
    EXPECT_TRUE(log.removed.empty());

    for (std::size_t i = 0; i < REAP_RANKS.size(); ++i)
    {
        uint32 const rank = REAP_RANKS[i];
        bool const isTop = (i + 1 == REAP_RANKS.size());
        EXPECT_EQ(player->GetTemporarySpellReplacement(rank), SPELL_THRESH);
        EXPECT_EQ(player->IsTemporarySpellReplacementServerOnly(rank), !isTop);
        EXPECT_EQ(player->GetClientShownSupersededSpell(rank), isTop ? SPELL_THRESH : rank);
    }

    log.Clear();
    player->SendInitialSpells();

    std::unordered_map<uint32, uint32> counts;
    for (uint32 spellId : log.initialSpells)
        ++counts[spellId];
    for (std::size_t i = 0; i + 1 < REAP_RANKS.size(); ++i)
        EXPECT_EQ(counts[REAP_RANKS[i]], 1u);
    EXPECT_EQ(counts[REAP_RANKS.back()], 0u);
    EXPECT_EQ(counts[SPELL_THRESH], 1u);

    log.Clear();
    std::vector<Player::TemporarySpellReplacementChange> clearBatch;
    for (uint32 rank : REAP_RANKS)
        clearBatch.push_back({ rank, 0, true, true });
    player->SetTemporarySpellReplacements(clearBatch);

    ASSERT_EQ(log.superseded.size(), 1u);
    EXPECT_EQ(log.superseded[0], std::make_pair(SPELL_THRESH, REAP_RANKS.back()));
    EXPECT_TRUE(log.learned.empty());
    EXPECT_TRUE(log.removed.empty());
    for (uint32 rank : REAP_RANKS)
    {
        EXPECT_FALSE(player->IsTemporarySpellReplacementServerOnly(rank));
        EXPECT_EQ(player->GetTemporarySpellReplacement(rank), rank);
    }
}

TEST_F(TemporarySpellReplacementTest, RankUpDuringActiveProcPreservesStandInInBothOrders)
{
    constexpr uint32 rank10 = 573446;
    constexpr uint32 rank11 = 573447;
    constexpr uint32 surgingSlash = 803736;

    auto runCase = [&](bool reverseOrder)
    {
        RecordedPackets log;
        ReplacementTestPlayer* player = CreateReplacementPlayer(log);
        player->AddActiveSpellForTest(rank10);
        player->AddActiveSpellForTest(rank11);
        player->AddActiveSpellForTest(surgingSlash);

        std::set<uint32> clientSpells = { rank10, rank11 };
        auto applyObserved = [&](std::vector<Player::TemporarySpellReplacementChange> const& changes)
        {
            std::size_t const startSup = log.superseded.size();
            std::size_t const startLrn = log.learned.size();
            std::size_t const startRem = log.removed.size();
            player->SetTemporarySpellReplacements(changes);
            for (std::size_t i = startRem; i < log.removed.size(); ++i)
                clientSpells.erase(log.removed[i].first);
            for (std::size_t i = startSup; i < log.superseded.size(); ++i)
            {
                clientSpells.erase(log.superseded[i].first);
                clientSpells.insert(log.superseded[i].second);
            }
            for (std::size_t i = startLrn; i < log.learned.size(); ++i)
                clientSpells.insert(log.learned[i]);
        };

        applyObserved({ { rank10, surgingSlash, true, true } });
        EXPECT_EQ(clientSpells, (std::set<uint32>{ surgingSlash, rank11 }));

        log.Clear();
        std::vector<Player::TemporarySpellReplacementChange> rankUpBatch = reverseOrder
            ? std::vector<Player::TemporarySpellReplacementChange>{
                { rank11, surgingSlash, true, true },
                { rank10, surgingSlash, true, false } }
            : std::vector<Player::TemporarySpellReplacementChange>{
                { rank10, surgingSlash, true, false },
                { rank11, surgingSlash, true, true } };
        applyObserved(rankUpBatch);

        EXPECT_EQ(clientSpells, (std::set<uint32>{ rank10, surgingSlash }));
        EXPECT_EQ(player->GetTemporarySpellReplacement(rank10), surgingSlash);
        EXPECT_TRUE(player->IsTemporarySpellReplacementServerOnly(rank10));
        EXPECT_EQ(player->GetTemporarySpellReplacement(rank11), surgingSlash);
        EXPECT_FALSE(player->IsTemporarySpellReplacementServerOnly(rank11));
        if (!reverseOrder)
        {
            ASSERT_EQ(log.superseded.size(), 2u);
            EXPECT_EQ(log.superseded[0], std::make_pair(surgingSlash, rank10));
            EXPECT_EQ(log.superseded[1], std::make_pair(rank11, surgingSlash));
            EXPECT_TRUE(log.learned.empty());
            EXPECT_TRUE(log.removed.empty());
        }
        player->GetSession()->SetSocketlessPacketObserver(nullptr);
    };

    runCase(false);
    runCase(true);
}

TEST_F(TemporarySpellReplacementTest, SingularClearOfServerOnlyRankEmitsNoPackets)
{
    RecordedPackets log;
    ReplacementTestPlayer* player = CreateReplacementPlayer(log);
    player->AddActiveSpellForTest(REAP_RANKS[0]);
    player->AddActiveSpellForTest(REAP_RANKS.back());
    player->AddActiveSpellForTest(SPELL_THRESH);

    player->SetTemporarySpellReplacements({
        { REAP_RANKS[0], SPELL_THRESH, true, false },
        { REAP_RANKS.back(), SPELL_THRESH, true, true }
    });

    log.Clear();
    player->SetTemporarySpellReplacement(REAP_RANKS[0], 0);

    EXPECT_TRUE(log.superseded.empty());
    EXPECT_TRUE(log.learned.empty());
    EXPECT_TRUE(log.removed.empty());
    EXPECT_FALSE(player->IsTemporarySpellReplacementServerOnly(REAP_RANKS[0]));
    EXPECT_EQ(player->GetTemporarySpellReplacement(REAP_RANKS[0]), REAP_RANKS[0]);
    EXPECT_EQ(player->GetTemporarySpellReplacement(REAP_RANKS.back()), SPELL_THRESH);
    EXPECT_EQ(player->GetClientShownSupersededSpell(REAP_RANKS.back()), SPELL_THRESH);
}

TEST_F(TemporarySpellReplacementTest, RejectedSingularUpdatePreservesServerOnlyState)
{
    RecordedPackets log;
    ReplacementTestPlayer* player = CreateReplacementPlayer(log);
    player->AddActiveSpellForTest(REAP_RANKS[0]);
    player->AddActiveSpellForTest(SPELL_THRESH);

    player->SetTemporarySpellReplacements({ { REAP_RANKS[0], SPELL_THRESH, true, false } });
    ASSERT_TRUE(player->IsTemporarySpellReplacementServerOnly(REAP_RANKS[0]));

    log.Clear();
    player->SetTemporarySpellReplacement(REAP_RANKS[0], 999999);

    EXPECT_TRUE(log.superseded.empty());
    EXPECT_TRUE(log.learned.empty());
    EXPECT_TRUE(log.removed.empty());
    EXPECT_TRUE(player->IsTemporarySpellReplacementServerOnly(REAP_RANKS[0]));
    EXPECT_EQ(player->GetTemporarySpellReplacement(REAP_RANKS[0]), SPELL_THRESH);
}

TEST_F(TemporarySpellReplacementTest, DeactivatedNonStackableReplacementRankSupersedesOnceWithoutDuplicateLearn)
{
    constexpr uint32 flamesOfXoroth = 801059;
    constexpr uint32 warbringerR1 = 802581;
    constexpr uint32 warbringerR2 = 802582;

    RecordedPackets log;
    ReplacementTestPlayer* player = CreateReplacementPlayer(log);
    player->AddActiveSpellForTest(flamesOfXoroth);
    player->AddActiveSpellForTest(warbringerR1);

    player->SetTemporarySpellReplacements({ { flamesOfXoroth, warbringerR1, true, true } });

    log.Clear();
    player->AddActiveSpellForTest(warbringerR2);
    player->SetSpellActiveForTest(warbringerR1, false);
    player->SetTemporarySpellReplacements({ { flamesOfXoroth, warbringerR2, true, true } });

    ASSERT_EQ(log.superseded.size(), 1u);
    EXPECT_EQ(log.superseded[0], std::make_pair(warbringerR1, warbringerR2));
    EXPECT_TRUE(log.learned.empty());
    EXPECT_TRUE(log.removed.empty());
    EXPECT_EQ(player->GetTemporarySpellReplacement(flamesOfXoroth), warbringerR2);
}

TEST_F(TemporarySpellReplacementTest, CastAsSendsLowerRankRequestsToTheTopRankWhileTheReplacementStands)
{
    RecordedPackets log;
    ReplacementTestPlayer* player = CreateReplacementPlayer(log);
    for (uint32 rank : PRIMORDIAL_BLAST_RANKS)
        player->AddActiveSpellForTest(rank);
    player->AddActiveSpellForTest(SPELL_RUNIC_OBLITERATION);
    uint32 const top = PRIMORDIAL_BLAST_RANKS.back();
    uint32 const lower = PRIMORDIAL_BLAST_RANKS[4];

    std::vector<Player::TemporarySpellReplacementChange> applyBatch;
    for (uint32 rank : PRIMORDIAL_BLAST_RANKS)
        applyBatch.push_back({ rank, SPELL_RUNIC_OBLITERATION, false, rank == top, rank == top ? 0 : top });
    player->SetTemporarySpellReplacements(applyBatch);

    for (uint32 rank : PRIMORDIAL_BLAST_RANKS)
    {
        EXPECT_EQ(player->GetTemporarySpellReplacement(rank), SPELL_RUNIC_OBLITERATION);
        EXPECT_EQ(player->GetCastReplacement(rank), top);
    }
    EXPECT_EQ(player->GetCastReplacement(SPELL_RUNIC_OBLITERATION), SPELL_RUNIC_OBLITERATION);

    player->SetSpellActiveForTest(top, false);
    EXPECT_EQ(player->GetCastReplacement(lower), lower);
    player->SetSpellActiveForTest(top, true);

    player->SetTemporarySpellReplacement(lower, 0);
    EXPECT_EQ(player->GetCastReplacement(lower), lower);

    std::vector<Player::TemporarySpellReplacementChange> redirectBatch;
    for (uint32 rank : PRIMORDIAL_BLAST_RANKS)
        redirectBatch.push_back({ rank, SPELL_RUNIC_OBLITERATION, true, rank == top });
    player->SetTemporarySpellReplacements(redirectBatch);
    for (uint32 rank : PRIMORDIAL_BLAST_RANKS)
        EXPECT_EQ(player->GetCastReplacement(rank), SPELL_RUNIC_OBLITERATION);

    player->SetTemporarySpellReplacements(applyBatch);
    std::vector<Player::TemporarySpellReplacementChange> clearBatch;
    for (uint32 rank : PRIMORDIAL_BLAST_RANKS)
        clearBatch.push_back({ rank, 0, true, true });
    player->SetTemporarySpellReplacements(clearBatch);
    for (uint32 rank : PRIMORDIAL_BLAST_RANKS)
        EXPECT_EQ(player->GetCastReplacement(rank), rank);
}
