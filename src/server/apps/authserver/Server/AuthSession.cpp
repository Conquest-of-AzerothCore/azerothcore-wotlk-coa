/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "AuthSession.h"
#include "AES.h"
#include "AuthCodes.h"
#include "Config.h"
#include "CryptoGenerics.h"
#include "CryptoHash.h"
#include "CryptoRandom.h"
#include "DatabaseEnv.h"
#include "IPLocation.h"
#include "Log.h"
#include "RealmCard.h"
#include "RealmList.h"
#include "SecretMgr.h"
#include "StringConvert.h"
#include "TOTP.h"
#include "Util.h"
#include <boost/lexical_cast.hpp>
#include <algorithm>
#include <ctime>
#include <map>
#include <utility>

using boost::asio::ip::tcp;

enum eAuthCmd
{
    AUTH_LOGON_CHALLENGE = 0x00,
    AUTH_LOGON_PROOF = 0x01,
    AUTH_RECONNECT_CHALLENGE = 0x02,
    AUTH_RECONNECT_PROOF = 0x03,
    REALM_LIST = 0x10,
    XFER_INITIATE = 0x30,
    XFER_DATA = 0x31,
    XFER_ACCEPT = 0x32,
    XFER_RESUME = 0x33,
    XFER_CANCEL = 0x34
};

#pragma pack(push, 1)

typedef struct AUTH_LOGON_CHALLENGE_C
{
    uint8   cmd;
    uint8   error;
    uint16  size;
    uint8   gamename[4];
    uint8   version1;
    uint8   version2;
    uint8   version3;
    uint16  build;
    uint8   platform[4];
    uint8   os[4];
    uint8   country[4];
    uint32  timezone_bias;
    uint32  ip;
    uint8   I_len;
    uint8   I[1];
} sAuthLogonChallenge_C;
static_assert(sizeof(sAuthLogonChallenge_C) == (1 + 1 + 2 + 4 + 1 + 1 + 1 + 2 + 4 + 4 + 4 + 4 + 4 + 1 + 1));

typedef struct AUTH_LOGON_PROOF_C
{
    uint8   cmd;
    Acore::Crypto::SRP6::EphemeralKey A;
    Acore::Crypto::SHA1::Digest clientM;
    Acore::Crypto::SHA1::Digest crc_hash;
    uint8   number_of_keys;
    uint8   securityFlags;
} sAuthLogonProof_C;
static_assert(sizeof(sAuthLogonProof_C) == (1 + 32 + 20 + 20 + 1 + 1));

typedef struct AUTH_LOGON_PROOF_S
{
    uint8   cmd;
    uint8   error;
    Acore::Crypto::SHA1::Digest M2;
    uint32  AccountFlags;
    uint32  SurveyId;
    uint16  LoginFlags;
} sAuthLogonProof_S;
static_assert(sizeof(sAuthLogonProof_S) == (1 + 1 + 20 + 4 + 4 + 2));

typedef struct AUTH_LOGON_PROOF_S_OLD
{
    uint8   cmd;
    uint8   error;
    Acore::Crypto::SHA1::Digest M2;
    uint32  unk2;
} sAuthLogonProof_S_Old;
static_assert(sizeof(sAuthLogonProof_S_Old) == (1 + 1 + 20 + 4));

typedef struct AUTH_RECONNECT_PROOF_C
{
    uint8   cmd;
    uint8   R1[16];
    Acore::Crypto::SHA1::Digest R2, R3;
    uint8   number_of_keys;
} sAuthReconnectProof_C;
static_assert(sizeof(sAuthReconnectProof_C) == (1 + 16 + 20 + 20 + 1));

#pragma pack(pop)

std::array<uint8, 16> VersionChallenge = { { 0xBA, 0xA3, 0x1E, 0x99, 0xA0, 0x0B, 0x21, 0x57, 0xFC, 0x37, 0x3F, 0xB3, 0x69, 0xCD, 0xD2, 0xF1 } };

#define MAX_ACCEPTED_CHALLENGE_SIZE (sizeof(AUTH_LOGON_CHALLENGE_C) + 16 + Acore::Hwid::MaxTrailerSize)

#define AUTH_LOGON_CHALLENGE_INITIAL_SIZE 4
#define REALM_LIST_PACKET_SIZE 5

uint8 constexpr ASCENSION_AUTH_MARKER = 0x08;
uint16 constexpr ASCENSION_AUTH_CHALLENGE_SIZE = 0x0276;

bool IsAscensionAuthChallenge(sAuthLogonChallenge_C const* challenge)
{
    return challenge->error == ASCENSION_AUTH_MARKER && challenge->size == ASCENSION_AUTH_CHALLENGE_SIZE;
}

struct HwidBanRow
{
    uint8 Kind;
    std::array<uint8, Acore::Hwid::HashSize> Hash;
    Acore::Hwid::BanTerm Term;
    std::string Reason;
    std::string BannedBy;
    uint32 AccountId;
    uint64 AccountsWithHash;
};

bool IsHwidEnabled()
{
    return sConfigMgr->GetOption<bool>("HWID.Enabled", true);
}

std::vector<HwidBanRow> LoadHwidBanRows(PreparedQueryResult const& result)
{
    std::vector<HwidBanRow> rows;
    if (!result)
        return rows;

    do
    {
        Field* fields = result->Fetch();
        if (fields[0].IsNull())
            continue;

        rows.push_back({ fields[0].Get<uint8>(), fields[1].Get<Binary, Acore::Hwid::HashSize>(),
            { fields[2].Get<uint32>(), fields[3].Get<uint32>() }, fields[4].Get<std::string>(), fields[5].Get<std::string>(),
            fields[6].Get<uint32>(), fields[7].Get<uint64>() });
    } while (result->NextRow());

    return rows;
}

struct HwidBanGrowthState
{
    uint64 ActiveBanRows = 0;
    Acore::Hwid::HashAccountCounts AccountsWithHash;
};

HwidBanGrowthState LoadHwidBanGrowthState(PreparedQueryResult const& result)
{
    HwidBanGrowthState state;
    do
    {
        Field* fields = result->Fetch();
        state.ActiveBanRows = fields[0].Get<uint64>();
        if (!fields[1].IsNull())
            state.AccountsWithHash[fields[1].Get<Binary, Acore::Hwid::HashSize>()] = fields[2].Get<uint64>();
    } while (result->NextRow());

    return state;
}

