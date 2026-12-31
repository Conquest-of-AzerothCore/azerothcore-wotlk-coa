-- #16813: Shockzip's Saw Blade (500658) is a reward of the quest Executive Malfunction (254050), not a Worldforged
-- item. Remove its pickup (1345126) from Stranglethorn Vale.
DELETE FROM `gameobject` WHERE `guid` = 6975029 AND `id` = 1345126 AND `map` = 0;
