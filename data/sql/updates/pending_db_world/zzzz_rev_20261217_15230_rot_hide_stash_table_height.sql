-- Rot Hide Stash back on the table top at its in-game placement height (#15230)
UPDATE `gameobject` SET `position_z` = 61.855438
WHERE `guid` = 6942550 AND `id` = 90313 AND `map` = 0 AND `position_z` BETWEEN 61.6514 AND 61.6714;
