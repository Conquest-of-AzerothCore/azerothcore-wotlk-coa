-- The Felwood Sprint (775155). The invisible finish volume is just inside the bridge.
-- Fleetwind and his temporary banner belong to the accepting player. Never credit a party from a crossing.
-- The only persistent actor other than the trigger is the stationary giver.
INSERT INTO `creature_template`
(`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `gossip_menu_id`, `type`, `rank`, `HealthModifier`, `DamageModifier`, `unit_flags`, `dynamicflags`, `type_flags`, `flags_extra`, `CreatureImmunitiesId`, `lootid`, `AIName`, `VerifiedBuild`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `unit_flags2`) VALUES
(764717, 'Fleetwind Hoofrunner', NULL, 52, 52, 35, 2, 0, 7, 0, 1.65, 1, 768, 0, 0, 0, 0, 0, 'SmartAI', 12340, 1, 2000, 2000, 2048),
(765131, 'Finish Line', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33555200, 0, 0, 0, 0, 0, 'SmartAI', 12340, 1, 2000, 2000, 2048),
(1845001, 'The Felwood Sprint - Bridge Trigger', NULL, 1, 1, 35, 0, 0, 10, 0, 1, 1, 33555200, 0, 0, 128, 0, 0, 'SmartAI', 12340, 1, 2000, 2000, 2048) AS incoming
ON DUPLICATE KEY UPDATE
  `name` = incoming.`name`,
  `subname` = incoming.`subname`,
  `minlevel` = incoming.`minlevel`,
  `maxlevel` = incoming.`maxlevel`,
  `faction` = incoming.`faction`,
  `npcflag` = incoming.`npcflag`,
  `gossip_menu_id` = incoming.`gossip_menu_id`,
  `type` = incoming.`type`,
  `rank` = incoming.`rank`,
  `HealthModifier` = incoming.`HealthModifier`,
  `DamageModifier` = incoming.`DamageModifier`,
  `unit_flags` = incoming.`unit_flags`,
  `dynamicflags` = incoming.`dynamicflags`,
  `type_flags` = incoming.`type_flags`,
  `flags_extra` = incoming.`flags_extra`,
  `CreatureImmunitiesId` = incoming.`CreatureImmunitiesId`,
  `lootid` = incoming.`lootid`,
  `AIName` = incoming.`AIName`,
  `VerifiedBuild` = incoming.`VerifiedBuild`,
  `unit_class` = incoming.`unit_class`,
  `BaseAttackTime` = incoming.`BaseAttackTime`,
  `RangeAttackTime` = incoming.`RangeAttackTime`,
  `unit_flags2` = incoming.`unit_flags2`;

INSERT IGNORE INTO `creature_model_info` (`DisplayID`,`BoundingRadius`,`CombatReach`,`Gender`,`DisplayID_Other_Gender`)
VALUES (411146, 0.3, 0.5, 2, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (764717, 765131, 1845001);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(764717, 0, 21139, 1, 1.0),
(765131, 0, 411146, 1, 1.0),
(1845001, 0, 16480, 1, 1.0);

DELETE FROM `creature` WHERE `guid` IN (12850000, 12850001);
INSERT INTO `creature` (`guid`, `id`, `map`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `Comment`) VALUES
(12850000, 764717, 1, 0, 4131.569, -971.058, 277.573, 4.1243, 60, 'Fleetwind Hoofrunner - River side of the Felwood road'),
(12850001, 1845001, 1, 0, 4248.736, -872.544, 284.802, 0.715585, 60, 'The Felwood Sprint - Bridge crossing');

DELETE FROM `creature_queststarter` WHERE `id` = 764717 AND `quest` = 775155;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(764717, 775155);

DELETE FROM `creature_questender` WHERE `id` = 764717 AND `quest` = 775155;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(764717, 775155);

DELETE FROM `waypoint_data` WHERE `id` IN (128500000);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`) VALUES
(128500000, 1, 4142, -965.15, 279.048, NULL, 7.195, 0, 1, 1),
(128500000, 2, 4151, -959.2, 280.284, NULL, 7.195, 0, 1, 1),
(128500000, 3, 4161, -950.3, 281.713, NULL, 7.195, 0, 1, 1),
(128500000, 4, 4170.65, -942.85, 282.381, NULL, 7.195, 0, 1, 1),
(128500000, 5, 4179.87, -935.17, 282.687, NULL, 7.195, 0, 1, 1),
(128500000, 6, 4188.31, -926.59, 282.9, NULL, 7.195, 0, 1, 1),
(128500000, 7, 4196.58, -917.8, 283.168, NULL, 7.195, 0, 1, 1),
(128500000, 8, 4205.6, -909.89, 283.434, NULL, 7.195, 0, 1, 1),
(128500000, 9, 4214.65, -901.95, 283.597, NULL, 7.195, 0, 1, 1),
(128500000, 10, 4224.36, -894.9, 283.825, NULL, 7.195, 0, 1, 1),
(128500000, 11, 4233.0, -886.22, 284.059, NULL, 7.195, 0, 1, 1),
(128500000, 12, 4240.5, -879.7, 284.248, NULL, 7.195, 0, 1, 1),
(128500000, 13, 4243.5, -877.095, 283.943, NULL, 7.195, 0, 1, 1),
(128500000, 14, 4245.0, -875.791, 284.087, NULL, 7.195, 0, 1, 1);

