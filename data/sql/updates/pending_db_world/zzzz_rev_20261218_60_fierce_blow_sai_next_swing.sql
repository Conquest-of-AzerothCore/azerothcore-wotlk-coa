-- Fierce Blow (975011) takes the place of the caster's next melee swing. A triggered SmartAI cast
-- went off at once, on top of the swing.
UPDATE `smart_scripts` SET `action_param2` = `action_param2` & ~2
WHERE `action_type` IN (11, 218) AND `action_param1` = 975011 AND `action_param2` & 2;