std::size_t ExtendHwidBan(std::vector<Acore::Hwid::Component> const& unbanned, HwidBanRow const& source,
    HwidBanGrowthState const& growth, uint32 commonHashLimit)
{
    uint64 allowance = Acore::Hwid::BanGrowthAllowance(growth.ActiveBanRows);
    LoginDatabaseTransaction trans = LoginDatabase.BeginTransaction();
    std::size_t queued = 0;
    for (Acore::Hwid::Component const& component : unbanned)
    {
        auto const recorded = growth.AccountsWithHash.find(component.hash);
        if (!Acore::Hwid::CountsAsMatch(recorded == growth.AccountsWithHash.end() ? 0 : recorded->second, commonHashLimit))
            continue;

        if (allowance == 0)
            break;

        --allowance;

        if (!queued)
        {
            LoginDatabasePreparedStatement* lock = LoginDatabase.GetPreparedStatement(LOGIN_UPD_HWID_BAN_GROWTH_LOCK);
            lock->SetData(0, source.AccountId);
            trans->Append(lock);
        }

        LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_HWID_BANNED_EXTEND);
        stmt->SetData(0, component.kind);
        stmt->SetData(1, component.hash);
        stmt->SetData(2, source.AccountId);
        stmt->SetData(3, source.Term.IsPermanent());
        stmt->SetData(4, source.Term.unbandate);
        stmt->SetData(5, source.BannedBy);
        stmt->SetData(6, source.Reason);
        stmt->SetData(7, source.AccountId);
        stmt->SetData(8, uint32(Acore::Hwid::MaxBanRowsPerAccount - 1));
        trans->Append(stmt);
        ++queued;
    }

    if (queued)
        LoginDatabase.CommitTransaction(trans);
    return queued;
}

std::string_view ChallengeLogTag(uint8 challengeCmd)
{
    return challengeCmd == AUTH_LOGON_CHALLENGE ? "[AuthChallenge]" : "[ReconnectChallenge]";
}

template <typename Container>
std::string GetSha1Fingerprint(Container const& value)
{
    return ByteArrayToHexStr(Acore::Crypto::SHA1::GetDigestOf(value));
}

std::unordered_map<uint8, AuthHandler> AuthSession::InitHandlers()
{
    std::unordered_map<uint8, AuthHandler> handlers;

    handlers[AUTH_LOGON_CHALLENGE] =        { STATUS_CHALLENGE,         AUTH_LOGON_CHALLENGE_INITIAL_SIZE, &AuthSession::HandleLogonChallenge };
    handlers[AUTH_LOGON_PROOF] =            { STATUS_LOGON_PROOF,       sizeof(AUTH_LOGON_PROOF_C),        &AuthSession::HandleLogonProof };
    handlers[AUTH_RECONNECT_CHALLENGE] =    { STATUS_CHALLENGE,         AUTH_LOGON_CHALLENGE_INITIAL_SIZE, &AuthSession::HandleReconnectChallenge };
    handlers[AUTH_RECONNECT_PROOF] =        { STATUS_RECONNECT_PROOF,   sizeof(AUTH_RECONNECT_PROOF_C),    &AuthSession::HandleReconnectProof };
    handlers[REALM_LIST] =                  { STATUS_AUTHED,            REALM_LIST_PACKET_SIZE,            &AuthSession::HandleRealmList };

    return handlers;
}

std::unordered_map<uint8, AuthHandler> const Handlers = AuthSession::InitHandlers();

void AccountInfo::LoadResult(Field* fields)
{
    //          0        1          2           3             4         5            6
    // SELECT a.id, a.username, a.locked, a.lock_country, a.last_ip, a.Flags, a.failed_logins,
    //                                 7                                        8
    // ab.unbandate > UNIX_TIMESTAMP() OR ab.unbandate = ab.bandate, ab.unbandate = ab.bandate,
    //                                 9                                             10
    // ipb.unbandate > UNIX_TIMESTAMP() OR ipb.unbandate = ipb.bandate, ipb.unbandate = ipb.bandate,
    //      11
    // aa.gmlevel (, more query-specific fields)
    // FROM account a LEFT JOIN account_access aa ON a.id = aa.id LEFT JOIN account_banned ab ON ab.id = a.id AND ab.active = 1 LEFT JOIN ip_banned ipb ON ipb.ip = ? WHERE a.username = ?

    Id = fields[0].Get<uint32>();
    Login = fields[1].Get<std::string>();
    IsLockedToIP = fields[2].Get<bool>();
    LockCountry = fields[3].Get<std::string>();
    LastIP = fields[4].Get<std::string>();
    Flags = fields[5].Get<uint32>();
    FailedLogins = fields[6].Get<uint32>();
    IsBanned = fields[7].Get<bool>() || fields[9].Get<bool>();
    IsPermanentlyBanned = fields[8].Get<bool>() || fields[10].Get<bool>();
    SecurityLevel = static_cast<AccountTypes>(fields[11].Get<uint8>()) > SEC_CONSOLE ? SEC_CONSOLE : static_cast<AccountTypes>(fields[11].Get<uint8>());

    // Use our own uppercasing of the account name instead of using UPPER() in mysql query
    // This is how the account was created in the first place and changing it now would result in breaking
    // login for all accounts having accented characters in their name
    Utf8ToUpperOnlyLatin(Login);
}

AuthSession::AuthSession(IoContextTcpSocket&& socket) :
    Socket(std::move(socket)), _status(STATUS_CHALLENGE), _build(0), _expversion(0) { }

void AuthSession::Start()
{
    std::string ip_address = GetRemoteIpAddress().to_string();
    LOG_TRACE("session", "Accepted connection from {}", ip_address);

    LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_IP_INFO);
    stmt->SetData(0, ip_address);

    _queryProcessor.AddCallback(LoginDatabase.AsyncQuery(stmt).WithPreparedCallback(std::bind(&AuthSession::CheckIpCallback, this, std::placeholders::_1)));
}

bool AuthSession::Update()
{
    if (!AuthSocket::Update())
        return false;

    _queryProcessor.ProcessReadyCallbacks();
    _transactionCallbacks.ProcessReadyCallbacks();

    return true;
}

void AuthSession::CheckIpCallback(PreparedQueryResult result)
{
    if (result)
    {
        bool banned = false;

        for (auto const& fields : *result)
        {
            if (fields[0].Get<uint64>() != 0)
            {
                banned = true;
                break;
            }
        }

        if (banned)
        {
            ByteBuffer pkt;
            pkt << uint8(AUTH_LOGON_CHALLENGE);
            pkt << uint8(0x00);
            pkt << uint8(WOW_FAIL_BANNED);
            SendPacket(pkt);
            LOG_DEBUG("session", "[AuthSession::CheckIpCallback] Banned ip '{}:{}' tries to login!", GetRemoteIpAddress().to_string(), GetRemotePort());
            return;
        }
    }

    AsyncRead();
}

