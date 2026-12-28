-- Let It Snow (1687, #15906): the achievement lists races only, but each criterion also asked for one stock class,
-- which players of a CoA class never have. Keep the race and accept any class.
UPDATE `achievement_criteria_data` SET `value1` = 0 WHERE `criteria_id` BETWEEN 6237 AND 6246 AND `type` = 2;
