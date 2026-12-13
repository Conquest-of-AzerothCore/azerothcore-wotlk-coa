-- Rattlegore (11622) as Ascension plays him (tester's report and dev realm tests; estimate, no combat log):
-- * he yells on pull, and his first War Stomp comes after 12 sec and stuns for 3 sec instead of 4 (157662, the 3 sec
--   War Stomp, gets the 8 yard radius of his old one);
-- * every 25 sec he grows by 30%, glows red and moves 50% slower for 10 sec, keeps his target and hits everyone
--   within 8 yards for 2,000 every second; in that time he neither swings nor uses another ability.
--   Here the phase came every 30 sec, fixated a random player and ran beside his other abilities;
-- * his melee hits 20% softer on every difficulty: Strike and his swings one-shot most geared tanks.
DELETE FROM `creature_text` WHERE `CreatureID` = 11622;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(11622, 0, 0, 'You enter... the ossuary of pain!', 14, 0, 100, 0, 0, 0, 0, 0, 'Rattlegore - On Aggro');

UPDATE `creature_template` SET `DamageModifier` = 5.6 WHERE `entry` = 11622;
UPDATE `creature_template` SET `DamageModifier` = 18.688 WHERE `entry` = 111622;
UPDATE `creature_template` SET `DamageModifier` = 39.72 WHERE `entry` = 211622;

DELETE FROM `coa_dungeon_spell_radius` WHERE `spell_id` = 157662;
INSERT INTO `coa_dungeon_spell_radius` (`spell_id`, `radius_index`, `comment`) VALUES
(157662, 14, 'Rattlegore: 3 sec War Stomp keeps the 8 yd radius of his old War Stomp 16727 (DBC 5 yd)');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 11622 AND `source_type` = 0 AND `id` IN (9000, 9001, 9002, 9010, 9011, 9012, 9013, 9014, 9015, 9016, 9017, 9018, 9019, 9020, 9021, 9022, 9023, 9024, 9025, 9026);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(11622, 0, 9000, 0, 0, 1, 100, 0, 14900, 16900, 20000, 22000, 0, 0, 11, 2100071, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - In Combat (Phase 1, first 14.9-16.9 s, then every 20-22 s) - Cast ''Knock Away'''),
(11622, 0, 9001, 0, 0, 1, 100, 0, 12000, 12000, 18000, 22000, 0, 0, 11, 157662, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - In Combat (Phase 1, first 12 s, then every 18-22 s) - Cast ''War Stomp'' (3 sec stun)'),
(11622, 0, 9002, 0, 0, 1, 100, 0, 6000, 9000, 12000, 16000, 0, 0, 11, 18368, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - In Combat (Phase 1, first 6-9 s, then every 12-16 s) - Cast ''Strike'''),
(11622, 0, 9010, 9012, 0, 0, 100, 0, 15000, 18000, 25000, 25000, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - In Combat (first 15-18 s, then every 25 s) - Set Event Phase 2'),
(11622, 0, 9012, 9019, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 218, 40417, 2, 1, 4294967246, 30, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - Linked - Custom Cast ''Rage'' (30% larger, 50% slower)'),
(11622, 0, 9019, 9013, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 20370, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - Linked - Cast ''Tag: Red Glow'''),
(11622, 0, 9013, 9014, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 1, 1000, 1000, 1000, 1000, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - Linked - Create Timed Event 1 (every second)'),
(11622, 0, 9014, 9023, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 2, 10000, 10000, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - Linked - Create Timed Event 2 (after 10 s)'),
(11622, 0, 9023, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - Linked - Stop Auto Attack'),
(11622, 0, 9015, 0, 59, 0, 100, 0, 1, 0, 0, 0, 0, 0, 218, 650622, 2, 2000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - On Timed Event 1 - Custom Cast ''Whirlwind (Bladestorm)'' (2000, 8 yards)'),
(11622, 0, 9016, 9018, 59, 0, 100, 0, 2, 0, 0, 0, 0, 0, 74, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - On Timed Event 2 - Remove Timed Event 1'),
(11622, 0, 9018, 9020, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 40417, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - Linked - Remove Aura ''Rage'''),
(11622, 0, 9020, 9024, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 20370, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - Linked - Remove Aura ''Tag: Red Glow'''),
(11622, 0, 9024, 9025, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 20, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - Linked - Start Auto Attack'),
(11622, 0, 9025, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Ascension kit - Linked - Set Event Phase 1'),
(11622, 0, 9021, 9022, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - On Aggro - Say Line 0'),
(11622, 0, 9022, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - Linked - Set Event Phase 1'),
(11622, 0, 9026, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 20, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Rattlegore - On Evade - Start Auto Attack');
