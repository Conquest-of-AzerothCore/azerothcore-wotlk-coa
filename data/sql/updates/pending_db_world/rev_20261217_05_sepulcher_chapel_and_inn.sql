-- Sepulcher spots set in game with World Edit: Diana and Wilson Crowder, and Father Graveshire with weapons out
UPDATE `creature` SET `position_x` = 506.094, `position_y` = 1598.066, `position_z` = 127.021, `orientation` = 1.528 WHERE `guid` = 12105004 AND `id` = 360006;
UPDATE `creature` SET `position_x` = 504.786, `position_y` = 1598.223, `position_z` = 127.004, `orientation` = 1.1196 WHERE `guid` = 12105003 AND `id` = 360005;
UPDATE `creature` SET `position_x` = 521.677, `position_y` = 1585.147, `position_z` = 127.622, `orientation` = 1.4966 WHERE `guid` = 12105005 AND `id` = 35914;

DELETE FROM `creature_addon` WHERE `guid` = 12105005;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105005, 0, 0, 0, 1, 0, 0, '');

-- Sepulcher crypts, the left-hand passage off the hall, gated as set by the contributor with World Edit (matching the
-- realm footage, Primitivebee, Blood Elf Templar part 8): two Sepulcher Gate panels across the passage mouth and a third
-- turned panel just inside it
DELETE FROM `gameobject` WHERE `guid` IN (12142472, 12142473, 12143926);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12142472, 326540, 0, 130, 13023, 1, 1, 529.97, 1663.179, 107.558, 4.7062, 0, 0, -0.709292, 0.704915, 300, 100, 1, '', 0, 'Sepulcher crypt west passage gate, left panel'),
(12142473, 326540, 0, 130, 13023, 1, 1, 540.03, 1663.2, 107.558, 4.7588, 0, 0, -0.690509, 0.723324, 300, 100, 1, '', 0, 'Sepulcher crypt west passage gate, right panel'),
(12143926, 326540, 0, 130, 13023, 1, 1, 535.926, 1665.202, 107.558, 0.6182, 0, 0, 0.304201, 0.952608, 300, 100, 1, '', 0, 'Sepulcher crypt west passage gate, turned panel inside');

-- Sepulcher crypts, Hadrec's war room: the Brown Table (12106200) back to stock size (1.74 -> 1.0, top 1.34 yd up) with the
-- scrolls and map moved down onto it and drawn in toward its middle; set with World Edit: two Silverpine Deathguards
-- added by the stairs (held still like the war-room guard, not swinging at dummies), the war-room guard and Advisor
-- Sorrelon moved, weapons sheathed on two guards
UPDATE `gameobject_scale` SET `scale` = 1 WHERE `guid` = 12106200;
UPDATE `gameobject` SET `position_x` = 575.67, `position_y` = 1744.71, `position_z` = 92.67 WHERE `guid` = 12106202;
UPDATE `gameobject` SET `position_x` = 576.47, `position_y` = 1744.19, `position_z` = 92.67 WHERE `guid` = 12106203;
UPDATE `gameobject` SET `position_x` = 575.67, `position_y` = 1743.5, `position_z` = 92.67 WHERE `guid` = 12106204;
UPDATE `gameobject` SET `position_x` = 577.25, `position_y` = 1743.68, `position_z` = 92.67 WHERE `guid` = 12106205;
UPDATE `gameobject` SET `position_x` = 578.49, `position_y` = 1744.42, `position_z` = 92.67 WHERE `guid` = 12106206;
UPDATE `gameobject` SET `position_x` = 578.6, `position_y` = 1743.16, `position_z` = 92.67 WHERE `guid` = 12106207;

