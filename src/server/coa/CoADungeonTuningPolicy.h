/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#ifndef COA_DUNGEON_TUNING_POLICY_H
#define COA_DUNGEON_TUNING_POLICY_H

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace DungeonTuning
{
constexpr float MinimumPercent = 5.0f;
constexpr float MaximumPercent = 1100.0f;

inline float ClampPercent(float percent)
{
    return std::clamp(percent, MinimumPercent, MaximumPercent);
}

inline std::int32_t ClampTrashSpellCap(std::int32_t cap)
{
    return cap > 0 ? cap : 0;
}

inline bool IsFinitePercent(float percent)
{
    return std::isfinite(percent);
}

struct MapPercentages
{
    std::map<std::uint32_t, float> entries;
    std::vector<std::string> rejected;
};

inline bool IsPlainNumber(std::string const& text)
{
    std::size_t const point = text.find('.');
    std::string const integer = text.substr(0, point);
    std::string const fraction = point == std::string::npos ? std::string() : text.substr(point + 1);
    if (integer.empty() || integer.find_first_not_of("0123456789") != std::string::npos)
        return false;
    return point == std::string::npos
        || (!fraction.empty() && fraction.find_first_not_of("0123456789") == std::string::npos);
}

inline std::string NormalizeMapPercentages(std::string const& text)
{
    auto const space = [](char c) { return std::isspace(static_cast<unsigned char>(c)) != 0; };
    std::string normalized;
    for (std::size_t i = 0; i < text.size(); ++i)
    {
        char const c = text[i];
        if (c == ';')
        {
            normalized += ' ';
            continue;
        }
        if (space(c))
        {
            std::size_t next = i;
            while (next < text.size() && space(text[next]))
                ++next;
            bool const joinsColon = (!normalized.empty() && normalized.back() == ':')
                || (next < text.size() && text[next] == ':');
            if (!joinsColon)
                normalized += ' ';
            i = next - 1;
            continue;
        }
        normalized += c;
    }
    return normalized;
}

inline MapPercentages ParseMapPercentages(std::string const& text)
{
    MapPercentages result;
    std::istringstream stream(NormalizeMapPercentages(text));
    std::string token;
    while (stream >> token)
    {
        std::size_t const colon = token.find(':');
        std::string const mapText = token.substr(0, colon);
        std::string const valueText = colon == std::string::npos ? std::string() : token.substr(colon + 1);
        bool valid = colon != std::string::npos && !mapText.empty() && mapText.size() <= 10
            && mapText.find_first_not_of("0123456789") == std::string::npos && IsPlainNumber(valueText);
        unsigned long long const mapId = valid ? std::strtoull(mapText.c_str(), nullptr, 10) : 0;
        double const value = valid ? std::strtod(valueText.c_str(), nullptr) : 0.0;
        valid = valid && mapId <= std::numeric_limits<std::uint32_t>::max() && value > 0.0
            && value <= double(std::numeric_limits<float>::max());
        if (!valid)
        {
            result.rejected.push_back(token);
            continue;
        }
        result.entries[std::uint32_t(mapId)] = ClampPercent(float(value));
    }
    return result;
}

inline std::string FormatMapPercentages(std::map<std::uint32_t, float> const& entries)
{
    std::ostringstream stream;
    for (auto const& [mapId, percent] : entries)
        stream << (stream.tellp() > 0 ? " " : "") << mapId << ':' << percent;
    return stream.str();
}
}

#endif
