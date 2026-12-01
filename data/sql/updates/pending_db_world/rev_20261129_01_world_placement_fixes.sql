-- Alterac Mountains: Syndicate Shadow MAge next to Jailer Eston out of the wall
UPDATE `creature` SET `position_x` = -488.869, `position_y` = -1469.069, `position_z` = 88.1965, `orientation` = 1.98249 WHERE `guid` = 16070 AND `id` = 2244;

-- Quest pickups and The Pains of Healing Syndicate Supply Crates
UPDATE `gameobject` SET
`position_x` = CASE `guid`
    WHEN 6940280 THEN 2884.815
    WHEN 6941633 THEN -7885.502
    WHEN 6940968 THEN -108.328
    WHEN 6940290 THEN -1029.871
    WHEN 6970002 THEN 684.850
    WHEN 9001608 THEN 718.734
    WHEN 9001609 THEN 651.230
    WHEN 9001610 THEN 691.329
    WHEN 9001612 THEN 685.051
    WHEN 9001613 THEN 688.717
END,
`position_y` = CASE `guid`
    WHEN 6940280 THEN -5005.443
    WHEN 6941633 THEN -616.710
    WHEN 6940968 THEN -3793.596
    WHEN 6940290 THEN -755.375
    WHEN 6970002 THEN -895.544
    WHEN 9001608 THEN -851.149
    WHEN 9001609 THEN -928.208
    WHEN 9001610 THEN -928.242
    WHEN 9001612 THEN -932.028
    WHEN 9001613 THEN -902.981
END,
`position_z` = CASE `guid`
    WHEN 6940280 THEN 101.055
    WHEN 6941633 THEN -255.274
    WHEN 6940968 THEN 134.674
    WHEN 6940290 THEN 0.037
    WHEN 6970002 THEN 167.975
    WHEN 9001608 THEN 160.890
    WHEN 9001609 THEN 166.425
    WHEN 9001610 THEN 164.320
    WHEN 9001612 THEN 165.050
    WHEN 9001613 THEN 164.940
END,
`orientation` = CASE `guid`
    WHEN 6940280 THEN 2.81124
    WHEN 6941633 THEN 5.80894
    WHEN 6940968 THEN 4.79066
    WHEN 6940290 THEN 5.75636
    WHEN 6970002 THEN 0
    WHEN 9001608 THEN 0
    WHEN 9001609 THEN 1.46002
    WHEN 9001610 THEN 4.91361
    WHEN 9001612 THEN 3.08554
    WHEN 9001613 THEN 0.03800
END,
`rotation0` = CASE `guid`
    WHEN 6941633 THEN 0.158549
    WHEN 6940968 THEN -0.520972
    WHEN 6940290 THEN -0.019573
    ELSE 0
END,
`rotation1` = CASE `guid`
    WHEN 6941633 THEN 0.656057
    WHEN 6940968 THEN 0.537847
    WHEN 6940290 THEN 0.099538
    WHEN 6970002 THEN 0.059108
    ELSE 0
END,
`rotation2` = CASE `guid`
    WHEN 6940280 THEN 0.986389
    WHEN 6941633 THEN 0.173331
    WHEN 6940968 THEN -0.453804
    WHEN 6940290 THEN 0.255074
    WHEN 9001609 THEN 0.666877
    WHEN 9001610 THEN 0.632508
    WHEN 9001612 THEN 0.999607
    WHEN 9001613 THEN -0.018999
    ELSE 0
END,
`rotation3` = CASE `guid`
    WHEN 6940280 THEN 0.164426
    WHEN 6941633 THEN -0.717223
    WHEN 6940968 THEN -0.483085
    WHEN 6940290 THEN -0.961585
    WHEN 6970002 THEN 0.998252
    WHEN 9001608 THEN 1
    WHEN 9001609 THEN 0.745168
    WHEN 9001610 THEN -0.774554
    WHEN 9001612 THEN 0.028021
    WHEN 9001613 THEN -0.999819
END
WHERE (`guid`, `id`) IN (
    (6940280, 90528),
    (6941633, 96182),
    (6940968, 95903),
    (6940290, 517323),
    (6970002, 9900006),
    (9001608, 10009),
    (9001609, 10009),
    (9001610, 10009),
    (9001612, 10009),
    (9001613, 10009)
);

-- Ring of the Sunken Courier at half size; Rusty Shotgun becomes a Withered Crossbow
UPDATE `gameobject_template` SET
`size` = CASE `entry` WHEN 95903 THEN 0.5 ELSE `size` END,
`displayId` = CASE `entry` WHEN 9900006 THEN 515022 ELSE `displayId` END,
`name` = CASE `entry` WHEN 9900006 THEN 'Withered Crossbow' ELSE `name` END
WHERE `entry` IN (95903, 9900006);

-- Duplicate Dino Wacker (Ashenvale) removed; two Syndicate Supply Crates added for The Pains of Healing
DELETE FROM `gameobject` WHERE `guid` IN (6941634, 12101066, 12101067);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101066, 10009, 0, 0, 0, 1, 1, 680.180, -993.468, 165.584, 5.16680, 0, 0, 0.529653, -0.848214, 120, 100, 1, '', 0, 'Syndicate Supply Crate (The Pains of Healing)'),
(12101067, 10009, 0, 0, 0, 1, 1, 739.836, -949.494, 166.202, 4.74993, 0, 0, 0.693712, -0.720253, 120, 100, 1, '', 0, 'Syndicate Supply Crate (The Pains of Healing)');
