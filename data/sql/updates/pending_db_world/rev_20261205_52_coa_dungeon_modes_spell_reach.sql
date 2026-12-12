-- Dungeon modes for coa_dungeon_spell_reach: a correction holds only on the modes in its `modes` mask (1 Normal,
-- 2 Heroic, 4 Mythic, 8 Manastorm). Existing rows keep every mode.
SELECT IF(NOT EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_dungeon_spell_reach'
            AND `COLUMN_NAME` = 'modes'),
    "ALTER TABLE `coa_dungeon_spell_reach` ADD COLUMN `modes` TINYINT UNSIGNED NOT NULL DEFAULT 15 "
        "COMMENT 'Dungeon modes: 1 Normal, 2 Heroic, 4 Mythic, 8 Manastorm; 15 all' AFTER `line_of_sight`",
    'DO 0') INTO @coa_dungeon_spell_reach_modes;
PREPARE `coa_dungeon_spell_reach_modes` FROM @coa_dungeon_spell_reach_modes;
EXECUTE `coa_dungeon_spell_reach_modes`;
DEALLOCATE PREPARE `coa_dungeon_spell_reach_modes`;
