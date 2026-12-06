-- Hardware ID bans: seen IDs per account, banned IDs, and the set each account sent at its latest login.
CREATE TABLE IF NOT EXISTS `account_hwid` (
  `account_id` INT UNSIGNED NOT NULL,
  `kind`       TINYINT UNSIGNED NOT NULL,
  `hash`       BINARY(32) NOT NULL,
  `first_seen` INT UNSIGNED NOT NULL,
  `last_seen`  INT UNSIGNED NOT NULL,
  PRIMARY KEY (`account_id`, `kind`, `hash`),
  KEY `idx_hash` (`hash`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='Hardware IDs seen per account';

CREATE TABLE IF NOT EXISTS `hwid_banned` (
  `kind`       TINYINT UNSIGNED NOT NULL,
  `hash`       BINARY(32) NOT NULL,
  `account_id` INT UNSIGNED NOT NULL COMMENT 'Account the ban was issued against',
  `bandate`    INT UNSIGNED NOT NULL,
  `unbandate`  INT UNSIGNED NOT NULL COMMENT 'Equal to bandate for a permanent ban, as account_banned',
  `bannedby`   VARCHAR(50) NOT NULL,
  `banreason`  VARCHAR(255) NOT NULL,
  `active`     TINYINT UNSIGNED NOT NULL DEFAULT 1,
  PRIMARY KEY (`kind`, `hash`, `account_id`, `bandate`),
  KEY `idx_hash` (`hash`),
  KEY `idx_account` (`account_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='Banned hardware IDs';

CREATE TABLE IF NOT EXISTS `account_hwid_session` (
  `account_id` INT UNSIGNED NOT NULL,
  `login_time` INT UNSIGNED NOT NULL,
  `hashes`     VARBINARY(264) NOT NULL COMMENT 'count x {kind, hash[32]}; empty = client sent none',
  PRIMARY KEY (`account_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='Hardware IDs of the latest authserver login';

-- Ban/unban hwid permissions, linked where ban ip / unban ip are (role 198).
DELETE FROM `rbac_permissions` WHERE `id` IN (1012, 1013);
INSERT INTO `rbac_permissions` (`id`, `name`) VALUES
(1012, 'Command: ban hwid'),
(1013, 'Command: unban hwid');

DELETE FROM `rbac_linked_permissions` WHERE `id` = 198 AND `linkedId` IN (1012, 1013);
INSERT INTO `rbac_linked_permissions` (`id`, `linkedId`) VALUES
(198, 1012),
(198, 1013);