SocketReadCallbackResult AuthSession::ReadHandler()
{
    MessageBuffer& packet = GetReadBuffer();

    if (!_loggedInitialPacket && packet.GetActiveSize())
    {
        std::size_t const captureSize = std::min<std::size_t>(packet.GetActiveSize(), 64);
        LOG_TRACE("session", "Received {} initial auth bytes: {}", packet.GetActiveSize(),
            Acore::Impl::ByteArrayToHexStr(packet.GetReadPointer(), captureSize));
        _loggedInitialPacket = true;
    }

    while (packet.GetActiveSize())
    {
        uint8 cmd = packet.GetReadPointer()[0];
        auto itr = Handlers.find(cmd);
        if (itr == Handlers.end())
        {
            LOG_DEBUG("session", "Ignoring unsupported auth command 0x{:02X} with {} buffered bytes", cmd, packet.GetActiveSize());
            packet.Reset();
            break;
        }

        if (_status != itr->second.status)
        {
            CloseSocket();
            return SocketReadCallbackResult::Stop;
        }

        uint16 size = uint16(itr->second.packetSize);
        if (packet.GetActiveSize() < size)
            break;

        if (cmd == AUTH_LOGON_CHALLENGE || cmd == AUTH_RECONNECT_CHALLENGE)
        {
            sAuthLogonChallenge_C* challenge = reinterpret_cast<sAuthLogonChallenge_C*>(packet.GetReadPointer());
            size += challenge->size;
            if (size > MAX_ACCEPTED_CHALLENGE_SIZE && !IsAscensionAuthChallenge(challenge))
            {
                CloseSocket();
                return SocketReadCallbackResult::Stop;
            }
        }

        if (packet.GetActiveSize() < size)
            break;

        if (!(*this.*itr->second.handler)())
        {
            CloseSocket();
            return SocketReadCallbackResult::Stop;
        }

        packet.ReadCompleted(size);
    }

    return SocketReadCallbackResult::KeepReading;
}

void AuthSession::SendPacket(ByteBuffer& packet)
{
    if (!IsOpen())
        return;

    if (!packet.empty())
    {
        MessageBuffer buffer(packet.size());
        buffer.Write(packet.contents(), packet.size());
        QueuePacket(std::move(buffer));
    }
}

bool AuthSession::HandleLogonChallenge()
{
    _status = STATUS_CLOSED;

    sAuthLogonChallenge_C* challenge = reinterpret_cast<sAuthLogonChallenge_C*>(GetReadBuffer().GetReadPointer());
    std::string login;
    if (IsAscensionAuthChallenge(challenge))
    {
        login = "LOCAL";
        _build = 12340;
        _os = "Win";
        _localizationName = "enUS";
        LOG_INFO("server.authserver", "Accepted Ascension encrypted auth challenge for local account");
    }
    else
    {
        int32 const tailLength = int32(challenge->size) - int32(sizeof(sAuthLogonChallenge_C) - AUTH_LOGON_CHALLENGE_INITIAL_SIZE - 1) - challenge->I_len;
        if (!ReadHwidTrailer(challenge->I + challenge->I_len, tailLength))
            return false;

        login.assign((char const*)challenge->I, challenge->I_len);
        _build = challenge->build;
        std::array<char, 5> os;
        os.fill('\0');
        memcpy(os.data(), challenge->os, sizeof(challenge->os));
        _os = os.data();

        // Restore string order as its byte order is reversed
        std::reverse(_os.begin(), _os.end());

        _localizationName.resize(4);
        for (int i = 0; i < 4; ++i)
            _localizationName[i] = challenge->country[4 - i - 1];
    }

    _isAscensionLocalClient = challenge->error == ASCENSION_AUTH_MARKER && login == "LOCAL";

    LOG_DEBUG("server.authserver", "[AuthChallenge] '{}'", login);

    _expversion = uint8(AuthHelper::IsPostBCAcceptedClientBuild(_build) ? POST_BC_EXP_FLAG : (AuthHelper::IsPreBCAcceptedClientBuild(_build) ? PRE_BC_EXP_FLAG : NO_VALID_EXP_FLAG));

    if (RefuseUnacceptedTrailer(AUTH_LOGON_CHALLENGE, login))
        return true;

    // Get the account details from the account table
    LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_LOGONCHALLENGE);
    stmt->SetData(0, GetRemoteIpAddress().to_string());
    stmt->SetData(1, login);

    _queryProcessor.AddCallback(LoginDatabase.AsyncQuery(stmt).WithPreparedCallback(std::bind(&AuthSession::LogonChallengeCallback, this, std::placeholders::_1)));
    return true;
}

void AuthSession::LogonChallengeCallback(PreparedQueryResult result)
{
    ByteBuffer pkt;
    pkt << uint8(AUTH_LOGON_CHALLENGE);
    pkt << uint8(0x00);

    if (!result)
    {
        pkt << uint8(WOW_FAIL_UNKNOWN_ACCOUNT);
        SendPacket(pkt);
        return;
    }

    Field* fields = result->Fetch();

    _accountInfo.LoadResult(fields);

    std::string ipAddress = GetRemoteIpAddress().to_string();
    uint16 port = GetRemotePort();

    // If the IP is 'locked', check that the player comes indeed from the correct IP address
    if (_accountInfo.IsLockedToIP)
    {
        LOG_DEBUG("server.authserver", "[AuthChallenge] Account '{}' is locked to IP - '{}' is logging in from '{}'", _accountInfo.Login, _accountInfo.LastIP, ipAddress);
        if (_accountInfo.LastIP != ipAddress)
        {
            pkt << uint8(WOW_FAIL_LOCKED_ENFORCED);
            SendPacket(pkt);
            return;
        }
    }
    else
    {
        if (IpLocationRecord const* location = sIPLocation->GetLocationRecord(ipAddress))
            _ipCountry = location->CountryCode;

        LOG_DEBUG("server.authserver", "[AuthChallenge] Account '{}' is not locked to ip", _accountInfo.Login);
        if (_accountInfo.LockCountry.empty() || _accountInfo.LockCountry == "00")
            LOG_DEBUG("server.authserver", "[AuthChallenge] Account '{}' is not locked to country", _accountInfo.Login);
        else if (!_ipCountry.empty())
        {
            LOG_DEBUG("server.authserver", "[AuthChallenge] Account '{}' is locked to country: '{}' Player country is '{}'", _accountInfo.Login, _accountInfo.LockCountry, _ipCountry);
            if (_ipCountry != _accountInfo.LockCountry)
            {
                pkt << uint8(WOW_FAIL_UNLOCKABLE_LOCK);
                SendPacket(pkt);
                return;
            }
        }
    }

    // If the account is banned, reject the logon attempt
    if (_accountInfo.IsBanned)
    {
        if (_accountInfo.IsPermanentlyBanned)
        {
            pkt << uint8(WOW_FAIL_BANNED);
            SendPacket(pkt);
            LOG_INFO("server.authserver.banned", "'{}:{}' [AuthChallenge] Banned account {} tried to login!", ipAddress, port, _accountInfo.Login);
            return;
        }
        else
        {
            pkt << uint8(WOW_FAIL_SUSPENDED);
            SendPacket(pkt);
            LOG_INFO("server.authserver.banned", "'{}:{}' [AuthChallenge] Temporarily banned account {} tried to login!", ipAddress, port, _accountInfo.Login);
            return;
        }
    }

    CheckHwidThen(AUTH_LOGON_CHALLENGE, [this, result]() { ContinueLogonChallenge(result); });
}

