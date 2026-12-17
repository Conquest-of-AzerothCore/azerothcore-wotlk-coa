-- Map.dbc ships Depthbreaker's Hollow as a continent. That bypasses raid entry checks and instance saves.
-- Preserve the client's map metadata and use the existing weekly MapDifficulty rows.
INSERT INTO `map_dbc` (`ID`, `Directory`, `InstanceType`, `MapName_Lang_enUS`, `MapName_Lang_Mask`,
    `MapDescription0_Lang_Mask`, `MapDescription1_Lang_Mask`, `LoadingScreenID`, `MinimapIconScale`,
    `TimeOfDayOverride`, `MaxPlayers`)
VALUES (884, 'Feralasbossmap', 2, 'Depthbreaker''s Hollow', 16712190, 16712188, 16712188, 3, 1, -1, 40)
ON DUPLICATE KEY UPDATE `InstanceType` = 2;

INSERT INTO `instance_template` (`map`, `parent`, `script`, `allowMount`)
VALUES (884, 1, '', 1)
ON DUPLICATE KEY UPDATE `parent` = 1;
