#include "../../../src/server/game/Battlegrounds/AscensionBattlegroundBracketsPolicy.h"
#include "../../../src/server/coa/AscensionClassTuningData.h"
#include "../../../src/server/coa/AscensionCustomClassData.h"
#include "../../../src/server/coa/AscensionSpellProgressionData.h"
#include <cmath>
#include <iostream>
#include <cstdlib>
#include <limits>
#include <type_traits>

#define CHECK(condition) \
    do \
    { \
        if (!(condition)) \
        { \
            std::cerr << __FILE__ << ':' << __LINE__ << ": " << #condition << '\n'; \
            std::exit(1); \
        } \
    } while (false)

using namespace AscensionBattlegroundBracketsPolicy;

static bool SameRows(std::vector<BracketRow> const& actual, std::vector<BracketRow> const& expected)
{
    if (actual.size() != expected.size())
        return false;
    for (std::size_t i = 0; i < actual.size(); ++i)
        if (actual[i].bracketId != expected[i].bracketId || actual[i].minLevel != expected[i].minLevel
            || actual[i].maxLevel != expected[i].maxLevel)
            return false;
    return true;
}

static std::vector<BracketRow> const StockTenLevelRows = {
    { 0, 10, 19 }, { 1, 20, 29 }, { 2, 30, 39 }, { 3, 40, 49 }, { 4, 50, 59 } };

static void ParsesDefaultRanges()
{
    auto ranges = ParseRanges("10-29,30-49,50-59");
    CHECK(ranges && ranges->size() == 3);
    CHECK((*ranges)[0].minLevel == 10 && (*ranges)[0].maxLevel == 29);
    CHECK((*ranges)[1].minLevel == 30 && (*ranges)[1].maxLevel == 49);
    CHECK((*ranges)[2].minLevel == 50 && (*ranges)[2].maxLevel == 59);
    auto spaced = ParseRanges(" 10 - 29 , 30-49");
    CHECK(spaced && spaced->size() == 2 && (*spaced)[1].maxLevel == 49);
}

static void RejectsInvalidRanges()
{
    for (char const* text : { "", "10-29,", "29-10", "0-9", "50-60", "10-29,20-39", "30-49,10-29", "a-b", "10",
             "10-29-30", "-29" })
        CHECK(!ParseRanges(text));
}

static void WidensEveryBattlegroundToAlignedIds()
{
    auto ranges = ParseRanges("10-29,30-49,50-59");
    std::vector<BracketRow> const expected = { { 0, 10, 29 }, { 2, 30, 49 }, { 4, 50, 59 } };
    auto warsong = Widen(StockTenLevelRows, *ranges);
    auto arathi = Widen(StockTenLevelRows, *ranges);
    auto eye = Widen(StockTenLevelRows, *ranges);
    CHECK(warsong && SameRows(*warsong, expected));
    CHECK(arathi && SameRows(*arathi, expected));
    CHECK(eye && SameRows(*eye, expected));
}

static void WidensMapStartingAtTwenty()
{
    std::vector<BracketRow> const fromTwenty(StockTenLevelRows.begin() + 1, StockTenLevelRows.end());
    auto widened = Widen(fromTwenty, *ParseRanges("10-29,30-49,50-59"));
    CHECK(widened && SameRows(*widened, { { 1, 20, 29 }, { 2, 30, 49 }, { 4, 50, 59 } }));
}

static void RejectsMapsThatGiveOneRangeDifferentIds()
{
    auto ranges = *ParseRanges("10-29,30-49,50-59");
    auto const tenLevel = *Widen(StockTenLevelRows, ranges);
    std::vector<BracketRow> const fromTwentyStock(StockTenLevelRows.begin() + 1, StockTenLevelRows.end());
    auto const fromTwenty = *Widen(fromTwentyStock, ranges);
    CHECK(!FirstMapWithMisalignedId({ tenLevel, tenLevel, tenLevel }, ranges));
    CHECK(!FirstMapWithMisalignedId({ fromTwenty }, ranges));
    CHECK(!FirstMapWithMisalignedId({ tenLevel, {}, tenLevel }, ranges));
    auto const misaligned = FirstMapWithMisalignedId({ tenLevel, tenLevel, fromTwenty }, ranges);
    CHECK(misaligned && *misaligned == 2);
    auto const reversed = FirstMapWithMisalignedId({ fromTwenty, tenLevel }, ranges);
    CHECK(reversed && *reversed == 1);
}

static void RejectsPartialRowsAndKeepsEmptyMaps()
{
    CHECK(!Widen(StockTenLevelRows, *ParseRanges("10-25")));
    auto empty = Widen({}, *ParseRanges("10-29,30-49,50-59"));
    CHECK(empty && empty->empty());
    auto single = Widen(StockTenLevelRows, *ParseRanges("10-19"));
    CHECK(single && SameRows(*single, { { 0, 10, 19 } }));
}

static LevelValues const HumanWarriorLevelTen = { 97, 0, { 33, 26, 31, 21, 23 } };
static LevelValues const HumanWarriorLevelTwelve = { 109, 0, { 36, 28, 34, 21, 23 } };
static LevelValues const HumanWarriorLevelTwentyNine = { 348, 0, { 60, 43, 56, 24, 30 } };
static LevelValues const HumanWarriorLevelFiftyNine = { 1619, 0, { 118, 79, 108, 30, 44 } };

static void LiftsWarriorHealthOnly()
{
    Lift const baseLift = LiftBetween(HumanWarriorLevelTwelve, HumanWarriorLevelTwentyNine);
    CHECK(baseLift.health == 239.0f);
    CHECK(!baseLift.Empty());
    CHECK(LiftBetween(HumanWarriorLevelTwentyNine, HumanWarriorLevelTwelve).Empty());
    CHECK(LiftBetween(HumanWarriorLevelTwelve, HumanWarriorLevelTwelve).Empty());

    Lift const playerLift = PlayerLiftBetween(HumanWarriorLevelTwelve, HumanWarriorLevelTwentyNine);
    CHECK(playerLift.health == 459.0f);
    CHECK(!playerLift.Empty());
    CHECK(PlayerLiftBetween(HumanWarriorLevelTwentyNine, HumanWarriorLevelTwelve).Empty());
    CHECK(PlayerLiftBetween(HumanWarriorLevelTwelve, HumanWarriorLevelTwelve).Empty());
}

static void CapsLiftLevel()
{
    CHECK(CappedLiftLevel(12, 29, 0) == 29);
    CHECK(CappedLiftLevel(12, 29, 5) == 17);
    CHECK(CappedLiftLevel(12, 29, 40) == 29);
    CHECK(CappedLiftLevel(10, 59, 0) == 59);
    CHECK(CappedLiftLevel(29, 29, 3) == 29);
}

