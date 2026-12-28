-- First Sparks (90300), Steady Glow (90301) and Hoarding the Light (90302): criteria 60399-60401 count the Light
-- Crystals collected in the Shadow Eye (credit 379190), which need a criteria data row each to advance.
DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (60399, 60400, 60401) AND `type` = 0;
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(60399, 0, 0, 0, ''),
(60400, 0, 0, 0, ''),
(60401, 0, 0, 0, '');
