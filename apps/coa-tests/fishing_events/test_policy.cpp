#include "../../../src/server/coa/CoAFishingEventsPolicy.h"
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <unordered_map>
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
    PruneKeepsUnexpiredLogoutRecords();
    return 0;
}
