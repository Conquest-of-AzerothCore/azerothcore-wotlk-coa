-- Occupational Hazard (254052) at Mirage Raceway. Quest template, texts and POIs are in the companion quest migration.
-- September AscensionDB creaturecache and npccache, client Spell.dbc and The Leveling Druid 3jzYLsS1JBM.
-- The cache has unusual creature families for both. The filmed friendly scorpid is a separate creature from 4139.
INSERT INTO `creature_template` (
  `entry`, `name`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `speed_walk`, `speed_run`,
  `detection_range`, `rank`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`,
  `family`, `type`, `type_flags`, `AIName`, `MovementType`, `HealthModifier`, `ManaModifier`, `movementId`,
  `flags_extra`) VALUES
(254997, 'Lost Scorpid Terror', 0, 32, 32, 35, 16777216, 1, 1.14286, 18, 0, 2000, 2000, 1, 0, 2048, 21, 1, 1, 'SmartAI', 1, 1.128, 1, 999, 2),
(749263, 'Tibbi Fizzcrank', 184210, 50, 50, 35, 3, 1, 1.14286, 18, 0, 2000, 2000, 2, 768, 2048, 304, 4, 1, '', 0, 2, 1, 999, 2)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`),
  `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`),
  `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`), `detection_range` = VALUES(`detection_range`),
  `rank` = VALUES(`rank`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`),
  `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`),
  `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`),
  `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HealthModifier` = VALUES(`HealthModifier`),
  `ManaModifier` = VALUES(`ManaModifier`), `movementId` = VALUES(`movementId`), `flags_extra` = VALUES(`flags_extra`);

-- The client has display 2491 but lacks 765123. Tibbi's goggles, pigtails, overalls and cuffs follow the filmed visit.
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (254997, 749263);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(254997, 0, 2491, 1, 1),
(749263, 0, 1564, 1, 1);

DELETE FROM `creature_display_preset` WHERE `entry` = 749263;
INSERT INTO `creature_display_preset` (
  `entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`,
  `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`,
  `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(749263, 1564, 7, 1, 1, 1, 0, 2, 3, 0, 0, 39559, 0, 0, 14454, 0, 0, 11071, 13474, 0, 0, 0);

DELETE FROM `npc_text` WHERE `ID` = 51600;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(51600, 'Goblins’ll steal your schematics, your lunch, and your last hairpin. That’s why I’m down here... off the grid, off the books, and off their radar!', 'Goblins’ll steal your schematics, your lunch, and your last hairpin. That’s why I’m down here... off the grid, off the books, and off their radar!', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` = 184210 AND `TextID` = 51600;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(184210, 51600);

DELETE FROM `creature_queststarter` WHERE `id` = 749263 AND `quest` = 254052;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(749263, 254052);

DELETE FROM `creature_questender` WHERE `id` = 749263 AND `quest` = 254052;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(749263, 254052);

-- A non-triggered player cast preserves the cast bar, movement interruption, fear and 25% speed boost.
-- The incomplete-quest check applies to the click and to the successful hit, including the time spent casting.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 254997 AND `spell_id` = 355223;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(254997, 355223, 1, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 254997 AND `SourceEntry` = 355223;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 254997 AND `SourceId` = 0;
INSERT INTO `conditions` (
  `SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
  `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(18, 254997, 355223, 0, 0, 9, 0, 254052, 0, 0, 0, 'Lost Scorpid Terror - Show Spook Scorpid during Occupational Hazard'),
(18, 254997, 355223, 0, 0, 1, 1, 355223, 0, 0, 1, 'Lost Scorpid Terror - Cannot spook a fleeing scorpid again'),
(22, 1, 254997, 0, 0, 9, 0, 254052, 0, 0, 0, 'Lost Scorpid Terror - Require Occupational Hazard on spell hit');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 254997 AND `source_type` = 0;
INSERT INTO `smart_scripts` (
  `entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
  `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`,
  `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
  `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`,
  `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(254997, 0, 0, 1, 8, 0, 100, 1, 355223, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Scorpid Terror - On Spook Scorpid hit - Disable spell click'),
(254997, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 254997, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Scorpid Terror - Linked - Grant credit to the caster'),
(254997, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 6000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Scorpid Terror - Linked - Despawn after fleeing');

-- First five scorpids follow minimap matches to the six filmed casts. Two casts took place at the same bend.
-- Additional sites follow the shoulders of the same circuit. Both original race paths remain untouched.
DELETE FROM `creature` WHERE `guid` BETWEEN 12821000 AND 12821012;
INSERT INTO `creature` (
  `guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`,
  `orientation`, `spawntimesecs`, `wander_distance`, `curhealth`, `curmana`, `MovementType`, `Comment`) VALUES
(12821000, 749263, 1, 1, 1, 0, -6372.94, -4139.78, -58.750, 5.958, 120, 0, 1, 0, 0, 'Tibbi Fizzcrank - Workshop inside the turtle shell'),
(12821001, 254997, 1, 1, 1, 0, -6202.42, -4210.87, -59.655, 5.15, 75, 3, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821002, 254997, 1, 1, 1, 0, -5854.78, -4212.66, -59.356, 3.45, 75, 3, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821003, 254997, 1, 1, 1, 0, -5669.34, -4065.31, -58.752, 0.74, 75, 3, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821004, 254997, 1, 1, 1, 0, -6377.31, -3918.62, -60.683, 2.07, 75, 3, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821005, 254997, 1, 1, 1, 0, -6412.44, -4072.97, -58.733, 4.17, 75, 3, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821006, 254997, 1, 1, 1, 0, -6310.92, -4222.40, -61.582, 1.46, 75, 4, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821007, 254997, 1, 1, 1, 0, -6018.28, -4186.73, -61.027, 1.94, 75, 4, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821008, 254997, 1, 1, 1, 0, -5714.92, -4158.28, -59.610, 0.85, 75, 4, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821009, 254997, 1, 1, 1, 0, -5644.26, -3918.33, -61.479, 1.14, 75, 4, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821010, 254997, 1, 1, 1, 0, -5727.73, -3804.41, -60.114, 4.36, 75, 4, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821011, 254997, 1, 1, 1, 0, -5898.87, -3791.65, -59.602, 5.49, 75, 4, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway'),
(12821012, 254997, 1, 1, 1, 0, -6056.16, -3868.24, -60.282, 3.97, 75, 4, 1, 0, 1, 'Lost Scorpid Terror - Mirage Raceway');

-- Giantseaturtle02 is already part of the client map. The September gameobjectcache supplies the workshop props.
-- Five models use a reduced scale to fit the desk, collector and steam pipes under the shell as filmed.
-- None of these decorations owns a quest, opens a container or participates in a race.
INSERT INTO `gameobject_template` (
  `entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data2`, `Data3`) VALUES
(515541, 5, 1054661, 'RPG PROP Cog Stack Small', 0.5, 0, 0, 0, 0),
(515543, 5, 1054105, 'RPG PROP Barrel 1', 1, 0, 0, 0, 0),
(515544, 5, 5311, 'RPG PROP Hazard Light', 1, 0, 0, 0, 0),
(515545, 5, 3491, 'RPG PROP Alchemy Lab', 0.72, 0, 0, 0, 0),
(515546, 5, 4991, 'RPG PROP Felix''s Bucket of Bolts', 1, 0, 0, 0, 0),
(515547, 5, 7159, 'RPG PROP Toshley''s Turbo Tesla Turret', 0.8, 0, 0, 0, 0),
(515548, 5, 4678, 'RPG PROP Chair', 1, 0, 0, 0, 0),
(515549, 5, 288, 'RPG PROP Barrel A', 1, 0, 0, 0, 0),
(515551, 5, 2029, 'RPG PROP Portable Oil Collector', 0.42, 0, 0, 0, 0),
(515552, 5, 8171, 'RPG PROP Portable Post-Tube', 0.5, 0, 0, 0, 0),
(515553, 5, 1208, 'RPG PROP Gnome Bucket Tools 01', 0.75, 0, 0, 0, 0),
(515555, 5, 2354, 'RPG PROP Doodad_gnomestructuralspotlight05', 1.44, 0, 0, 0, 0),
(515556, 5, 31, 'RPG PROP Doodad_stormwindcrate06', 0.66, 0, 0, 0, 0),
(515558, 5, 1009545, 'RPG PROP Covert Ops Table', 1, 0, 0, 0, 0),
(515559, 5, 1009567, 'RPG PROP Spare Part', 1, 0, 0, 0, 0),
(515560, 5, 1001211, 'RPG PROP Tool Bucket', 0.83, 0, 0, 0, 0),
(515561, 5, 1007412, 'RPG PROP Refrigeration Pipe', 0.13, 0, 0, 0, 0),
(515562, 5, 1010119, 'RPG PROP Refrigeration Pipe', 0.119, 0, 0, 0, 0),
(515563, 5, 1010121, 'RPG PROP Refrigeration Pipe', 0.082, 0, 0, 0, 0),
(515564, 5, 1011773, 'RPG PROP Rocket Rice', 1, 0, 0, 0, 0),
(515567, 5, 1022587, 'RPG PROP Gnome Wrench', 1, 0, 0, 0, 0),
(515568, 5, 1055423, 'RPG PROP Mechanical Flotsam', 1, 0, 0, 0, 0),
(515570, 5, 1006768, 'RPG PROP Rug', 0.35, 0, 0, 0, 0),
(515597, 5, 2373, 'Power Converter', 0.5, 43, 0, 0, 0)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
  `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`),
  `Data2` = VALUES(`Data2`), `Data3` = VALUES(`Data3`);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12821100 AND 12821124;
INSERT INTO `gameobject` (
  `guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`,
  `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(12821100, 515544, 1, 1, 1, -6370.990, -4134.860, -58.750, 2.9496064, 0, 0, 0.9953962, 0.09584575, 120, 255, 1, 'Tibbi Fizzcrank - Hazard Light'),
(12821101, 515547, 1, 1, 1, -6377.380, -4134.690, -58.750, 0.0174533, 0, 0, 0.00872654, 0.99996192, 120, 255, 1, 'Tibbi Fizzcrank - Toshley''s Turbo Tesla Turret'),
(12821102, 515568, 1, 1, 1, -6371.910, -4138.260, -58.740, 0.1221730, 0, 0, 0.06104854, 0.9981348, 120, 255, 1, 'Tibbi Fizzcrank - Mechanical Flotsam'),
(12821103, 515560, 1, 1, 1, -6372.180, -4136.990, -58.750, 1.1693706, 0, 0, 0.55193699, 0.83388582, 120, 255, 1, 'Tibbi Fizzcrank - Tool Bucket'),
(12821104, 515555, 1, 1, 1, -6371.680, -4139.600, -56.700, 3.2463124, -0.00818715, 0.15622008, 0.98633475, -0.05169161, 120, 255, 1, 'Tibbi Fizzcrank - Doodad_gnomestructuralspotlight05'),
(12821105, 515558, 1, 1, 1, -6371.190, -4141.570, -58.735, 1.5882496, 0, 0, 0.71325045, 0.70090926, 120, 255, 1, 'Tibbi Fizzcrank - Covert Ops Table'),
(12821106, 515564, 1, 1, 1, -6371.750, -4141.490, -57.645, 2.1118484, 0, 0, 0.8703557, 0.49242356, 120, 255, 1, 'Tibbi Fizzcrank - Rocket Rice'),
(12821107, 515567, 1, 1, 1, -6371.440, -4140.680, -57.553, 0.3141593, 0.69840112, 0.11061587, 0.11061587, 0.69840112, 120, 255, 1, 'Tibbi Fizzcrank - Gnome Wrench'),
(12821108, 515553, 1, 1, 1, -6371.060, -4142.600, -57.650, 0.1570796, 0, 0, 0.0784591, 0.99691733, 120, 255, 1, 'Tibbi Fizzcrank - Gnome Bucket Tools 01'),
(12821109, 515559, 1, 1, 1, -6371.830, -4139.450, -58.170, 5.5152404, 0, 0, 0.37460659, -0.92718385, 120, 255, 1, 'Tibbi Fizzcrank - Spare Part'),
(12821110, 515543, 1, 1, 1, -6370.870, -4145.180, -58.750, 0.4537856, 0, 0, 0.22495105, 0.97437006, 120, 255, 1, 'Tibbi Fizzcrank - Barrel 1'),
(12821111, 515552, 1, 1, 1, -6371.940, -4145.260, -58.750, 1.5184364, 0, 0, 0.68835458, 0.72537437, 120, 255, 1, 'Tibbi Fizzcrank - Portable Post-Tube'),
(12821112, 515548, 1, 1, 1, -6373.060, -4145.760, -58.750, 1.8849556, 0, 0, 0.80901699, 0.58778525, 120, 255, 1, 'Tibbi Fizzcrank - Chair'),
(12821113, 515541, 1, 1, 1, -6374.200, -4145.780, -58.720, 0.3490659, 0, 0, 0.17364818, 0.98480775, 120, 255, 1, 'Tibbi Fizzcrank - Cog Stack Small'),
(12821114, 515561, 1, 1, 1, -6373.080, -4144.260, -57.830, 0.7330383, 0, 0, 0.35836795, 0.93358043, 120, 255, 1, 'Tibbi Fizzcrank - Refrigeration Pipe'),
(12821115, 515545, 1, 1, 1, -6375.260, -4143.910, -58.750, 4.3284165, 0, 0, 0.82903757, -0.5591929, 120, 255, 1, 'Tibbi Fizzcrank - Alchemy Lab'),
(12821116, 515570, 1, 1, 1, -6374.750, -4141.410, -58.732, 0.0872665, 0, 0, 0.04361939, 0.99904822, 120, 255, 1, 'Tibbi Fizzcrank - Rug'),
(12821117, 515556, 1, 1, 1, -6376.780, -4142.220, -58.750, 0.1047198, 0, 0, 0.05233596, 0.99862953, 120, 255, 1, 'Tibbi Fizzcrank - Doodad_stormwindcrate06'),
(12821118, 515551, 1, 1, 1, -6376.810, -4140.860, -58.735, 0.5235988, 0, 0, 0.25881905, 0.96592583, 120, 255, 1, 'Tibbi Fizzcrank - Portable Oil Collector'),
(12821119, 515546, 1, 1, 1, -6376.510, -4139.680, -58.750, 1.3264502, 0, 0, 0.61566148, 0.78801075, 120, 255, 1, 'Tibbi Fizzcrank - Felix''s Bucket of Bolts'),
(12821120, 515563, 1, 1, 1, -6375.480, -4138.040, -57.713, 1.2915436, 0, 0, 0.60181502, 0.79863551, 120, 255, 1, 'Tibbi Fizzcrank - Refrigeration Pipe'),
(12821121, 515549, 1, 1, 1, -6376.720, -4143.260, -58.750, 0.2792527, 0, 0, 0.1391731, 0.99026807, 120, 255, 1, 'Tibbi Fizzcrank - Barrel A'),
(12821122, 515597, 1, 1, 1, -6372.060, -4143.760, -58.750, 3.5779250, 0, 0, 0.97629601, -0.21643961, 120, 255, 1, 'Tibbi Fizzcrank - Power Converter'),
(12821123, 515556, 1, 1, 1, -6370.650, -4143.730, -58.750, 0.2792527, 0, 0, 0.1391731, 0.99026807, 120, 255, 1, 'Tibbi Fizzcrank - Doodad_stormwindcrate06'),
(12821124, 515562, 1, 1, 1, -6371.370, -4136.390, -58.494, 4.7123890, 0, 0, 0.70710678, -0.70710678, 120, 255, 1, 'Tibbi Fizzcrank - Refrigeration Pipe');