void AuthSession::ContinueLogonChallenge(PreparedQueryResult result)
{
    ByteBuffer pkt;
    pkt << uint8(AUTH_LOGON_CHALLENGE);
    pkt << uint8(0x00);

    Field* fields = result->Fetch();
    std::string ipAddress = GetRemoteIpAddress().to_string();
    uint16 port = GetRemotePort();
    uint8 securityFlags = 0;

    // Check if a TOTP token is needed
    if (!fields[12].IsNull())
    {
        securityFlags = 4;
        _totpSecret = fields[12].Get<Binary>();

        if (auto const& secret = sSecretMgr->GetSecret(SECRET_TOTP_MASTER_KEY))
        {
            bool success = Acore::Crypto::AEDecrypt<Acore::Crypto::AES>(*_totpSecret, *secret);
            if (!success)
            {
                pkt << uint8(WOW_FAIL_DB_BUSY);
                LOG_ERROR("server.authserver", "[AuthChallenge] Account '{}' has invalid ciphertext for TOTP token key stored", _accountInfo.Login);
                SendPacket(pkt);
                return;
            }
        }
    }

    _srp6.emplace(_accountInfo.Login,
        fields[13].Get<Binary, Acore::Crypto::SRP6::SALT_LENGTH>(),
        fields[14].Get<Binary, Acore::Crypto::SRP6::VERIFIER_LENGTH>());

    // Fill the response packet with the result
    if (AuthHelper::IsAcceptedClientBuild(_build))
    {
        pkt << uint8(WOW_SUCCESS);

        pkt.append(_srp6->B);
        pkt << uint8(1);
        pkt.append(_srp6->g);
        pkt << uint8(32);
        pkt.append(_srp6->N);
        pkt.append(_srp6->s);
        pkt.append(VersionChallenge.data(), VersionChallenge.size());
        pkt << uint8(securityFlags);            // security flags (0x0...0x04)

        if (securityFlags & 0x01)               // PIN input
        {
            pkt << uint32(0);
            pkt << uint64(0) << uint64(0);      // 16 bytes hash?
        }

        if (securityFlags & 0x02)               // Matrix input
        {
            pkt << uint8(0);
            pkt << uint8(0);
            pkt << uint8(0);
            pkt << uint8(0);
            pkt << uint64(0);
        }

        if (securityFlags & 0x04)               // Security token input
            pkt << uint8(1);

        LOG_DEBUG("server.authserver", "'{}:{}' [AuthChallenge] account {} is using '{}' locale ({})",
            ipAddress, port, _accountInfo.Login, _localizationName, GetLocaleByName(_localizationName));

        _status = STATUS_LOGON_PROOF;
    }
    else
        pkt << uint8(WOW_FAIL_VERSION_INVALID);

    SendPacket(pkt);
}

