-- Fretful Withered Treants thinned and the Moonbathed Necklace set down (World Edit), on the slimmer silver
-- night elf necklace model
DELETE FROM `creature_addon` WHERE `guid` IN (9007012, 9007014, 9007018, 9007019, 9007022, 9007024, 9007025);
DELETE FROM `creature` WHERE `guid` IN (9007012, 9007014, 9007018, 9007019, 9007022, 9007024, 9007025) AND `id1` = 161787;

UPDATE `gameobject` SET `position_x` = 10704.944, `position_y` = 768.92, `position_z` = 1322.587, `orientation` = 5.9026,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.189146, `rotation3` = 0.981949
WHERE `guid` = 6941964 AND `id` = 1344800;

UPDATE `gameobject_template` SET `displayId` = 1032915 WHERE `entry` = 1344800;
