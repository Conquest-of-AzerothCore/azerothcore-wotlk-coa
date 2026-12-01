-- Captive Cultist (256286) kneels on Captain Duskveil's tower floor, where her Sentinels hold him (spot from the user,
-- in game); the stock Auberdine Sentinel (6086) that the CoA south-east tower now encloses is removed
UPDATE `creature` SET `position_x` = 6295.8965, `position_y` = 489.28317, `position_z` = 59.140038, `orientation` = 1.4898672
WHERE `guid` = 12140156 AND `id` = 256286;
UPDATE `creature_addon` SET `bytes1` = 8 WHERE `guid` = 12140156;

DELETE FROM `creature_addon` WHERE `guid` = 38980;
DELETE FROM `creature` WHERE `guid` = 38980 AND `id` = 6086;
