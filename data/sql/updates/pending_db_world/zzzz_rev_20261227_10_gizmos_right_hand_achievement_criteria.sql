-- Gizmo's Right Hand (90084, #16790): criteria 60157-60160 count the investors' pin credits 371926-371929, which need
-- a criteria data row each to advance.
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (60157, 60158, 60159, 60160) AND `type` = 0;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60157, 0, 0, 0, ''),
(60158, 0, 0, 0, ''),
(60159, 0, 0, 0, ''),
(60160, 0, 0, 0, '');
