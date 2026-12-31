-- The Beast (10430): on Heroic and Mythic her leash covers her lair and the patrol in front of it, and ends at y -505, the
-- line where her script stops the chase, so that crossing it resets her like every other leashed boss.
DELETE FROM `coa_boss_leash_point` WHERE `entry` = 10430;
INSERT INTO `coa_boss_leash_point` (`entry`, `point`, `x`, `y`, `z`) VALUES
(10430, 0, -20, -505, 110.9),
(10430, 1, 205, -505, 110.9),
(10430, 2, 205, -645, 110.9),
(10430, 3, -20, -645, 110.9);
