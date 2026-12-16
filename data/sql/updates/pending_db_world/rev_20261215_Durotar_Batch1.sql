-- Ascended Tools changes (2026-12-15): 48 changes
-- Consolidated SQL (20 statements)

-- ============================================================
-- SHARED CLEANUP (deleted gameobjects + creatures)
-- ============================================================
DELETE FROM `linked_respawn`
    WHERE (`guid`       IN (12555,12592,12457,12509,12199,6941512) AND `linkType` IN (2,3))
       OR (`linkedGuid` IN (12555,12592,12457,12509,12199,6941512) AND `linkType` IN (1,2))
       OR (`guid`       IN (6433,6434,7509) AND `linkType` IN (0,1))
       OR (`linkedGuid` IN (6433,6434,7509) AND `linkType` IN (0,3));

DELETE FROM `smart_scripts`
    WHERE (`source_type` = 1 AND `entryorguid` IN (-12555,-12592,-12457,-12509,-12199,-6941512))
       OR (`source_type` = 0 AND `entryorguid` IN (-6433,-6434,-7509));

DELETE FROM `spawn_group`
    WHERE (`spawnType` = 1 AND `spawnId` IN (12555,12592,12457,12509,12199,6941512))
       OR (`spawnType` = 0 AND `spawnId` IN (6433,6434,7509));

-- ============================================================
-- DELETED GAMEOBJECTS
-- 12555, 12592, 12457, 12509, 12199 Cactus Apple
-- 6941512 Burning Blade Initiate's Stash
-- ============================================================
DELETE FROM `gameobject_addon`      WHERE `guid` IN (12555,12592,12457,12509,12199,6941512);
DELETE FROM `game_event_gameobject` WHERE `guid` IN (12555,12592,12457,12509,12199,6941512);
DELETE FROM `pool_gameobject`       WHERE `guid` IN (12555,12592,12457,12509,12199,6941512);
DELETE FROM `gameobject`            WHERE `guid` IN (12555,12592,12457,12509,12199,6941512);

-- ============================================================
-- DELETED CREATURES
-- 6433, 6434 Burning Blade Cultist; 7509 Vile Familiar
-- ============================================================
DELETE FROM `creature_addon`             WHERE `guid` IN (6433,6434,7509);
DELETE FROM `game_event_creature`        WHERE `guid` IN (6433,6434,7509);
DELETE FROM `game_event_model_equip`     WHERE `guid` IN (6433,6434,7509);
DELETE FROM `game_event_npc_vendor`      WHERE `guid` IN (6433,6434,7509);
DELETE FROM `game_event_npcflag`         WHERE `guid` IN (6433,6434,7509);
DELETE FROM `pool_creature`              WHERE `guid` IN (6433,6434,7509);
DELETE FROM `creature_formations`        WHERE `leaderGUID` IN (6433,6434,7509) OR `memberGUID` IN (6433,6434,7509);
DELETE FROM `creature_movement_override` WHERE `SpawnId` IN (6433,6434,7509);
DELETE FROM `creature_sparring`          WHERE `GUID` IN (6433,6434,7509);
DELETE FROM `creature_multispawn`        WHERE `spawnId` IN (6433,6434,7509);
DELETE FROM `creature`                   WHERE `guid` IN (6433,6434,7509);