static void ComputesWarriorRatio()
{
    float const own = PlayerOutputHealth(HumanWarriorLevelTwelve);
    float const top = PlayerOutputHealth(HumanWarriorLevelTwentyNine);
    CHECK(own == 269.0f && top == 728.0f);
    CHECK(std::abs(OutputRatio(own, top) - 728.0f / 269.0f) < 1e-6f);
    CHECK(OutputRatio(728.0f, 269.0f) == 1.0f);
    CHECK(OutputRatio(0.0f, 728.0f) == 1.0f);
    CHECK(PlayerStaminaHealth(15) == 15.0f);
}

static void BridgesFortyNineLevels()
{
    float const own = static_cast<float>(HumanWarriorLevelTen.health)
        + PlayerStaminaHealth(HumanWarriorLevelTen.stats[2]);
    float const top = static_cast<float>(HumanWarriorLevelFiftyNine.health)
        + PlayerStaminaHealth(HumanWarriorLevelFiftyNine.stats[2]);
    float const ratio = OutputRatio(own, top);
    CHECK(ratio > 1.0f && std::isfinite(ratio));
    CHECK(ScaleAmount(4000000000u, ratio) == UINT32_MAX);
    CHECK(ScaleAmount(std::int32_t(2000000000), ratio) == INT32_MAX);
    CHECK(ScaleAmount(1000u, 1.0f) == 1000u);
    CHECK(ScaleAmount(1000u, 728.0f / 269.0f) == 2706u);
}

static void KeepsHealthShare()
{
    CHECK(KeptHealth(269, 269, 728) == 728);
    CHECK(KeptHealth(0, 269, 728) == 0);
    CHECK(KeptHealth(1, 728, 269) == 1);
    CHECK(KeptHealth(364, 728, 269) == 135);
    CHECK(KeptHealth(100, 0, 728) == 100);
    CHECK(KeptHealth(728, 728, 269) == 269);
}

static void ComputesGearBudgetsAndCatchUp()
{
    CHECK(GearHealthBudget(10) == 140.0f);
    CHECK(GearHealthBudget(12) == 158.0f);
    CHECK(GearHealthBudget(13) == 167.0f);
    CHECK(GearHealthBudget(29) == 365.0f);
    CHECK(GearHealthBudget(59) == 900.0f);
    CHECK(GearHealthBudget(5) == 140.0f);
    CHECK(GearHealthBudget(70) == 900.0f);

    for (std::uint32_t level = 10; level < 59; ++level)
    {
        CHECK(GearHealthBudget(level) <= GearHealthBudget(level + 1));
        CHECK(GearShieldArmorBudget(level, true) <= GearShieldArmorBudget(level + 1, true));
        CHECK(GearShieldArmorBudget(level, false) <= GearShieldArmorBudget(level + 1, false));
        for (ArmorTier tier : { ArmorTier::Cloth, ArmorTier::Leather, ArmorTier::Mail, ArmorTier::Plate })
        {
            CHECK(GearArmorBudget(tier, level, true) <= GearArmorBudget(tier, level + 1, true));
            CHECK(GearArmorBudget(tier, level, false) <= GearArmorBudget(tier, level + 1, false));
        }
    }

    CHECK(GearArmorBudget(ArmorTier::Plate, 15, true) == 638.0f);
    CHECK(GearArmorBudget(ArmorTier::Plate, 59, true) == 2798.0f);
    CHECK(GearArmorBudget(ArmorTier::Cloth, 59, false) == 1471.0f);

    CHECK(GearCatchUpAmount(185.0f, 900.0f, 185.0f, 1.0f) == 715.0f);
    CHECK(GearCatchUpAmount(185.0f, 900.0f, 0.0f, 1.0f) == 715.0f);
    CHECK(GearCatchUpAmount(880.0f, 900.0f, 200.0f, 1.0f) == 20.0f);
    CHECK(GearCatchUpAmount(820.0f, 900.0f, 1100.0f, 1.0f) == 0.0f);
    CHECK(GearCatchUpAmount(185.0f, 900.0f, 185.0f, 0.0f) == 0.0f);
    CHECK(GearCatchUpAmount(185.0f, 900.0f, 185.0f, 0.5f) == 265.0f);
    CHECK(GearCatchUpAmount(185.0f, 900.0f, -50.0f, 1.0f) == 715.0f);
    CHECK(GearCatchUpAmount(185.0f, 900.0f, 0.0f, -0.5f) == 0.0f);
    CHECK(PlayerGearLift(15, 59, ArmorTier::Plate, ArmorTier::Plate, true, GearValues{}, -0.5f).Empty());
    CHECK(GearArmorBudget(ArmorTier::Plate, 45, true) == 1512.0f);
    CHECK(GearArmorBudget(ArmorTier::Plate, 46, true) == 2258.0f);

    Lift const greenFifteen = PlayerGearLift(15, 59, ArmorTier::Cloth, ArmorTier::Cloth, true,
        GearValues{ 185.0f, 130.0f, 0.0f, false }, 1.0f);
    CHECK(greenFifteen.health == 715.0f && greenFifteen.armor == 264.0f);

    Lift const nakedFifteen = PlayerGearLift(15, 59, ArmorTier::Cloth, ArmorTier::Cloth, true,
        GearValues{ 0.0f, 0.0f, 0.0f, false }, 1.0f);
    CHECK(nakedFifteen.health == 715.0f && nakedFifteen.armor == 264.0f);
    CHECK(nakedFifteen.health < 185.0f + greenFifteen.health);

    Lift const withShield = PlayerGearLift(15, 59, ArmorTier::Plate, ArmorTier::Plate, true,
        GearValues{ 185.0f, 638.0f, 231.0f, true }, 1.0f);
    CHECK(withShield.health == 715.0f);
    CHECK(withShield.armor == (2798.0f - 638.0f) + (1513.0f - 231.0f));

    Lift const warFifteenToFiftyNine = PlayerGearLift(15, 59, ArmorTier::Mail, ArmorTier::Plate, false,
        GearValues{ 185.0f, 794.0f, 0.0f, false }, 1.0f);
    CHECK(warFifteenToFiftyNine.armor == 2536.0f - 794.0f);

    CHECK(PlayerGearLift(59, 59, ArmorTier::Plate, ArmorTier::Plate, true, GearValues{}, 1.0f).Empty());
    CHECK(PlayerGearLift(15, 59, ArmorTier::Plate, ArmorTier::Plate, true, GearValues{}, 0.0f).Empty());
}