DELETE FROM `creature` WHERE `guid` IN (12142460, 12142462);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142460, 500341, 0, 130, 13023, 1, 1, 1, 592.285, 1724.235, 94.338, 2.725, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, crypt stairs (World Edit)'),
(12142462, 500341, 0, 130, 13023, 1, 1, 1, 589.465, 1726.804, 94.323, 5.5068, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, crypt stairs (World Edit)');

DELETE FROM `creature_addon` WHERE `guid` IN (12106001, 12142460);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12106001, 0, 0, 0, 0, 0, 0, ''),
(12142460, 0, 0, 0, 0, 0, 0, '');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-12142460, -12142462) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-12142460, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Silverpine Deathguard - On Reset - Set Emote State None'),
(-12142462, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Silverpine Deathguard - On Reset - Set Emote State None');

UPDATE `creature` SET `position_x` = 580.4, `position_y` = 1740, `position_z` = 91.37, `orientation` = 2.2341 WHERE `guid` = 12106001 AND `id` = 500341;
UPDATE `creature` SET `position_x` = 574.974, `position_y` = 1740.395, `position_z` = 91.328, `orientation` = 1.0222 WHERE `guid` = 17631 AND `id` = 16288;

-- Sepulcher crypt training hall, set in game with World Edit: two more Target Dummies on the east side and two
-- Silverpine Deathguards drilling at them (the entry's swing script)
DELETE FROM `gameobject` WHERE `guid` IN (12142496, 12142497);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12142496, 326569, 0, 130, 13023, 1, 1, 599.039, 1693.97, 94.346, 3.2174, 0, 0, 0.999281, -0.037904, 300, 100, 1, '', 0, 'Sepulcher Target Dummy, training hall east (World Edit)'),
(12142497, 326569, 0, 130, 13023, 1, 1, 598.77, 1699.57, 94.346, 3.1821, 0, 0, 0.999795, -0.02024, 300, 100, 1, '', 0, 'Sepulcher Target Dummy, training hall east (World Edit)');

DELETE FROM `creature` WHERE `guid` IN (12142465, 12142466);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142465, 500341, 0, 130, 13023, 1, 1, 1, 595.994, 1693.921, 94.346, 0.1779, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, training hall east (World Edit)'),
(12142466, 500341, 0, 130, 13023, 1, 1, 1, 595.756, 1699.805, 94.346, 6.1658, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, training hall east (World Edit)');

-- Silverpine, set in game with World Edit: two Silverpine Deathguards moved from the Sepulcher to the road south of it,
-- and a Moonrage Whitescalp moved
UPDATE `creature` SET `position_x` = 581.57, `position_y` = 1403.142, `position_z` = 94.054, `orientation` = 5.1605 WHERE `guid` = 17868 AND `id` = 7489;
UPDATE `creature` SET `position_x` = 594.123, `position_y` = 1407.672, `position_z` = 94.314, `orientation` = 5.0191 WHERE `guid` = 17641 AND `id` = 7489;
UPDATE `creature` SET `position_x` = 556.721, `position_y` = 1367.019, `position_z` = 88.785, `orientation` = 3.7585 WHERE `guid` = 19165 AND `id` = 1769;

-- Mura Runetotem (8385): spot set in game with World Edit
UPDATE `creature` SET `position_x` = 456.679, `position_y` = 1608.851, `position_z` = 140.935, `orientation` = 3.0752 WHERE `guid` = 17633 AND `id` = 8385;

-- Sepulcher inn, upper floor: the Exhausted Adventurer moved out of the fireplace (World Edit) and a Cozy Fire lit in it
UPDATE `creature` SET `position_x` = 425.503, `position_y` = 1622.826, `position_z` = 146.646, `orientation` = 4.6625 WHERE `guid` = 12105120 AND `id` = 360120;

DELETE FROM `gameobject` WHERE `guid` = 12106317;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12106317, 3797, 0, 0, 0, 1, 1, 426, 1619.5, 146.88, 1.96, 0, 0, 0.8329, 0.5534, 300, 100, 1, '', 0, 'Cozy Fire, Sepulcher inn upper floor fireplace');

-- Sepulcher graveyard: both Memorial Plaques laid over the obelisks' own plaques (TombstoneMonument01 face at
-- 0.76 yd, 1.0-1.43 yd up, leaning back 4.75 deg), 1.1 scale to cover it; Killian's had been on the wrong face.
-- World Edit: Father Killian beside his obelisk; Brother Greyson moved and set to work (emote state 69)
UPDATE `gameobject` SET `position_x` = 556.221, `position_y` = 1645.058, `position_z` = 138.294, `orientation` = 3.9848,
    `rotation0` = 0.03783, `rotation1` = 0.01697, `rotation2` = 0.91166, `rotation3` = -0.40885 WHERE `guid` = 12105108;
UPDATE `gameobject` SET `position_x` = 547.3, `position_y` = 1655.317, `position_z` = 138.23, `orientation` = 4.671,
    `rotation0` = 0.02992, `rotation1` = 0.02871, `rotation2` = 0.72095, `rotation3` = -0.69174 WHERE `guid` = 12105109;

DELETE FROM `gameobject_scale` WHERE `guid` IN (12105108, 12105109);
INSERT INTO `gameobject_scale` (`guid`, `scale`) VALUES
(12105108, 1.1),
(12105109, 1.1);

