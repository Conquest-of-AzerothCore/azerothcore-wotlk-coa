-- Dungeon modes for coa_dungeon_creature_damage: a row applies only on the modes in its `modes` mask (1 Normal,
-- 2 Heroic, 4 Mythic, 8 Manastorm). One creature and spell can carry one row per mode set; existing rows keep every mode.
SELECT IF(NOT EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS`
        WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'coa_dungeon_creature_damage'
            AND `COLUMN_NAME` = 'modes'),
    "ALTER TABLE `coa_dungeon_creature_damage` ADD COLUMN `modes` TINYINT UNSIGNED NOT NULL DEFAULT 15 "
        "COMMENT 'Dungeon modes: 1 Normal, 2 Heroic, 4 Mythic, 8 Manastorm; 15 all' AFTER `spell_id`, "
        "DROP PRIMARY KEY, ADD PRIMARY KEY (`entry`, `spell_id`, `modes`)",
    'DO 0') INTO @coa_dungeon_creature_damage_modes;
PREPARE `coa_dungeon_creature_damage_modes` FROM @coa_dungeon_creature_damage_modes;
EXECUTE `coa_dungeon_creature_damage_modes`;
DEALLOCATE PREPARE `coa_dungeon_creature_damage_modes`;
