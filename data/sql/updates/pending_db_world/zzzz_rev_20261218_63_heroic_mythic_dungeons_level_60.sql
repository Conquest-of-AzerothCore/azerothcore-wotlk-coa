-- Heroic and Mythic vanilla dungeons kept the Normal minimum level (8-45) as provisional access, so a level 55
-- character could enter against level 63 creatures (#14723). Both difficulties now require level 60.
UPDATE `dungeon_access_template`
SET `min_level` = 60, `comment` = REPLACE(`comment`, '(provisional Normal access)', '(level 60)')
WHERE `difficulty` IN (1, 2)
  AND `map_id` IN (33, 34, 36, 43, 47, 48, 70, 90, 109, 129, 189, 209, 229, 230, 289, 329, 349, 389, 429);
