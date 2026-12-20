-- The Denholms' Rest (255148). Alkuin has a blue cast in hqHRzjdCkS8 at 16:00.
-- Use Father Dayton's ghost effect for both living spirits. Retain the shared reset.
START TRANSACTION;

DELETE FROM `creature_template_addon`
WHERE `entry` IN (255540, 255541) AND `auras` = '22650' AND `bytes2` = 1
  AND `path_id` = 0 AND `mount` = 0 AND `bytes1` = 0 AND `emote` = 0 AND `visibilityDistanceType` = 0;

INSERT INTO `creature_template_addon` (`entry`, `bytes2`, `auras`)
SELECT `ct`.`entry`, 1, '22650'
FROM `creature_template` AS `ct`
LEFT JOIN `creature_template_addon` AS `a` ON `a`.`entry` = `ct`.`entry`
WHERE `ct`.`entry` IN (255540, 255541) AND `a`.`entry` IS NULL;

-- Look across the open floor of the farmhouse toward (1057.25, 1598.60).
UPDATE `creature` SET `orientation` = 4.4912
WHERE `guid` = 12105101 AND `id` = 255540 AND `map` = 0 AND `orientation` BETWEEN 3.0999 AND 3.1001;

COMMIT;
