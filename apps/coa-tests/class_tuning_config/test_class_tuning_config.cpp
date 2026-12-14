#include "../../../src/server/coa/AscensionClassTuningConfigPolicy.h"
#include <cstdlib>
#include <iostream>
#include <set>
#include <string>
#include <string_view>

#define CHECK(condition) \
    do \
    { \
        if (!(condition)) \
        { \
            std::cerr << __FILE__ << ':' << __LINE__ << ": " << #condition << '\n'; \
            std::exit(1); \
        } \
    } while (false)

using namespace AscensionClassTuningConfigPolicy;

static void TestValueParsing()
{
    CHECK(ParseOverrideValue("dbc").status == ValueParseStatus::UseDbc);
    CHECK(ParseOverrideValue("DBC").status == ValueParseStatus::UseDbc);
    CHECK(ParseOverrideValue("  dBc \t").status == ValueParseStatus::UseDbc);

    auto const flatZero = ParseOverrideValue("0");
    CHECK(flatZero.status == ValueParseStatus::Override && flatZero.value == (TuningOverride{ 0, 0 }));
    CHECK(flatZero.value.IsFlat() && !flatZero.value.ScalesWithLevel());

    auto const flatNeg = ParseOverrideValue("-10");
    CHECK(flatNeg.status == ValueParseStatus::Override && flatNeg.value == (TuningOverride{ -10, -10 }));

    auto const flatPos = ParseOverrideValue(" +15 ");
    CHECK(flatPos.status == ValueParseStatus::Override && flatPos.value == (TuningOverride{ 15, 15 }));

    auto const minBound = ParseOverrideValue("-100");
    CHECK(minBound.status == ValueParseStatus::Override && minBound.value == (TuningOverride{ -100, -100 }));

    auto const maxBound = ParseOverrideValue("1000");
    CHECK(maxBound.status == ValueParseStatus::Override && maxBound.value == (TuningOverride{ 1000, 1000 }));

    auto const rampUp = ParseOverrideValue("0:20");
    CHECK(rampUp.status == ValueParseStatus::Override && rampUp.value == (TuningOverride{ 0, 20 }));
    CHECK(!rampUp.value.IsFlat() && rampUp.value.ScalesWithLevel());

    auto const rampSpaced = ParseOverrideValue(" +10 : -48 ");
    CHECK(rampSpaced.status == ValueParseStatus::Override && rampSpaced.value == (TuningOverride{ 10, -48 }));

    auto const rampEqual = ParseOverrideValue("-20:-20");
    CHECK(rampEqual.status == ValueParseStatus::Override && rampEqual.value == (TuningOverride{ -20, -20 }));
    CHECK(rampEqual.value.IsFlat());

    for (char const* invalid : { "", "   ", "abc", "dbc:10", "1.5", "10%", ":20", "10:", "1:2:3",
             "-101", "1001", "0:1001", "-101:0", "+-5", "--5", "++5", "+ 5", "- 5", "+", "-", "10 20" })
        CHECK(ParseOverrideValue(invalid).status == ValueParseStatus::Invalid);
}

static void TestEnableParsing()
{
    for (char const* truthy : { "1", "true", "TRUE", " yes ", "On" })
    {
        auto const parsed = ParseEnableValue(truthy);
        CHECK(parsed && *parsed);
    }

    for (char const* falsy : { "0", "false", "FALSE", " no ", "Off" })
    {
        auto const parsed = ParseEnableValue(falsy);
        CHECK(parsed && !*parsed);
    }

    for (char const* invalid : { "", "   ", "2", "-1", "enabled", "dbc" })
        CHECK(!ParseEnableValue(invalid));
}

static void TestEvaluateOverride()
{
    TuningOverride const flat{ -15, -15 };
    for (std::uint32_t level : { 1u, 10u, 15u, 35u, 60u, 80u })
        CHECK(EvaluateOverride(flat, level) == -15);

    TuningOverride const asc{ 0, 20 };
    CHECK(EvaluateOverride(asc, 1) == 0);
    CHECK(EvaluateOverride(asc, 10) == 0);
    CHECK(EvaluateOverride(asc, 35) == 10);
    CHECK(EvaluateOverride(asc, 60) == 20);
    CHECK(EvaluateOverride(asc, 80) == 20);

    TuningOverride const pvpTyrant{ -20, -48 };
    CHECK(EvaluateOverride(pvpTyrant, 1) == -20);
    CHECK(EvaluateOverride(pvpTyrant, 10) == -20);
    CHECK(EvaluateOverride(pvpTyrant, 15) == -22);
    CHECK(EvaluateOverride(pvpTyrant, 29) == -30);
    CHECK(EvaluateOverride(pvpTyrant, 60) == -48);
    CHECK(EvaluateOverride(pvpTyrant, 70) == -48);

    TuningOverride const zeroToNegTen{ 0, -10 };
    CHECK(EvaluateOverride(zeroToNegTen, 12) == 0);
    CHECK(EvaluateOverride(zeroToNegTen, 29) == -3);
    CHECK(EvaluateOverride(zeroToNegTen, 60) == -10);

    TuningOverride const crossZero{ 10, -10 };
    CHECK(EvaluateOverride(crossZero, 10) == 10);
    CHECK(EvaluateOverride(crossZero, 35) == 0);
    CHECK(EvaluateOverride(crossZero, 60) == -10);

    for (std::uint32_t lv = 1; lv < 80; ++lv)
    {
        CHECK(EvaluateOverride(asc, lv) <= EvaluateOverride(asc, lv + 1));
        CHECK(EvaluateOverride(pvpTyrant, lv) >= EvaluateOverride(pvpTyrant, lv + 1));
        CHECK(EvaluateOverride(crossZero, lv) == -EvaluateOverride(TuningOverride{ -10, 10 }, lv));
    }
}

