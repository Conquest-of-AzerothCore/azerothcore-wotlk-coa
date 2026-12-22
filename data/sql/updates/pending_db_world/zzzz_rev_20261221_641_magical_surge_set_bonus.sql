-- Warlord's Regalia and its sister sets (#14408): 954160 recast Magical Surge (954172) every second. The script keeps
-- it off for the 15 seconds after it is consumed, as the set bonus text says.
DELETE FROM `spell_script_names` WHERE `spell_id` = 954160 AND `ScriptName` = 'aura_ascension_magical_surge_set';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(954160, 'aura_ascension_magical_surge_set');
