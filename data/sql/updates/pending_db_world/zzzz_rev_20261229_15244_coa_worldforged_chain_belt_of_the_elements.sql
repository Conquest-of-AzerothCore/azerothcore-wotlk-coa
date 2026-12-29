-- #15244: remove the Worldforged Chain Belt of the Elements (1345021, level 10) from the Swamp of Sorrows. Its
-- Silverpine Forest spawn 6940231 stays.
DELETE FROM `gameobject` WHERE `guid` = 6940230 AND `id` = 1345021 AND `map` = 0;
