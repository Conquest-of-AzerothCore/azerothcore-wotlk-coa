-- Dungeon modes for coa_boss_leash (1 Normal, 2 Heroic, 4 Mythic, 8 Manastorm). `modes` lists the modes on which the
-- boss resets when it leaves the area; the default 6 (Heroic and Mythic) is the rule every leash had so far.
-- `target_modes` lists the modes on which it also resets when its target leaves the area: it replaces `target`, whose
-- 1 meant every mode.
SELECT IF(NOT EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_boss_leash'
            AND `COLUMN_NAME` = 'modes'),
    "ALTER TABLE `coa_boss_leash` ADD COLUMN `modes` TINYINT UNSIGNED NOT NULL DEFAULT 6 "
        "COMMENT 'Modes on which the boss resets outside the area: 1 Normal, 2 Heroic, 4 Mythic, 8 Manastorm' "
        "AFTER `radius`",
    'DO 0') INTO @coa_boss_leash_modes;
PREPARE `coa_boss_leash_modes` FROM @coa_boss_leash_modes;
EXECUTE `coa_boss_leash_modes`;
DEALLOCATE PREPARE `coa_boss_leash_modes`;

SELECT IF(NOT EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_boss_leash'
            AND `COLUMN_NAME` = 'target_modes'),
    "ALTER TABLE `coa_boss_leash` ADD COLUMN `target_modes` TINYINT UNSIGNED NOT NULL DEFAULT 0 "
        "COMMENT 'Modes on which it also resets when its target is outside the area; 0 none' AFTER `modes`",
    'DO 0') INTO @coa_boss_leash_target_modes;
PREPARE `coa_boss_leash_target_modes` FROM @coa_boss_leash_target_modes;
EXECUTE `coa_boss_leash_target_modes`;
DEALLOCATE PREPARE `coa_boss_leash_target_modes`;

SELECT IF(EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_boss_leash'
            AND `COLUMN_NAME` = 'target'),
    "UPDATE `coa_boss_leash` SET `target_modes` = IF(`target` = 1, 15, 0)",
    'DO 0') INTO @coa_boss_leash_target_migrate;
PREPARE `coa_boss_leash_target_migrate` FROM @coa_boss_leash_target_migrate;
EXECUTE `coa_boss_leash_target_migrate`;
DEALLOCATE PREPARE `coa_boss_leash_target_migrate`;

SELECT IF(EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_boss_leash'
            AND `COLUMN_NAME` = 'target'),
    "ALTER TABLE `coa_boss_leash` DROP COLUMN `target`",
    'DO 0') INTO @coa_boss_leash_target_drop;
PREPARE `coa_boss_leash_target_drop` FROM @coa_boss_leash_target_drop;
EXECUTE `coa_boss_leash_target_drop`;
DEALLOCATE PREPARE `coa_boss_leash_target_drop`;