UPDATE `creature` SET `position_x` = 547.194, `position_y` = 1652.987, `position_z` = 137.373, `orientation` = 1.5005 WHERE `guid` = 12105117 AND `id` = 360017;
UPDATE `creature` SET `position_x` = 568.046, `position_y` = 1479.651, `position_z` = 110.515, `orientation` = 5.5806 WHERE `guid` = 12105118 AND `id` = 360118;

DELETE FROM `creature_addon` WHERE `guid` = 12105118;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105118, 0, 0, 0, 1, 69, 0, '');

-- Sepulcher chapel, from World Edit: the Ghoulish Altar Boy moved, two more added, Shadow Priest Allister turned
UPDATE `creature` SET `position_x` = 535.364, `position_y` = 1427.68, `position_z` = 100.938, `orientation` = 4.7606 WHERE `guid` = 12105121 AND `id` = 360122;
UPDATE `creature` SET `position_x` = 531.861, `position_y` = 1419.26, `position_z` = 100.938, `orientation` = 0.5116 WHERE `guid` = 17866 AND `id` = 2121;

DELETE FROM `creature` WHERE `guid` IN (12142469, 12142470);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12142469, 360122, 0, 0, 0, 1, 1, 0, 541.747, 1419.37, 100.938, 2.9408, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Ghoulish Altar Boy (chapel, World Edit)'),
(12142470, 360122, 0, 0, 0, 1, 1, 0, 525.439, 1418.581, 101.632, 6.2819, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Ghoulish Altar Boy (chapel, World Edit)');

-- Sierra Mogart <Food & Drink>, Sepulcher inn: look set with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 360018 AND `display_id` = 58;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360018, 58, 5, 1, 1, 22, 4, 9, 20, 0, 0, 0, 0, 5029, 147559, 0, 14891, 6663, 0, 0, 0, 0);

-- Sepulcher, from World Edit: Edwin Harly and Innkeeper Bates moved
UPDATE `creature` SET `position_x` = 573.656, `position_y` = 1556.243, `position_z` = 133.525, `orientation` = 0.2681 WHERE `guid` = 17624 AND `id` = 2140;
UPDATE `creature` SET `position_x` = 429.747, `position_y` = 1627.719, `position_z` = 141.881, `orientation` = 5.3528 WHERE `guid` = 17865 AND `id` = 6739;

-- Sepulcher inn, from World Edit: Jenna Bates moved
UPDATE `creature` SET `position_x` = 425.041, `position_y` = 1628.328, `position_z` = 141.875, `orientation` = 4.759 WHERE `guid` = 12105100 AND `id` = 360121;

-- Sepulcher inn upper floor, from World Edit: the fireplace Cozy Fire re-placed and at full size (this spawn only;
-- the stock template stays 0.84)
DELETE FROM `gameobject` WHERE `guid` IN (12106317, 12142522);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12142522, 3797, 0, 0, 0, 1, 1, 425.561, 1619.197, 146.781, 4.5996, 0, 0, -0.745839, 0.666127, 300, 100, 1, '', 0, 'Cozy Fire, Sepulcher inn upper floor fireplace');

DELETE FROM `gameobject_scale` WHERE `guid` IN (12106317, 12142522);
INSERT INTO `gameobject_scale` (`guid`, `scale`) VALUES
(12142522, 1);