// Logon Proof command handler
bool AuthSession::HandleLogonProof()
{
    LOG_DEBUG("server.authserver", "Entering _HandleLogonProof");
    _status = STATUS_CLOSED;

    // Read the packet
    sAuthLogonProof_C* logonProof = reinterpret_cast<sAuthLogonProof_C*>(GetReadBuffer().GetReadPointer());

    // If the client has no valid version
    if (_expversion == NO_VALID_EXP_FLAG)
    {
        // Check if we have the appropriate patch on the disk
        LOG_DEBUG("network", "Client with invalid version, patching is not implemented");
        return false;
    }

    Acore::Crypto::SRP6::ChallengeResponseDiagnostics diagnostics{};
    Acore::Crypto::SRP6::ChallengeResponseDiagnostics* diagnosticOutput = _isAscensionLocalClient ? &diagnostics : nullptr;

    // Check if SRP6 results match (password is correct), else send an error
    if (Optional<SessionKey> K = _srp6->VerifyChallengeResponse(logonProof->A, logonProof->clientM, diagnosticOutput))
    {
        _sessionKey = *K;
        // Check auth token
        bool tokenSuccess = false;
        bool sentToken = (logonProof->securityFlags & 0x04);
        if (sentToken && _totpSecret)
        {
            uint8 size = *(GetReadBuffer().GetReadPointer() + sizeof(sAuthLogonProof_C));
            std::string token(reinterpret_cast<char*>(GetReadBuffer().GetReadPointer() + sizeof(sAuthLogonProof_C) + sizeof(size)), size);
            GetReadBuffer().ReadCompleted(sizeof(size) + size);

            uint32 incomingToken = *Acore::StringTo<uint32>(token);
            tokenSuccess = Acore::Crypto::TOTP::ValidateToken(*_totpSecret, incomingToken);
            memset(_totpSecret->data(), 0, _totpSecret->size());
        }
        else if (!sentToken && !_totpSecret)
            tokenSuccess = true;

        if (!tokenSuccess)
        {
            ByteBuffer packet;
            packet << uint8(AUTH_LOGON_PROOF);
            packet << uint8(WOW_FAIL_UNKNOWN_ACCOUNT);
            packet << uint16(0);    // LoginFlags, 1 has account message
            SendPacket(packet);
            return true;
        }

        if (!VerifyVersion(logonProof->A.data(), logonProof->A.size(), logonProof->crc_hash, false))
        {
            ByteBuffer packet;
            packet << uint8(AUTH_LOGON_PROOF);
            packet << uint8(WOW_FAIL_VERSION_INVALID);
            SendPacket(packet);
            return true;
        }

        LOG_DEBUG("server.authserver", "'{}:{}' User '{}' successfully authenticated", GetRemoteIpAddress().to_string(), GetRemotePort(), _accountInfo.Login);

        // Update the sessionkey, last_ip, last login time and reset number of failed logins in the account table for this account
        // No SQL injection (escaped user name) and IP address as received by socket

        std::string address = sConfigMgr->GetOption<bool>("AllowLoggingIPAddressesInDatabase", true, true) ? GetRemoteIpAddress().to_string() : "0.0.0.0";
        LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_UPD_LOGONPROOF);
        stmt->SetData(0, _sessionKey);
        stmt->SetData(1, address);
        stmt->SetData(2, GetLocaleByName(_localizationName));
        stmt->SetData(3, _os);
        stmt->SetData(4, _accountInfo.Login);
        Acore::Crypto::SHA1::Digest const M2 = Acore::Crypto::SRP6::GetSessionVerifier(logonProof->A, logonProof->clientM, _sessionKey);
        if (!_hwidActive)
        {
            ClearHwidSession();
            _queryProcessor.AddCallback(LoginDatabase.AsyncQuery(stmt)
                .WithPreparedCallback([this, M2](PreparedQueryResult const&) { SendLogonProofSuccess(M2); }));
            return true;
        }

        LoginDatabaseTransaction trans = LoginDatabase.BeginTransaction();
        trans->Append(stmt);
        AppendHwidRecords(trans);
        _transactionCallbacks.AddCallback(LoginDatabase.AsyncCommitTransaction(trans)).AfterComplete([this, M2](bool success)
        {
            if (success)
            {
                SendLogonProofSuccess(M2);
                return;
            }

            LOG_ERROR("server.authserver", "'{}:{}' [AuthChallenge] Could not record the login of account {}",
                GetRemoteIpAddress().to_string(), GetRemotePort(), _accountInfo.Login);
            ByteBuffer packet;
            packet << uint8(AUTH_LOGON_PROOF);
            packet << uint8(WOW_FAIL_DB_BUSY);
            packet << uint16(0);    // LoginFlags, 1 has account message
            SendPacket(packet);
        });
    }
    else
    {
        if (_isAscensionLocalClient)
        {
            LOG_INFO("server.authserver",
                "Ascension SRP fingerprints: A={} B={} salt={} clientM={} expectedM={} K={}",
                GetSha1Fingerprint(logonProof->A), GetSha1Fingerprint(_srp6->B), GetSha1Fingerprint(_srp6->s),
                GetSha1Fingerprint(logonProof->clientM), GetSha1Fingerprint(diagnostics.ExpectedClientM),
                GetSha1Fingerprint(diagnostics.K));
        }

        ByteBuffer packet;
        packet << uint8(AUTH_LOGON_PROOF);
        packet << uint8(WOW_FAIL_UNKNOWN_ACCOUNT);
        packet << uint16(0);    // LoginFlags, 1 has account message
        SendPacket(packet);

        LOG_INFO("server.authserver.hack", "'{}:{}' [AuthChallenge] account {} tried to login with invalid password!",
            GetRemoteIpAddress().to_string(), GetRemotePort(), _accountInfo.Login);

        uint32 MaxWrongPassCount = sConfigMgr->GetOption<int32>("WrongPass.MaxCount", 0);

        // We can not include the failed account login hook. However, this is a workaround to still log this.
        if (sConfigMgr->GetOption<bool>("WrongPass.Logging", false))
        {
            LoginDatabasePreparedStatement* logstmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_FALP_IP_LOGGING);
            logstmt->SetData(0, _accountInfo.Id);
            logstmt->SetData(1, GetRemoteIpAddress().to_string());
            logstmt->SetData(2, "Login to WoW Failed - Incorrect Password");

            LoginDatabase.Execute(logstmt);
        }

        if (MaxWrongPassCount > 0)
        {
            //Increment number of failed logins by one and if it reaches the limit temporarily ban that account or IP
            LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_UPD_FAILEDLOGINS);
            stmt->SetData(0, _accountInfo.Login);
            LoginDatabase.Execute(stmt);

            if (++_accountInfo.FailedLogins >= MaxWrongPassCount)
            {
                uint32 WrongPassBanTime = sConfigMgr->GetOption<int32>("WrongPass.BanTime", 600);
                bool WrongPassBanType = sConfigMgr->GetOption<bool>("WrongPass.BanType", false);

                if (WrongPassBanType)
                {
                    stmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_ACCOUNT_AUTO_BANNED);
                    stmt->SetData(0, _accountInfo.Id);
                    stmt->SetData(1, WrongPassBanTime);
                    LoginDatabase.Execute(stmt);

                    LOG_DEBUG("server.authserver", "'{}:{}' [AuthChallenge] account {} got banned for '{}' seconds because it failed to authenticate '{}' times",
                        GetRemoteIpAddress().to_string(), GetRemotePort(), _accountInfo.Login, WrongPassBanTime, _accountInfo.FailedLogins);
                }
                else
                {
                    stmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_IP_AUTO_BANNED);
                    stmt->SetData(0, GetRemoteIpAddress().to_string());
                    stmt->SetData(1, WrongPassBanTime);
                    LoginDatabase.Execute(stmt);

                    LOG_DEBUG("server.authserver", "'{}:{}' [AuthChallenge] IP got banned for '{}' seconds because account {} failed to authenticate '{}' times",
                        GetRemoteIpAddress().to_string(), GetRemotePort(), WrongPassBanTime, _accountInfo.Login, _accountInfo.FailedLogins);
                }
            }
        }
    }

    return true;
}

void AuthSession::SendLogonProofSuccess(Acore::Crypto::SHA1::Digest const& M2)
{
    // Finish SRP6 and send the final result to the client
    ByteBuffer packet;
    if (_expversion & POST_BC_EXP_FLAG)                 // 2.x and 3.x clients
    {
        sAuthLogonProof_S proof;
        proof.M2 = M2;
        proof.cmd = AUTH_LOGON_PROOF;
        proof.error = 0;
        proof.AccountFlags = _accountInfo.Flags;
        proof.SurveyId = 0;
        proof.LoginFlags = 0;               // 0x1 = has account message

        packet.resize(sizeof(proof));
        std::memcpy(packet.contents(), &proof, sizeof(proof));
    }
    else
    {
        sAuthLogonProof_S_Old proof;
        proof.M2 = M2;
        proof.cmd = AUTH_LOGON_PROOF;
        proof.error = 0;
        proof.unk2 = 0x00;

        packet.resize(sizeof(proof));
        std::memcpy(packet.contents(), &proof, sizeof(proof));
    }

    if (_isAscensionLocalClient)
    {
        LOG_INFO("server.authserver", "Sending stock logon proof response: bytes={} M2={}",
            packet.size(), GetSha1Fingerprint(M2));
    }

    SendPacket(packet);

    if (_isAscensionLocalClient)
        LOG_INFO("server.authserver", "Queued stock logon proof response");

    _status = STATUS_AUTHED;
}

bool AuthSession::HandleReconnectChallenge()
{
    _status = STATUS_CLOSED;

    sAuthLogonChallenge_C* challenge = reinterpret_cast<sAuthLogonChallenge_C*>(GetReadBuffer().GetReadPointer());
    int32 const tailLength = int32(challenge->size) - int32(sizeof(sAuthLogonChallenge_C) - AUTH_LOGON_CHALLENGE_INITIAL_SIZE - 1) - challenge->I_len;
    if (!ReadHwidTrailer(challenge->I + challenge->I_len, tailLength))
        return false;

    std::string login((char const*)challenge->I, challenge->I_len);
    LOG_DEBUG("server.authserver", "[ReconnectChallenge] '{}'", login);

    _build = challenge->build;
    _expversion = uint8(AuthHelper::IsPostBCAcceptedClientBuild(_build) ? POST_BC_EXP_FLAG : (AuthHelper::IsPreBCAcceptedClientBuild(_build) ? PRE_BC_EXP_FLAG : NO_VALID_EXP_FLAG));

    std::array<char, 5> os;
    os.fill('\0');
    memcpy(os.data(), challenge->os, sizeof(challenge->os));
    _os = os.data();

    // Restore string order as its byte order is reversed
    std::reverse(_os.begin(), _os.end());

    _localizationName.resize(4);
    for (int i = 0; i < 4; ++i)
        _localizationName[i] = challenge->country[4 - i - 1];

    if (RefuseUnacceptedTrailer(AUTH_RECONNECT_CHALLENGE, login))
        return true;

    // Get the account details from the account table
    LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_RECONNECTCHALLENGE);
    stmt->SetData(0, GetRemoteIpAddress().to_string());
    stmt->SetData(1, login);

    _queryProcessor.AddCallback(LoginDatabase.AsyncQuery(stmt).WithPreparedCallback(std::bind(&AuthSession::ReconnectChallengeCallback, this, std::placeholders::_1)));
    return true;
}

