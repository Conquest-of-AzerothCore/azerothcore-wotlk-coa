DROP TABLE IF EXISTS `coa_fishing_event`;
CREATE TABLE `coa_fishing_event` (
  `zone_or_area` MEDIUMINT UNSIGNED NOT NULL,
  `event_type` TINYINT UNSIGNED NOT NULL,
  `entry` INT UNSIGNED NOT NULL,
  `weight` INT UNSIGNED NOT NULL DEFAULT '1',
  `duration_s` INT UNSIGNED NOT NULL DEFAULT '0',
  `comment` VARCHAR(255) NOT NULL DEFAULT '',
  PRIMARY KEY (`zone_or_area`, `event_type`, `entry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='CoA random fishing events';
