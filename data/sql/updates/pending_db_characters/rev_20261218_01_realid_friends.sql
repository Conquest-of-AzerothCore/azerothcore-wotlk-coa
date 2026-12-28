-- Real ID friends (docs/coa/realid-friends.md). account_lo < account_hi.
-- note_lo is account_lo's note about account_hi; char_lo is account_lo's offline display name (shown to account_hi).
CREATE TABLE IF NOT EXISTS `realid_friend` (
  `id` int unsigned NOT NULL AUTO_INCREMENT,
  `account_lo` int unsigned NOT NULL,
  `account_hi` int unsigned NOT NULL,
  `note_lo` varchar(127) NOT NULL DEFAULT '',
  `note_hi` varchar(127) NOT NULL DEFAULT '',
  `char_lo` varchar(25) NOT NULL,
  `char_hi` varchar(25) NOT NULL,
  `created` int unsigned NOT NULL,
  PRIMARY KEY (`id`),
  UNIQUE KEY `accounts` (`account_lo`, `account_hi`),
  KEY `account_hi` (`account_hi`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- sender_char is the character that sent the invite (the invite's display name).
CREATE TABLE IF NOT EXISTS `realid_invite` (
  `id` int unsigned NOT NULL AUTO_INCREMENT,
  `sender` int unsigned NOT NULL,
  `receiver` int unsigned NOT NULL,
  `sender_char` varchar(25) NOT NULL,
  `note` varchar(127) NOT NULL DEFAULT '',
  `created` int unsigned NOT NULL,
  PRIMARY KEY (`id`),
  UNIQUE KEY `sender_receiver` (`sender`, `receiver`),
  KEY `receiver` (`receiver`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
