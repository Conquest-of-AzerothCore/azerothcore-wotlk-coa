#include "../../../src/server/coa/CoADungeonTuningPolicy.h"
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>

namespace
{
bool Near(float a, float b)
{
    return std::fabs(a - b) < 1e-4f;
}
}

int main()
{
    using namespace DungeonTuning;
    SpellBurstWindow crystals;
    auto first = crystals.Resolve(0, 6000, 3928, 0);
    auto second = crystals.Resolve(0, 6000, 3928, first.deferred);
    assert(first.immediate == 1500 && second.immediate == 1500);
    assert(first.deferred + second.deferred == 4856);
    assert(crystals.Available(999, 3000) == 0);
    assert(crystals.Available(1000, 3000) == 3000);
    std::uint32_t total = 3000;
    for (std::uint32_t ticks = 4; ticks; --ticks)
    {
        std::uint32_t budget = 1500;
        for (auto hit : { &first, &second })
        {
            auto amount = SpellBurstWindow::Portion(hit->deferred, ticks, budget);
            assert(amount == 607);
            hit->deferred -= amount;
            budget -= amount;
            total += amount;
        }
    }
    assert(total == 7856);

    SpellBurstWindow rapid;
    assert(rapid.Resolve(0, 6000, 1800, 0).immediate == 1800);
    auto combo = rapid.Resolve(750, 6000, 1900, 0);
    assert(combo.immediate == 1200 && combo.deferred == 700);
    assert(rapid.Available(1000, 3000) == 1800);
    assert(rapid.Available(1749, 3000) == 1800);
    assert(rapid.Available(1750, 3000) == 3000);
    assert(rapid.Resolve(1750, 6000, 3000, 0).immediate == 3000);

    SpellBurstWindow lethal;
    auto skullcracker = lethal.Resolve(0, 5000, 50000, 0);
    assert(skullcracker.immediate + skullcracker.deferred == 6000);
    assert(lethal.Resolve(1, 5000, 50000, 9000).deferred == 0);
    assert(SpellBurstWindow::Limit(3000) == 1950);
    assert(SpellBurstWindow::Portion(1, 4, 1500) == 1);
    assert(SpellBurstWindow::Portion(5000, 1, 1500) == 1500);

    assert(SpellBurstWindow::Limit(5000, 1.0f) == 3000);
    assert(SpellBurstWindow::Limit(5000, 1.16f) == 3400);
    assert(SpellBurstWindow::Limit(5000, 1.35f) == 3600);
    assert(SpellBurstWindow::Limit(5000, 2.07f) == 4250);
    assert(SpellBurstWindow::Limit(5000, 25.0f) == 4250);
    assert(SpellBurstWindow::Limit(1000000, 2.07f) == 6210);
    SpellBurstWindow keystone;
    auto keg = keystone.Resolve(0, 5000, 8100, 0, 2.07f);
    assert(keg.immediate == 2125 && keg.immediate + keg.deferred == 6000);


    assert(ClampPercent(4.0f) == 5.0f && ClampPercent(1101.0f) == 1100.0f && ClampPercent(150.0f) == 150.0f);
    assert(ClampTrashSpellCap(-10) == 0 && ClampTrashSpellCap(-1) == 0 && ClampTrashSpellCap(0) == 0);
    assert(ClampTrashSpellCap(460) == 460 && ClampTrashSpellCap(600) == 600);

    float const nan = std::numeric_limits<float>::quiet_NaN();
    float const infinity = std::numeric_limits<float>::infinity();
    assert(!IsFinitePercent(nan) && !IsFinitePercent(infinity) && !IsFinitePercent(-infinity));
    assert(IsFinitePercent(0.0f) && IsFinitePercent(100.0f) && IsFinitePercent(-5.0f));

    MapPercentages parsed = ParseMapPercentages("34:150 36:120");
    assert(parsed.rejected.empty() && parsed.entries.size() == 2);
    assert(parsed.entries.at(34) == 150.0f && parsed.entries.at(36) == 120.0f);
    assert(FormatMapPercentages(parsed.entries) == "34:150 36:120");

    parsed = ParseMapPercentages("");
    assert(parsed.entries.empty() && parsed.rejected.empty());
    assert(FormatMapPercentages({}).empty());
    parsed = ParseMapPercentages("   ");
    assert(parsed.entries.empty() && parsed.rejected.empty());

    parsed = ParseMapPercentages("34: 150 ; 36 : 12.5 ; ");
    assert(parsed.rejected.empty() && parsed.entries.size() == 2);
    assert(parsed.entries.at(34) == 150.0f && Near(parsed.entries.at(36), 12.5f));

    parsed = ParseMapPercentages("1:4 2:1101 3:0.5 4:99999999999999999999 5:5 6:1100");
    assert(parsed.rejected.empty() && parsed.entries.size() == 6);
    assert(parsed.entries.at(1) == 5.0f && parsed.entries.at(2) == 1100.0f && parsed.entries.at(3) == 5.0f);
    assert(parsed.entries.at(4) == 1100.0f && parsed.entries.at(5) == 5.0f && parsed.entries.at(6) == 1100.0f);

    parsed = ParseMapPercentages("34:150 34:200");
    assert(parsed.entries.size() == 1 && parsed.entries.at(34) == 200.0f);

    for (char const* bad : { "34", "34:", ":150", "x:150", "34:x", "34:150x", "34:-5", "34:+5", "34:0", "34:0.0",
        "34:1e2", "34:1.5.5", "34:.5", "34:5.", "34:inf", "34:nan", "34:0x10", "-34:150", "3.4:150", "34::150",
        "34:150:1", "34:1,5", "4294967296:150", "99999999999:150" })
    {
        parsed = ParseMapPercentages(bad);
        assert(parsed.entries.empty());
        assert(parsed.rejected.size() == 1 && parsed.rejected[0] == bad);
    }

    parsed = ParseMapPercentages("bad 34:150 36:0 37:abc 38:200");
    assert(parsed.entries.size() == 2 && parsed.entries.at(34) == 150.0f && parsed.entries.at(38) == 200.0f);
    assert(parsed.rejected.size() == 3 && parsed.rejected[0] == "bad" && parsed.rejected[1] == "36:0"
        && parsed.rejected[2] == "37:abc");

    parsed = ParseMapPercentages("34:150; 36:abc ;37:200");
    assert(parsed.entries.size() == 2 && parsed.rejected.size() == 1 && parsed.rejected[0] == "36:abc");

    for (char const* mixed : { "34:150 36:120;", "34:150;36:120", " 34:150 ; 36:120 ", "34 : 150\t36 : 120",
        "34: 150; 36 : 120", "34:150;\n36:120" })
    {
        parsed = ParseMapPercentages(mixed);
        assert(parsed.rejected.empty() && parsed.entries.size() == 2);
        assert(parsed.entries.at(34) == 150.0f && parsed.entries.at(36) == 120.0f);
    }

    parsed = ParseMapPercentages("34:150; 36:120 33:110");
    assert(parsed.rejected.empty() && parsed.entries.size() == 3);
    assert(parsed.entries.at(34) == 150.0f && parsed.entries.at(36) == 120.0f && parsed.entries.at(33) == 110.0f);

    parsed = ParseMapPercentages("34:;150 36 :; 120");
    assert(parsed.entries.empty() && parsed.rejected.size() == 4);

    parsed = ParseMapPercentages("4294967295:100");
    assert(parsed.entries.size() == 1 && parsed.entries.count(std::numeric_limits<std::uint32_t>::max()) == 1);

    assert(ParseMapPercentages(FormatMapPercentages(ParseMapPercentages("36:12.5 34:150").entries)).entries
        == ParseMapPercentages("34:150 36:12.5").entries);
}