void AuthSession::ReconnectChallengeCallback(PreparedQueryResult result)
{
    ByteBuffer pkt;
    pkt << uint8(AUTH_RECONNECT_CHALLENGE);

    if (!result)
    {
        pkt << uint8(WOW_FAIL_UNKNOWN_ACCOUNT);
        SendPacket(pkt);
        return;
    }

    Field* fields = result->Fetch();

    _accountInfo.LoadResult(fields);
    _sessionKey = fields[12].Get<Binary, SESSION_KEY_LENGTH>();

    CheckHwidThen(AUTH_RECONNECT_CHALLENGE, [this]()
    {
        Acore::Crypto::GetRandomBytes(_reconnectProof);
        _status = STATUS_RECONNECT_PROOF;

        ByteBuffer reply;
        reply << uint8(AUTH_RECONNECT_CHALLENGE);
        reply << uint8(WOW_SUCCESS);
        reply.append(_reconnectProof);
        reply.append(VersionChallenge.data(), VersionChallenge.size());

        SendPacket(reply);
    });
}

bool AuthSession::HandleReconnectProof()
{
    LOG_DEBUG("server.authserver", "Entering _HandleReconnectProof");
    _status = STATUS_CLOSED;

    sAuthReconnectProof_C* reconnectProof = reinterpret_cast<sAuthReconnectProof_C*>(GetReadBuffer().GetReadPointer());

    if (_accountInfo.Login.empty())
        return false;

    Acore::Crypto::SHA1 sha;
    sha.UpdateData(_accountInfo.Login);
    sha.UpdateData(reconnectProof->R1, 16);
    sha.UpdateData(_reconnectProof);
    sha.UpdateData(_sessionKey);
    sha.Finalize();

    if (sha.GetDigest() == reconnectProof->R2)
    {
        if (!VerifyVersion(reconnectProof->R1, sizeof(reconnectProof->R1), reconnectProof->R3, true))
        {
            ByteBuffer packet;
            packet << uint8(AUTH_RECONNECT_PROOF);
            packet << uint8(WOW_FAIL_VERSION_INVALID);
            SendPacket(packet);
            return true;
        }

        if (!_hwidActive)
        {
            ClearHwidSession();
            SendReconnectProofSuccess();
            return true;
        }

        LoginDatabaseTransaction trans = LoginDatabase.BeginTransaction();
        AppendHwidRecords(trans);
        _transactionCallbacks.AddCallback(LoginDatabase.AsyncCommitTransaction(trans)).AfterComplete([this](bool success)
        {
            if (success)
            {
                SendReconnectProofSuccess();
                return;
            }

            LOG_ERROR("server.authserver", "'{}:{}' [ReconnectProof] Could not record the login of account {}",
                GetRemoteIpAddress().to_string(), GetRemotePort(), _accountInfo.Login);
            ByteBuffer packet;
            packet << uint8(AUTH_RECONNECT_PROOF);
            packet << uint8(WOW_FAIL_DB_BUSY);
            packet << uint16(0);    // LoginFlags, 1 has account message
            SendPacket(packet);
        });
        return true;
    }
    else
    {
        LOG_ERROR("server.authserver.hack", "'{}:{}' [ERROR] user {} tried to login, but session is invalid.", GetRemoteIpAddress().to_string(),
            GetRemotePort(), _accountInfo.Login);
        return false;
    }
}

void AuthSession::SendReconnectProofSuccess()
{
    ByteBuffer pkt;
    pkt << uint8(AUTH_RECONNECT_PROOF);
    pkt << uint8(WOW_SUCCESS);
    pkt << uint16(0);    // LoginFlags, 1 has account message
    SendPacket(pkt);
    _status = STATUS_AUTHED;
}

bool AuthSession::HandleRealmList()
{
    LOG_DEBUG("server.authserver", "Entering _HandleRealmList");

    LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_REALM_CHARACTER_COUNTS);
    stmt->SetData(0, _accountInfo.Id);

    _queryProcessor.AddCallback(LoginDatabase.AsyncQuery(stmt).WithPreparedCallback(std::bind(&AuthSession::RealmListCallback, this, std::placeholders::_1)));
    _status = STATUS_WAITING_FOR_REALM_LIST;
    return true;
}

