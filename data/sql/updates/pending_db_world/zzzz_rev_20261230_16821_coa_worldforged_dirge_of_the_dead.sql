-- #16821: Worldforged Dirge of the Dead (515444) floated 1.2 yd above the ground in a tent at Bathran's Haunt in
-- Ashenvale at (3790, -146.8, 1.685). It is back at its recorded position on the ground of the same tent, 5.6 yd away.
UPDATE `gameobject` SET `position_x` = 3787.304, `position_y` = -142.023, `position_z` = 0.626,
    `orientation` = 4.5912, `rotation0` = 0.415824, `rotation1` = -0.47463, `rotation2` = -0.578927,
    `rotation3` = 0.516392
WHERE `guid` = 6941637 AND `id` = 515444 AND `map` = 1;
