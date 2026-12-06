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
#include "HMAC.h"
#include <algorithm>
#include <set>

namespace Acore::Hwid
{
    namespace
    {
        constexpr std::array<uint8, 4> Magic = { 'C', 'H', 'W', '1' };

        bool IsAllZero(std::array<uint8, HashSize> const& hash)
        {
            return std::all_of(hash.begin(), hash.end(), [](uint8 byte) { return byte == 0; });
        }

        bool HasValidComponents(std::vector<Component> const& components)
        {
            std::set<uint8> seenKinds;
            for (Component const& component : components)
            {
                if (component.kind < MinKind || component.kind > MaxKind || IsAllZero(component.hash))
                    return false;

                if (!seenKinds.insert(component.kind).second)
                    return false;
            }
            return true;
        }
    }

    bool IsUsableSecret(std::string_view secret)
    {
        return secret.size() >= MinSecretLength;
    }

    void SealComponents(std::vector<Component>& components, std::string_view secret)
    {
        for (Component& component : components)
        {
            std::array<uint8, ComponentSize> clientValue;
            clientValue[0] = component.kind;
            std::copy(component.hash.begin(), component.hash.end(), clientValue.begin() + 1);
            Acore::Crypto::HMAC_SHA256 hmac(reinterpret_cast<uint8 const*>(secret.data()), secret.size());
            hmac.UpdateData(clientValue.data(), clientValue.size());
            hmac.Finalize();
            component.hash = hmac.GetDigest();
        }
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

        if (!HasValidComponents(parsed.components))
            return ParseResult::Malformed;

        out = std::move(parsed);
        return ParseResult::Ok;
    }

    std::optional<std::vector<uint8>> EncodeTrailer(Trailer const& trailer)
    {
        if (trailer.components.size() > MaxComponents)
            return std::nullopt;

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

    uint8 DeviceClass(uint8 kind)
    {
        switch (kind)
        {
            case KindHostMac:
                return KindPrimaryMac;
            case KindHostDisk:
                return KindSystemDisk;
            default:
                return kind;
        }
    }

    bool IsBanned(Trailer const& trailer, std::function<bool(Component const&)> const& isBannedHash, uint32 threshold)
    {
        std::set<uint8> sentClasses;
        std::set<uint8> matchedClasses;
        for (Component const& component : trailer.components)
        {
            sentClasses.insert(DeviceClass(component.kind));
            if (isBannedHash(component))
                matchedClasses.insert(DeviceClass(component.kind));
        }

        size_t const matches = matchedClasses.size();
        return matches > 0 && (matches >= threshold || sentClasses.size() == 1);
    }

    bool IsTrailerAccepted(std::optional<Trailer> const& trailer, bool required)
    {
        if (!required)
            return true;

        if (!trailer)
            return false;

        if (!trailer->components.empty())
            return true;

        return trailer->platform >= PlatformWineFirst && trailer->platform <= PlatformWineLast;
    }

    TailEvaluation EvaluateTail(uint8 const* tail, int32 tailLength, bool enabled, bool required)
    {
        TailEvaluation evaluation;
        if (tailLength < 0)
            return evaluation;

        if (!enabled)
        {
            if (size_t(tailLength) <= MaxTrailerSize)
                evaluation.decision = TailDecision::Accept;
            return evaluation;
        }

        Trailer trailer;
        switch (ParseTrailer(tail, size_t(tailLength), trailer))
        {
            case ParseResult::Ok:
                evaluation.trailer = std::move(trailer);
                break;
            case ParseResult::NoTrailer:
                break;
            default:
                return evaluation;
        }

        evaluation.decision = IsTrailerAccepted(evaluation.trailer, required) ? TailDecision::Accept : TailDecision::RefuseVersion;
        return evaluation;
    }

    uint64 BanGrowthAllowance(uint64 activeBanRows)
    {
        return activeBanRows >= MaxBanRowsPerAccount ? 0 : MaxBanRowsPerAccount - activeBanRows;
    }

    uint32 EffectiveMatchThreshold(int32 configured)
    {
        return uint32(std::max<int32>(configured, 1));
    }

    bool CountsAsMatch(uint64 accountsWithHash, uint32 commonHashLimit)
    {
        return commonHashLimit == 0 || accountsWithHash <= commonHashLimit;
    }

    std::vector<Component> WithoutCommonHashes(std::vector<Component> const& components,
        HashAccountCounts const& accountsWithHash, uint32 commonHashLimit)
    {
        std::vector<Component> kept;
        for (Component const& component : components)
        {
            auto const recorded = accountsWithHash.find(component.hash);
            if (CountsAsMatch(recorded == accountsWithHash.end() ? 0 : recorded->second, commonHashLimit))
                kept.push_back(component);
        }
        return kept;
    }

    bool OutlastsBan(BanTerm const& candidate, BanTerm const& current)
    {
        if (current.IsPermanent())
            return false;

        return candidate.IsPermanent() || candidate.unbandate > current.unbandate;
    }

    std::vector<uint8> EncodeSessionHashes(Trailer const& trailer)
    {
        std::vector<uint8> bytes;
        bytes.reserve(trailer.components.size() * ComponentSize);
        for (Component const& component : trailer.components)
        {
            bytes.push_back(component.kind);
            bytes.insert(bytes.end(), component.hash.begin(), component.hash.end());
        }
        return bytes;
    }

    std::optional<std::vector<Component>> DecodeSessionHashes(std::vector<uint8> const& bytes)
    {
        if (bytes.size() % ComponentSize != 0 || bytes.size() / ComponentSize > MaxComponents)
            return std::nullopt;

        std::vector<Component> components;
        for (size_t offset = 0; offset < bytes.size(); offset += ComponentSize)
        {
            Component component{ bytes[offset], {} };
            std::copy_n(bytes.begin() + offset + 1, HashSize, component.hash.begin());
            components.push_back(component);
        }
        return components;
    }

    std::optional<uint32> ChooseBanTargetAccount(uint32 namedAccountId, uint32 characterAccountId)
    {
        if (namedAccountId && characterAccountId && namedAccountId != characterAccountId)
            return std::nullopt;

        return namedAccountId ? namedAccountId : characterAccountId;
    }

    std::string_view KindName(uint8 kind)
    {
        switch (kind)
        {
            case KindSystemUuid:
                return "System UUID";
            case KindBaseboard:
                return "Board";
            case KindSystemDisk:
                return "Disk";
            case KindTpm:
                return "TPM";
            case KindPrimaryMac:
                return "MAC";
            case KindHostDisk:
                return "Host disk";
            case KindHostMac:
                return "Host MAC";
            default:
                return "Unknown";
        }
    }

    std::string DescribeComponents(std::vector<Component> const& components)
    {
        static constexpr char HexDigits[] = "0123456789abcdef";

        std::string text;
        for (Component const& component : components)
        {
            if (!text.empty())
                text += ", ";

            text += KindName(component.kind);
            text += ' ';
            for (size_t i = 0; i < FingerprintBytes; ++i)
            {
                text += HexDigits[component.hash[i] >> 4];
                text += HexDigits[component.hash[i] & 0x0F];
            }
        }
        return text;
    }
}