static void ComputesTemplarTuningDeltaAndScaleClamp()
{
    CHECK(ClampOutputScale(0.8f) == 0.8f);
    CHECK(ClampOutputScale(0.5f) == 0.5f);
    CHECK(ClampOutputScale(0.0f) == 0.0f);
    CHECK(ClampOutputScale(-0.5f) == 1.0f);
    CHECK(ClampOutputScale(std::numeric_limits<float>::quiet_NaN()) == 1.0f);
    CHECK(ClampOutputScale(std::numeric_limits<float>::infinity()) == 1.0f);

    CHECK(LevelScaledPointsDelta(12, 29, 10, 10, 60, -0.40f) == -7);
    CHECK(LevelScaledPointsDelta(16, 59, 10, 10, 60, -0.40f) == -17);
    CHECK(LevelScaledPointsDelta(59, 59, 10, 10, 60, -0.40f) == 0);
    CHECK(LevelScaledPointsDelta(60, 60, 10, 10, 60, -0.40f) == 0);
    CHECK(LevelScaledPointsDelta(29, 12, 10, 10, 60, -0.40f) == 0);

    CHECK(LevelScaledPointsDelta(16, 59, 10, 10, 60, -0.56f) == -24);
    CHECK(LevelScaledPointsDelta(16, 59, 10, 10, 60, 0.50f) == 21);

    CHECK(LevelScaledPointsDelta(5, 29, 10, 10, 60, -0.40f) == -7);
    CHECK(LevelScaledPointsDelta(16, 70, 10, 10, 60, -0.40f) == -18);
    CHECK(LevelScaledPointsDelta(16, 59, 10, 10, 60, 0.0f) == 0);

    CHECK(BoundedSignedHeal(500u, 1000u) == 500u);
    CHECK(BoundedSignedHeal(ScaleAmount(6u, 536870912.0f), 1000u) ==
        static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max()) - 1000u);
    CHECK(BoundedSignedHeal(100u, static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max())) == 0u);
}

static bool Near(float actual, float expected, float tolerance)
{
    return std::abs(actual - expected) <= tolerance;
}

static void ComputesMeanEffectPoints()
{
    CHECK(EffectiveSpellLevel(15, 12, 12, 16) == 3);
    CHECK(EffectiveSpellLevel(29, 24, 24, 28) == 4);
    CHECK(EffectiveSpellLevel(5, 10, 10, 60) == 0);
    CHECK(EffectiveSpellLevel(70, 10, 10, 0) == 60);

    CHECK(MeanEffectPoints({ 65, 5, 0.99f, 12, 12, 16 }, 15) == 70.0f);
    CHECK(MeanEffectPoints({ 168, 9, 2.425f, 24, 24, 28 }, 29) == 182.0f);
    CHECK(MeanEffectPoints({ 72, 12, 1.06f, 10, 10, 15 }, 15) == 83.5f);
    CHECK(MeanEffectPoints({ 255, 48, 3.7883f, 28, 28, 33 }, 29) == 282.5f);
    CHECK(MeanEffectPoints({ 87, 12, 1.32f, 11, 11, 16 }, 15) == 98.5f);
    CHECK(MeanEffectPoints({ 87, 12, 1.32f, 11, 11, 16 }, 11) == 93.5f);
    CHECK(MeanEffectPoints({ 157, 26, 4.44023f, 24, 24, 30 }, 29) == 192.5f);

    CHECK(MeanEffectPoints({ 100, 0, 0.0f, 10, 10, 20 }, 15) == 100.0f);
    CHECK(MeanEffectPoints({ 100, 1, 0.0f, 10, 10, 20 }, 15) == 101.0f);
    CHECK(MeanEffectPoints({ 100, -3, 0.0f, 10, 10, 20 }, 15) == 99.0f);
    CHECK(MeanEffectPoints({ 100, 0, 2.0f, 10, 10, 20 }, 5) == 100.0f);
}

static std::vector<RankStep> const LichfrostToThirty = {
    { 801722, 1 }, { 501969, 6 }, { 501970, 12 }, { 501971, 18 }, { 501972, 24 }, { 501973, 30 } };

static void ResolvesTopAndOwnRanks()
{
    auto const ranks = ResolveCatchUpRanks(LichfrostToThirty, 501970, 15, 29, 1);
    CHECK(ranks && ranks->top == 4 && ranks->denominator == 2);

    std::vector<RankStep> fullChain = LichfrostToThirty;
    for (RankStep step : { RankStep{ 501974, 36 }, RankStep{ 501975, 42 }, RankStep{ 501976, 48 },
             RankStep{ 501977, 54 }, RankStep{ 501978, 60 }, RankStep{ 501979, 68 }, RankStep{ 501980, 76 } })
        fullChain.push_back(step);
    auto const toFiftyNine = ResolveCatchUpRanks(fullChain, 501970, 15, 59, 1);
    CHECK(toFiftyNine && fullChain[toFiftyNine->top].spellId == 501977 && toFiftyNine->denominator == 2);
}

static void ResolvesDenominatorToHigherOfOwnBestAndCastRank()
{
    auto const ownedAbove = ResolveCatchUpRanks(LichfrostToThirty, 501971, 15, 29, 1);
    CHECK(ownedAbove && ownedAbove->top == 4 && ownedAbove->denominator == 3);
    auto const castBelow = ResolveCatchUpRanks(LichfrostToThirty, 501969, 15, 29, 1);
    CHECK(castBelow && castBelow->top == 4 && castBelow->denominator == 2);
}

static void RejectsUnresolvableRanks()
{
    CHECK(!ResolveCatchUpRanks(LichfrostToThirty, 2653, 15, 29, 1));
    CHECK(!ResolveCatchUpRanks(LichfrostToThirty, 501970, 15, 15, 1));
    CHECK(!ResolveCatchUpRanks(LichfrostToThirty, 501970, 29, 15, 1));
    CHECK(!ResolveCatchUpRanks({}, 501970, 15, 29, 1));

    std::vector<RankStep> const fromSix(LichfrostToThirty.begin() + 1, LichfrostToThirty.end());
    CHECK(!ResolveCatchUpRanks(fromSix, 501969, 5, 29, 1));

    std::vector<RankStep> const dawnsear = { { 500146, 0 }, { 502366, 18 }, { 502367, 24 } };
    auto const fallback = ResolveCatchUpRanks(dawnsear, 500146, 15, 29, 11);
    CHECK(fallback && fallback->top == 2 && fallback->denominator == 0);
    CHECK(!ResolveCatchUpRanks(dawnsear, 500146, 15, 29, 16));
}

