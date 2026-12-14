CREATE TABLE IF NOT EXISTS `character_callboard_pvp_victims` (
    `reset_time` BIGINT NOT NULL,
    `killer_guid` INT UNSIGNED NOT NULL,
    `victim_key` BIGINT UNSIGNED NOT NULL,
    PRIMARY KEY (`reset_time`, `killer_guid`, `victim_key`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
