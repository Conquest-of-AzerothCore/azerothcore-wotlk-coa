-- #16852: Worldforged Crystal Resonator Coffer (95920, holds Crystal Fused Carapace) stood on the cliff above The
-- Slithering Scar in Un'Goro Crater at z -218.762, where nobody can reach it. It now stands on the hive floor below.
UPDATE `gameobject` SET `position_x` = -8145.8999, `position_y` = -1172.3, `position_z` = -332.5538,
    `orientation` = 0.6569, `rotation0` = 0.002111, `rotation1` = -0.006195, `rotation2` = 0.322551,
    `rotation3` = 0.946529
WHERE `guid` = 6941593 AND `id` = 95920 AND `map` = 1;
