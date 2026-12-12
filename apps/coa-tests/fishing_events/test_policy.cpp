#include "../../../src/server/coa/CoAFishingEventsPolicy.h"
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace CoAFishingEventsPolicy;

namespace
{
EventRow Row(EventType type, std::uint32_t entry, std::uint32_t weight = 1)
{
    return EventRow{ type, entry, weight, 60 };
}

void SelectRowsPrefersArea()
{
    std::unordered_map<std::uint32_t, std::vector<EventRow>> rows;
    rows[87] = { Row(EventType::GiantFish, 6295) };
    rows[12] = { Row(EventType::HostilePull, 735) };
    std::vector<EventRow> const* selected = SelectRows(rows, 87, 12);
    assert(selected);
    assert(selected->size() == 1);
    assert(selected->front().entry == 6295);
}

void SelectRowsFallsBackToZone()
{
    std::unordered_map<std::uint32_t, std::vector<EventRow>> rows;
    rows[12] = { Row(EventType::HostilePull, 735) };
    std::vector<EventRow> const* selected = SelectRows(rows, 87, 12);
    assert(selected);
    assert(selected->front().entry == 735);
    rows[87] = {};
    assert(SelectRows(rows, 87, 12) == selected);
    std::unordered_map<std::uint32_t, std::vector<EventRow>> empty;
    assert(SelectRows(empty, 87, 12) == nullptr);
}

void SelectRowsDoesNotMerge()
{
    std::unordered_map<std::uint32_t, std::vector<EventRow>> rows;
    rows[87] = { Row(EventType::GiantFish, 6295) };
    rows[12] = { Row(EventType::HostilePull, 735) };
    std::vector<EventRow> const* selected = SelectRows(rows, 87, 12);
    assert(selected->size() == 1);
    assert(selected->front().type == EventType::GiantFish);
}

void FilterBySkillGatesHostileOnly()
{
    std::vector<EventRow> const rows = { Row(EventType::GiantFish, 6295), Row(EventType::HostilePull, 735),
        Row(EventType::RarePool, 180248) };
    std::vector<EventRow> const gated = FilterBySkill(rows, 74, 75);
    assert(gated.size() == 2);
    assert(gated[0].type == EventType::GiantFish);
    assert(gated[1].type == EventType::RarePool);
    assert(FilterBySkill(rows, 75, 75).size() == 3);
    assert(FilterBySkill(rows, 1, -70).size() == 3);
}

void PickEventReturnsNothingWhenAllFiltered()
{
    std::vector<EventRow> const rows = { Row(EventType::HostilePull, 735) };
    assert(!PickEvent(FilterBySkill(rows, 1, 300), 0));
    assert(!PickEvent({}, 7));
    assert(!PickEvent({ Row(EventType::GiantFish, 6295, 0) }, 0));
}

void PickEventWeights()
{
    std::vector<EventRow> const rows = { Row(EventType::GiantFish, 1, 1), Row(EventType::GiantFish, 2, 0),
        Row(EventType::GiantFish, 3, 3) };
    assert(PickEvent(rows, 0)->entry == 1);
    assert(PickEvent(rows, 1)->entry == 3);
    assert(PickEvent(rows, 3)->entry == 3);
    assert(PickEvent(rows, 4)->entry == 1);
    for (std::uint64_t roll = 0; roll < 40; ++roll)
        assert(PickEvent(rows, roll)->entry != 2);
}

void PickEventHandlesMaxWeights()
{
    std::uint32_t const max = std::numeric_limits<std::uint32_t>::max();
    std::vector<EventRow> const rows = { Row(EventType::GiantFish, 1, max), Row(EventType::GiantFish, 2, max) };
    assert(PickEvent(rows, max - 1)->entry == 1);
    assert(PickEvent(rows, max)->entry == 2);
    assert(PickEvent(rows, std::uint64_t(max) * 2 - 1)->entry == 2);
}

void CooldownRules()
{
    assert(CooldownElapsed(100, 101, 0));
    assert(!CooldownElapsed(100, 101, 60));
    assert(!CooldownElapsed(100, 100, 60));
    assert(!CooldownElapsed(100, 50, 60));
    assert(CooldownElapsed(110, 50, 60));
}

void RollHitsRules()
{
    assert(!RollHits(0.0f, 0.0f));
    assert(RollHits(100.0f, 99.99f));
    assert(RollHits(5.0f, 4.99f));
    assert(!RollHits(5.0f, 5.0f));
}

void ResolveLootOwnerRules()
{
    assert(ResolveLootOwner(87, 12, false, true) == 12);
    assert(ResolveLootOwner(87, 12, true, true) == 87);
    assert(ResolveLootOwner(87, 12, false, false) == 1);
    assert(ResolveLootOwner(12, 0, true, false) == 12);
}

void FilterGiantFishDropsFishTheCatchAreaLacks()
{
    std::vector<EventRow> rows = { Row(EventType::GiantFish, 6295), Row(EventType::GiantFish, 6256),
        Row(EventType::HostilePull, 735), Row(EventType::RarePool, 180248) };
    std::vector<EventRow> allowed = FilterGiantFish(rows, [](std::uint32_t item) { return item == 6295; });
    assert(allowed.size() == 3);
    assert(allowed[0].entry == 6295);
    assert(allowed[1].entry == 735);
    assert(allowed[2].entry == 180248);
    assert(!PickEvent(FilterGiantFish({ Row(EventType::GiantFish, 6256) }, [](std::uint32_t) { return false; }), 0));
}

void ArmedEventIsSingleUse()
{
    PlayerEventState state;
    assert(!state.TakeArmed(7));
    assert(!state.IsArmed(7));
    state.Arm(7, Row(EventType::HostilePull, 735));
    assert(state.IsArmed(7));
    assert(!state.IsArmed(8));
    std::optional<EventRow> armed = state.TakeArmed(7);
    assert(armed && armed->entry == 735);
    assert(!state.IsArmed(7));
    assert(!state.TakeArmed(7));
}

void LogoutKeepsARunningCooldown()
{
    PlayerEventState state;
    state.Record(7, 1000);
    state.Arm(7, Row(EventType::RarePool, 180248));
    state.Logout(7, 1030, 60);
    assert(!state.TakeArmed(7));
    assert(!state.IsReady(7, 1030, 60));
    assert(state.IsReady(7, 1060, 60));
    assert(state.IsReady(8, 1030, 60));
}

void LogoutForgetsAnElapsedCooldown()
{
    PlayerEventState state;
    state.Record(7, 1000);
    state.Logout(7, 1060, 60);
    assert(state.TrackedPlayers() == 0);
    state.Record(7, 1000);
    state.Logout(7, 1000, 0);
    assert(state.TrackedPlayers() == 0);
}

EventRow ContestRow(EventType type, std::uint32_t entry, std::uint16_t gameEvent)
{
    EventRow row = Row(type, entry);
    row.gameEvent = gameEvent;
    return row;
}

void FilterByContestKeepsNormalRowsOutsideEvents()
{
    auto const none = [](std::uint16_t) { return false; };
    std::vector<EventRow> const rows = { Row(EventType::GiantFish, 6364), ContestRow(EventType::GiantFish, 6364, 15) };
    std::vector<EventRow> const allowed = FilterByContest(rows, none);
    assert(allowed.size() == 1);
    assert(allowed.front().gameEvent == 0);
    assert(!HasActiveContest(rows, none));
    assert(FilterByContest(std::vector<EventRow>{ ContestRow(EventType::RarePool, 180684, 15) }, none).empty());
}

void FilterByContestUsesOnlyActiveContestRows()
{
    auto const stranglethorn = [](std::uint16_t event) { return event == 15; };
    std::vector<EventRow> const rows = { Row(EventType::GiantFish, 6364), ContestRow(EventType::GiantFish, 6364, 15),
        ContestRow(EventType::HostilePull, 1150, 15), ContestRow(EventType::RarePool, 180684, 64) };
    assert(HasActiveContest(rows, stranglethorn));
    std::vector<EventRow> const allowed = FilterByContest(rows, stranglethorn);
    assert(allowed.size() == 2);
    for (EventRow const& row : allowed)
        assert(row.gameEvent == 15);
}

void EffectiveChanceRules()
{
    assert(EffectiveChance(5.0f, 0.0f, true) == 5.0f);
    assert(EffectiveChance(5.0f, 40.0f, true) == 40.0f);
    assert(EffectiveChance(5.0f, 40.0f, false) == 5.0f);
    assert(EffectiveChance(5.0f, 0.0f, false) == 5.0f);
}

void PityDueRules()
{
    std::uint32_t const max = std::numeric_limits<std::uint32_t>::max();
    assert(!PityDue(0, 0));
    assert(!PityDue(max, 0));
    assert(!PityDue(0, 3));
    assert(!PityDue(1, 3));
    assert(PityDue(2, 3));
    assert(PityDue(9, 3));
    assert(PityDue(0, 1));
    assert(PityDue(max, max));
}

void MissesCountAndResetOnEvent()
{
    PlayerEventState state;
    assert(state.CatchesWithoutEvent(7) == 0);
    state.CountMiss(7);
    state.CountMiss(7);
    assert(state.CatchesWithoutEvent(7) == 2);
    assert(state.CatchesWithoutEvent(8) == 0);
    state.Record(7, 1000);
    assert(state.CatchesWithoutEvent(7) == 0);
}

void MissesSaturate()
{
    std::uint32_t const max = std::numeric_limits<std::uint32_t>::max();
    assert(NextMissCount(0) == 1);
    assert(NextMissCount(max - 1) == max);
    assert(NextMissCount(max) == max);
}

void LogoutForgetsMisses()
{
    PlayerEventState state;
    state.CountMiss(7);
    assert(state.TrackedPlayers() == 1);
    state.Logout(7, 1000, 60);
    assert(state.CatchesWithoutEvent(7) == 0);
    assert(state.TrackedPlayers() == 0);
}

void PruneKeepsUnexpiredLogoutRecords()
{
    PlayerEventState state;
    state.Record(7, 1000);
    state.Record(8, 1030);
    state.Record(9, 1000);
    state.Logout(7, 1030, 60);
    state.Logout(8, 1030, 60);
    state.PruneLoggedOut(1060, 60);
    assert(state.TrackedPlayers() == 2);
    assert(state.IsReady(7, 1060, 120));
    assert(!state.IsReady(8, 1060, 60));
    assert(!state.IsReady(9, 1060, 120));
    state.PruneLoggedOut(1090, 60);
    assert(state.TrackedPlayers() == 1);
}

void IsValidEventTypeRules()
{
    assert(IsValidEventType(0));
    assert(IsValidEventType(1));
    assert(IsValidEventType(2));
    assert(!IsValidEventType(3));
}

void ChooseRewardSplitsBothByRoll()
{
    EventRow const row{ EventType::GiantFish, 6295, 1, 0, 2, 25 };
    std::optional<Reward> const even = ChooseReward(row, 0);
    assert(even && even->currency == Currency::Tokens && even->amount == 2);
    std::optional<Reward> const odd = ChooseReward(row, 1);
    assert(odd && odd->currency == Currency::Runes && odd->amount == 25);
}

void ChooseRewardUsesTheOnlySetColumn()
{
    std::optional<Reward> const runes = ChooseReward(EventRow{ EventType::RarePool, 1, 1, 60, 0, 40 }, 0);
    assert(runes && runes->currency == Currency::Runes && runes->amount == 40);
    std::optional<Reward> const tokens = ChooseReward(EventRow{ EventType::RarePool, 1, 1, 60, 4, 0 }, 1);
    assert(tokens && tokens->currency == Currency::Tokens && tokens->amount == 4);
    assert(!ChooseReward(EventRow{ EventType::RarePool, 1, 1, 60, 0, 0 }, 0));
    assert(!ChooseReward(Row(EventType::GiantFish, 6295), 1));
}

void PendingKillsTakeOnceAndPrune()
{
    PendingKills kills;
    kills.Track(10, 0, 99, EventRow{ EventType::HostilePull, 735, 1, 60, 4, 50 }, 100);
    kills.Track(11, 0, 99, EventRow{ EventType::HostilePull, 735, 1, 60, 4, 50 }, 50);
    assert(kills.Size() == 2);
    assert(!kills.Take(12, 0));
    std::optional<std::pair<std::uint64_t, EventRow>> const taken = kills.Take(10, 0);
    assert(taken && taken->first == 99 && taken->second.rewardTokens == 4 && taken->second.rewardRunes == 50);
    assert(!kills.Take(10, 0));
    kills.Prune(49);
    assert(kills.Size() == 1);
    kills.Prune(50);
    assert(kills.Size() == 0);
    assert(!kills.Take(11, 0));
}

void PendingKillsKeepSameGuidOnOtherMapsApart()
{
    std::uint64_t const easternKingdoms = 0;
    std::uint64_t const kalimdor = std::uint64_t(1) << 32;
    std::uint64_t const kalimdorCopy = kalimdor | 7;
    PendingKills kills;
    kills.Track(10, easternKingdoms, 99, EventRow{ EventType::HostilePull, 735, 1, 60, 4, 50 }, 100);
    kills.Track(10, kalimdor, 98, EventRow{ EventType::HostilePull, 3461, 1, 60, 4, 80 }, 100);
    assert(kills.Size() == 2);
    assert(!kills.Take(10, kalimdorCopy));
    std::optional<std::pair<std::uint64_t, EventRow>> const kalimdorKill = kills.Take(10, kalimdor);
    assert(kalimdorKill && kalimdorKill->first == 98 && kalimdorKill->second.entry == 3461);
    std::optional<std::pair<std::uint64_t, EventRow>> const easternKill = kills.Take(10, easternKingdoms);
    assert(easternKill && easternKill->first == 99 && easternKill->second.entry == 735);
    assert(kills.Size() == 0);
}

void IsValidDurationRules()
{
    static_assert(MaxDurationSeconds == 4294967);
    assert(IsValidDuration(EventType::GiantFish, 0));
    for (EventType const type : { EventType::HostilePull, EventType::RarePool })
    {
        assert(!IsValidDuration(type, 0));
        assert(IsValidDuration(type, 1));
        assert(IsValidDuration(type, 60));
        assert(IsValidDuration(type, MaxDurationSeconds));
        assert(std::uint64_t(MaxDurationSeconds) * 1000 <= std::numeric_limits<std::uint32_t>::max());
        assert(!IsValidDuration(type, MaxDurationSeconds + 1));
    }
}
}

int main()
{
    SelectRowsPrefersArea();
    SelectRowsFallsBackToZone();
    SelectRowsDoesNotMerge();
    FilterBySkillGatesHostileOnly();
    PickEventReturnsNothingWhenAllFiltered();
    PickEventWeights();
    PickEventHandlesMaxWeights();
    CooldownRules();
    RollHitsRules();
    ResolveLootOwnerRules();
    IsValidEventTypeRules();
    IsValidDurationRules();
    FilterGiantFishDropsFishTheCatchAreaLacks();
    ArmedEventIsSingleUse();
    LogoutKeepsARunningCooldown();
    LogoutForgetsAnElapsedCooldown();
    ChooseRewardSplitsBothByRoll();
    ChooseRewardUsesTheOnlySetColumn();
    PendingKillsTakeOnceAndPrune();
    PendingKillsKeepSameGuidOnOtherMapsApart();
    FilterByContestKeepsNormalRowsOutsideEvents();
    FilterByContestUsesOnlyActiveContestRows();
    EffectiveChanceRules();
    PityDueRules();
    MissesCountAndResetOnEvent();
    MissesSaturate();
    LogoutForgetsMisses();
    PruneKeepsUnexpiredLogoutRecords();
    return 0;
}
