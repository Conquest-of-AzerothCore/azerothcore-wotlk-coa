-- Ursol's Will. Only the existing Ashenvale bear can answer the completed channel.
-- The spell chain and bear display survive in the data. The award and brief reaction are reconstructed.
-- Keep feeding, the vendor, crafting, combat, the rod and the vanity store independent.
START TRANSACTION;

SELECT (
    EXISTS (SELECT 1 FROM `creature` WHERE `guid` = 12820002 AND `id` = 255340 AND `map` = 1)
    AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 255340 AND `name` = 'Mishu' AND `AIName` = 'SmartAI')
    AND EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = -12820002 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 62 AND `action_type` = 33 AND `action_param1` = 255342)
    AND EXISTS (SELECT 1 FROM `quest_template` WHERE `ID` = 255059 AND `RewardItem3` = 355106)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 355111 AND `spellid_1` = 355604 AND `spellcharges_1` = 0)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 559205 AND `spellid_1` = 55884 AND `spellid_2` = 364443 AND `spelltrigger_2` = 6)
    AND EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` = 378882 AND `CreatureDisplayID` = 141655)
    AND NOT EXISTS (SELECT 1 FROM `smart_scripts` WHERE `entryorguid` = -12820002 AND `source_type` = 0 AND `id` >= 5)
    AND NOT EXISTS (SELECT 1 FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (355604, 355606))
        OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = -12820002 AND `SourceId` = 0 AND `SourceGroup` >= 6))
    AND NOT EXISTS (SELECT 1 FROM `spell_custom_attr` WHERE `spell_id` IN (355604, 355606))
    AND NOT EXISTS (SELECT 1 FROM `spell_linked_spell` WHERE `spell_trigger` IN (355604, 355606, 355607, -355604, -355606, -355607) OR `spell_effect` IN (355604, 355606, 355607, -355604, -355606, -355607))
) INTO @ursol_ready;

-- Positive effect zero and no initial threat. Neither step should provoke the sleeping bear.
INSERT IGNORE INTO `spell_custom_attr`
    (`spell_id`, `attributes`)
SELECT 355604, 33554448 WHERE @ursol_ready
UNION ALL
SELECT 355606, 33554448 WHERE @ursol_ready;

-- Linked aura ownership and removal follow the caster on cancellation or expiry.
INSERT IGNORE INTO `spell_linked_spell`
    (`spell_trigger`, `spell_effect`, `type`, `comment`)
SELECT 355604, 355607, 2, 'Ursol - Limit the lock to the lifetime of the channel' WHERE @ursol_ready
UNION ALL
SELECT 355606, -355604, 1, 'Ursol - End the channel after the cleansing hit' WHERE @ursol_ready;

-- Check again on the actual cleansing hit. Smart event groups are script ids plus one.
INSERT IGNORE INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`)
SELECT 17, 0, 355604, 0, 0, 2, 0, 355111, 1, 0, 0, 'Ursol - Cast - Carrying the Rod of Ursol' WHERE @ursol_ready
UNION ALL
SELECT 17, 0, 355604, 0, 0, 8, 0, 255059, 0, 0, 0, 'Ursol - Cast - Returned to Eikta after feeding Mishu' WHERE @ursol_ready
UNION ALL
SELECT 17, 0, 355604, 0, 0, 25, 0, 364443, 0, 0, 1, 'Ursol - Cast - Has not learned the mount' WHERE @ursol_ready
UNION ALL
SELECT 17, 0, 355604, 0, 0, 2, 0, 559205, 1, 1, 1, 'Ursol - Cast - Has no mount item in bags or bank' WHERE @ursol_ready
UNION ALL
SELECT 17, 0, 355604, 0, 0, 42, 1, 0, 3, 0, 0, 'Ursol - Cast - Mishu is asleep' WHERE @ursol_ready
UNION ALL
SELECT 17, 0, 355604, 0, 0, 106, 1, 0, 0, 0, 1, 'Ursol - Cast - Mishu is out of combat' WHERE @ursol_ready
UNION ALL
SELECT 17, 0, 355604, 0, 0, 31, 1, 3, 255340, 12820002, 0, 'Ursol - Cast - Only the wild bear in Ashenvale' WHERE @ursol_ready
UNION ALL
SELECT 17, 0, 355604, 0, 0, 1, 1, 355607, 0, 0, 1, 'Ursol - Cast - No active rod user' WHERE @ursol_ready
UNION ALL
SELECT 17, 0, 355604, 0, 0, 1, 1, 355604, 0, 0, 1, 'Ursol - Cast - No channel in progress' WHERE @ursol_ready
UNION ALL
SELECT 22, 6, -12820002, 0, 0, 2, 0, 355111, 1, 0, 0, 'Ursol - Finish - Carrying the Rod of Ursol' WHERE @ursol_ready
UNION ALL
SELECT 22, 6, -12820002, 0, 0, 8, 0, 255059, 0, 0, 0, 'Ursol - Finish - Returned to Eikta after feeding Mishu' WHERE @ursol_ready
UNION ALL
SELECT 22, 6, -12820002, 0, 0, 25, 0, 364443, 0, 0, 1, 'Ursol - Finish - Has not learned the mount' WHERE @ursol_ready
UNION ALL
SELECT 22, 6, -12820002, 0, 0, 2, 0, 559205, 1, 1, 1, 'Ursol - Finish - Has no mount item in bags or bank' WHERE @ursol_ready
UNION ALL
SELECT 22, 6, -12820002, 0, 0, 42, 1, 0, 3, 0, 0, 'Ursol - Finish - Mishu is asleep' WHERE @ursol_ready
UNION ALL
SELECT 22, 6, -12820002, 0, 0, 106, 1, 0, 0, 0, 1, 'Ursol - Finish - Mishu is out of combat' WHERE @ursol_ready
UNION ALL
SELECT 22, 6, -12820002, 0, 0, 1, 1, 355607, 0, 0, 0, 'Ursol - Finish - Lock active on the bear' WHERE @ursol_ready
UNION ALL
SELECT 22, 6, -12820002, 0, 0, 1, 1, 355604, 0, 0, 0, 'Ursol - Finish - Channel still active' WHERE @ursol_ready
UNION ALL
SELECT 22, 10, -12820002, 0, 0, 106, 1, 0, 0, 0, 1, 'Ursol - Rest - Do not sleep during combat' WHERE @ursol_ready;

