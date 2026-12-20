-- Spell 364443 looks up 378882 for its mount display. The archived creature has one model, 141655.
-- The Ashenvale bear already supplies its model info. Do not replace an occupied entry or create a spawn.
START TRANSACTION;

SELECT (
    EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 559205 AND `name` = 'Mishu'
        AND `spellid_1` = 55884 AND `spellid_2` = 364443 AND `spelltrigger_2` = 6)
    AND EXISTS (SELECT 1 FROM `creature_model_info` WHERE `DisplayID` = 141655 AND `DisplayID_Other_Gender` = 0)
    AND NOT EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 378882)
    AND NOT EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` = 378882)
    AND NOT EXISTS (SELECT 1 FROM `creature` WHERE `id` = 378882)
) INTO @mishu_mount_ready;

INSERT IGNORE INTO `creature_template`
    (`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `unit_class`, `type`, `BaseAttackTime`, `RangeAttackTime`, `VerifiedBuild`)
SELECT 378882, 'Mishu', 1, 1, 35, 1, 12, 2000, 2000, 0 WHERE @mishu_mount_ready;

INSERT IGNORE INTO `creature_template_model`
    (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT 378882, 0, 141655, 1, 1, 0 WHERE @mishu_mount_ready;

COMMIT;