DELETE FROM `creature_text` WHERE `CreatureID` IN (764717);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `comment`) VALUES
(764717, 0, 0, 'Ready to race? Let''s see who''s the fastest!', 15, 0, 100, 0, 'Fleetwind - Personal start signal'),
(764717, 1, 0, 'Great work $N, seems I''m not the only speedy one in Azeroth!', 15, 0, 100, 0, 'Fleetwind - Greet the winner');

DELETE FROM `spell_dbc` WHERE `ID` IN (1845000, 1845002);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1845000, 384, 1, 1, -1, 90, 1, 764717, 1, 'The Felwood Sprint - Win the race', 16712190),
(1845002, 384, 1, 6, -1, 3, 21, 0, 1, 'The Felwood Sprint - Greet the winner', 16712190);

DELETE FROM `spell_dbc` WHERE `ID` IN (1845003);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `DurationIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectAura_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1845003, 384, 1, 21, 1, -1, 6, 1, 261, 1, 1, 'The Felwood Sprint - Personal race', 16712190);

DELETE FROM `spell_area` WHERE `spell` IN (1845003);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(1845003, 361, 775155, 775155, 0, 0, 2, 1, 10, 10);

DELETE FROM `spell_dbc` WHERE `ID` IN (1845004);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `AttributesEx`, `AttributesEx2`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1845004, 384, 1024, 5, 1, 13, -1, 3, 21, 1, 'The Felwood Sprint - Check the runner', 16712190);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (764717, 765131, 1845001);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(764717, 0, 0, 1, 19, 0, 100, 0, 775155, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Restore alignment before placing the finish line'),
(764717, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 12, 765131, 3, 23290, 0, 0, 3, 1, 0, 0, 0, 0, 113.431, 95.267, 6.477, -3.408715, 'Fleetwind - Show the runner a private chequered banner'),
(764717, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 12, 764717, 3, 81000, 0, 0, 3, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Fleetwind - Race the accepting player'),
(765131, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 41, 1, 0, 0, 0, 0, 0, 207, 1, 765131, 210, 0, 0, 0, 0, 0, 'Finish Line - Remove only a stale banner of the same runner'),
(765131, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0.715585, 'Finish Line - Align both uprights with the bridge'),
(765131, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 48, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Finish Line - Keep the short personal timer running'),
(765131, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Finish Line - Watch the accepting player'),
(764717, 0, 3, 4, 54, 0, 100, 0, 0, 0, 0, 0, 0, 41, 1, 0, 0, 0, 0, 0, 207, 1, 764717, 210, 0, 0, 0, 0, 0, 'Fleetwind - Replace any earlier run by this same player'),
(764717, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 48, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Finish the sprint even if the player falls behind'),
(764717, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Do not interrupt the race for a hand-in'),
(764717, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Give the start signal to this player only'),
(764717, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Watch the accepting player'),
(764717, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 232, 128500000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Run the smooth road spline once'),
(764717, 0, 9, 10, 109, 0, 100, 0, 0, 128500000, 0, 0, 0, 6, 775155, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Fail only an unfinished run when he crosses'),
(764717, 0, 10, 11, 61, 0, 100, 0, 0, 0, 0, 0, 0, 82, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Wait at the bridge for the winner'),
(764717, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Turn to the runner'),
(764717, 0, 12, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 1845002, 2, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Check that the player beat him'),
(764717, 0, 13, 0, 31, 0, 100, 0, 1845002, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Fleetwind - Congratulate only the player who won'),
(1845001, 0, 0, 0, 10, 0, 100, 0, 2, 2, 0, 0, 1, 85, 1845000, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'The Felwood Sprint - Individual credit inside the bridge'),
(764717, 0, 14, 15, 60, 1, 100, 0, 500, 500, 500, 500, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sprint - Wait for the accepting player'),
(764717, 0, 15, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 1845004, 2, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Sprint - Verify the accepting player is present'),
(764717, 0, 16, 0, 31, 2, 100, 0, 1845004, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sprint - Keep this personal scene'),
(764717, 0, 17, 0, 60, 2, 100, 1, 300, 300, 0, 0, 0, 41, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sprint - Clear only this personal scene on abandonment, loss, logout or reward'),
(765131, 0, 4, 5, 60, 1, 100, 0, 500, 500, 500, 500, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sprint - Wait for the accepting player'),
(765131, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 1845004, 2, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'Sprint - Verify the accepting player is present'),
(765131, 0, 6, 0, 31, 2, 100, 0, 1845004, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sprint - Keep this personal scene'),
(765131, 0, 7, 0, 60, 2, 100, 1, 300, 300, 0, 0, 0, 41, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sprint - Clear only this personal scene on abandonment, loss, logout or reward');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 30 AND `SourceGroup` = 0 AND `SourceEntry` IN (764717,765131) AND `SourceId` IN (0,12850000)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` IN (764717,1845001)) OR (`SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` IN (1845000,1845002,1845004));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 764717, 0, 0, 9, 0, 775155, 0, 0, 0, 'Fleetwind - This player accepted the sprint'),
(22, 1, 764717, 0, 0, 31, 1, 3, 764717, 12850000, 0, 'Fleetwind - Start only at the roadside giver'),
(22, 1, 1845001, 0, 0, 9, 0, 775155, 0, 0, 0, 'Bridge - This runner is still racing'),
(22, 1, 1845001, 0, 0, 36, 0, 0, 0, 0, 0, 'Bridge - Cross alive'),
(17, 0, 1845004, 0, 0, 47, 1, 775155, 10, 0, 0, 'Sprint - This player has the active or completed race'),
(17, 0, 1845000, 0, 0, 9, 0, 775155, 0, 0, 0, 'Sprint credit - This player is still racing'),
(17, 0, 1845000, 0, 0, 36, 0, 0, 0, 0, 0, 'Sprint credit - A living runner'),
(17, 0, 1845000, 0, 0, 29, 0, 1845001, 2, 0, 0, 'Sprint credit - At the far side of the finish line'),
(17, 0, 1845002, 0, 0, 28, 1, 775155, 0, 0, 0, 'Fleetwind - Only the winning player receives a greeting'),
(30, 0, 764717, 12850000, 0, 47, 0, 775155, 10, 0, 1, 'Fleetwind - Leave the starting line for this player during the race'),
(30, 0, 764717, 12850000, 1, 28, 0, 775155, 0, 0, 0, 'Fleetwind - Recovery hand-in for a winner who has left the bridge'),
(30, 0, 764717, 12850000, 1, 35, 0, 1, 24, 4, 0, 'Fleetwind - Show the recovery giver only near the starting line'),
(30, 0, 764717, 0, 0, 47, 0, 775155, 10, 0, 0, 'Fleetwind - Leave after defeat, abandonment or reward'),
(30, 0, 765131, 0, 0, 47, 0, 775155, 10, 0, 0, 'Finish Line - Clear on defeat, abandonment or reward');