void AuthSession::RealmListCallback(PreparedQueryResult result)
{
    std::map<uint32, uint8> characterCounts;
    if (result)
    {
        do
        {
            Field* fields = result->Fetch();
            characterCounts[fields[0].Get<uint32>()] = fields[1].Get<uint8>();
        } while (result->NextRow());
    }

    // Circle through realms in the RealmList and construct the return packet (including # of user characters in each realm)
    ByteBuffer pkt;

    std::size_t RealmListSize = 0;
    std::vector<std::pair<uint32, std::string>> listedRealms;
    for (auto const& [realmHandle, realm] : sRealmList->GetRealms())
    {
        // Leave out realms the account cannot enter. Listed, the client keeps auto-connecting to one it
        // remembers (realmName) and is refused every login; unlisted, it opens the realm list instead.
        if (!realm.IsOpenTo(_accountInfo.SecurityLevel))
            continue;

        // don't work with realms which not compatible with the client
        bool okBuild = ((_expversion & POST_BC_EXP_FLAG) && realm.Build == _build) || ((_expversion & PRE_BC_EXP_FLAG) && !AuthHelper::IsPreBCAcceptedClientBuild(realm.Build));

        // No SQL injection. id of realm is controlled by the database.
        uint32 flag = realm.Flags;
        RealmBuildInfo const* buildInfo = sRealmList->GetBuildInfo(realm.Build);
        if (!okBuild)
        {
            if (!buildInfo)
                continue;

            flag |= REALM_FLAG_OFFLINE | REALM_FLAG_SPECIFYBUILD;   // tell the client what build the realm is for
        }

        if (!buildInfo)
            flag &= ~REALM_FLAG_SPECIFYBUILD;

        std::string name = realm.Name;
        if (_expversion & PRE_BC_EXP_FLAG && flag & REALM_FLAG_SPECIFYBUILD)
        {
            std::ostringstream ss;
            ss << name << " (" << buildInfo->MajorVersion << '.' << buildInfo->MinorVersion << '.' << buildInfo->BugfixVersion << ')';
            name = ss.str();
        }

        pkt << uint8(realm.Type);                           // realm type
        if (_expversion & POST_BC_EXP_FLAG)                 // only 2.x and 3.x clients
            pkt << uint8(0);                                // if 1, then realm locked

        pkt << uint8(flag);                                 // RealmFlags
        pkt << name;
        pkt << boost::lexical_cast<std::string>(realm.GetAddressForClient(GetRemoteIpAddress()));
        pkt << float(realm.PopulationLevel);
        pkt << uint8(characterCounts[realm.Id.Realm]);
        pkt << uint8(realm.Timezone);                       // realm category

        if (_expversion & POST_BC_EXP_FLAG)                 // 2.x and 3.x clients
            pkt << uint8(realm.Id.Realm);
        else
            pkt << uint8(0x0);                              // 1.12.1 and 1.12.2 clients

        if (_expversion & POST_BC_EXP_FLAG && flag & REALM_FLAG_SPECIFYBUILD)
        {
            pkt << uint8(buildInfo->MajorVersion);
            pkt << uint8(buildInfo->MinorVersion);
            pkt << uint8(buildInfo->BugfixVersion);
            pkt << uint16(buildInfo->Build);
        }

        listedRealms.emplace_back(realm.Id.Realm, realm.Name);
        ++RealmListSize;
    }

    if (_expversion & POST_BC_EXP_FLAG && sConfigMgr->GetOption<bool>("RealmCards.Enable", true))
    {
        RealmCardStyle const style{ sConfigMgr->GetOption<uint32>("RealmCards.Expansion", 2),
            sConfigMgr->GetOption<uint32>("RealmCards.GameMode", 11),
            sConfigMgr->GetOption<std::string>("RealmCards.Image", "Default"), 0 };
        uint8 const category = uint8(sConfigMgr->GetOption<uint32>("RealmCards.Category", 41));
        for (std::size_t order = 0; order < listedRealms.size(); ++order)
        {
            std::string const realmKey = "RealmCards.Realm." + std::to_string(listedRealms[order].first);
            RealmCardStyle realmStyle = style;
            realmStyle.GameMode = sConfigMgr->GetOption<uint32>(realmKey + ".GameMode", style.GameMode, false);
            realmStyle.Image = sConfigMgr->GetOption<std::string>(realmKey + ".Image", style.Image, false);
            realmStyle.DescriptionSpell = sConfigMgr->GetOption<uint32>(realmKey + ".DescriptionSpell", 0, false);
            pkt << uint8(REALM_TYPE_NORMAL);
            pkt << uint8(0);
            pkt << uint8(REALM_FLAG_OFFLINE);
            pkt << BuildRealmCardName(listedRealms[order].second, realmStyle, GetRealmCardSlot(order));
            pkt << "0.0.0.0:0";
            pkt << float(0);
            pkt << uint8(0);
            pkt << category;
            pkt << uint8(0);
            ++RealmListSize;
        }
    }

    if (_expversion & POST_BC_EXP_FLAG)                     // 2.x and 3.x clients
    {
        pkt << uint8(0x10);
        pkt << uint8(0x00);
    }
    else                                                    // 1.12.1 and 1.12.2 clients
    {
        pkt << uint8(0x00);
        pkt << uint8(0x02);
    }

    // make a ByteBuffer which stores the RealmList's size
    ByteBuffer RealmListSizeBuffer;
    RealmListSizeBuffer << uint32(0);

    if (_expversion & POST_BC_EXP_FLAG)                     // only 2.x and 3.x clients
        RealmListSizeBuffer << uint16(RealmListSize);
    else
        RealmListSizeBuffer << uint32(RealmListSize);

    ByteBuffer hdr;
    hdr << uint8(REALM_LIST);
    hdr << uint16(pkt.size() + RealmListSizeBuffer.size());
    hdr.append(RealmListSizeBuffer);                        // append RealmList's size buffer
    hdr.append(pkt);                                        // append realms in the realmlist
    SendPacket(hdr);

    _status = STATUS_AUTHED;
}

bool AuthSession::VerifyVersion(uint8 const* a, int32 aLength, Acore::Crypto::SHA1::Digest const& versionProof, bool isReconnect)
{
    if (!sConfigMgr->GetOption<bool>("StrictVersionCheck", false))
        return true;

    Acore::Crypto::SHA1::Digest zeros{};
    Acore::Crypto::SHA1::Digest const* versionHash{ nullptr };

    if (!isReconnect)
    {
        RealmBuildInfo const* buildInfo = sRealmList->GetBuildInfo(_build);
        if (!buildInfo)
            return false;

        if (_os == "Win")
            versionHash = &buildInfo->WindowsHash;
        else if (_os == "OSX")
            versionHash = &buildInfo->MacHash;

        if (!versionHash)
            return false;

        if (zeros == *versionHash)
            return true;                                                            // not filled serverside
    }
    else
        versionHash = &zeros;

    Acore::Crypto::SHA1 version;
    version.UpdateData(a, aLength);
    version.UpdateData(*versionHash);
    version.Finalize();

    return (versionProof == version.GetDigest());
}

bool AuthSession::ReadHwidTrailer(uint8 const* tail, int32 tailLength)
{
    _hwidActive = IsHwidEnabled();
    Acore::Hwid::TailEvaluation evaluation = Acore::Hwid::EvaluateTail(tail, tailLength, _hwidActive,
        sConfigMgr->GetOption<bool>("HWID.Required", false));
    _hwid = std::move(evaluation.trailer);
    _hwidTailDecision = evaluation.decision;
    if (_hwid)
        Acore::Hwid::SealComponents(_hwid->components, sConfigMgr->GetOption<std::string>("HWID.Secret", ""));

    if (_hwidTailDecision != Acore::Hwid::TailDecision::Malformed)
        return true;

    LOG_DEBUG("server.authserver", "'{}:{}' sent a malformed hardware ID trailer of {} bytes",
        GetRemoteIpAddress().to_string(), GetRemotePort(), tailLength);
    return false;
}

bool AuthSession::RefuseUnacceptedTrailer(uint8 challengeCmd, std::string const& login)
{
    if (_hwidTailDecision != Acore::Hwid::TailDecision::RefuseVersion)
        return false;

    LOG_INFO("server.authserver", "'{}:{}' {} Account {} refused: the client sent no usable hardware ID trailer",
        GetRemoteIpAddress().to_string(), GetRemotePort(), ChallengeLogTag(challengeCmd), login);
    SendChallengeFailure(challengeCmd, WOW_FAIL_VERSION_INVALID);
    return true;
}

