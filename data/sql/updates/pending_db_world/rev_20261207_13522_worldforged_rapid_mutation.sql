-- Rapid Mutation (Shifting Form and its tiers, #13522) applies one of the seven "Mutation:" auras each tick.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_worldforged_rapid_mutation'
  AND `spell_id` IN (201036, 312261, 316261, 320261);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(201036, 'spell_worldforged_rapid_mutation'),
(312261, 'spell_worldforged_rapid_mutation'),
(316261, 'spell_worldforged_rapid_mutation'),
(320261, 'spell_worldforged_rapid_mutation');
