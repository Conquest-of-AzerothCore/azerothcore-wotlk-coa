START TRANSACTION;
UPDATE `creature_template`
SET `skinloot` = 100005
WHERE `entry` IN (164085, 164424)
    AND `skinloot` = 0;
COMMIT;
