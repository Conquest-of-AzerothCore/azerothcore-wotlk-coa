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

#ifndef __AUTHSESSION_H__
#define __AUTHSESSION_H__

#include "AsyncCallbackProcessor.h"
#include "AuthCodes.h"
#include "BigNumber.h"
#include "ByteBuffer.h"
#include "Common.h"
#include "CryptoHash.h"
#include "DatabaseEnvFwd.h"
#include "HwidTrailer.h"
#include "Optional.h"
#include "QueryResult.h"
#include "SRP6.h"
#include "Socket.h"
#include "Transaction.h"
#include <boost/asio/ip/tcp.hpp>

using boost::asio::ip::tcp;

class Field;
struct AuthHandler;

enum AuthStatus
{
    STATUS_CHALLENGE = 0,
    STATUS_LOGON_PROOF,
    STATUS_RECONNECT_PROOF,
    STATUS_AUTHED,
    STATUS_WAITING_FOR_REALM_LIST,
    STATUS_CLOSED
};

// cppcheck-suppress ctuOneDefinitionRuleViolation
struct AccountInfo
{
    void LoadResult(Field* fields);

    uint32 Id = 0;
    std::string Login;
    bool IsLockedToIP = false;
    std::string LockCountry;
    std::string LastIP;
    uint32 Flags;
    uint32 FailedLogins = 0;
    bool IsBanned = false;
    bool IsPermanentlyBanned = false;
    AccountTypes SecurityLevel = SEC_PLAYER;
};

class AuthSession final : public Socket<AuthSession>
{
    typedef Socket<AuthSession> AuthSocket;

public:
    static std::unordered_map<uint8, AuthHandler> InitHandlers();

    AuthSession(IoContextTcpSocket&& socket);

    void Start() override;
    bool Update() final;

    void SendPacket(ByteBuffer& packet);

protected:
    SocketReadCallbackResult ReadHandler() final;

private:
    bool HandleLogonChallenge();
    bool HandleLogonProof();
    bool HandleReconnectChallenge();
    bool HandleReconnectProof();
    bool HandleRealmList();

    void CheckIpCallback(PreparedQueryResult result);
    void LogonChallengeCallback(PreparedQueryResult result);
    void ReconnectChallengeCallback(PreparedQueryResult result);
    void ContinueLogonChallenge(PreparedQueryResult result);
    void RealmListCallback(PreparedQueryResult result);

    bool ReadHwidTrailer(uint8 const* tail, int32 tailLength);
    bool RefuseUnacceptedTrailer(uint8 challengeCmd, std::string const& login);
    void CheckHwidThen(uint8 challengeCmd, std::function<void()> proceed);
    void HwidMatchCallback(uint8 challengeCmd, PreparedQueryResult result, std::function<void()> const& proceed);
    void SendChallengeFailure(uint8 challengeCmd, AuthResult error);
    void AppendHwidRecords(LoginDatabaseTransaction& trans);
    LoginDatabasePreparedStatement* HwidSessionStatement(uint32 loginTime, std::vector<uint8> const& hashes) const;
    void ClearHwidSession() const;
    void SendLogonProofSuccess(Acore::Crypto::SHA1::Digest const& M2);
    void SendReconnectProofSuccess();

    bool VerifyVersion(uint8 const* a, int32 aLength, Acore::Crypto::SHA1::Digest const& versionProof, bool isReconnect);

    Optional<Acore::Crypto::SRP6> _srp6;
    SessionKey _sessionKey = {};
    std::array<uint8, 16> _reconnectProof = {};

    AuthStatus _status;
    AccountInfo _accountInfo;
    Optional<std::vector<uint8>> _totpSecret;
    std::string _localizationName;
    std::string _os;
    std::string _ipCountry;
    uint16 _build;
    uint8 _expversion;
    bool _loggedInitialPacket = false;
    bool _isAscensionLocalClient = false;
    bool _hwidActive = false;
    Acore::Hwid::TailDecision _hwidTailDecision = Acore::Hwid::TailDecision::Accept;
    std::optional<Acore::Hwid::Trailer> _hwid;

    QueryCallbackProcessor _queryProcessor;
    AsyncCallbackProcessor<TransactionCallback> _transactionCallbacks;
};

#pragma pack(push, 1)

struct AuthHandler
{
    AuthStatus status;
    std::size_t packetSize;
    bool (AuthSession::* handler)();
};

#pragma pack(pop)

#endif