static void ComputesRankCatchUpFactor()
{
    RankCatchUpDirections const off{ false, false };
    RankCatchUpDirections const raiseOnly{ true, false };
    RankCatchUpDirections const lowerOnly{ false, true };
    RankCatchUpDirections const both{ true, true };

    CHECK(RankCatchUpFactor(182.0f, 70.0f, 1.8597f, off) == 1.0f);
    CHECK(Near(RankCatchUpFactor(182.0f, 70.0f, 1.8597f, raiseOnly), 1.398f, 0.001f));
    CHECK(RankCatchUpFactor(182.0f, 70.0f, 1.8597f, lowerOnly) == 1.0f);
    CHECK(Near(RankCatchUpFactor(182.0f, 70.0f, 1.8597f, both), 1.398f, 0.001f));
    CHECK(Near(RankCatchUpFactor(282.5f, 83.5f, 1.7343f, raiseOnly), 1.951f, 0.001f));

    CHECK(RankCatchUpFactor(192.5f, 93.5f, 2.1127f, off) == 1.0f);
    CHECK(RankCatchUpFactor(192.5f, 93.5f, 2.1127f, raiseOnly) == 1.0f);
    CHECK(Near(RankCatchUpFactor(192.5f, 93.5f, 2.1127f, lowerOnly), 0.9745f, 0.0005f));
    CHECK(Near(RankCatchUpFactor(192.5f, 93.5f, 2.1127f, both), 0.9745f, 0.0005f));

    for (RankCatchUpDirections const directions : { off, raiseOnly, lowerOnly, both })
    {
        CHECK(RankCatchUpFactor(182.0f, 70.0f, 1.0f, directions) == 1.0f);
        CHECK(RankCatchUpFactor(50.0f, 70.0f, 0.5f, directions) == 1.0f);
        CHECK(RankCatchUpFactor(182.0f, 0.0f, 1.8597f, directions) == 1.0f);
        CHECK(RankCatchUpFactor(0.0f, 70.0f, 1.8597f, directions) == 1.0f);
        CHECK(RankCatchUpFactor(-182.0f, 70.0f, 1.8597f, directions) == 1.0f);
        CHECK(RankCatchUpFactor(182.0f, 70.0f, std::numeric_limits<float>::quiet_NaN(), directions) == 1.0f);
        CHECK(RankCatchUpFactor(std::numeric_limits<float>::infinity(), 70.0f, 1.8597f, directions) == 1.0f);
        CHECK(RankCatchUpFactor(140.0f, 70.0f, 2.0f, directions) == 1.0f);
    }
}

static void ChoosesRankCatchUpDirectionsPerEffect()
{
    for (RankCatchUpDirections const spellParity : { RankCatchUpDirections{ false, false },
             RankCatchUpDirections{ true, false }, RankCatchUpDirections{ false, true },
             RankCatchUpDirections{ true, true } })
        for (bool const statTermParity : { false, true })
        {
            RankCatchUpDirections const school =
                RankCatchUpEffectDirections(RankCatchUpEffect::SchoolDamageOrHeal, spellParity, statTermParity);
            CHECK(school.raiseBelowTop == spellParity.raiseBelowTop);
            CHECK(school.lowerAboveTop == spellParity.lowerAboveTop);
            RankCatchUpDirections const weapon =
                RankCatchUpEffectDirections(RankCatchUpEffect::FlatWeapon, spellParity, statTermParity);
            CHECK(weapon.raiseBelowTop == statTermParity && weapon.lowerAboveTop == statTermParity);
            RankCatchUpDirections const other =
                RankCatchUpEffectDirections(RankCatchUpEffect::Other, spellParity, statTermParity);
            CHECK(!other.raiseBelowTop && !other.lowerAboveTop);
        }
}

static void RebasesFlatWeaponPointsInBothDirections()
{
    RankCatchUpDirections const weapon =
        RankCatchUpEffectDirections(RankCatchUpEffect::FlatWeapon, RankCatchUpDirections{}, true);
    CHECK(Near(RankCatchUpFactor(49.0f, 25.0f, 717.0f / 456.0f, weapon), 1.2465f, 0.0005f));
    CHECK(ScaleAmount(std::int32_t(25), RankCatchUpFactor(49.0f, 25.0f, 717.0f / 456.0f, weapon)) == 31);
    CHECK(Near(RankCatchUpFactor(52.5f, 31.5f, 717.0f / 456.0f, weapon), 1.0600f, 0.0005f));
    CHECK(Near(RankCatchUpFactor(52.5f, 52.5f, 717.0f / 684.0f, weapon), 0.9540f, 0.0005f));
    RankCatchUpDirections const keyOff =
        RankCatchUpEffectDirections(RankCatchUpEffect::FlatWeapon, RankCatchUpDirections{ true, true }, false);
    CHECK(RankCatchUpFactor(49.0f, 25.0f, 717.0f / 456.0f, keyOff) == 1.0f);
    CHECK(RankCatchUpFactor(52.5f, 52.5f, 717.0f / 684.0f, keyOff) == 1.0f);
}

static void NeutralStatTermFactorsLeaveWeaponTermsExact()
{
    StatTermFactors const neutral;
    for (float const value : { 0.0f, 17.25f, 28.75f, 100.0f, 4271.4287f, 1.0e9f, -3.5f,
             std::numeric_limits<float>::denorm_min(), std::numeric_limits<float>::max() })
    {
        CHECK(value * neutral.weapon == value);
        CHECK(value * neutral.attackPower / 14.0f * 2.4f == value / 14.0f * 2.4f);
        CHECK(value * neutral.rangedAttackPower / 14.0f * 2.8f == value / 14.0f * 2.8f);
        CHECK(value * neutral.spellPower * .2f == value * .2f);
    }
}

static void RebasesWithExistingScaleAmount()
{
    CHECK(ScaleAmount(std::int32_t(68), 1.3981f) == 95);
    CHECK(ScaleAmount(std::int32_t(72), 1.3981f) == 101);
}

static std::vector<std::vector<RankStep>> ChainsFromRankData()
{
    std::vector<RankRow> rows;
    for (AscensionProgression::Rank const& rank : AscensionProgression::Ranks)
        rows.push_back({ rank.ClassId, rank.FirstSpellId, rank.SpellId, rank.RequiredLevel });
    std::vector<FirstRankLevel> firstLevels;
    for (AscensionCompatData::ClassSpell const& spell : AscensionCompatData::ClassSpells)
        firstLevels.push_back({ spell.ClassId, spell.SpellId, spell.RequiredLevel });
    return BuildRankChains(rows, firstLevels);
}

