#include "../../../modules/mod-hero-call-board/src/HeroCallBoardPvpChallengesPolicy.h"
#include <bit>
#include <cassert>
#include <iostream>
#include <string_view>

namespace
{
using namespace CallboardPvp;

void MatchKillsExcludeSkirmishOneVersusOneAndWargames()
{
    assert(!MatchKillCounts({ true, 1, false, false }, true, true));
    assert(MatchKillCounts({ true, 1, true, false }, true, true));
    assert(MatchKillCounts({ true, 2, false, false }, true, true));
    assert(MatchKillCounts({ false, 0, false, false }, true, true));
    assert(!MatchKillCounts({ false, 0, false, true }, true, true));
    assert(!MatchKillCounts({ false, 0, false, false }, true, false));
    assert(!MatchKillCounts({ false, 0, false, false }, false, true));
}

void ArenaCreditsMatchTheLiveProvingGroundsQuests()
{
    assert(ArenaParticipationCredit({ true, 1, true, false }) == 890002);
    assert(ArenaParticipationCredit({ true, 2, true, false }) == 890003);
    assert(ArenaParticipationCredit({ true, 2, false, false }) == 80417);
    assert(ArenaParticipationCredit({ true, 3, false, false }) == 80418);
    assert(ArenaParticipationCredit({ true, 3, true, false }) == 0);
    assert(ArenaParticipationCredit({ true, 1, false, false }) == 0);
    assert(ArenaParticipationCredit({ true, 2, false, true }) == 0);
    assert(ArenaParticipationCredit({ false, 0, false, false }) == 0);
}

void WinStreakGrowsOnlyOnWins()
{
    assert(NextWinStreak(2, MatchOutcome::Won) == 3);
    assert(NextWinStreak(2, MatchOutcome::Lost) == 0);
    assert(NextWinStreak(2, MatchOutcome::LeftEarly) == 0);
    assert(NextWinStreak(0, MatchOutcome::Won) == 1);
}

void ClassSetCountsEachClassOnce()
{
    std::uint32_t mask = 0;
    mask = AddClass(mask, 1);
    mask = AddClass(mask, 1);
    mask = AddClass(mask, 4);
    assert(std::popcount(mask) == 2);
    assert(HasClass(mask, 1));
    assert(HasClass(mask, 4));
    assert(!HasClass(mask, 2));
    assert(AddClass(0, 0) == 0);
    assert(AddClass(0, 33) == 0);
    assert(HasClass(AddClass(0, 32), 32));
}

void LedgerCreditsEachVictimOncePerDay()
{
    VictimLedger ledger;
    std::uint64_t const player = VictimKey(false, 7, 100);
    std::uint64_t const alt = VictimKey(false, 7, 200);
    std::uint64_t const bot = VictimKey(true, 7, 7);
    assert(player == alt);
    assert(player != bot);
    assert(ledger.TryCredit(player, 10));
    assert(!ledger.TryCredit(alt, 10));
    assert(ledger.TryCredit(bot, 10));
    assert(!ledger.TryCredit(bot, 10));
    assert(ledger.TryCredit(player, 11));
}

void StoredKeysKeepBotsApartFromAccounts()
{
    assert(StoredKey(VictimKey(false, 7, 7)) == 7);
    assert(StoredKey(VictimKey(true, 0, 7)) == (0x80000000u | 7));
    assert(StoredKey(VictimKey(false, 7, 7)) != StoredKey(VictimKey(true, 0, 7)));
}

void HighRiskKillsNeedBothRulesetsOpenWorldAndHonor()
{
    assert(HighRiskKillCounts(true, true, true, true, false));
    assert(!HighRiskKillCounts(false, true, true, true, false));
    assert(!HighRiskKillCounts(true, false, true, true, false));
    assert(!HighRiskKillCounts(true, true, false, true, false));
    assert(!HighRiskKillCounts(true, true, true, false, false));
    assert(!HighRiskKillCounts(true, true, true, true, true));
}

void VictimSlotsHoldFiveDistinctVictims()
{
    VictimSlots slots;
    for (std::uint32_t key = 1; key <= 5; ++key)
        assert(slots.Add(key));
    assert(slots.count == 5);
    assert(!slots.Add(3));
    assert(!slots.Add(6));
    slots.Clear();
    assert(slots.count == 0);
    assert(slots.Add(3));
    assert(!slots.Add(3));
    assert(!slots.Add(0));
}

void SettingsSourceSurvivesDisabledPlayerSettings()
{
    assert(std::string_view(SETTING_SOURCE).starts_with("core."));
}
}

int main()
{
    MatchKillsExcludeSkirmishOneVersusOneAndWargames();
    ArenaCreditsMatchTheLiveProvingGroundsQuests();
    WinStreakGrowsOnlyOnWins();
    ClassSetCountsEachClassOnce();
    LedgerCreditsEachVictimOncePerDay();
    StoredKeysKeepBotsApartFromAccounts();
    HighRiskKillsNeedBothRulesetsOpenWorldAndHonor();
    VictimSlotsHoldFiveDistinctVictims();
    SettingsSourceSurvivesDisabledPlayerSettings();
    std::cout << "callboard pvp challenge policy: ok\n";
    return 0;
}
