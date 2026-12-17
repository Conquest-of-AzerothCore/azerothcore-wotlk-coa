START TRANSACTION;

-- #15381: Argent Dawn Quartermasters Hasana (10856) and Lightspark (10857)
-- match Quartermaster Miranda Breechlock (11536) with the 20 CoA reputation items.
DELETE FROM `npc_vendor` WHERE `ExtendedCost` = 0 AND `entry` IN (10856, 10857) AND `item` IN (
    856003, 856004, 856005, 856016, 856023, 856024, 856025, 856035,
    1519800, 1519810, 1519811, 1519865, 1519867, 1519874, 1519875, 1519880,
    1519881, 1519882, 1519883, 1519884
);

INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(10856, 0, 856003, 0, 0, 0),
(10856, 0, 856004, 0, 0, 0),
(10856, 0, 856005, 0, 0, 0),
(10856, 0, 856016, 0, 0, 0),
(10856, 0, 856023, 0, 0, 0),
(10856, 0, 856024, 0, 0, 0),
(10856, 0, 856025, 0, 0, 0),
(10856, 0, 856035, 0, 0, 0),
(10856, 0, 1519800, 0, 0, 0),
(10856, 0, 1519810, 0, 0, 0),
(10856, 0, 1519811, 0, 0, 0),
(10856, 0, 1519865, 0, 0, 0),
(10856, 0, 1519867, 0, 0, 0),
(10856, 0, 1519874, 0, 0, 0),
(10856, 0, 1519875, 0, 0, 0),
(10856, 0, 1519880, 0, 0, 0),
(10856, 0, 1519881, 0, 0, 0),
(10856, 0, 1519882, 0, 0, 0),
(10856, 0, 1519883, 0, 0, 0),
(10856, 0, 1519884, 0, 0, 0),
(10857, 0, 856003, 0, 0, 0),
(10857, 0, 856004, 0, 0, 0),
(10857, 0, 856005, 0, 0, 0),
(10857, 0, 856016, 0, 0, 0),
(10857, 0, 856023, 0, 0, 0),
(10857, 0, 856024, 0, 0, 0),
(10857, 0, 856025, 0, 0, 0),
(10857, 0, 856035, 0, 0, 0),
(10857, 0, 1519800, 0, 0, 0),
(10857, 0, 1519810, 0, 0, 0),
(10857, 0, 1519811, 0, 0, 0),
(10857, 0, 1519865, 0, 0, 0),
(10857, 0, 1519867, 0, 0, 0),
(10857, 0, 1519874, 0, 0, 0),
(10857, 0, 1519875, 0, 0, 0),
(10857, 0, 1519880, 0, 0, 0),
(10857, 0, 1519881, 0, 0, 0),
(10857, 0, 1519882, 0, 0, 0),
(10857, 0, 1519883, 0, 0, 0),
(10857, 0, 1519884, 0, 0, 0);

-- #15666: Silvermane Stalker (2926) in The Hinterlands stealths via Sneak (22766).
UPDATE `creature_template_addon`
SET `bytes1` = 131072, `auras` = '22766'
WHERE `entry` = 2926;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 2926 AND `source_type` = 0 AND `id` = 1;
INSERT INTO `smart_scripts` (
    `entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
    `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`,
    `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
    `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`,
    `target_x`, `target_y`, `target_z`, `target_o`, `comment`
) VALUES (
    2926, 0, 1, 0, 1, 0, 100, 1, 1000, 1500, 0, 0, 0, 0, 11, 22766, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Silvermane Stalker - Out of Combat - Cast ''Sneak'' (No Repeat)'
);

-- #12863: Brambleblade Ravine Quilboars (2952, 2953, 8554) share hostile quilboar faction 111 for social assist.
UPDATE `creature_template` SET `faction` = 111 WHERE `entry` IN (2952, 2953, 8554);

-- #16022: Separate Booty Bay First-Class Experimental Teleporter (7905414) from PX-238 Winter Wondervolt (41190).
UPDATE `gameobject`
SET `position_x` = -14301.000, `position_y` = 515.000, `position_z` = 8.718
WHERE `guid` = 7905414 AND `id` = 323232;

-- #15330: Move Lakeshire woodcutting tree (8000076) clear of the building wall and overhang.
UPDATE `gameobject`
SET `position_x` = -9242.000, `position_y` = -2196.000, `position_z` = 63.934
WHERE `guid` = 8000076 AND `id` = 244616;

-- #10986: Raise sunk Dolanaar mailbox (49531) to terrain height.
UPDATE `gameobject` SET `position_z` = 1306.632 WHERE `guid` = 49531 AND `id` = 142109;

