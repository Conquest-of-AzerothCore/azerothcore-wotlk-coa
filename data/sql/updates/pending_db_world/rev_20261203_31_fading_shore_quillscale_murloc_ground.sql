-- Quillscale Murloc (9960784) comes down from an isolated 3-polygon navmesh island at z 10.208 to the camp's main
-- navmesh at 1.84 (mmtile 0004628), where players can reach it and it can fight.
UPDATE `creature` SET `position_z` = 1.84 WHERE `guid` = 9960784 AND `id` = 164429 AND `position_z` BETWEEN 10.2 AND 10.22;