static std::vector<RankStep> const* ChainStartingWith(std::vector<std::vector<RankStep>> const& chains,
    std::uint32_t firstSpellId)
{
    for (std::vector<RankStep> const& chain : chains)
        if (!chain.empty() && chain.front().spellId == firstSpellId)
            return &chain;
    return nullptr;
}

static void BuildsChainsFromRankData()
{
    std::vector<RankRow> const rows = {
        { 23, 801722, 501970, 12 }, { 23, 801722, 501969, 6 }, { 27, 500146, 502366, 18 } };
    std::vector<FirstRankLevel> const firstLevels = { { 23, 801722, 1 }, { 27, 801722, 3 }, { 23, 500146, 9 } };
    auto const small = BuildRankChains(rows, firstLevels);
    CHECK(small.size() == 2);
    CHECK(small[0].size() == 3 && small[0][0].spellId == 801722 && small[0][0].requiredLevel == 1);
    CHECK(small[0][1].spellId == 501969 && small[0][2].spellId == 501970 && small[0][2].requiredLevel == 12);
    CHECK(small[1].size() == 2 && small[1][0].spellId == 500146 && small[1][0].requiredLevel == 0);

    auto const chains = ChainsFromRankData();
    CHECK(chains.size() == 456);
    std::size_t members = 0;
    for (std::vector<RankStep> const& chain : chains)
    {
        CHECK(chain.size() >= 2);
        members += chain.size();
        std::uint32_t previous = 0;
        for (RankStep const& step : chain)
        {
            if (step.requiredLevel == 0)
                continue;
            CHECK(step.requiredLevel > previous);
            previous = step.requiredLevel;
        }
    }
    CHECK(members == AscensionProgression::Ranks.size() + chains.size());

    auto const* lichfrost = ChainStartingWith(chains, 801722);
    CHECK(lichfrost && lichfrost->size() == 13);
    CHECK((*lichfrost)[0].requiredLevel == 1 && (*lichfrost)[2].spellId == 501970 && (*lichfrost)[4].spellId == 501972);
    auto const* dawnsear = ChainStartingWith(chains, 500146);
    CHECK(dawnsear && (*dawnsear)[0].requiredLevel == 0 && (*dawnsear)[2].spellId == 502367);
    auto const* horusathBlast = ChainStartingWith(chains, 500154);
    CHECK(horusathBlast && (*horusathBlast)[0].requiredLevel == 0 && (*horusathBlast)[2].spellId == 502381);
}

static void ResolvesWeaponStrikeChainRanks()
{
    std::vector<std::vector<RankStep>> const chains = ChainsFromRankData();
    auto const* smiteEvil = ChainStartingWith(chains, 802004);
    CHECK(smiteEvil);
    auto const smiteRanks = ResolveCatchUpRanks(*smiteEvil, 802004, 20, 29, 17);
    CHECK(smiteRanks && (*smiteEvil)[smiteRanks->top].spellId == 803359 &&
        (*smiteEvil)[smiteRanks->denominator].spellId == 802004);
    auto const* darkslayer = ChainStartingWith(chains, 804179);
    CHECK(darkslayer);
    auto const darkslayerRanks = ResolveCatchUpRanks(*darkslayer, 680257, 20, 29, 1);
    CHECK(darkslayerRanks && (*darkslayer)[darkslayerRanks->top].spellId == 680258 &&
        (*darkslayer)[darkslayerRanks->denominator].spellId == 680257);
}

static bool IsChainMember(std::vector<std::vector<RankStep>> const& chains, std::uint32_t spellId)
{
    for (std::vector<RankStep> const& chain : chains)
        for (RankStep const& step : chain)
            if (step.spellId == spellId)
                return true;
    return false;
}

static void ExcludesTemplarPerLevelCancellation()
{
    auto const chains = ChainsFromRankData();
    std::size_t members = 0;
    for (std::uint32_t spellId : { 501589u, 501590u, 501591u, 501592u, 501593u, 573324u, 801446u, 572739u, 572740u,
             572741u, 748505u, 748506u, 748507u, 805421u })
        members += IsChainMember(chains, spellId) ? 1 : 0;
    CHECK(members == 14);
    CHECK(!IsChainMember(chains, 804150));
    CHECK(!IsChainMember(chains, 803844));
    CHECK(!IsChainMember(chains, 807035));
}

static bool IsTuningEntry(std::uint32_t spellId, std::uint8_t classId, std::uint32_t specId)
{
    AscensionClassTuning::Entry const* entry = AscensionClassTuning::FindEntry(spellId);
    return entry && entry->ClassId == classId && entry->SpecId == specId;
}

static void FindsTuningEntriesAndTwins()
{
    CHECK(AscensionClassTuning::Entries.size() == 91);
    CHECK(IsTuningEntry(887085, 31, 60));
    CHECK(IsTuningEntry(887185, 31, 60));
    CHECK(IsTuningEntry(887129, 14, 9));
    CHECK(IsTuningEntry(887015, 27, 0));
    CHECK(IsTuningEntry(887115, 27, 0));
    CHECK(IsTuningEntry(887181, 30, 56));
    CHECK(AscensionClassTuning::FindEntry(887007) && AscensionClassTuning::FindEntry(887007)->ClassId == 19);
    for (std::uint32_t const spellId : { 886999u, 887091u, 887099u, 887191u })
        CHECK(!AscensionClassTuning::FindEntry(spellId));

    std::size_t resolved = 0;
    for (std::uint32_t spellId = 886000; spellId < 888000; ++spellId)
        if (AscensionClassTuning::FindEntry(spellId))
            ++resolved;
    CHECK(resolved == 182);
}

static void SelectsOnlyPlayerFacingLevelScaledEffects()
{
    for (TuningEffectScope const scope :
        { TuningEffectScope::DamageToPlayers, TuningEffectScope::DamageTaken, TuningEffectScope::HealingDone })
    {
        CHECK(TuningEffectFollowsLift(scope, -0.56f));
        CHECK(TuningEffectFollowsLift(scope, 0.50f));
        CHECK(TuningEffectFollowsLift(scope, 0.25f));
        CHECK(!TuningEffectFollowsLift(scope, 0.0f));
    }
    CHECK(!TuningEffectFollowsLift(TuningEffectScope::Other, -0.4f));
    CHECK(!TuningEffectFollowsLift(TuningEffectScope::Other, 0.0f));
}

