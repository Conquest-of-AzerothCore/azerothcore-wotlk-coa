-- Blackrock Caverns (map 645) could not be entered on foot (#16716). The client carries both trigger boxes, but the
-- world had no rows for them, so walking into the doorway under Blackrock Mountain did nothing.
--
-- WHERE EACH VALUE COMES FROM
--   triggers  AreaTrigger.dbc 6108 (the doorway, map 0) and 6011 (inside, map 645), copied as they are:
--     box_x, box_y, box_z and box_o become length, width, height and orientation.
--   arrival points  inside, the Dungeon Finder's entrance for Blackrock Caverns (lfg_dungeon_template 45, 1045 and
--     2045); outside, on the server floor 10 yd in front of the doorway's box, facing away from it.
--   portal objects  CoA's own type-31 portals from the client object cache: normal 6300939, heroic 6300940, mythic
--     6300941, and 6300942, the portal inside that leads out. The cache has no positions for them. They stand on the
--     server floor at the face of the trigger box the player walks toward, as the Vaults of the Inquisition's do.
--
-- Gameobject guid block 7912700-7912799.

DELETE FROM `areatrigger` WHERE `entry` IN (6108, 6011);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`)
VALUES
(6108, 0, -7570.48, -1330.47, 245.54, 0, 5, 5, 5, 0),
(6011, 645, 214.39, 1141.73, 207.16, 0, 40, 5, 20, 0);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (6108, 6011);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`,
    `target_position_z`, `target_orientation`)
VALUES
(6108, 'Blackrock Mountain - Blackrock Caverns', 645, 209.903, 1133.02, 205.569, 4.67748),
(6011, 'Blackrock Caverns - Blackrock Mountain', 0, -7570.48, -1318, 245.54, 1.5707964);

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `size`,
    `Data0`, `Data1`, `AIName`, `ScriptName`)
VALUES
(6300939, 31, 8196, 'Doodad_InstanceNewPortal_Purple01', '', '', 1, 645, 0, '', ''),
(6300940, 31, 8197, 'Doodad_InstanceNewPortal_Purple_Skull01', '', '', 1, 645, 1, '', ''),
(6300941, 31, 9040, 'Doodad_InstancePortal_Green_5Man_Mythic01', '', '', 1, 645, 2, '', ''),
(6300942, 31, 8196, 'Doodad_InstanceNewPortal_Purple02', '', '', 2.75, 0, 0, '', '')
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
    `IconName` = VALUES(`IconName`), `castBarCaption` = VALUES(`castBarCaption`), `size` = VALUES(`size`),
    `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `AIName` = VALUES(`AIName`),
    `ScriptName` = VALUES(`ScriptName`);

DELETE FROM `gameobject` WHERE `guid` IN (7912700, 7912701, 7912702, 7912703);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`,
    `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`,
    `animprogress`, `state`, `ScriptName`, `Comment`)
VALUES
(7912700, 6300939, 0, 0, 0, 1, 1, -7570.48, -1327.97, 245.54, 1.5707964, 0, 0, 0.7071068, 0.7071068, 300, 100, 1, '',
    'CoA Blackrock Caverns portal (normal): trigger 6108, on the floor at the box face'),
(7912701, 6300940, 0, 0, 0, 1, 1, -7570.48, -1327.97, 245.54, 1.5707964, 0, 0, 0.7071068, 0.7071068, 300, 100, 1, '',
    'CoA Blackrock Caverns portal (heroic): trigger 6108, on the floor at the box face'),
(7912702, 6300941, 0, 0, 0, 1, 1, -7570.48, -1327.97, 245.54, 1.5707964, 0, 0, 0.7071068, 0.7071068, 300, 100, 1, '',
    'CoA Blackrock Caverns portal (mythic): trigger 6108, on the floor at the box face'),
(7912703, 6300942, 645, 0, 0, 7, 1, 214.39, 1139.23, 206.195, 4.712389, 0, 0, 0.7071068, -0.7071068, 300, 100, 1, '',
    'CoA Blackrock Caverns exit portal: trigger 6011, on the floor at the box face');
