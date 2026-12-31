-- #17055: Worldforged Leather Cape (90579, holds Palemane Threads) stood twice in Palemane Rock in Mulgore. Remove
-- spawn 6942021 at (-2387.5, 477.5, 51.687). It came from a rounded map marker 23 yd from the recorded position.
-- Spawn 6941903 stays, 1 yd from that position.
DELETE FROM `gameobject` WHERE `guid` = 6942021 AND `id` = 90579 AND `map` = 1;