static void ComputesClassTuningLiftDeltas()
{
    CHECK(LevelScaledPointsDelta(15, 29, 10, 10, 60, -0.56f) == -8);
    CHECK(LevelScaledPointsDelta(15, 29, 10, 10, 60, 0.50f) == 7);
    CHECK(LevelScaledPointsDelta(15, 29, 10, 10, 60, -0.40f) == -5);
    CHECK(LevelScaledPointsDelta(15, 29, 0, 0, 0, 0.55f) == 7);

    CHECK(LevelScaledPointsDelta(20, 29, 0, 0, 0, 0.55f) == 4);
    CHECK(LevelScaledPointsDelta(20, 29, 10, 10, 60, -0.56f) == -5);
    CHECK(LevelScaledPointsDelta(20, 29, 10, 10, 60, -0.40f) == -3);

    CHECK(LevelScaledPointsDelta(10, 59, 10, 10, 60, -0.56f) == -27);
    CHECK(LevelScaledPointsDelta(10, 59, 10, 10, 60, 0.50f) == 24);
    CHECK(LevelScaledPointsDelta(10, 59, 0, 0, 0, 0.55f) == 27);
    CHECK(LevelScaledPointsDelta(10, 59, 10, 10, 60, 0.25f) == 12);
    CHECK(LevelScaledPointsDelta(10, 59, 0, 0, 0, 0.10f) == 4);
    CHECK(LevelScaledPointsDelta(10, 59, 10, 10, 60, -0.66f) == -32);
    CHECK(LevelScaledPointsDelta(20, 59, 10, 10, 60, -0.40f) == -15);
}

static void CapsTheTuningLiftWithMaxLiftLevels()
{
    CHECK(LevelScaledPointsDelta(15, CappedLiftLevel(15, 29, 5), 10, 10, 60, -0.56f) ==
        LevelScaledPointsDelta(15, 20, 10, 10, 60, -0.56f));
}

static void InterpolatesStatTermBudgets()
{
    CHECK(Near(StatTermBudget(StatTermKind::SpellPower, 10), 19.0f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::SpellPower, 11), 24.3f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::SpellPower, 13), 34.9f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::SpellPower, 15), 45.5f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::SpellPower, 24), 83.0556f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::SpellPower, 49), 293.0f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::SpellPower, 59), 388.0f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::SpellPower, 60), 388.0f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::SpellPower, 5), 19.0f, 0.001f));
    CHECK(StatTermBudget(StatTermKind::HealingPower, 24) == StatTermBudget(StatTermKind::SpellPower, 24));
    CHECK(Near(StatTermBudget(StatTermKind::AttackPower, 11), 84.5f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::AttackPower, 24), 204.7222f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::AttackPower, 49), 474.0714f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::AttackPower, 59), 700.5f, 0.001f));
    CHECK(StatTermBudget(StatTermKind::RangedAttackPower, 49) == StatTermBudget(StatTermKind::AttackPower, 49));
    CHECK(Near(StatTermBudget(StatTermKind::Weapon, 24), 25.6711f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::Weapon, 10), 9.79f, 0.001f));
    CHECK(Near(StatTermBudget(StatTermKind::Weapon, 59), 47.6f, 0.001f));

    for (StatTermKind kind : { StatTermKind::AttackPower, StatTermKind::RangedAttackPower, StatTermKind::SpellPower,
             StatTermKind::HealingPower, StatTermKind::Weapon })
        for (std::uint32_t level = 10; level < 59; ++level)
            CHECK(StatTermBudget(kind, level) < StatTermBudget(kind, level + 1));
}

static LevelValues const NeutralStatLevel = { 100, 0, { 20, 20, 20, 20, 20 } };

static void ComputesStatTermFactors()
{
    CHECK(Near(StatTermFactor(102.5f / 45.5f, 1.8597f), 1.2113f, 0.001f));

    StatTermFactors const fifteen = ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 15, 59, 7.276f);
    CHECK(Near(fifteen.spellPower, 1.1720f, 0.001f));
    CHECK(Near(fifteen.healingPower, 1.1720f, 0.001f));
    CHECK(Near(fifteen.attackPower, 0.7859f, 0.001f));
    CHECK(Near(fifteen.rangedAttackPower, 0.7859f, 0.001f));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 20, 59, 5.494f).weapon, 0.3747f, 0.001f));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 10, 59, 9.821f).spellPower, 2.0793f,
        0.001f));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 45, 59, 1.631f).attackPower, 1.1199f,
        0.001f));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 10, 59, 9.821f).attackPower, 0.9511f,
        0.001f));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 10, 29, 2.7791f).attackPower, 1.1994f,
        0.001f));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 20, 29, 1.5724f).attackPower, 0.9436f,
        0.001f));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 15, 29, 1.8597f).spellPower, 1.2113f,
        0.001f));
}

static void AppliesTheRatioTheOutputPathApplies()
{
    CHECK(StatTermAppliedRatio(CatchUpSkipReason::None, 1.5137f) == 1.5137f);
    CHECK(StatTermAppliedRatio(CatchUpSkipReason::PercentHealthHeal, 1.4171f) == 1.0f);
    for (CatchUpSkipReason neutral : { CatchUpSkipReason::PeriodicDamagePercent, CatchUpSkipReason::InheritedAmount,
        CatchUpSkipReason::ExplicitChannel, CatchUpSkipReason::Leech, CatchUpSkipReason::MaxHealthHeal })
        CHECK(!StatTermAppliedRatio(neutral, 1.4171f));

    StatTermFactors const skipped = ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 20, 29,
        *StatTermAppliedRatio(CatchUpSkipReason::PercentHealthHeal, 1.4171f));
    CHECK(Near(skipped.spellPower, 102.5f / 67.5f, 0.0001f));
    CHECK(Near(skipped.attackPower, 250.0f / 168.5f, 0.0001f));
    StatTermFactors const scaled = ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 20, 29,
        *StatTermAppliedRatio(CatchUpSkipReason::None, 1.4171f));
    CHECK(Near(scaled.spellPower, 102.5f / 67.5f / 1.4171f, 0.0001f));
}

static bool AllStatTermFactorsAreOne(StatTermFactors const& factors)
{
    if (factors.attackPower != 1.0f || factors.rangedAttackPower != 1.0f || factors.spellPower != 1.0f
        || factors.healingPower != 1.0f || factors.weapon != 1.0f)
        return false;
    for (float stat : factors.stats)
        if (stat != 1.0f)
            return false;
    return true;
}

