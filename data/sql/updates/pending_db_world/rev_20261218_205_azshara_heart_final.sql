-- Thel'dralor. Player-cache introductions and four concurrent errands.
-- Only the courier has a time limit. Match the original elixir's three-minute life.
-- A single-player credit spell prevents another player's hand-in from advancing your duties.
DELETE FROM `creature_queststarter` WHERE `quest` IN (85001, 85003, 85004, 85005, 85006);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(916187, 85001),
(916188, 85003),
(916182, 85004),
(916183, 85005),
(916190, 85006);

DELETE FROM `creature_questender` WHERE `quest` IN (85001, 85003, 85004, 85005, 85006);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(916188, 85001),
(916188, 85003),
(916181, 85004),
(916183, 85005),
(916190, 85006);

DELETE FROM `spell_dbc` WHERE `ID` IN (1844300, 1844301, 1844302, 1844303, 1844304);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `ImplicitTargetA_1`, `EffectMiscValue_1`, `SchoolMask`, `Name_Lang_enUS`, `Name_Lang_Mask`) VALUES
(1844300, 384, 1, 1, -1, 90, 1, 916188, 1, 'Find High Priestess Aerithel', 16712190),
(1844301, 384, 1, 1, -1, 90, 1, 916190, 1, 'Assist Acolyte Thiandris', 16712190),
(1844302, 384, 1, 1, -1, 90, 1, 916192, 1, 'Assist Groundskeeper Dalenian', 16712190),
(1844303, 384, 1, 1, -1, 90, 1, 916183, 1, 'Assist Groundskeeper Theladrin', 16712190),
(1844304, 384, 1, 1, -1, 90, 1, 916182, 1, 'Assist Priestess Ir''lynn', 16712190);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (916181, 916183, 916188, 916190);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(916181, 0, 0, 0, 20, 0, 100, 0, 85004, 0, 0, 0, 0, 0, 134, 1844304, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Only after handing in 85004'),
(916181, 0, 10, 0, 62, 0, 100, 0, 184404, 1, 0, 0, 0, 0, 134, 1844305, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - Tell the visitor what to ask of Ir\'lynn'),
(916181, 0, 11, 12, 62, 0, 100, 0, 184404, 2, 0, 0, 0, 0, 134, 1844306, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - Borrow the focus and reveal the spirit'),
(916181, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844312, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Filaria - Borrow the focus and reveal the spirit'),
(916181, 0, 13, 14, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 66, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 1.258, 'Filaria - Borrow the focus and reveal the spirit'),
(916181, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 916176, 3, 44000, 0, 0, 3, 1, 0, 0, 0, 0, 1.07, 3.31, 0, 1.84, 'Filaria - Borrow the focus and reveal the spirit'),
(916183, 0, 0, 0, 20, 0, 100, 0, 85005, 0, 0, 0, 0, 0, 134, 1844303, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Only after handing in 85005'),
(916183, 0, 10, 11, 62, 0, 100, 0, 184406, 1, 0, 0, 0, 0, 5, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - Name the light in the ruins'),
(916183, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844303, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Theladrin - Name the light in the ruins'),
(916188, 0, 0, 0, 10, 0, 100, 0, 1, 7, 0, 0, 1, 0, 134, 1844300, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Welcome the approaching visitor'),
(916188, 0, 1, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 1844300, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Welcome the approaching visitor'),
(916188, 0, 2, 0, 20, 0, 100, 0, 85008, 0, 0, 0, 0, 0, 134, 1844302, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Only after handing in 85008'),
(916188, 0, 3, 0, 19, 0, 100, 0, 85003, 0, 0, 0, 0, 0, 134, 1844301, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Restore credit for 85006 when retaking the parent'),
(916188, 0, 4, 0, 19, 0, 100, 0, 85003, 0, 0, 0, 0, 0, 134, 1844302, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Restore credit for 85008 when retaking the parent'),
(916188, 0, 5, 0, 19, 0, 100, 0, 85003, 0, 0, 0, 0, 0, 134, 1844303, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Restore credit for 85005 when retaking the parent'),
(916188, 0, 6, 0, 19, 0, 100, 0, 85003, 0, 0, 0, 0, 0, 134, 1844304, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Restore credit for 85004 when retaking the parent'),
(916188, 0, 10, 0, 62, 0, 100, 0, 184411, 2, 0, 0, 0, 0, 11, 914752, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Light of Thel\'dralor on request'),
(916188, 0, 11, 0, 62, 0, 100, 0, 184514, 1, 0, 0, 0, 0, 134, 1844308, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Aerithel - Agree to leave at the sixth reply'),
(916190, 0, 0, 0, 20, 0, 100, 0, 85006, 0, 0, 0, 0, 0, 134, 1844301, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Duties of the Devout - Only after handing in 85006');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceGroup` <= 10 AND `SourceEntry` IN (916181, 916183, 916188, 916190);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 916188, 0, 0, 9, 0, 85001, 0, 0, 0, 'Aerithel - Welcome the approaching visitor'),
(22, 2, 916188, 0, 0, 9, 0, 85001, 0, 0, 0, 'Aerithel - Welcome the approaching visitor'),
(22, 1, 916190, 0, 0, 9, 0, 85003, 0, 0, 0, 'Duties of the Devout - Only after handing in 85006'),
(22, 4, 916188, 0, 0, 8, 0, 85006, 0, 0, 0, 'Duties of the Devout - Restore credit for 85006 when retaking the parent'),
(22, 3, 916188, 0, 0, 9, 0, 85003, 0, 0, 0, 'Duties of the Devout - Only after handing in 85008'),
(22, 5, 916188, 0, 0, 8, 0, 85008, 0, 0, 0, 'Duties of the Devout - Restore credit for 85008 when retaking the parent'),
(22, 1, 916183, 0, 0, 9, 0, 85003, 0, 0, 0, 'Duties of the Devout - Only after handing in 85005'),
(22, 6, 916188, 0, 0, 8, 0, 85005, 0, 0, 0, 'Duties of the Devout - Restore credit for 85005 when retaking the parent'),
(22, 1, 916181, 0, 0, 9, 0, 85003, 0, 0, 0, 'Duties of the Devout - Only after handing in 85004'),
(22, 7, 916188, 0, 0, 8, 0, 85004, 0, 0, 0, 'Duties of the Devout - Restore credit for 85004 when retaking the parent');

-- Six additional residents around the two sparse hunting grounds. Keep native templates and abilities.
DELETE FROM `creature` WHERE `guid` IN (12843000, 12843001, 12843002, 12843003, 12843004, 12843005);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(12843000, 8764, 1, 16, 4591.74, -7429.7, 90.005, 5.18, 180, 4, 1, 'Supplying the Faithful - Mistwing Ravager'),
(12843001, 8764, 1, 16, 4547.0, -7446.53, 84.602, 2.97, 180, 4, 1, 'Supplying the Faithful - Mistwing Ravager'),
(12843002, 8764, 1, 16, 4558.24, -7382.73, 92.547, 3.93, 180, 4, 1, 'Supplying the Faithful - Mistwing Ravager'),
(12843003, 8764, 1, 16, 4511.96, -7470.45, 75.416, 1.23, 180, 4, 1, 'Supplying the Faithful - Mistwing Ravager'),
(12843004, 8761, 1, 16, 4250.95, -7005.79, 102.38, 2.96, 180, 4, 1, 'Supplying the Faithful - Mosshoof Courser'),
(12843005, 8761, 1, 16, 4200.09, -7000.14, 92.761, 0.75, 180, 4, 1, 'Supplying the Faithful - Mosshoof Courser');

DELETE FROM `creature_questitem` WHERE (`CreatureEntry` = 8761 AND `Idx` = 3) OR (`CreatureEntry` = 8764 AND `Idx` = 1) OR (`CreatureEntry` = 6378 AND `Idx` = 1) OR (`CreatureEntry` = 6379 AND `Idx` = 1) OR (`CreatureEntry` = 6380 AND `Idx` = 1);
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(8761, 3, 916003),
(8764, 1, 916005),
(6378, 1, 916006),
(6379, 1, 916006),
(6380, 1, 916006);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (6378, 6379, 6380, 8761, 8764) AND `Item` IN (916003, 916005, 916006);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `MinCount`, `MaxCount`, `Comment`) VALUES
(8761, 916003, 100, 1, 1, 1, 1, 'Mosshoof Courser - Mosshoof Venison'),
(8764, 916005, 100, 1, 1, 1, 1, 'Mistwing Ravager - Mistwing Hide'),
(6378, 916006, 100, 1, 1, 1, 1, 'Thunderhead Skystormer - Thunderhead Feather'),
(6379, 916006, 100, 1, 1, 1, 1, 'Thunderhead Patriarch - Thunderhead Feather'),
(6380, 916006, 100, 1, 1, 1, 1, 'Thunderhead Consort - Thunderhead Feather');

-- Ancient Relic. The captured chest uses the standard quick-open lock and grants one relic.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `castBarCaption`, `size`, `Data0`, `Data1`, `Data3`, `Data8`, `VerifiedBuild`) VALUES
(1000024, 3, 403, 'Ancient Relic', 'Looting', 1, 57, 1000024, 1, 85005, 12340) AS incoming
ON DUPLICATE KEY UPDATE
  `type` = incoming.`type`,
  `displayId` = incoming.`displayId`,
  `name` = incoming.`name`,
  `castBarCaption` = incoming.`castBarCaption`,
  `size` = incoming.`size`,
  `Data0` = incoming.`Data0`,
  `Data1` = incoming.`Data1`,
  `Data3` = incoming.`Data3`,
  `Data8` = incoming.`Data8`,
  `VerifiedBuild` = incoming.`VerifiedBuild`;

DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` IN (1000024);
INSERT INTO `gameobject_questitem` (`GameObjectEntry`, `Idx`, `ItemId`) VALUES
(1000024, 0, 916002);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (1000024);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1000024, 916002, 100, 1, 1, 1, 1, 'Ancient Relic - Thel''dralor Relic');

-- Seat the tablet backs on the actual ruin slabs and hillsides. Keep the carved faces up.
DELETE FROM `gameobject` WHERE `guid` IN (12843000, 12843001, 12843002, 12843003, 12843004, 12843005, 12843006, 12843007, 12843008, 12843009, 12843010, 12843011, 12843012, 12843013, 12843014, 12843015);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12843000, 1000024, 1, 4457.8992, -6990.0273, 115.2011, 2.63583, 0.68422599, -0.18776261, 0.68483057, 0.16609363, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843001, 1000024, 1, 4461.0806, -6960.5637, 110.1295, 3.36725, -0.70261091, -0.079611, -0.70261091, 0.079611, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843002, 1000024, 1, 4478.6644, -6952.4519, 110.1295, 3.83386, -0.66516888, -0.23989656, -0.66516888, 0.23989656, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843003, 1000024, 1, 4444.9088, -6948.8471, 111.144, 3.06408, 0.66995714, -0.01991121, 0.74128491, 0.03546353, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843004, 1000024, 1, 4488.4567, -6970.0838, 111.4443, 0.59824, 0.19068796, -0.70058441, 0.22444088, 0.64995837, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843005, 1000024, 1, 4474.4999, -6962.4865, 110.1295, 1.92793, 0.5808602, -0.40323867, 0.5808602, 0.40323867, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843006, 1000024, 1, 4508.3009, -6988.9113, 108.9707, 1.2426, 0.41890049, -0.53981656, 0.40176323, 0.6096776, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843007, 1000024, 1, 4385.8235, -7170.6656, 116.8049, 2.59809, 0.70001175, -0.20804621, 0.66113052, 0.17206617, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843008, 1000024, 1, 4349.7639, -7151.1795, 122.3651, 3.18453, -0.71206118, 0.02299555, -0.69975667, 0.05273221, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843009, 1000024, 1, 4360.6569, -7113.851, 131.7072, 2.543, 0.70071816, -0.1854164, 0.64950621, 0.22968781, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843010, 1000024, 1, 4359.2225, -7167.7255, 118.4577, 3.64038, -0.64160842, -0.14184681, -0.72419319, 0.20919452, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843011, 1000024, 1, 4345.9056, -7106.6357, 127.0618, 4.16828, -0.61033789, -0.29493818, -0.61634531, 0.40077125, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843012, 1000024, 1, 4350.7378, -7034.224, 131.1718, 2.29039, 0.64844658, -0.31911909, 0.63822235, 0.26524004, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843013, 1000024, 1, 4550.7228, -7035.4697, 107.1161, 2.78099, 0.7310927, -0.17410386, 0.65439265, 0.083436, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843014, 1000024, 1, 4567.1701, -7061.7386, 104.2563, 4.89254, -0.42812066, -0.5224704, -0.47738572, 0.56199666, 60, 255, 1, 'Lost Knowledge - scattered keepsake'),
(12843015, 1000024, 1, 4575.4324, -7073.0698, 103.9347, 3.87756, -0.68732503, -0.25464239, -0.63143168, 0.25305256, 60, 255, 1, 'Lost Knowledge - scattered keepsake');