-- Award only on spell 355606. The five-second timer handles posture alone.
INSERT IGNORE INTO `smart_scripts`
    (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `target_type`, `comment`)
SELECT -12820002, 0, 5, 6, 8, 0, 100, 0, 355606, 0, 1000, 1000, 56, 559205, 1, 0, 7, 'Mishu - On Ursol cleansing - Give mount to the caster' WHERE @ursol_ready
UNION ALL
SELECT -12820002, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 91, 3, 0, 0, 1, 'Mishu - After cleansing - Wake' WHERE @ursol_ready
UNION ALL
SELECT -12820002, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 66, 0, 0, 0, 7, 'Mishu - After cleansing - Face the caster' WHERE @ursol_ready
UNION ALL
SELECT -12820002, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 67, 355606, 5000, 5000, 1, 'Mishu - After cleansing - Schedule return to rest' WHERE @ursol_ready
UNION ALL
SELECT -12820002, 0, 9, 10, 59, 0, 100, 0, 355606, 0, 0, 0, 66, 0, 0, 0, 1, 'Mishu - Return to rest - Face home' WHERE @ursol_ready
UNION ALL
SELECT -12820002, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 90, 3, 0, 0, 1, 'Mishu - Return to rest - Sleep' WHERE @ursol_ready;

COMMIT;