static void StatTermFactorsAreNeutralWithoutALift()
{
    float const nan = std::numeric_limits<float>::quiet_NaN();
    float const inf = std::numeric_limits<float>::infinity();
    CHECK(StatTermFactor(2.5f, 1.0f) == 2.5f);
    for (float bad : { nan, inf, -inf, 0.0f, -1.0f })
    {
        CHECK(StatTermFactor(2.5f, bad) == 1.0f);
        CHECK(StatTermFactor(bad, 2.5f) == 1.0f);
    }
    for (float belowOne : { 0.5f, 0.999f, 1e-30f })
        CHECK(StatTermFactor(2.5f, belowOne) == 1.0f);
    CHECK(StatTermFactor(std::numeric_limits<float>::max(), 1e-30f) == 1.0f);
    CHECK(AllStatTermFactorsAreOne(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 15, 29, 0.5f)));

    CHECK(AllStatTermFactorsAreOne(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 29, 29, 2.0f)));
    CHECK(AllStatTermFactorsAreOne(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 45, 29, 2.0f)));

    LevelValues own = NeutralStatLevel;
    own.stats[3] = 0;
    LevelValues lifted = NeutralStatLevel;
    lifted.stats[3] = 80;
    CHECK(ComputeStatTermFactors(own, lifted, 15, 29, 2.0f).stats[3] == 1.0f);

    LevelValues dropped = NeutralStatLevel;
    dropped.stats[1] = 0;
    CHECK(ComputeStatTermFactors(NeutralStatLevel, dropped, 15, 29, 2.0f).stats[1] == 1.0f);
}

static void StatTermFactorsAreNeutralOutsideTheMeasuredLevels()
{
    CHECK(AllStatTermFactorsAreOne(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 9, 29, 2.0f)));
    CHECK(AllStatTermFactorsAreOne(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 1, 19, 2.0f)));
    CHECK(AllStatTermFactorsAreOne(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 59, 60, 1.1f)));
    CHECK(AllStatTermFactorsAreOne(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 15, 80, 2.0f)));
    CHECK(!AllStatTermFactorsAreOne(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 10, 59, 2.0f)));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 10, 59, 1.0f).spellPower, 388.0f / 19.0f,
        0.001f));
}

static void PrimaryStatFactorsFollowTheLevelTables()
{
    LevelValues lifted = NeutralStatLevel;
    lifted.stats[2] = 60;
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, lifted, 15, 29, 2.0f).stats[2], 1.5f, 0.001f));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, NeutralStatLevel, 15, 29, 2.0f).stats[2], 0.5f, 0.001f));
    CHECK(Near(ComputeStatTermFactors(NeutralStatLevel, lifted, 15, 29, 1.0f).stats[2], 3.0f, 0.001f));
}

struct StackCaster
{
    int id;
};

struct StackSpell
{
    int id;
};

using TestStatTermStack = StatTermContextStack<StackCaster, StackSpell>;

static TestStatTermStack::Entry StackEntry(StackCaster const* caster, StackSpell const* spell, std::uint8_t mask,
    float spellPower, bool active)
{
    TestStatTermStack::Entry entry;
    entry.caster = caster;
    entry.spell = spell;
    entry.effectMask = mask;
    entry.factors.spellPower = spellPower;
    entry.factors.stats[3] = spellPower;
    entry.active = active;
    return entry;
}

static_assert(!std::is_copy_constructible_v<TestStatTermStack::Scope>);
static_assert(!std::is_move_constructible_v<TestStatTermStack::Scope>);
static_assert(!std::is_copy_assignable_v<TestStatTermStack::Scope>);
static_assert(!std::is_move_assignable_v<TestStatTermStack::Scope>);
static_assert(!std::is_copy_constructible_v<TestStatTermStack>);

static void MatchesOnlyTheTopActiveStatTermEntry()
{
    StackCaster const caster{ 1 };
    StackCaster const other{ 2 };
    StackSpell const spell{ 10 };
    StackSpell const nested{ 11 };
    TestStatTermStack stack;

    CHECK(!stack.MatchWithoutEffectIndex(&caster, &spell));
    CHECK(!stack.Match(&caster, &spell, 0));

    {
        TestStatTermStack::Scope const outer(stack, StackEntry(&caster, &spell, 0x1 | 0x4, 2.0f, true));
        CHECK(stack.Depth() == 1);
        CHECK(stack.Match(&caster, &spell, 0) && stack.Match(&caster, &spell, 0)->spellPower == 2.0f);
        CHECK(stack.Match(&caster, &spell, 2));
        CHECK(!stack.Match(&caster, &spell, 1));
        CHECK(!stack.Match(&caster, &spell, 8));
        CHECK(!stack.Match(&caster, &spell, 255));
        CHECK(!stack.Match(&other, &spell, 0));
        CHECK(!stack.Match(&caster, &nested, 0));

        {
            TestStatTermStack::Scope const inactive(stack, StackEntry(&caster, &spell, 0x1, 3.0f, false));
            CHECK(stack.Depth() == 2);
            CHECK(!stack.MatchWithoutEffectIndex(&caster, &spell));
            CHECK(!stack.Match(&caster, &spell, 0));
        }
        CHECK(stack.Depth() == 1);
        CHECK(stack.Match(&caster, &spell, 0) && stack.Match(&caster, &spell, 0)->spellPower == 2.0f);

        {
            TestStatTermStack::Scope const inner(stack, StackEntry(&caster, &nested, 0x1, 4.0f, true));
            CHECK(!stack.Match(&caster, &spell, 0));
            CHECK(!stack.MatchWithoutEffectIndex(&caster, &spell));
            CHECK(stack.Match(&caster, &nested, 0) && stack.Match(&caster, &nested, 0)->spellPower == 4.0f);
        }
        CHECK(stack.Match(&caster, &spell, 0) && stack.Match(&caster, &spell, 0)->spellPower == 2.0f);
    }
    CHECK(stack.Depth() == 0 && !stack.MatchWithoutEffectIndex(&caster, &spell));
}

static void MatchesWithoutAnEffectIndexOnTheWholeFrame()
{
    StackCaster const caster{ 1 };
    StackCaster const other{ 2 };
    StackSpell const spell{ 10 };
    StackSpell const nested{ 11 };
    TestStatTermStack stack;
    TestStatTermStack::Scope const frame(stack, StackEntry(&caster, &spell, 0x2, 2.0f, true));

    CHECK(!stack.Match(&caster, &spell, 0));
    CHECK(!stack.Match(&caster, &spell, 2));
    CHECK(stack.Match(&caster, &spell, 1));
    StatTermFactors const* whole = stack.MatchWithoutEffectIndex(&caster, &spell);
    CHECK(whole && whole == stack.Match(&caster, &spell, 1) && whole->spellPower == 2.0f);
    CHECK(!stack.MatchWithoutEffectIndex(&other, &spell));
    CHECK(!stack.MatchWithoutEffectIndex(&caster, &nested));
    CHECK(!stack.MatchWithoutEffectIndex(&caster, nullptr));
}