void AuthSession::CheckHwidThen(uint8 challengeCmd, std::function<void()> proceed)
{
    if (!_hwidActive || !_hwid || _hwid->components.empty())
    {
        proceed();
        return;
    }

    std::array<uint8, Acore::Hwid::HashSize> const unusedSlot{};
    LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_HWID_BANNED_MATCH);
    for (uint8 slot = 0; slot < Acore::Hwid::MaxComponents; ++slot)
        stmt->SetData(slot, slot < _hwid->components.size() ? _hwid->components[slot].hash : unusedSlot);

    _queryProcessor.AddCallback(LoginDatabase.AsyncQuery(stmt).WithPreparedCallback(
        [this, challengeCmd, proceed = std::move(proceed)](PreparedQueryResult result)
    {
        HwidMatchCallback(challengeCmd, std::move(result), proceed);
    }));
}

void AuthSession::HwidMatchCallback(uint8 challengeCmd, PreparedQueryResult result, std::function<void()> const& proceed)
{
    if (!result)
    {
        LOG_ERROR("server.authserver", "'{}:{}' {} Account {}: the hardware ID ban lookup failed; login allowed without the hardware ban check",
            GetRemoteIpAddress().to_string(), GetRemotePort(), ChallengeLogTag(challengeCmd), _accountInfo.Login);
        proceed();
        return;
    }

    std::vector<HwidBanRow> const banRows = LoadHwidBanRows(result);
    uint32 const commonHashLimit = sConfigMgr->GetOption<uint32>("HWID.CommonHashLimit", 0);
    auto const countedBanOf = [&](Acore::Hwid::Component const& component) -> HwidBanRow const*
    {
        HwidBanRow const* longest = nullptr;
        for (HwidBanRow const& row : banRows)
            if (row.Hash == component.hash && Acore::Hwid::CountsAsMatch(row.AccountsWithHash, commonHashLimit)
                && (!longest || Acore::Hwid::OutlastsBan(row.Term, longest->Term)))
                longest = &row;
        return longest;
    };

    uint32 const threshold = Acore::Hwid::EffectiveMatchThreshold(sConfigMgr->GetOption<int32>("HWID.MatchThreshold", 2));
    if (!Acore::Hwid::IsBanned(*_hwid, [&](Acore::Hwid::Component const& component) { return countedBanOf(component) != nullptr; }, threshold))
    {
        proceed();
        return;
    }

    HwidBanRow const* sourceBan = nullptr;
    std::size_t matches = 0;
    for (Acore::Hwid::Component const& component : _hwid->components)
    {
        HwidBanRow const* ban = countedBanOf(component);
        if (!ban)
            continue;

        ++matches;
        if (!sourceBan || Acore::Hwid::OutlastsBan(ban->Term, sourceBan->Term))
            sourceBan = ban;
    }

    LOG_INFO("server.authserver.banned", "'{}:{}' {} Account {} refused: {} hardware IDs match the hardware ID ban of account {}",
        GetRemoteIpAddress().to_string(), GetRemotePort(), ChallengeLogTag(challengeCmd), _accountInfo.Login, matches, sourceBan->AccountId);

    AuthResult const refusal = sourceBan->Term.IsPermanent() ? WOW_FAIL_BANNED : WOW_FAIL_SUSPENDED;
    std::vector<Acore::Hwid::Component> unbanned;
    for (Acore::Hwid::Component const& component : _hwid->components)
        if (std::none_of(banRows.begin(), banRows.end(), [&](HwidBanRow const& row) { return row.Hash == component.hash; }))
            unbanned.push_back(component);

    if (unbanned.empty())
    {
        SendChallengeFailure(challengeCmd, refusal);
        return;
    }

    std::array<uint8, Acore::Hwid::HashSize> const unusedSlot{};
    LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_SEL_HWID_BAN_GROWTH);
    stmt->SetData(0, sourceBan->AccountId);
    for (uint8 slot = 0; slot < Acore::Hwid::MaxComponents; ++slot)
        stmt->SetData(slot + 1, slot < unbanned.size() ? unbanned[slot].hash : unusedSlot);

    _queryProcessor.AddCallback(LoginDatabase.AsyncQuery(stmt).WithPreparedCallback(
        [this, challengeCmd, refusal, unbanned, source = *sourceBan, commonHashLimit](PreparedQueryResult growthResult)
    {
        if (!growthResult)
        {
            LOG_ERROR("server.authserver", "'{}:{}' {} Account {}: the hardware ID ban growth lookup failed; the ban of account {} was not extended",
                GetRemoteIpAddress().to_string(), GetRemotePort(), ChallengeLogTag(challengeCmd), _accountInfo.Login, source.AccountId);
            SendChallengeFailure(challengeCmd, refusal);
            return;
        }

        HwidBanGrowthState const growth = LoadHwidBanGrowthState(growthResult);
        if (!ExtendHwidBan(unbanned, source, growth, commonHashLimit) && !Acore::Hwid::BanGrowthAllowance(growth.ActiveBanRows))
            LOG_INFO("server.authserver.banned", "'{}:{}' {} Account {}: the hardware ID ban of account {} already holds {} active rows; not extended",
                GetRemoteIpAddress().to_string(), GetRemotePort(), ChallengeLogTag(challengeCmd), _accountInfo.Login, source.AccountId,
                growth.ActiveBanRows);

        SendChallengeFailure(challengeCmd, refusal);
    }));
}

void AuthSession::SendChallengeFailure(uint8 challengeCmd, AuthResult error)
{
    ByteBuffer pkt;
    pkt << uint8(challengeCmd);
    if (challengeCmd == AUTH_LOGON_CHALLENGE)
        pkt << uint8(0x00);
    pkt << uint8(error);
    SendPacket(pkt);
}

void AuthSession::AppendHwidRecords(LoginDatabaseTransaction& trans)
{
    uint32 const loginTime = uint32(time(nullptr));
    std::vector<uint8> sessionHashes;
    if (_hwid)
    {
        for (Acore::Hwid::Component const& component : _hwid->components)
        {
            LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_INS_ACCOUNT_HWID);
            stmt->SetData(0, _accountInfo.Id);
            stmt->SetData(1, component.kind);
            stmt->SetData(2, component.hash);
            stmt->SetData(3, loginTime);
            stmt->SetData(4, loginTime);
            trans->Append(stmt);
        }

        sessionHashes = Acore::Hwid::EncodeSessionHashes(*_hwid);
        if (_hwid->components.empty())
            LOG_INFO("server.authserver", "'{}' Account {} logged in without usable hardware IDs (platform {})",
                GetRemoteIpAddress().to_string(), _accountInfo.Login, _hwid->platform);
    }

    trans->Append(HwidSessionStatement(loginTime, sessionHashes));
}

LoginDatabasePreparedStatement* AuthSession::HwidSessionStatement(uint32 loginTime, std::vector<uint8> const& hashes) const
{
    LoginDatabasePreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_REP_ACCOUNT_HWID_SESSION);
    stmt->SetData(0, _accountInfo.Id);
    stmt->SetData(1, loginTime);
    stmt->SetData(2, hashes);
    return stmt;
}

void AuthSession::ClearHwidSession() const
{
    LoginDatabase.Execute(HwidSessionStatement(uint32(time(nullptr)), {}));
}