-- #13707: Ground outdoor Wild Turkey 241320 and move the 17 indoor Lion's Pride Inn turkeys outdoors onto clear lawn.
UPDATE `creature` SET `position_z` = 58.089 WHERE `guid` = 241320 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9460.000, `position_y` = -35.000, `position_z` = 58.593 WHERE `guid` = 241343 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9445.000, `position_y` = 20.000, `position_z` = 57.174 WHERE `guid` = 241347 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9445.000, `position_y` = 5.000, `position_z` = 57.719 WHERE `guid` = 241348 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9448.000, `position_y` = -10.000, `position_z` = 57.851 WHERE `guid` = 241350 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9452.000, `position_y` = -25.000, `position_z` = 59.355 WHERE `guid` = 241359 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9458.000, `position_y` = -40.000, `position_z` = 59.089 WHERE `guid` = 241360 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9465.000, `position_y` = -52.000, `position_z` = 60.268 WHERE `guid` = 241362 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9468.000, `position_y` = -35.000, `position_z` = 58.286 WHERE `guid` = 241363 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9485.000, `position_y` = -60.000, `position_z` = 60.747 WHERE `guid` = 241366 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9498.000, `position_y` = -58.000, `position_z` = 59.912 WHERE `guid` = 241372 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9508.000, `position_y` = -48.000, `position_z` = 59.369 WHERE `guid` = 241375 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9512.000, `position_y` = -32.000, `position_z` = 57.333 WHERE `guid` = 241377 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9515.000, `position_y` = -15.000, `position_z` = 57.881 WHERE `guid` = 241378 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9515.000, `position_y` = 5.000, `position_z` = 56.170 WHERE `guid` = 241381 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9510.000, `position_y` = 22.000, `position_z` = 56.453 WHERE `guid` = 244077 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9500.000, `position_y` = 38.000, `position_z` = 56.326 WHERE `guid` = 244198 AND `id` = 32820;
UPDATE `creature` SET `position_x` = -9440.000, `position_y` = -18.000, `position_z` = 59.585 WHERE `guid` = 244199 AND `id` = 32820;

-- #15739: Ground the 12 underground or floating Hillsbrad Attacker (41756) spawns in Azurelode Mine.
UPDATE `creature` SET `position_z` = 2.220 WHERE `guid` = 9950746 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 17.046 WHERE `guid` = 9950747 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 3.865 WHERE `guid` = 9950748 AND `id` = 41756;
UPDATE `creature` SET `position_x` = -802.000, `position_y` = 164.300, `position_z` = 20.263 WHERE `guid` = 9950749 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 4.304 WHERE `guid` = 9950750 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 19.777 WHERE `guid` = 9950752 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 16.174 WHERE `guid` = 9950753 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 19.731 WHERE `guid` = 9950754 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 22.045 WHERE `guid` = 9950755 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 8.096 WHERE `guid` = 9950756 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 15.558 WHERE `guid` = 9950757 AND `id` = 41756;
UPDATE `creature` SET `position_z` = 7.773 WHERE `guid` = 9950758 AND `id` = 41756;

-- #15741: Give Hillsbrad Attacker (41756) standard level-25 Hillsbrad humanoid gold and loot.
UPDATE `creature_template` SET `lootid` = 41756, `mingold` = 21, `maxgold` = 120 WHERE `entry` = 41756;

DELETE FROM `creature_loot_template` WHERE `Entry` = 41756;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(41756, 1, 1000125, 0, 0, 1, 5, 1, 1, 'Hillsbrad Attacker - World Loot Level 25'),
(41756, 422, 0, 4.5402, 0, 1, 0, 1, 1, 'Hillsbrad Attacker - Dwarven Mild'),
(41756, 1205, 0, 2.4214, 0, 1, 0, 1, 1, 'Hillsbrad Attacker - Melon Juice'),
(41756, 2589, 0, 12.578, 0, 1, 0, 1, 3, 'Hillsbrad Attacker - Linen Cloth'),
(41756, 2592, 0, 24.2326, 0, 1, 0, 1, 2, 'Hillsbrad Attacker - Wool Cloth'),
(41756, 3770, 0, 0.02, 0, 1, 0, 1, 1, 'Hillsbrad Attacker - Mutton Chop'),
(41756, 4306, 0, 4.6992, 0, 1, 0, 1, 1, 'Hillsbrad Attacker - Silk Cloth');

-- #9550: Move Shadewell Murloc Oracle 7500317 out of the Northshire waterfall and ground floating spawns.
UPDATE `creature`
SET `position_x` = -8703.500, `position_y` = -433.800, `position_z` = 146.697
WHERE `guid` = 7500317 AND `id` = 161717;
UPDATE `creature` SET `position_z` = 143.572 WHERE `guid` = 7500320 AND `id` = 161717;
UPDATE `creature` SET `position_z` = 143.316 WHERE `guid` = 7500321 AND `id` = 161717;
UPDATE `creature` SET `position_z` = 140.039 WHERE `guid` = 7500323 AND `id` = 161717;
UPDATE `creature` SET `position_z` = 140.039 WHERE `guid` = 9000034 AND `id` = 161717;
UPDATE `creature` SET `position_z` = 140.039 WHERE `guid` = 9000142 AND `id` = 161717;

COMMIT;
