#include "../../../src/server/coa/AscensionHighRiskPolicy.h"
#include <cassert>
#include <limits>

int main()
{
    using namespace HighRisk;
    for (unsigned level = 1; level <= 80; ++level)
    {
        assert(Eligible(level, true, false, false) == (level >= 15));
        assert(!Eligible(level, true, true, false));
        assert(!Eligible(level, true, false, true));
        assert(!Eligible(level, false, false, false));
    }
    assert(GearLimit(15) == 1 && GearLimit(59) == 1 && GearLimit(60) == 2);
    assert(GoldLoss(0, 5) == 0 && GoldLoss(19, 5) == 0 && GoldLoss(20, 5) == 1);
    assert(GoldLoss(100000, 3) == 3000);
    assert(GoldLoss(2147483646, 5) == 107374182);
    assert(GoldLoss(std::numeric_limits<unsigned>::max(), 100) == 4294967295U);
    static_assert(Verdict(40, 35, false, false) == KillVerdict::Drops);
    static_assert(Verdict(35, 40, false, false) == KillVerdict::Drops);
    static_assert(Verdict(40, 34, false, false) == KillVerdict::OutOfLevelRange);
    static_assert(Verdict(34, 40, false, false) == KillVerdict::OutOfLevelRange);
    static_assert(Verdict(60, 59, true, false) == KillVerdict::AcrossMaxLevel);
    static_assert(Verdict(59, 60, false, true) == KillVerdict::AcrossMaxLevel);
    static_assert(Verdict(60, 60, true, true) == KillVerdict::Drops);
    static_assert(Verdict(60, 50, true, false) == KillVerdict::OutOfLevelRange);
    for (unsigned killer = 1; killer <= 80; ++killer)
        for (unsigned victim = 1; victim <= 80; ++victim)
        {
            unsigned const apart = killer > victim ? killer - victim : victim - killer;
            assert((Verdict(killer, victim, false, false) == KillVerdict::Drops) == (apart <= 5));
            assert((Verdict(killer, victim, true, true) == KillVerdict::Drops) == (apart <= 5));
        }
}