static void TestKeyAndSlotMapping()
{
    CHECK(EntryDescriptors.size() == 91);

    auto const enableParsed = ParseConfigKey(EnableKey);
    CHECK(enableParsed.status == KeyParseStatus::EnableToggle && !enableParsed.ref);

    std::size_t supportedTotal = 0;
    std::set<std::string> seenKeys;
    for (std::size_t i = 0; i < EntryCount; ++i)
    {
        for (TuningSlot slot : AllSlots)
        {
            std::string const key = BuildConfigKey(i, slot);
            CHECK(seenKeys.insert(key).second);
            ParsedKey const parsedKey = ParseConfigKey(key);
            std::optional<SlotRef> const bySpell =
                FindSlotForSpellEffect(SpellIdFor(i, slot), EffectIndexFor(slot));

            if (EntrySupported(i, slot))
            {
                ++supportedTotal;
                CHECK(parsedKey.status == KeyParseStatus::Slot && parsedKey.ref);
                CHECK(parsedKey.ref->entryIndex == i && parsedKey.ref->slot == slot);
                CHECK(bySpell && *bySpell == *parsedKey.ref);
            }
            else
            {
                CHECK(parsedKey.status == KeyParseStatus::UnsupportedSlot && parsedKey.ref);
                CHECK(!bySpell);
            }
        }
    }

    CHECK(supportedTotal == 91 * 5 - 3);
    CHECK(supportedTotal == 452);

    CHECK(ParseConfigKey("ClassTuning.Barbarian.Class.DamageTaken").status == KeyParseStatus::UnsupportedSlot);
    CHECK(ParseConfigKey("ClassTuning.Stormbringer.Class.HealingDone").status == KeyParseStatus::UnsupportedSlot);
    CHECK(ParseConfigKey("ClassTuning.Primalist.Grovekeeper.HealingDone").status == KeyParseStatus::UnsupportedSlot);

    for (char const* unknown : { "", "ClassTuning", "ClassTuning.Tinker.Demolition",
             "ClassTuning.Tinker.Demolition.PvEDamage.Extra", "ClassTuning.Tinker.Demolition.Unknown",
             "ClassTuning.UnknownClass.Class.PvEDamage", "Other.Tinker.Demolition.PvEDamage" })
        CHECK(ParseConfigKey(unknown).status == KeyParseStatus::Unknown);

    CHECK(!FindSlotForSpellEffect(887100, 2));
    CHECK(!FindSlotForSpellEffect(887190, 2));
    CHECK(!FindSlotForSpellEffect(886999, 0));
    CHECK(!FindSlotForSpellEffect(887091, 0));
    CHECK(!FindSlotForSpellEffect(887191, 0));
    CHECK(!FindSlotForSpellEffect(887000, 3));
}

static void TestOverrideTable()
{
    OverrideTable table;
    CHECK(table.enabled && table.activeCount == 0);
    CHECK(!table.ActiveOverride(887074, 0));

    auto const tinkerRef = FindSlotForSpellEffect(887074, 0);
    CHECK(tinkerRef.has_value());
    table.Set(tinkerRef->entryIndex, tinkerRef->slot, TuningOverride{ 0, 20 });
    CHECK(table.activeCount == 1);
    table.Set(tinkerRef->entryIndex, tinkerRef->slot, TuningOverride{ 5, 25 });
    CHECK(table.activeCount == 1);

    auto active = table.ActiveOverride(887074, 0);
    CHECK(active && *active == (TuningOverride{ 5, 25 }));

    auto const barbUnsupported = ParseConfigKey("ClassTuning.Barbarian.Class.DamageTaken");
    table.Set(barbUnsupported.ref->entryIndex, barbUnsupported.ref->slot, TuningOverride{ 10, 10 });
    CHECK(table.activeCount == 1);
    CHECK(!table.ActiveOverride(887000, 1));

    table.enabled = false;
    CHECK(!table.ActiveOverride(887074, 0));
    table.enabled = true;
    CHECK(table.ActiveOverride(887074, 0).has_value());

    table.ClearSlot(tinkerRef->entryIndex, tinkerRef->slot);
    CHECK(table.activeCount == 0);
    CHECK(!table.ActiveOverride(887074, 0));
}

static int DumpKeys()
{
    std::cout << EnableKey << '\n';
    for (std::size_t i = 0; i < EntryCount; ++i)
        for (TuningSlot slot : AllSlots)
            if (EntrySupported(i, slot))
                std::cout << BuildConfigKey(i, slot) << '\t'
                          << SpellIdFor(i, slot) << '\t'
                          << static_cast<unsigned>(EffectIndexFor(slot)) << '\t'
                          << ExpectedAuraName(slot) << '\n';
    return 0;
}

int main(int argc, char** argv)
{
    if (argc == 2 && std::string_view(argv[1]) == "--dump-keys")
        return DumpKeys();

    TestValueParsing();
    TestEnableParsing();
    TestEvaluateOverride();
    TestKeyAndSlotMapping();
    TestOverrideTable();
    return 0;
}
