-- Worldforged Quel'thalas Relic (object 90531, Quel'thalas Commander Aegis) (#14427): rev_20261016_90 moved the
-- Wetlands map-marker copy 6940919 onto a two-record CoA-realm pin in Alterac instead of removing it. Live has
-- one spawn, in the Eastern Plaguelands (6940920). Remove the Alterac copy.
DELETE FROM `gameobject`
WHERE `guid` = 6940919 AND `id` = 90531 AND `map` = 0
  AND `position_x` BETWEEN 1239.69 AND 1239.79
  AND `position_y` BETWEEN -565.12 AND -565.02;
