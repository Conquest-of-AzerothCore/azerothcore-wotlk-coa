CREATE TABLE IF NOT EXISTS `coa_dungeon_mark_boss_pairs` (
    `entry` INT UNSIGNED NOT NULL,
    `partner` INT UNSIGNED NOT NULL,
    `comment` VARCHAR(255) NOT NULL DEFAULT '',
    PRIMARY KEY (`entry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

DELETE FROM `coa_dungeon_mark_boss_pairs` WHERE `entry` IN (7267, 7797, 5719, 5722);
INSERT INTO `coa_dungeon_mark_boss_pairs` (`entry`, `partner`, `comment`) VALUES
    (7267, 7797, 'Zul''Farrak - Chief Ukorz Sandscalp and Ruuzlu: the second kill gives the Mark'),
    (7797, 7267, 'Zul''Farrak - Ruuzlu and Chief Ukorz Sandscalp: the second kill gives the Mark'),
    (5719, 5722, 'Sunken Temple - Morphaz and Hazzas: the second kill gives the Mark'),
    (5722, 5719, 'Sunken Temple - Hazzas and Morphaz: the second kill gives the Mark');
