-- Per-boss control rules for vanilla dungeon bosses (BossControlTargeting.h). A boss without a row spares tanks and
-- healers on every mode. `rules`: 1 spares tanks and healers, 2 spares a player who fights the boss alone, 0 no rule.
-- `modes`: 1 Normal, 2 Heroic, 4 Mythic, 8 Manastorm; outside them the boss has no control rule.
CREATE TABLE IF NOT EXISTS `coa_dungeon_boss_control` (
    `entry` INT UNSIGNED NOT NULL,
    `rules` TINYINT UNSIGNED NOT NULL DEFAULT 1,
    `modes` TINYINT UNSIGNED NOT NULL DEFAULT 15,
    `comment` VARCHAR(255) NOT NULL DEFAULT '',
    PRIMARY KEY (`entry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DELETE FROM `coa_dungeon_boss_control` WHERE `entry` IN (4275, 11487);
INSERT INTO `coa_dungeon_boss_control` (`entry`, `rules`, `modes`, `comment`) VALUES
(4275, 2, 8, 'Archmage Arugal, Manastorm: curses take tanks and healers, never a lone player'),
(11487, 3, 15, 'Magister Kalendris: spares tanks and healers, never dominates a lone player');