-- ============================================================
-- MOVED GAMEOBJECTS (27)
-- ============================================================
UPDATE `gameobject` `g`
JOIN (
              SELECT 12441 AS `guid`, -492.9625 AS `x`, -4214.4265 AS `y`, 50.0930 AS `z`, 6.1348 AS `o`, 0.019580 AS `r0`, -0.001455 AS `r1`, -0.074095 AS `r2`, 0.997058 AS `r3` -- Cactus Apple
    UNION ALL SELECT 6941535,  -561.1399, -4264.3724,  73.7054, 4.8115,  0.504145, -0.498007, -0.450211, 0.543264 -- Abandoned Mallet
    UNION ALL SELECT 6942443,  -603.0000, -4106.0260,  45.1230, 2.3113, -0.009515, -0.086270,  0.910734, 0.403770 -- Worn Axe
    UNION ALL SELECT 6942218,  -242.9167, -3905.1091, 104.7505, 0.9431, -0.073220,  0.023766,  0.455565, 0.886868 -- Southfury Totem
    UNION ALL SELECT 6942199,  -363.5275, -4288.8999,  56.4774, 5.7460,  0.019733,  0.096229, -0.263491, 0.959647 -- Stuck Sword
    UNION ALL SELECT 6942059,  -794.2850, -5385.8198,   3.6159, 2.9102,  0.000000,  0.000000,  0.993312, 0.115458 -- Abandoned Banner
    UNION ALL SELECT 6941463, -1363.6000, -5134.7998,   1.3455, 3.2997,  0.000000,  0.000000, -0.996877, 0.078976 -- Bloodtalon Vestments
    UNION ALL SELECT 6942115,   -58.3000, -4968.8483,  22.6732, 4.8714, -0.310120, -0.321682, -0.590658, 0.671914 -- Sailor's Gambeson
    UNION ALL SELECT 6942085,   596.9732, -4884.6704,  25.6842, 4.2919,  0.372728, -0.574935, -0.611173, 0.396222 -- Retired Shadow Blade
    UNION ALL SELECT 6942264,  1034.7111, -5133.3819,   0.7326, 3.9467, -0.156199, -0.251700, -0.860916, 0.413609 -- Fishy Fishing Pole
    UNION ALL SELECT 6941511,   951.7000, -4714.8826,  24.6790, 0.0613,  0.000000,  0.000000,  0.030630, 0.999531 -- Burning Blade Initiate's Stash
    UNION ALL SELECT 6942378,   937.4145, -4702.6466,  21.9189, 0.0087,  0.030087,  0.080728,  0.001885, 0.996280 -- Darkmist Widow's Previous Meal
    UNION ALL SELECT 6941870,   872.9095, -4741.1001,  31.2771, 1.3362,  0.373564,  0.183374,  0.593538, 0.688866 -- Runic Belt
    UNION ALL SELECT 6942346,   867.9593, -4721.3979,  35.3719, 0.0000, -0.112658, -0.097387, -0.011096, 0.988788 -- Totem Charged Mace
    UNION ALL SELECT 6942318,   970.6601, -4280.4991,  -6.0600, 0.8309,  0.000000,  0.000000,  0.403602, 0.914935 -- Broken Tail Spike
    UNION ALL SELECT 6942013,  1019.3980, -3924.0006,  19.6698, 4.7310, -0.676877, -0.027881, -0.704855, 0.210331 -- Orcish Fishing Device
    UNION ALL SELECT 6941918,   742.0716, -4280.2148,  19.7619, 5.0877,  0.114684,  0.176023, -0.549471, 0.808669 -- Logsplitter
    UNION ALL SELECT 6941486,   435.3452, -4244.4200,  25.3334, 5.9948,  0.025553, -0.021338, -0.143112, 0.989146 -- Looted Shield
    UNION ALL SELECT 6941553,   168.9860, -3966.8101,  50.1741, 1.0115,  0.265620, -0.479658,  0.405138, 0.731599 -- Champion's Band
    UNION ALL SELECT 6941735,    55.8138, -4227.1888,  65.1587, 2.3166, -0.544928,  0.238470,  0.736427, 0.322274 -- Firestarter
    UNION ALL SELECT 6942128,  -157.5403, -4471.5215, -39.4759, 4.2740,  0.401669,  0.257576, -0.741117, 0.472295 -- Sandstone Sniper
    UNION ALL SELECT 6941664,   -92.3914, -4036.8045,  63.9699, 4.2126, -0.037816,  0.063734, -0.857642, 0.508880 -- Loot Basket
    UNION ALL SELECT 6942347,  -266.9000, -3977.3000, 167.3508, 1.9655,  0.149839, -0.099904,  0.818417, 0.545675 -- Totem Charged Mace
    UNION ALL SELECT 7917010,  -586.7920, -4188.8901,  49.3900, 0.0000,  0.000000,  0.000000,  0.000000, 1.000000 -- Durotar Cliff Rock 06
    UNION ALL SELECT 7917011,  -581.3776, -4193.7868,  53.2200, 0.0000,  0.000000,  0.000000,  0.000000, 1.000000 -- Durotar Bush 01 - small
    UNION ALL SELECT 7917020,  -551.9000, -4194.8501,  46.6900, 4.4419,  0.045547, -0.031104, -0.795343, 0.603645 -- Druids of the flame- Book 3 (Stand)
    UNION ALL SELECT 6941547,  -916.8000, -4491.2998,  29.6213, 4.8442,  0.545576, -0.478033, -0.453636, 0.517732 -- Centaur Axe
) `v` ON `v`.`guid` = `g`.`guid`
SET `g`.`position_x` = `v`.`x`, `g`.`position_y` = `v`.`y`, `g`.`position_z` = `v`.`z`, `g`.`orientation` = `v`.`o`,
    `g`.`rotation0` = `v`.`r0`, `g`.`rotation1` = `v`.`r1`, `g`.`rotation2` = `v`.`r2`, `g`.`rotation3` = `v`.`r3`;

-- ============================================================
-- MOVED CREATURES (12)
-- ============================================================
UPDATE `creature` `c`
JOIN (
              SELECT 6417 AS `guid`, 1451.9037 AS `x`, -4689.6396 AS `y`, -4.8970 AS `z`, 0.7942 AS `o` -- Burning Blade Fanatic
    UNION ALL SELECT 6456,    1468.0771, -4691.5385,   7.2795, 1.0276 -- Gazz'uz
    UNION ALL SELECT 9012068, -154.5439, -4489.3220, -41.5634, 0.6833 -- Sinister Bat
    UNION ALL SELECT 7504,    -142.7787, -4235.9551,  58.6620, 2.4321 -- Felstalker
    UNION ALL SELECT 9012077, -152.5470, -4293.2051,   1.3765, 5.1709 -- Sinister Snake
    UNION ALL SELECT 6568,    -145.4524, -4276.9751,  63.7659, 2.3793 -- Vile Familiar
    UNION ALL SELECT 13066,   -141.8301, -4368.7827,  67.2901, 2.1461 -- Felstalker
    UNION ALL SELECT 13068,   -155.6694, -4354.9385,  66.3341, 1.3624 -- Felstalker
    UNION ALL SELECT 4704,     -38.3210, -4333.9434,  68.7489, 5.7948 -- Felstalker
    UNION ALL SELECT 13060,    -85.5065, -4324.5355,  65.9733, 0.7751 -- Vile Familiar
    UNION ALL SELECT 13043,    -42.5786, -4331.9121,  68.9022, 5.9436 -- Felstalker
    UNION ALL SELECT 9012083, -279.0257, -4485.7207, -49.0124, 1.5438 -- Sinister Spider
) `v` ON `v`.`guid` = `c`.`guid`
SET `c`.`position_x` = `v`.`x`, `c`.`position_y` = `v`.`y`, `c`.`position_z` = `v`.`z`, `c`.`orientation` = `v`.`o`;