static void UnmatchedStatTermsReturnTheLiveValue()
{
    StackCaster const caster{ 1 };
    StackSpell const spell{ 10 };
    TestStatTermStack stack;

    float const liveFloat = 123.456f;
    std::int32_t const liveInt = 987;
    {
        TestStatTermStack::Scope const frame(stack, StackEntry(&caster, &spell, 0x1, 1.5f, false));
        for (StatTermKind kind : { StatTermKind::AttackPower, StatTermKind::RangedAttackPower,
                 StatTermKind::SpellPower, StatTermKind::HealingPower, StatTermKind::Weapon })
        {
            CHECK(ApplyStatTerm(stack.Match(&caster, &spell, 0), kind, liveFloat) == liveFloat);
            CHECK(ApplyStatTerm(stack.Match(&caster, &spell, 0), kind, liveInt) == liveInt);
        }
        CHECK(ApplyPrimaryStatTerm(stack.Match(&caster, &spell, 0), 3, liveFloat) == liveFloat);
    }

    TestStatTermStack::Scope const frame(stack, StackEntry(&caster, &spell, 0x1, 1.5f, true));
    StatTermFactors const* active = stack.Match(&caster, &spell, 0);
    CHECK(Near(ApplyStatTerm(active, StatTermKind::SpellPower, 100.0f), 150.0f, 0.001f));
    CHECK(ApplyStatTerm(active, StatTermKind::SpellPower, std::int32_t(101)) == 152);
    CHECK(ApplyStatTerm(active, StatTermKind::AttackPower, liveFloat) == liveFloat);
    CHECK(Near(ApplyPrimaryStatTerm(active, 3, 40.0f), 60.0f, 0.001f));
    CHECK(ApplyPrimaryStatTerm(active, 2, liveFloat) == liveFloat);
    CHECK(ApplyPrimaryStatTerm(active, 5, liveFloat) == liveFloat);
    CHECK(ApplyStatTerm(stack.Match(&caster, &spell, 1), StatTermKind::SpellPower, liveFloat) == liveFloat);
}

static void AppliesEachStatTermKindToItsOwnFactor()
{
    StatTermFactors factors;
    factors.attackPower = 2.0f;
    factors.rangedAttackPower = 3.0f;
    factors.spellPower = 5.0f;
    factors.healingPower = 7.0f;
    factors.weapon = 11.0f;
    factors.stats = { 13.0f, 17.0f, 19.0f, 23.0f, 29.0f };

    CHECK(ApplyStatTerm(&factors, StatTermKind::AttackPower, 10.0f) == 20.0f);
    CHECK(ApplyStatTerm(&factors, StatTermKind::RangedAttackPower, 10.0f) == 30.0f);
    CHECK(ApplyStatTerm(&factors, StatTermKind::SpellPower, std::int32_t(10)) == 50);
    CHECK(ApplyStatTerm(&factors, StatTermKind::HealingPower, std::int32_t(10)) == 70);
    CHECK(ApplyStatTerm(&factors, StatTermKind::Weapon, 10.0f) == 110.0f);
    for (std::size_t stat = 0; stat < factors.stats.size(); ++stat)
        CHECK(ApplyPrimaryStatTerm(&factors, stat, 10.0f) == 10.0f * factors.stats[stat]);
}

static void RoundsAndSaturatesIntegerStatTerms()
{
    StatTermFactors half;
    half.spellPower = 1.5f;
    CHECK(ApplyStatTerm(&half, StatTermKind::SpellPower, std::int32_t(-101)) == -152);
    CHECK(ApplyStatTerm(&half, StatTermKind::SpellPower, std::int32_t(-100)) == -150);
    CHECK(ApplyStatTerm(&half, StatTermKind::SpellPower, std::int32_t(0)) == 0);

    StatTermFactors saturating;
    saturating.spellPower = 1e9f;
    CHECK(ApplyStatTerm(&saturating, StatTermKind::SpellPower, std::int32_t(1000)) ==
        std::numeric_limits<std::int32_t>::max());
    CHECK(ApplyStatTerm(&saturating, StatTermKind::SpellPower, std::int32_t(-1000)) ==
        std::numeric_limits<std::int32_t>::min());
}

int main()
{
    ParsesDefaultRanges();
    RejectsInvalidRanges();
    WidensEveryBattlegroundToAlignedIds();
    WidensMapStartingAtTwenty();
    RejectsMapsThatGiveOneRangeDifferentIds();
    RejectsPartialRowsAndKeepsEmptyMaps();
    LiftsWarriorHealthOnly();
    CapsLiftLevel();
    ComputesWarriorRatio();
    BridgesFortyNineLevels();
    KeepsHealthShare();
    ComputesGearBudgetsAndCatchUp();
    ComputesTemplarTuningDeltaAndScaleClamp();
    ComputesMeanEffectPoints();
    ResolvesTopAndOwnRanks();
    ResolvesDenominatorToHigherOfOwnBestAndCastRank();
    RejectsUnresolvableRanks();
    ComputesRankCatchUpFactor();
    ChoosesRankCatchUpDirectionsPerEffect();
    RebasesFlatWeaponPointsInBothDirections();
    NeutralStatTermFactorsLeaveWeaponTermsExact();
    RebasesWithExistingScaleAmount();
    BuildsChainsFromRankData();
    ResolvesWeaponStrikeChainRanks();
    ExcludesTemplarPerLevelCancellation();
    FindsTuningEntriesAndTwins();
    SelectsOnlyPlayerFacingLevelScaledEffects();
    ComputesClassTuningLiftDeltas();
    CapsTheTuningLiftWithMaxLiftLevels();
    InterpolatesStatTermBudgets();
    ComputesStatTermFactors();
    StatTermFactorsAreNeutralWithoutALift();
    AppliesTheRatioTheOutputPathApplies();
    StatTermFactorsAreNeutralOutsideTheMeasuredLevels();
    PrimaryStatFactorsFollowTheLevelTables();
    MatchesOnlyTheTopActiveStatTermEntry();
    MatchesWithoutAnEffectIndexOnTheWholeFrame();
    UnmatchedStatTermsReturnTheLiveValue();
    AppliesEachStatTermKindToItsOwnFactor();
    RoundsAndSaturatesIntegerStatTerms();
    std::cout << "Battleground wide bracket policy checks passed\n";
}
