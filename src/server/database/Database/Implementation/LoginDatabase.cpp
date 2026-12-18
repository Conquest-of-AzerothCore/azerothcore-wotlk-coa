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

#include "LoginDatabase.h"
#include "MySQLPreparedStatement.h"

void LoginDatabaseConnection::DoPrepareStatements()
{
    if (!m_reconnecting)
        m_stmts.resize(MAX_LOGINDATABASE_STATEMENTS);

    PrepareStatement(LOGIN_INS_RAF_LINK_LOCK, "INSERT IGNORE INTO raf_link_lock (id) VALUES (1)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_RAF_LINK_LOCK, "UPDATE raf_link_lock SET generation = generation + 1 WHERE id = 1", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_RAF_ACCOUNT, "INSERT IGNORE INTO raf_accounts (account_id, started_at) SELECT id, UNIX_TIMESTAMP() FROM account WHERE id = ? AND recruiter <> 0", CONNECTION_BOTH);
    PrepareStatement(LOGIN_INS_RAF_PROGRESS, "INSERT IGNORE INTO raf_progress (account_id, realm_id, guid, baseline_time, played_time, session_token) VALUES (?, ?, ?, ?, ?, ?)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_UPD_RAF_PROGRESS, "UPDATE raf_progress SET qualified_seconds = LEAST(7200, qualified_seconds + IF(session_token = ?, GREATEST(played_time, ?) - played_time, 0)), played_time = IF(session_token = ?, GREATEST(played_time, ?), ?), session_token = ? WHERE account_id = ? AND realm_id = ? AND guid = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_UPD_RAF_VALIDATION, "UPDATE raf_accounts a SET validated_at = UNIX_TIMESTAMP() WHERE a.account_id = ? AND a.validated_at IS NULL AND EXISTS (SELECT 1 FROM raf_progress p WHERE p.account_id = a.account_id AND p.qualified_seconds >= 7200)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_RAF_RECRUITS, "SELECT a.id, r.validated_at, COALESCE(MAX(p.qualified_seconds), 0) FROM account a LEFT JOIN raf_accounts r ON r.account_id = a.id LEFT JOIN raf_progress p ON p.account_id = a.id WHERE a.recruiter = ? GROUP BY a.id, r.validated_at ORDER BY a.id", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_RAF_VALID_COUNT, "SELECT COUNT(*) FROM account a JOIN raf_accounts r ON r.account_id = a.id WHERE a.recruiter = ? AND r.validated_at IS NOT NULL", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_INS_RAF_CLAIM, "INSERT IGNORE INTO raf_claims (account_id, reward_id, realm_id, guid, item_id, quantity, created_at) SELECT ?, ?, ?, ?, ?, ?, UNIX_TIMESTAMP() WHERE (SELECT COUNT(*) FROM account a JOIN raf_accounts r ON r.account_id = a.id WHERE a.recruiter = ? AND r.validated_at IS NOT NULL) >= ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_RAF_CLAIMS, "SELECT claim_id, reward_id, realm_id, guid, item_id, quantity, delivered_at FROM raf_claims WHERE account_id = ? ORDER BY claim_id", CONNECTION_BOTH);
    PrepareStatement(LOGIN_UPD_RAF_CLAIM_DELIVERED, "UPDATE raf_claims SET delivered_at = UNIX_TIMESTAMP() WHERE claim_id = ? AND delivered_at IS NULL", CONNECTION_SYNCH);

    PrepareStatement(LOGIN_INS_RAF_RECRUIT_CLAIM,
        "INSERT IGNORE INTO raf_recruit_claims "
        "(account_id, reward_id, realm_id, guid, item_id, quantity, created_at) "
        "SELECT ?, ?, ?, ?, ?, ?, UNIX_TIMESTAMP() FROM account WHERE id = ? AND recruiter <> 0",
        CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_RAF_RECRUIT_CLAIMS,
        "SELECT claim_id, reward_id, realm_id, guid, item_id, quantity, delivered_at "
        "FROM raf_recruit_claims WHERE account_id = ? ORDER BY claim_id", CONNECTION_BOTH);
    PrepareStatement(LOGIN_UPD_RAF_RECRUIT_CLAIM_DELIVERED,
        "UPDATE raf_recruit_claims SET delivered_at = UNIX_TIMESTAMP() "
        "WHERE claim_id = ? AND delivered_at IS NULL", CONNECTION_SYNCH);

    // Unused hash slots are bound to 32 zero bytes, which never match a stored hash.
    // The probe row makes a successful lookup return a row (all NULL when nothing matches), so no result means a DB error.
    PrepareStatement(LOGIN_SEL_HWID_BANNED_MATCH,
        "SELECT hb.kind, hb.hash, hb.bandate, hb.unbandate, hb.banreason, hb.bannedby, hb.account_id, "
        "(SELECT COUNT(DISTINCT ah.account_id) FROM account_hwid ah WHERE ah.hash = hb.hash) "
        "FROM (SELECT 1 AS present) AS probe LEFT JOIN hwid_banned hb ON hb.active = 1 "
        "AND (hb.unbandate = hb.bandate OR hb.unbandate > UNIX_TIMESTAMP()) "
        "AND hb.hash IN (?, ?, ?, ?, ?, ?, ?, ?)", CONNECTION_BOTH);
    PrepareStatement(LOGIN_SEL_HWID_BAN_GROWTH,
        "SELECT source_bans.active_rows, ah.hash, COUNT(DISTINCT ah.account_id) "
        "FROM (SELECT COUNT(*) AS active_rows FROM hwid_banned WHERE account_id = ? AND active = 1 "
        "AND (unbandate = bandate OR unbandate > UNIX_TIMESTAMP())) AS source_bans "
        "LEFT JOIN account_hwid ah ON ah.hash IN (?, ?, ?, ?, ?, ?, ?, ?) "
        "GROUP BY source_bans.active_rows, ah.hash", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_HWID_BANNED,
        "INSERT IGNORE INTO hwid_banned (kind, hash, account_id, bandate, unbandate, bannedby, banreason, active) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, 1)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_HWID_BANNED_ISSUED_COUNT,
        "SELECT COUNT(*) FROM hwid_banned WHERE account_id = ? AND bandate = ? AND active = 1", CONNECTION_SYNCH);
    // Growth runs as one transaction per source account: the lock statement holds the account's active ban rows, so
    // concurrent growth and .unban hwid wait, and each insert re-counts them (none left: unbanned; the cap: full).
    PrepareStatement(LOGIN_UPD_HWID_BAN_GROWTH_LOCK,
        "UPDATE hwid_banned SET active = 1 WHERE account_id = ? AND active = 1", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_HWID_BANNED_EXTEND,
        "INSERT IGNORE INTO hwid_banned (kind, hash, account_id, bandate, unbandate, bannedby, banreason, active) "
        "SELECT ?, ?, ?, UNIX_TIMESTAMP(), IF(?, UNIX_TIMESTAMP(), GREATEST(?, UNIX_TIMESTAMP() + 1)), ?, ?, 1 FROM DUAL "
        "WHERE (SELECT COUNT(*) FROM hwid_banned WHERE account_id = ? AND active = 1 "
        "AND (unbandate = bandate OR unbandate > UNIX_TIMESTAMP())) BETWEEN 1 AND ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_ACCOUNT_HWID,
        "INSERT INTO account_hwid (account_id, kind, hash, first_seen, last_seen) VALUES (?, ?, ?, ?, ?) "
        "ON DUPLICATE KEY UPDATE last_seen = VALUES(last_seen)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_REP_ACCOUNT_HWID_SESSION,
        "REPLACE INTO account_hwid_session (account_id, login_time, hashes) VALUES (?, ?, ?)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_ACCOUNT_HWID_SESSION,
        "SELECT hashes FROM account_hwid_session WHERE account_id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_HWID_LATEST,
        "SELECT kind, hash FROM (SELECT kind, hash, ROW_NUMBER() OVER (PARTITION BY kind ORDER BY last_seen DESC) AS newest "
        "FROM account_hwid WHERE account_id = ? AND last_seen >= ?) AS ranked WHERE newest = 1", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_HWID_ACCOUNT_COUNTS,
        "SELECT hash, COUNT(DISTINCT account_id) FROM account_hwid WHERE hash IN (?, ?, ?, ?, ?, ?, ?, ?) GROUP BY hash", CONNECTION_BOTH);
    PrepareStatement(LOGIN_SEL_HWID_BANNED_ACTIVE_COUNT,
        "SELECT COUNT(*) FROM hwid_banned WHERE account_id = ? AND active = 1 "
        "AND (unbandate = bandate OR unbandate > UNIX_TIMESTAMP())", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_HWID_ACCOUNTS_WITH_HASHES,
        "SELECT DISTINCT account_id FROM account_hwid WHERE hash IN (?, ?, ?, ?, ?, ?, ?, ?)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_UPD_HWID_UNBAN, "UPDATE hwid_banned SET active = 0 WHERE account_id = ? AND active = 1", CONNECTION_BOTH);
    PrepareStatement(LOGIN_UPD_EXPIRED_HWID_BANS,
        "UPDATE hwid_banned SET active = 0 WHERE active = 1 AND unbandate <> bandate AND unbandate <= UNIX_TIMESTAMP()", CONNECTION_ASYNC);

    // Real ID friends invite lookup; the email parameter is upper-cased like the stored column.
    PrepareStatement(LOGIN_SEL_REALID_BY_EMAIL, "SELECT id FROM account WHERE email = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_REALID_BY_ID, "SELECT id FROM account WHERE id = ?", CONNECTION_ASYNC);

    // COUNT always returns a row: a failed read must not prove an ID absent.
    PrepareStatement(LOGIN_SEL_FRESH_CHECK_ACCOUNT_COUNT, "SELECT COUNT(*) FROM account WHERE id = ?", CONNECTION_SYNCH);

    PrepareStatement(LOGIN_SEL_LOGONCHALLENGE,
        "SELECT a.id, a.username, a.locked, a.lock_country, a.last_ip, a.Flags, a.failed_logins, "
        "ab.unbandate > UNIX_TIMESTAMP() OR ab.unbandate = ab.bandate, ab.unbandate = ab.bandate, "
        "ipb.unbandate > UNIX_TIMESTAMP() OR ipb.unbandate = ipb.bandate, ipb.unbandate = ipb.bandate, "
        "aa.gmlevel, a.totp_secret, a.salt, a.verifier "
        "FROM account a "
        "LEFT JOIN account_access aa ON a.id = aa.id "
        "LEFT JOIN account_banned ab ON ab.id = a.id AND ab.active = 1 "
        "LEFT JOIN ip_banned ipb ON ipb.ip = ? "
        "WHERE a.username = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_RECONNECTCHALLENGE,
        "SELECT a.id, a.username, a.locked, a.lock_country, a.last_ip, a.Flags, a.failed_logins, "
        "ab.unbandate > UNIX_TIMESTAMP() OR ab.unbandate = ab.bandate, ab.unbandate = ab.bandate, "
        "ipb.unbandate > UNIX_TIMESTAMP() OR ipb.unbandate = ipb.bandate, ipb.unbandate = ipb.bandate, "
        "aa.gmlevel, a.session_key "
        "FROM account a "
        "LEFT JOIN account_access aa ON a.id = aa.id "
        "LEFT JOIN account_banned ab ON ab.id = a.id AND ab.active = 1 "
        "LEFT JOIN ip_banned ipb ON ipb.ip = ? "
        "WHERE a.username = ? AND a.session_key IS NOT NULL", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_ACCOUNT_INFO_BY_NAME, "SELECT a.id, a.session_key, a.last_ip, a.locked, a.lock_country, a.expansion, a.Flags, a.mutetime, a.locale, a.recruiter, a.os, a.totaltime, "
        "aa.gmlevel, ab.unbandate > UNIX_TIMESTAMP() OR ab.unbandate = ab.bandate, r.id, ahs.hashes FROM account a LEFT JOIN account_access aa ON a.id = aa.id AND aa.RealmID IN (-1, ?) "
        "LEFT JOIN account_banned ab ON a.id = ab.id AND ab.active = 1 LEFT JOIN account r ON a.id = r.recruiter "
        "LEFT JOIN account_hwid_session ahs ON a.id = ahs.account_id WHERE a.username = ? "
        "AND a.session_key IS NOT NULL ORDER BY aa.RealmID DESC LIMIT 1", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_IP_INFO, "SELECT unbandate > UNIX_TIMESTAMP() OR unbandate = bandate AS banned, NULL as country FROM ip_banned WHERE ip = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_REALMLIST, "SELECT id, name, address, localAddress, localSubnetMask, port, icon, flag, timezone, allowedSecurityLevel, population, gamebuild FROM realmlist WHERE flag <> 3 ORDER BY name", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_DEL_EXPIRED_IP_BANS, "DELETE FROM ip_banned WHERE unbandate<>bandate AND unbandate<=UNIX_TIMESTAMP()", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_EXPIRED_ACCOUNT_BANS, "UPDATE account_banned SET active = 0 WHERE active = 1 AND unbandate<>bandate AND unbandate<=UNIX_TIMESTAMP()", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_IP_BANNED, "SELECT * FROM ip_banned WHERE ip = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_INS_IP_AUTO_BANNED, "INSERT INTO ip_banned (ip, bandate, unbandate, bannedby, banreason) VALUES (?, UNIX_TIMESTAMP(), UNIX_TIMESTAMP()+?, 'realmd', 'Failed login autoban')", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_IP_BANNED_ALL, "SELECT ip, bandate, unbandate, bannedby, banreason FROM ip_banned WHERE (bandate = unbandate OR unbandate > UNIX_TIMESTAMP()) ORDER BY unbandate", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_IP_BANNED_BY_IP, "SELECT ip, bandate, unbandate, bannedby, banreason FROM ip_banned WHERE (bandate = unbandate OR unbandate > UNIX_TIMESTAMP()) AND ip LIKE CONCAT('%%', ?, '%%') ORDER BY unbandate", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_BANNED, "SELECT bandate, unbandate FROM account_banned WHERE id = ? AND active = 1", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_BANNED_ALL, "SELECT account.id, username FROM account, account_banned WHERE account.id = account_banned.id AND active = 1 GROUP BY account.id", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_BANNED_BY_USERNAME, "SELECT account.id, username FROM account, account_banned WHERE account.id = account_banned.id AND active = 1 AND username LIKE CONCAT('%%', ?, '%%') GROUP BY account.id", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_INS_ACCOUNT_AUTO_BANNED, "INSERT INTO account_banned VALUES (?, UNIX_TIMESTAMP(), UNIX_TIMESTAMP()+?, 'realmd', 'Failed login autoban', 1)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_DEL_ACCOUNT_BANNED, "DELETE FROM account_banned WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_LOGON, "UPDATE account SET salt = ?, verifier = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_LOGONPROOF, "UPDATE account SET session_key = ?, last_ip = ?, last_login = NOW(), locale = ?, failed_logins = 0, os = ? WHERE username = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_FAILEDLOGINS, "UPDATE account SET failed_logins = failed_logins + 1 WHERE username = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_FAILEDLOGINS, "SELECT id, failed_logins FROM account WHERE username = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_ID_BY_NAME, "SELECT id FROM account WHERE username = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_LIST_BY_NAME, "SELECT id, username FROM account WHERE username = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_LIST_BY_EMAIL, "SELECT id, username FROM account WHERE email = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_NUM_CHARS_ON_REALM, "SELECT numchars FROM realmcharacters WHERE realmid = ? AND acctid= ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_REALM_CHARACTER_COUNTS, "SELECT realmid, numchars FROM realmcharacters WHERE acctid = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_ACCOUNT_BY_IP, "SELECT id, username FROM account WHERE last_ip = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_BY_ID, "SELECT 1 FROM account WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_INS_IP_BANNED, "INSERT INTO ip_banned (ip, bandate, unbandate, bannedby, banreason) VALUES (?, UNIX_TIMESTAMP(), UNIX_TIMESTAMP()+?, ?, ?)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_DEL_IP_NOT_BANNED, "DELETE FROM ip_banned WHERE ip = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_ACCOUNT_BANNED, "INSERT INTO account_banned VALUES (?, UNIX_TIMESTAMP(), UNIX_TIMESTAMP()+?, ?, ?, 1)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_ACCOUNT_NOT_BANNED, "UPDATE account_banned SET active = 0 WHERE id = ? AND active != 0", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_DEL_REALM_CHARACTERS, "DELETE FROM realmcharacters WHERE acctid = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_REP_REALM_CHARACTERS, "REPLACE INTO realmcharacters (numchars, acctid, realmid) VALUES (?, ?, ?)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_SUM_REALM_CHARACTERS, "SELECT SUM(numchars) FROM realmcharacters WHERE acctid = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_ACCOUNT, "INSERT INTO account(username, salt, verifier, expansion, reg_mail, email, joindate) VALUES(?, ?, ?, ?, ?, ?, NOW())", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_REALM_CHARACTERS_INIT, "INSERT INTO realmcharacters (realmid, acctid, numchars) SELECT realmlist.id, account.id, 0 FROM realmlist, account LEFT JOIN realmcharacters ON acctid=account.id WHERE acctid IS NULL", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_EXPANSION, "UPDATE account SET expansion = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_ACCOUNT_LOCK, "UPDATE account SET locked = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_ACCOUNT_LOCK_COUNTRY, "UPDATE account SET lock_country = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_EMAIL, "UPDATE account SET email = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_USERNAME, "UPDATE account SET username = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_MUTE_TIME, "UPDATE account SET mutetime = ? , mutereason = ? , muteby = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_MUTE_TIME_LOGIN, "UPDATE account SET mutetime = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_LAST_IP, "UPDATE account SET last_ip = ? WHERE username = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_LAST_ATTEMPT_IP, "UPDATE account SET last_attempt_ip = ? WHERE username = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_ACCOUNT_ONLINE, "UPDATE account SET online = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_UPTIME_PLAYERS, "UPDATE uptime SET uptime = ?, maxplayers = ? WHERE realmid = ? AND starttime = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_UPD_REALM_ONLINE, "UPDATE realmlist SET flag = flag & ~? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_DEL_OLD_LOGS, "DELETE FROM logs WHERE (time + ?) < ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_DEL_ACCOUNT_ACCESS, "DELETE FROM account_access WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_DEL_ACCOUNT_ACCESS_BY_REALM, "DELETE FROM account_access WHERE id = ? AND (RealmID = ? OR RealmID = -1)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_ACCOUNT_ACCESS, "INSERT INTO account_access (id,gmlevel,RealmID) VALUES (?, ?, ?)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_GET_ACCOUNT_ID_BY_USERNAME, "SELECT id FROM account WHERE username = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_GET_ACCOUNT_ACCESS_GMLEVEL, "SELECT gmlevel FROM account_access WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_GET_GMLEVEL_BY_REALMID, "SELECT gmlevel FROM account_access WHERE id = ? AND (RealmID = ? OR RealmID = -1)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_GET_USERNAME_BY_ID, "SELECT username FROM account WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_CHECK_PASSWORD, "SELECT salt, verifier FROM account WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_CHECK_PASSWORD_BY_NAME, "SELECT salt, verifier FROM account WHERE username = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_FLAG, "SELECT Flags FROM account WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_UPD_SET_ACCOUNT_FLAG, "UPDATE account SET Flags = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_PINFO, "SELECT a.username, aa.gmlevel, a.email, a.reg_mail, a.last_ip, DATE_FORMAT(a.last_login, '%Y-%m-%d %T'), a.mutetime, a.mutereason, a.muteby, a.failed_logins, a.locked, a.OS FROM account a LEFT JOIN account_access aa ON (a.id = aa.id AND (aa.RealmID = ? OR aa.RealmID = -1)) WHERE a.id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_PINFO_BANS, "SELECT unbandate, bandate = unbandate, bannedby, banreason FROM account_banned WHERE id = ? AND active ORDER BY bandate ASC LIMIT 1", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_INFO_DETAILED, "SELECT a.username, aa.gmlevel, a.email, a.reg_mail, a.last_ip, DATE_FORMAT(a.last_login, '%Y-%m-%d %T'), a.mutetime, a.mutereason, a.muteby, a.failed_logins, a.locked, a.OS, a.expansion, a.Flags, DATE_FORMAT(a.joindate, '%Y-%m-%d %T'), a.totaltime, a.lock_country FROM account a LEFT JOIN account_access aa ON (a.id = aa.id AND (aa.RealmID = ? OR aa.RealmID = -1)) WHERE a.id = ? ORDER BY aa.RealmID DESC LIMIT 1", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_GM_ACCOUNTS, "SELECT a.username, aa.gmlevel FROM account a, account_access aa WHERE a.id=aa.id AND aa.gmlevel >= ? AND (aa.realmid = -1 OR aa.realmid = ?)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_INFO, "SELECT a.username, a.last_ip, aa.gmlevel, a.expansion FROM account a LEFT JOIN account_access aa ON (a.id = aa.id) WHERE a.id = ? ORDER BY a.last_ip", CONNECTION_SYNCH); // Only used in ".account onlinelist" command
    PrepareStatement(LOGIN_SEL_ACCOUNT_ACCESS_GMLEVEL_TEST, "SELECT 1 FROM account_access WHERE id = ? AND gmlevel > ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_ACCESS, "SELECT a.id, aa.gmlevel, aa.RealmID FROM account a LEFT JOIN account_access aa ON (a.id = aa.id) WHERE a.username = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_UPD_RAF_RECRUITER,
        "WITH RECURSIVE ancestors AS (SELECT id, recruiter FROM account WHERE id = ? "
        "UNION DISTINCT SELECT a.id, a.recruiter FROM account a JOIN ancestors p ON a.id = p.recruiter) "
        "UPDATE account recruit JOIN (SELECT COUNT(*) AS blocked FROM ancestors WHERE id = ?) ancestry "
        "JOIN (SELECT COUNT(*) AS used FROM raf_accounts r JOIN account a ON a.id = r.account_id "
        "WHERE a.recruiter <> 0 AND r.shared_address = ?) shared "
        "SET recruit.recruiter = ? WHERE recruit.id = ? AND recruit.recruiter = 0 AND ancestry.blocked = 0 "
        "AND (? IS NULL OR shared.used < ?)",
        CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_RAF_LINKED_ACCOUNT,
        "INSERT IGNORE INTO raf_accounts (account_id, started_at, shared_address) "
        "SELECT id, UNIX_TIMESTAMP(), ? FROM account WHERE id = ? AND recruiter = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_RAF_SHARED_ADDRESS_LINKS,
        "SELECT COUNT(*) FROM raf_accounts r JOIN account a ON a.id = r.account_id "
        "WHERE a.recruiter <> 0 AND r.shared_address = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_RAF_STATUS, "SELECT recruiter FROM account WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_ACCOUNT_RECRUITER, "SELECT 1 FROM account WHERE recruiter = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_BANS, "SELECT 1 FROM account_banned WHERE id = ? AND active = 1 UNION SELECT 1 FROM ip_banned WHERE ip = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_ACCOUNT_WHOIS, "SELECT username, email, last_ip FROM account WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_LAST_ATTEMPT_IP, "SELECT last_attempt_ip FROM account WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_LAST_IP, "SELECT last_ip FROM account WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_REALMLIST_SECURITY_LEVEL, "SELECT allowedSecurityLevel from realmlist WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_UPD_REALMLIST_SECURITY_LEVEL, "UPDATE realmlist SET allowedSecurityLevel = ? WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_DEL_ACCOUNT, "DELETE FROM account WHERE id = ?", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_AUTOBROADCAST, "SELECT id, weight, text FROM autobroadcast WHERE realmid = ? OR realmid = -1", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_AUTOBROADCAST_LOCALIZED, "SELECT id, locale, text FROM autobroadcast_locale WHERE realmid = ? OR realmid = -1", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_INS_AUTOBROADCAST, "INSERT INTO autobroadcast (realmid, weight, text) VALUES (?, ?, ?)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_DEL_AUTOBROADCAST, "DELETE FROM autobroadcast WHERE id = ? AND (realmid = ? OR realmid = -1)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_INS_AUTOBROADCAST_LOCALE, "REPLACE INTO autobroadcast_locale (realmid, id, locale, text) VALUES (?, ?, ?, ?)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_DEL_AUTOBROADCAST_LOCALE, "DELETE FROM autobroadcast_locale WHERE id = ? AND (realmid = ? OR realmid = -1)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_AUTOBROADCAST_BY_ID, "SELECT 1 FROM autobroadcast WHERE id = ? AND (realmid = ? OR realmid = -1)", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_AUTOBROADCAST_LOCALE_BY_ID, "SELECT locale, text FROM autobroadcast_locale WHERE (realmid = ? OR realmid = -1) AND id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_AUTOBROADCAST_MAX_ID, "SELECT MAX(id) FROM autobroadcast WHERE realmid = ? OR realmid = -1", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_MOTD, "SELECT text FROM motd WHERE realmid = ? OR realmid = -1 ORDER BY realmid DESC", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_SEL_MOTD_LOCALE, "SELECT locale, text FROM motd_localized WHERE realmid = ? OR realmid = -1 ORDER BY realmid DESC", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_REP_MOTD, "REPLACE INTO motd (realmid, text) VALUES (?, ?)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_REP_MOTD_LOCALE, "REPLACE INTO motd_localized (realmid, locale, text) VALUES (?, ?, ?)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_INS_ACCOUNT_MUTE, "INSERT INTO account_muted VALUES (?, UNIX_TIMESTAMP(), ?, ?, ?)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_ACCOUNT_MUTE_INFO, "SELECT mutedate, mutetime, mutereason, mutedby FROM account_muted WHERE guid = ? ORDER BY mutedate ASC", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_DEL_ACCOUNT_MUTED, "DELETE FROM account_muted WHERE guid = ?", CONNECTION_ASYNC);
    // 0: uint32, 1: uint32, 2: uint8, 3: uint32, 4: string // Complete name: "Login_Insert_AccountLoginDeLete_IP_Logging"
    PrepareStatement(LOGIN_INS_ALDL_IP_LOGGING, "INSERT INTO logs_ip_actions (account_id,character_guid,type,ip,systemnote,unixtime,time) VALUES (?, ?, ?, (SELECT last_ip FROM account WHERE id = ?), ?, unix_timestamp(NOW()), NOW())", CONNECTION_ASYNC);
    // 0: uint32, 1: uint32, 2: uint8, 3: uint32, 4: string // Complete name: "Login_Insert_FailedAccountLogin_IP_Logging"
    PrepareStatement(LOGIN_INS_FACL_IP_LOGGING, "INSERT INTO logs_ip_actions (account_id,character_guid,type,ip,systemnote,unixtime,time) VALUES (?, ?, ?, (SELECT last_attempt_ip FROM account WHERE id = ?), ?, unix_timestamp(NOW()), NOW())", CONNECTION_ASYNC);
    // 0: uint32, 1: uint32, 2: uint8, 3: string, 4: string // Complete name: "Login_Insert_CharacterDelete_IP_Logging"
    PrepareStatement(LOGIN_INS_CHAR_IP_LOGGING, "INSERT INTO logs_ip_actions (account_id,character_guid,type,ip,systemnote,unixtime,time) VALUES (?, ?, ?, ?, ?, unix_timestamp(NOW()), NOW())", CONNECTION_ASYNC);
    // 0: string, 1: string, 2: string                      // Complete name: "Login_Insert_Failed_Account_Login_due_password_IP_Logging"
    PrepareStatement(LOGIN_INS_FALP_IP_LOGGING, "INSERT INTO logs_ip_actions (account_id,character_guid,type,ip,systemnote,unixtime,time) VALUES (?, 0, 1, ?, ?, unix_timestamp(NOW()), NOW())", CONNECTION_ASYNC);

    // DB logging
    PrepareStatement(LOGIN_INS_LOG, "INSERT INTO logs (time, realm, type, level, string) VALUES (?, ?, ?, ?, ?)", CONNECTION_ASYNC);

    // TOTP
    PrepareStatement(LOGIN_SEL_SECRET_DIGEST, "SELECT digest FROM secret_digest WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_INS_SECRET_DIGEST, "INSERT INTO secret_digest (id, digest) VALUES (?,?)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_DEL_SECRET_DIGEST, "DELETE FROM secret_digest WHERE id = ?", CONNECTION_ASYNC);

    PrepareStatement(LOGIN_SEL_ACCOUNT_TOTP_SECRET, "SELECT totp_secret FROM account WHERE id = ?", CONNECTION_SYNCH);
    PrepareStatement(LOGIN_UPD_ACCOUNT_TOTP_SECRET, "UPDATE account SET totp_secret = ? WHERE id = ?", CONNECTION_ASYNC);

    PrepareStatement(LOGIN_INS_UPTIME, "INSERT INTO uptime (realmid, starttime, uptime, revision) VALUES (?, ?, 0, ?)", CONNECTION_ASYNC);

    PrepareStatement(LOGIN_GET_EMAIL_BY_ID, "SELECT email FROM account WHERE id = ?", CONNECTION_SYNCH);

    // RBAC
    PrepareStatement(LOGIN_SEL_RBAC_ACCOUNT_PERMISSIONS, "SELECT permissionId, granted FROM rbac_account_permissions WHERE accountId = ? AND (realmId = ? OR realmId = -1) ORDER BY permissionId, realmId", CONNECTION_BOTH);
    PrepareStatement(LOGIN_INS_RBAC_ACCOUNT_PERMISSION, "INSERT INTO rbac_account_permissions (accountId, permissionId, granted, realmId) VALUES (?, ?, ?, ?) ON DUPLICATE KEY UPDATE granted = VALUES(granted)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_DEL_RBAC_ACCOUNT_PERMISSION, "DELETE FROM rbac_account_permissions WHERE accountId = ? AND permissionId = ? AND (realmId = ? OR realmId = -1)", CONNECTION_ASYNC);
    PrepareStatement(LOGIN_SEL_RBAC_DEFAULT_PERMISSIONS, "SELECT secId, permissionId FROM rbac_default_permissions WHERE (realmId = ? OR realmId = -1) ORDER BY secId ASC", CONNECTION_SYNCH);
}

LoginDatabaseConnection::LoginDatabaseConnection(MySQLConnectionInfo& connInfo) : MySQLConnection(connInfo)
{
}

LoginDatabaseConnection::LoginDatabaseConnection(ProducerConsumerQueue<SQLOperation*>* q, MySQLConnectionInfo& connInfo) : MySQLConnection(q, connInfo)
{
}

LoginDatabaseConnection::~LoginDatabaseConnection()
{
}
