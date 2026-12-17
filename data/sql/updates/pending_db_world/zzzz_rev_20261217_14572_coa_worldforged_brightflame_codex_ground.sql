-- #14572: the Brightflame Codex (guid 6940186) clipped into the hillside; lift it so its uphill edge rests on the ground
UPDATE `gameobject` SET `position_z` = 112.877
WHERE `guid` = 6940186 AND `id` = 340114 AND `map` = 0 AND `position_z` BETWEEN 112.74 AND 112.76;
