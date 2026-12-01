-- Fretful Withered Treants thinned and the Moonbathed Necklace set down (World Edit), on the slimmer silver
-- night elf necklace model
DELETE FROM `creature_addon` WHERE `guid` IN (9007012, 9007014, 9007018, 9007019, 9007022, 9007024, 9007025);
DELETE FROM `creature` WHERE `guid` IN (9007012, 9007014, 9007018, 9007019, 9007022, 9007024, 9007025) AND `id` = 161787;

UPDATE `gameobject` SET `position_x` = 10705.215, `position_y` = 769.89, `position_z` = 1322.589, `orientation` = 4.1573,
    `rotation0` = 0.0423747, `rotation1` = -0.0761464, `rotation2` = -0.484453, `rotation3` = -0.870466
WHERE `guid` = 6941964 AND `id` = 1344800;

UPDATE `gameobject_template` SET `displayId` = 1032915 WHERE `entry` = 1344800;
