SELECT IF(
    EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_fishing_event' AND `COLUMN_NAME` = 'reward_tokens'),
    'DO 0',
    'ALTER TABLE `coa_fishing_event` ADD COLUMN `reward_tokens` INT UNSIGNED NOT NULL DEFAULT ''0'' AFTER `duration_s`')
    INTO @coa_fishing_event_reward_tokens;
PREPARE `coa_fishing_event_reward_tokens` FROM @coa_fishing_event_reward_tokens;
EXECUTE `coa_fishing_event_reward_tokens`;
DEALLOCATE PREPARE `coa_fishing_event_reward_tokens`;

SELECT IF(
    EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_fishing_event' AND `COLUMN_NAME` = 'reward_runes'),
    'DO 0',
    'ALTER TABLE `coa_fishing_event` ADD COLUMN `reward_runes` INT UNSIGNED NOT NULL DEFAULT ''0'' AFTER `reward_tokens`')
    INTO @coa_fishing_event_reward_runes;
PREPARE `coa_fishing_event_reward_runes` FROM @coa_fishing_event_reward_runes;
EXECUTE `coa_fishing_event_reward_runes`;
DEALLOCATE PREPARE `coa_fishing_event_reward_runes`;

DELETE FROM `command` WHERE `name` = 'fishingevent force';
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('fishingevent force', 2, 'Syntax: .fishingevent force giant|hostile|pool #entry [#durationSeconds] [#tokens] [#runes]\nArms a fishing event for your next open-water catch. Hostile and pool events need #durationSeconds. #tokens and #runes set the reward; when both are set, one of them is paid at random.');
