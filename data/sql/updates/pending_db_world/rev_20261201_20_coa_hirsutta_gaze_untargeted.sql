-- Hirsutta the Witch (161790) cast Petrifying Gaze (256779) at her victim, so the finished cast named that player and the
-- client turned the gaze onto them even after they stepped behind her. She now casts it on herself while her victim
-- is within its cone, as Elydna Wingstroke casts Wind; spell_coa_petrifying_gaze keeps the cone she faced.
-- The gaze hit a 24 degree, 15 yd cone, but its cast effect (7FX_Guldan_DestroyerStorm_Blast03 at scale 0.15) fans
-- about 30 degrees to each side and reaches about 10 yd. The hit now matches it: a 60 degree cone, 10 yd long
-- (AscensionCompat).
DELETE FROM `spell_cone` WHERE `ID` = 256779;
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(256779, 60);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 161790 AND `source_type` = 0 AND `id` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
  `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
  `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
  `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
  `target_y`, `target_z`, `target_o`, `comment`) VALUES
(161790, 0, 1, 0, 9, 0, 100, 0, 8000, 10000, 30000, 40000, 0, 10, 11, 256779, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hirsutta the Witch - In Combat with the victim within 10 yd - Cast ''Petrifying Gaze'' (60 degree cone from her facing, no target)');
