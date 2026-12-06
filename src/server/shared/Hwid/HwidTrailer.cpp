/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "HwidTrailer.h"
#include <algorithm>

namespace Acore::Hwid
{
    namespace
    {
        constexpr std::array<uint8, 4> Magic = { 'C', 'H', 'W', '1' };
    }

    ParseResult ParseTrailer(uint8 const* tail, size_t tailLen, Trailer& out)
    {
        if (tailLen == 0)
            return ParseResult::NoTrailer;

        if (!tail || tailLen < PayloadHeaderSize + TrailerFooterSize || tailLen > MaxTrailerSize)
            return ParseResult::Malformed;

        size_t const magicPos = tailLen - Magic.size();
        for (size_t i = 0; i < Magic.size(); ++i)
            if (tail[magicPos + i] != Magic[i])
                return ParseResult::Malformed;

        size_t const lenPos = magicPos - 2;
        size_t const payloadLen = size_t(tail[lenPos]) | (size_t(tail[lenPos + 1]) << 8);
        if (payloadLen + TrailerFooterSize != tailLen)
            return ParseResult::Malformed;

        if (tail[0] != TrailerVersion)
            return ParseResult::Malformed;

        size_t const count = tail[2];
        if (count > MaxComponents || payloadLen != PayloadHeaderSize + count * ComponentSize)
            return ParseResult::Malformed;

        Trailer parsed;
        parsed.version = tail[0];
        parsed.platform = tail[1];
        parsed.components.reserve(count);
        uint8 const* cursor = tail + PayloadHeaderSize;
        for (size_t i = 0; i < count; ++i, cursor += ComponentSize)
        {
            Component component;
            component.kind = cursor[0];
            std::copy(cursor + 1, cursor + ComponentSize, component.hash.begin());
            parsed.components.push_back(component);
        }

        out = std::move(parsed);
        return ParseResult::Ok;
    }

    std::vector<uint8> EncodeTrailer(Trailer const& trailer)
    {
        size_t const payloadLen = PayloadHeaderSize + trailer.components.size() * ComponentSize;

        std::vector<uint8> bytes;
        bytes.reserve(payloadLen + TrailerFooterSize);
        bytes.push_back(trailer.version);
        bytes.push_back(trailer.platform);
        bytes.push_back(uint8(trailer.components.size()));
        for (Component const& component : trailer.components)
        {
            bytes.push_back(component.kind);
            bytes.insert(bytes.end(), component.hash.begin(), component.hash.end());
        }
        bytes.push_back(uint8(payloadLen & 0xFF));
        bytes.push_back(uint8(payloadLen >> 8));
        bytes.insert(bytes.end(), Magic.begin(), Magic.end());
        return bytes;
    }

    bool IsBanned(Trailer const& trailer, std::function<bool(Component const&)> const& isBannedHash, uint32 threshold)
    {
        size_t const count = trailer.components.size();
        if (count == 0)
            return false;

        size_t matches = 0;
        for (Component const& component : trailer.components)
            if (isBannedHash(component))
                ++matches;

        return matches > 0 && (matches >= threshold || count == 1);
    }
}
