-- #16868: Worldforged Spear of a Slain Hunter (96180, holds Talon Ripper) was 0.8 yd under the Un'Goro terrain at
-- (-7022.4, -213.8, -215.089). It returns to the place recorded for it, beside a bone pile that was missing here, as
-- were the dragon bones. No tilt was recorded and a level spear floats there, so it is tilted and 0.84 yd lower, with
-- its lower end in the bones. Source of the three positions and both bone objects: AscensionDB archive, world-object
-- records 96180, 98052 and 98053 (snapshot 2026-12-17). The bones' facing was not recorded and is 0.
UPDATE `gameobject` SET `position_x` = -7019.2002, `position_y` = -217.967, `position_z` = -215.9285,
    `orientation` = 6.2421, `rotation0` = -0.009199, `rotation1` = -0.448055, `rotation2` = -0.01835,
    `rotation3` = 0.89377
WHERE `guid` = 6942285 AND `id` = 96180 AND `map` = 1;

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`)
VALUES
(98052, 5, 1008469, 'Pile of Bones RPG Prop', 1),
(98053, 5, 7187, 'Dragon Bones RPG Prop', 1)
ON DUPLICATE KEY UPDATE
    `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `size` = VALUES(`size`);

DELETE FROM `gameobject` WHERE `guid` IN (15390101, 15390102);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
    `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`,
    `Comment`) VALUES
(15390101, 98052, 1, 1, 1, -7021.86, -217.545, -218.899, 0, 0, 0, 0, 1, 300, 100, 1, 'King Vashak: Pile of Bones'),
(15390102, 98053, 1, 1, 1, -7027.03, -220.953, -217.523, 0, 0, 0, 0, 1, 300, 100, 1, 'King Vashak: Dragon Bones');
