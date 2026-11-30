/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#ifndef COA_DUNGEON_TUNING_POLICY_H
#define COA_DUNGEON_TUNING_POLICY_H

#include <algorithm>
#include <cctype>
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

inline MapPercentages ParseMapPercentages(std::string const& text)
{
    MapPercentages result;
    char const separator = text.find(';') != std::string::npos ? ';' : ' ';
    std::istringstream stream(text);
    std::string token;
    while (separator == ';' ? bool(std::getline(stream, token, ';')) : bool(stream >> token))
    {
        std::string compact;
        for (char c : token)
            if (!std::isspace(static_cast<unsigned char>(c)))
                compact += c;
        if (compact.empty())
            continue;
        std::size_t const colon = compact.find(':');
        std::string const mapText = compact.substr(0, colon);
        std::string const valueText = colon == std::string::npos ? std::string() : compact.substr(colon + 1);
        bool valid = colon != std::string::npos && !mapText.empty() && mapText.size() <= 10
            && mapText.find_first_not_of("0123456789") == std::string::npos && IsPlainNumber(valueText);
        unsigned long long const mapId = valid ? std::strtoull(mapText.c_str(), nullptr, 10) : 0;
        double const value = valid ? std::strtod(valueText.c_str(), nullptr) : 0.0;
        valid = valid && mapId <= std::numeric_limits<std::uint32_t>::max() && value > 0.0
            && value <= double(std::numeric_limits<float>::max());
        if (!valid)
        {
            std::size_t const first = token.find_first_not_of(" \t\r\n");
            std::size_t const last = token.find_last_not_of(" \t\r\n");
            result.rejected.push_back(token.substr(first, last - first + 1));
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
