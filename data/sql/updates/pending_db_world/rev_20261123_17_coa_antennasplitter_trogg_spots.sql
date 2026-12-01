-- Antennasplitter Troggs (164398): one spawn removed and one moved, as placed in game.
DELETE FROM `creature` WHERE `guid` = 9990022 AND `id` = 164398;
UPDATE `creature` SET `position_x` = -7187.929, `position_y` = -385.572, `position_z` = 396.203, `orientation` = 1.1375
    WHERE `guid` = 9990021 AND `id` = 164398;
