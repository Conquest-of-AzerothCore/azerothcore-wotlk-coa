-- #4476: Trim Lord Melenas (2038) pool 387 to the single cave-end spawn (guid 49850).
DELETE FROM `pool_creature` WHERE `pool_entry` = 387 AND `guid` IN (49818, 49819);
DELETE FROM `creature_addon` WHERE `guid` IN (49818, 49819);
DELETE FROM `creature` WHERE `guid` IN (49818, 49819) AND `id` = 2038 AND `map` = 1;

-- #5303: Align Heggin Stonewhisker (5847) to SUB/stock (HealthModifier 0.9, rank 2).
UPDATE `creature_template`
SET `HealthModifier` = 0.9, `rank` = 2
WHERE `entry` = 5847;

-- #8167: Set Sinister Bat (161793), Sinister Snake (161794), and Sinister Spider (161795) to neutral faction 7.
UPDATE `creature_template`
SET `faction` = 7
WHERE `entry` IN (161793, 161794, 161795);

-- #8902: Remove the 3 duplicate stock Defias Bandit spawns stacked over the 8 SUB spawns (9002244-9002254).
DELETE FROM `creature`
WHERE `guid` IN (81412, 81416, 81424) AND `id` = 116 AND `map` = 0;

-- #7328: Add missing Portable Runeforge gameobject_template rows (SpellFocus 1552, displays 128175-128177).
INSERT INTO `gameobject_template`
    (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `AIName`, `ScriptName`, `VerifiedBuild`)
VALUES
    (2201001, 8, 128175, 'Portable Runeforge', '', '', '', 0.15, 1552, 10, '', '', 0),
    (2201002, 8, 128176, 'Portable Runeforge', '', '', '', 0.15, 1552, 10, '', '', 0),
    (2201003, 8, 128177, 'Portable Runeforge', '', '', '', 0.15, 1552, 10, '', '', 0)
ON DUPLICATE KEY UPDATE
    `type` = VALUES(`type`),
    `displayId` = VALUES(`displayId`),
    `name` = VALUES(`name`),
    `size` = VALUES(`size`),
    `Data0` = VALUES(`Data0`),
    `Data1` = VALUES(`Data1`),
    `VerifiedBuild` = VALUES(`VerifiedBuild`);

-- #10963: Relocate Plains Bolter (6940897) from buried (42.9, 30.8) to verified LootCollector pin (40.1, 30.4) at server floorZ.
UPDATE `gameobject`
SET `position_x` = -862.6, `position_y` = -2309.6, `position_z` = 53.642
WHERE `guid` = 6940897 AND `id` = 95875 AND `map` = 0;

-- #9271: Lower Prancefin Ring (6942038) from inaccessible treetop (z -189.603) to server ground directly underneath.
UPDATE `gameobject`
SET `position_x` = -7493.1, `position_y` = -1808.5, `position_z` = -271.869
WHERE `guid` = 6942038 AND `id` = 735924 AND `map` = 1;

-- #4493: Add permanent Portal to Stormwind (195139, spell 17334) at Darnassus coordinates.
DELETE FROM `gameobject` WHERE `guid` = 9020020 AND `id` = 195139 AND `map` = 1;
INSERT INTO `gameobject`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`,
     `position_x`, `position_y`, `position_z`, `orientation`,
     `rotation0`, `rotation1`, `rotation2`, `rotation3`,
     `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`)
VALUES
    (9020020, 195139, 1, 0, 0, 1, 1,
     9923.9, 2614.45, 1316.42, 0,
     0, 0, 0, 1,
     120, 100, 1, '', 0, 'Darnassus permanent Portal to Stormwind (#4493)');
