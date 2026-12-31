-- #16852: Worldforged Crystal Resonator Coffer (95920, holds Crystal Fused Carapace) stood twice in Un'Goro Crater.
-- Remove spawn 6941593 at (-8145.9, -1172.3, -218.762), on the cliff above The Slithering Scar where nobody can reach
-- it. That position is the hive coffer's percentage on the Kalimdor map, read on the hive's own map. Spawn 6941595
-- inside the hive stays. It was stuck in the raised hive floor and now stands 3.3 yd beside it.
DELETE FROM `gameobject` WHERE `guid` = 6941593 AND `id` = 95920 AND `map` = 1;
UPDATE `gameobject` SET `position_x` = -7969.922, `position_y` = -1073.0094, `position_z` = -328.10764,
    `orientation` = 4.604812, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.7441,
    `rotation3` = -0.668068
WHERE `guid` = 6941595 AND `id` = 95920 AND `map` = 1;
