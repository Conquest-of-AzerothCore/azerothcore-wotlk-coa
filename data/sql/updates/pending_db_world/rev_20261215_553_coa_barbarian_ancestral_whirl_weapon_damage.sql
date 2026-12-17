-- Ancestral Whirl 804756 (tooltip: "dealing Physical Damage") hit for its flat 15 points and ignored the Honored
-- Ancestor's weapon; live combat logs of August 2026 show about one weapon swing more than that per target (#15082).
DELETE FROM `spell_script_names` WHERE `spell_id` = 804756 AND `ScriptName` = 'spell_ascension_barbarian_ancestral_whirl';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (804756, 'spell_ascension_barbarian_ancestral_whirl');
