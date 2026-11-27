-- Ranger Marked for Death 806973 (Ranger ADR 0018): "direct critical strikes on enemies below 35% health". The
-- spell_proc row shipped in rev_20260921_40_ranger_dead_procs.sql without its health gate; the proc now needs the
-- struck enemy (ConditionTarget 1) strictly below 35 percent health (CONDITION_HP_PCT 38, COMP_TYPE_LOW 2).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 24 AND `SourceEntry` = 806973;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
`ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
`NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(24, 0, 806973, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Marked for Death only procs on a target below 35 percent health');
