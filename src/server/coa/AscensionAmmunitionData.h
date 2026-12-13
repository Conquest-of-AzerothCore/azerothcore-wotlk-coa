#ifndef ASCENSION_AMMUNITION_DATA_H
#define ASCENSION_AMMUNITION_DATA_H

#include <array>
#include <cstdint>

namespace AscensionAmmunition
{
inline constexpr std::uint32_t FrostbloomItem = 9580125;
inline constexpr std::uint32_t FrostbloomRelease = 958048;
inline constexpr std::uint32_t PlainWandShot = 5019;

constexpr std::uint32_t WandSpellForViewer(std::uint32_t castSpell, bool viewerHasRows)
{
    return viewerHasRows ? castSpell : PlainWandShot;
}

constexpr bool ShowFrostbloom(std::uint32_t equipped, std::uint32_t visible, bool showTransmog, bool showVisuals)
{
    return showVisuals && (showTransmog ? visible : equipped) == FrostbloomItem;
}

constexpr std::array<std::uint32_t, 32> FrostbloomVisual()
{
    std::array<std::uint32_t, 32> visual{};
    constexpr std::uint32_t holdWand = 372;
    constexpr std::uint32_t releaseWand = 2971;
    constexpr std::uint32_t iceImpact = 4991;
    constexpr std::uint32_t smallIceLance = 4202;
    visual[0] = FrostbloomRelease;
    visual[1] = holdWand;
    visual[2] = releaseWand;
    visual[3] = iceImpact;
    visual[7] = 1;
    visual[8] = smallIceLance;
    visual[10] = 1;
    visual[16] = 0xFFFFFFFFu;
    return visual;
}

constexpr bool IsWinterVeilShot(std::uint32_t spell)
{
    constexpr std::uint32_t Shoot = 3018;
    constexpr std::uint32_t AutoShot = 75;
    return spell == Shoot || spell == AutoShot;
}

constexpr std::uint32_t WinterVeilDisplay(std::uint32_t equipped, std::uint32_t visible, bool showTransmog)
{
    constexpr std::uint32_t WinterVeilLongbow = 9580120;
    constexpr std::uint32_t WinterVeilArbalest = 9580122;
    constexpr std::uint32_t WinterVeilArrow = 958046;
    constexpr std::uint32_t WinterVeilBolt = 958047;
    switch (showTransmog ? visible : equipped)
    {
        case WinterVeilLongbow:
            return WinterVeilArrow;
        case WinterVeilArbalest:
            return WinterVeilBolt;
        default:
            return 0;
    }
}

struct Entry
{
    std::uint32_t AppearanceId;
    std::uint32_t ItemDisplayId;
};

inline constexpr std::array<Entry, 43> Entries =
{{
    {2196, 143439},
    {2201, 143440},
    {2202, 143441},
    {2203, 143442},
    {11715, 136342},
    {14642, 143443},
    {14643, 143444},
    {14644, 143445},
    {19381, 142758},
    {19382, 142759},
    {19383, 142760},
    {19384, 142761},
    {19385, 142762},
    {19386, 142763},
    {19387, 142764},
    {19388, 142765},
    {20107, 169026},
    {20108, 169027},
    {20109, 169028},
    {20110, 169029},
    {47695, 142747},
    {47696, 142746},
    {47697, 142748},
    {47698, 142749},
    {47879, 142750},
    {122838, 143425},
    {122839, 143426},
    {122840, 143427},
    {122841, 143428},
    {122842, 143429},
    {122843, 143430},
    {122844, 143431},
    {122845, 143432},
    {122846, 143433},
    {122847, 143434},
    {122848, 143435},
    {122849, 143436},
    {122850, 143437},
    {122851, 143438},
    {233197, 142751},
    {233198, 142752},
    {233199, 142753},
    {233270, 142705},
}};
}

#endif
