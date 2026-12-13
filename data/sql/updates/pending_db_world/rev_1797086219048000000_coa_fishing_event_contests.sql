SELECT IF(
    EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_fishing_event' AND `COLUMN_NAME` = 'game_event'),
    'DO 0',
    'ALTER TABLE `coa_fishing_event` ADD COLUMN `game_event` SMALLINT UNSIGNED NOT NULL DEFAULT ''0'' '
        'AFTER `reward_runes`')
    INTO @coa_fishing_event_game_event;
PREPARE `coa_fishing_event_game_event` FROM @coa_fishing_event_game_event;
EXECUTE `coa_fishing_event_game_event`;
DEALLOCATE PREPARE `coa_fishing_event_game_event`;

SELECT IF(
    EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_fishing_event' AND `INDEX_NAME` = 'PRIMARY'
            AND `COLUMN_NAME` = 'game_event'),
    'DO 0',
    'ALTER TABLE `coa_fishing_event` DROP PRIMARY KEY, '
        'ADD PRIMARY KEY (`zone_or_area`, `event_type`, `entry`, `game_event`)')
    INTO @coa_fishing_event_contest_key;
PREPARE `coa_fishing_event_contest_key` FROM @coa_fishing_event_contest_key;
EXECUTE `coa_fishing_event_contest_key`;
DEALLOCATE PREPARE `coa_fishing_event_contest_key`;

DELETE FROM `coa_fishing_event` WHERE `zone_or_area` = 33 AND `game_event` = 15;
INSERT INTO `coa_fishing_event`
    (`zone_or_area`, `event_type`, `entry`, `weight`, `duration_s`, `reward_tokens`, `reward_runes`, `game_event`,
    `comment`) VALUES
(33, 0, 6364, 2, 0, 4, 80, 15, 'Stranglethorn Fishing Extravaganza: 32 Pound Catfish'),
(33, 1, 1150, 1, 60, 8, 160, 15, 'Stranglethorn Fishing Extravaganza: River Crocolisk'),
(33, 2, 180684, 2, 120, 4, 80, 15, 'Stranglethorn Fishing Extravaganza: Greater Sagefish School');