-- Domina Shadebinder (360001): Shadow Channeling (12380) is a channeled spell, so as a spawn aura it showed no channel;
-- cast it as the stock Blackhand Dreadweavers do (on reset, and out of combat whenever it has dropped)
UPDATE `creature_addon` SET `auras` = '' WHERE `guid` = 12105112;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 360001;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 360001 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(360001, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 12380, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Domina Shadebinder - On Reset - Cast Shadow Channeling'),
(360001, 0, 1, 0, 1, 0, 100, 0, 2000, 2000, 5000, 5000, 0, 0, 11, 12380, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Domina Shadebinder - Out of Combat - Cast Shadow Channeling');

-- Edwin Harly (Sepulcher, by his hearse): a looping routine set by the contributor. He kneels at his crates, walks
-- up the hearse's side and around the tip of its front shaft (clear of the wheels and shaft, from the DuskwoodHearse
-- model bounds), talks with Alexandre Lefevre at the left counter of her stall, steps in between the shafts to work
-- at the front of the hearse, steps back out, walks back around and looks out toward the cobblestone path before
-- kneeling again
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 17624 AND `id` = 2140;
DELETE FROM `creature_addon` WHERE `guid` = 17624;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(17624, 176240, 0, 0, 1, 0, 0, '');

DELETE FROM `waypoint_data` WHERE `id` = 176240;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(176240, 1, 573.66, 1556.24, 133.526, 0.268, 0, 12000, 0, 0, 0, 100, 0),
(176240, 2, 572.43, 1553.29, 133.526, NULL, 0, 0, 0, 0, 0, 100, 0),
(176240, 3, 570.72, 1548.21, 133.634, NULL, 0, 0, 0, 0, 0, 100, 0),
(176240, 4, 574.7, 1544.5, 134.184, 4.112, 0, 10000, 0, 0, 0, 100, 0),
(176240, 5, 573.0, 1547.16, 134.016, NULL, 0, 0, 0, 0, 0, 100, 0),
(176240, 6, 574.18, 1549.53, 133.942, 1.057, 0, 8000, 0, 0, 0, 100, 0),
(176240, 7, 573.0, 1547.16, 134.016, NULL, 0, 0, 0, 0, 0, 100, 0),
(176240, 8, 570.72, 1548.21, 133.634, NULL, 0, 0, 0, 0, 0, 100, 0),
(176240, 9, 572.43, 1553.29, 133.526, NULL, 0, 0, 0, 0, 0, 100, 0),
(176240, 10, 573.2, 1556.9, 133.389, 3.65, 0, 15000, 0, 0, 0, 100, 0);

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 2140;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2140 AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (214000, 214001, 214002) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2140, 0, 0, 0, 108, 0, 100, 0, 1, 176240, 0, 0, 0, 0, 80, 214000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - On Waypoint 1 Reached - Run Script (kneel at the crates)'),
(2140, 0, 1, 0, 108, 0, 100, 0, 4, 176240, 0, 0, 0, 0, 80, 214001, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - On Waypoint 4 Reached - Run Script (talk at Alexandre''s counter)'),
(2140, 0, 2, 0, 108, 0, 100, 0, 6, 176240, 0, 0, 0, 0, 80, 214002, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - On Waypoint 6 Reached - Run Script (work at the hearse front)'),
(214000, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - Actionlist - Kneel'),
(214000, 9, 1, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 0, 0, 91, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - Actionlist - Stand up'),
(214001, 9, 0, 0, 0, 0, 100, 0, 500, 500, 0, 0, 0, 0, 5, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - Actionlist - Play Emote Talk'),
(214001, 9, 1, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 0, 0, 5, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - Actionlist - Play Emote Talk'),
(214001, 9, 2, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 0, 0, 5, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - Actionlist - Play Emote Talk'),
(214002, 9, 0, 0, 0, 0, 100, 0, 500, 500, 0, 0, 0, 0, 17, 69, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - Actionlist - Set Emote State Use Standing'),
(214002, 9, 1, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Edwin Harly - Actionlist - Set Emote State None');

-- Domina Shadebinder (360001): the directed channel pose (emote state 469, one arm held out to the device) as in the
-- realm footage (hqHRzjdCkS8 1:07:20); the Shadow Channeling spell only draws its hand effect
UPDATE `creature_addon` SET `emote` = 469 WHERE `guid` = 12105112;

-- Apothecary Janice (500336), Sepulcher, set by the contributor: walks between her spot behind the desk and the front
-- of the tent, 20 seconds at each end, bending around the lantern post and a tent stake between them; on the way back
-- she works at the large medical crate for 5 seconds
UPDATE `creature` SET `MovementType` = 2, `wander_distance` = 0 WHERE `guid` = 12105107 AND `id` = 500336;
DELETE FROM `creature_addon` WHERE `guid` = 12105107;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12105107, 121051070, 0, 0, 1, 0, 0, '');

DELETE FROM `waypoint_data` WHERE `id` = 121051070;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(121051070, 1, 457.324, 1538.738, 131.61, 0.2511, 0, 20000, 0, 0, 0, 100, 0),
(121051070, 2, 459.2, 1542.23, 131.466, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051070, 3, 463.514, 1544.957, 131.262, 0.246, 0, 20000, 0, 0, 0, 100, 0),
(121051070, 4, 459.2, 1542.23, 131.466, NULL, 0, 0, 0, 0, 0, 100, 0),
(121051070, 5, 459.93, 1538.527, 131.463, 4.4644, 0, 6000, 0, 0, 0, 100, 0);

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 500336;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 500336 AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 50033600 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(500336, 0, 0, 0, 108, 0, 100, 0, 5, 121051070, 0, 0, 0, 0, 80, 50033600, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Apothecary Janice - On Waypoint 5 Reached - Run Script (work at the crate)'),
(50033600, 9, 0, 0, 0, 0, 100, 0, 300, 300, 0, 0, 0, 0, 17, 69, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Apothecary Janice - Actionlist - Set Emote State Use Standing'),
(50033600, 9, 1, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Apothecary Janice - Actionlist - Set Emote State None');
