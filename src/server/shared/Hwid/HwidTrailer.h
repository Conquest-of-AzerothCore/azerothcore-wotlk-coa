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

#ifndef ACORE_HWID_TRAILER_H
#define ACORE_HWID_TRAILER_H

#include "Define.h"
#include <array>
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Acore::Hwid
{
    constexpr uint8 TrailerVersion = 1;
    constexpr size_t MaxComponents = 8;
    constexpr size_t HashSize = 32;
    constexpr size_t ComponentSize = 1 + HashSize;
    constexpr size_t PayloadHeaderSize = 3;
    constexpr size_t TrailerFooterSize = 2 + 4;
    constexpr size_t MaxTrailerSize = PayloadHeaderSize + MaxComponents * ComponentSize + TrailerFooterSize;
    constexpr uint8 PlatformWindows = 0;
    constexpr uint8 PlatformWineFirst = 1;
    constexpr uint8 PlatformWineLast = 3;
    constexpr uint8 MinKind = 1;
    constexpr uint8 MaxKind = 7;
    constexpr uint8 KindSystemUuid = 1;
    constexpr uint8 KindBaseboard = 2;
    constexpr uint8 KindSystemDisk = 3;
    constexpr uint8 KindTpm = 4;
    constexpr uint8 KindPrimaryMac = 5;
    constexpr uint8 KindHostDisk = 6;
    constexpr uint8 KindHostMac = 7;
    // Active hwid_banned rows per source account, the .ban hwid rows included; growth stops there.
    constexpr uint64 MaxBanRowsPerAccount = 16;
    // Leading hash bytes shown to staff: enough to compare two machines, too few to forge a trailer from.
    constexpr size_t FingerprintBytes = 8;
    constexpr size_t MinSecretLength = 32;

    struct Component
    {
        uint8 kind = 0;
        std::array<uint8, HashSize> hash{};
    };

    struct Trailer
    {
        uint8 version = TrailerVersion;
        uint8 platform = PlatformWindows;
        std::vector<Component> components;
    };

    enum class ParseResult
    {
        NoTrailer,
        Ok,
        Malformed
    };

    enum class TailDecision
    {
        Accept,
        RefuseVersion,
        Malformed
    };

    struct TailEvaluation
    {
        TailDecision decision = TailDecision::Malformed;
        std::optional<Trailer> trailer;
    };

    using HashAccountCounts = std::map<std::array<uint8, HashSize>, uint64>;

    struct BanTerm
    {
        uint32 bandate;
        uint32 unbandate;

        bool IsPermanent() const { return unbandate == bandate; }
    };

    bool IsUsableSecret(std::string_view secret);
    // The client's hash key ships in the client, so its hashes can be reversed by guessing serials. Each hash becomes
    // HMAC-SHA256(secret, kind || hash) before it is stored or matched; the secret never enters the database.
    void SealComponents(std::vector<Component>& components, std::string_view secret);
    ParseResult ParseTrailer(uint8 const* tail, size_t tailLen, Trailer& out);
    std::optional<std::vector<uint8>> EncodeTrailer(Trailer const& trailer);
    uint8 DeviceClass(uint8 kind);
    // Counts matching device classes against the threshold (below 1 acts as 1); one sent class needs one match.
    bool IsBanned(Trailer const& trailer, std::function<bool(Component const&)> const& isBannedHash, uint32 threshold);
    bool IsTrailerAccepted(std::optional<Trailer> const& trailer, bool required);
    TailEvaluation EvaluateTail(uint8 const* tail, int32 tailLength, bool enabled, bool required);
    uint64 BanGrowthAllowance(uint64 activeBanRows);
    uint32 EffectiveMatchThreshold(int32 configured);
    bool CountsAsMatch(uint64 accountsWithHash, uint32 commonHashLimit);
    std::vector<Component> WithoutCommonHashes(std::vector<Component> const& components,
        HashAccountCounts const& accountsWithHash, uint32 commonHashLimit);
    bool OutlastsBan(BanTerm const& candidate, BanTerm const& current);
    std::vector<uint8> EncodeSessionHashes(Trailer const& trailer);
    std::optional<std::vector<Component>> DecodeSessionHashes(std::vector<uint8> const& bytes);
    // 0: neither exists. No value: the name is an account and also a character of another account.
    std::optional<uint32> ChooseBanTargetAccount(uint32 namedAccountId, uint32 characterAccountId);
    std::string_view KindName(uint8 kind);
    // "Disk 0123456789abcdef, MAC ..." in the order given; empty for no components.
    std::string DescribeComponents(std::vector<Component> const& components);
}

#endif
