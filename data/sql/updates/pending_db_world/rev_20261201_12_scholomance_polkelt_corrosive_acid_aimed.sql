-- Lorekeeper Polkelt's Corrosive Acid (Normal 2100370, Heroic 2100371, Mythic 2100372) turned with the tank during its
-- 3 s cast, so a tank who stepped aside was still hit (#14464). The cone now lands where it was aimed at cast start.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (2100370, 2100371, 2100372) AND `ScriptName` = 'spell_coa_cone_aimed_at_cast_start';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(2100370, 'spell_coa_cone_aimed_at_cast_start'),
(2100371, 'spell_coa_cone_aimed_at_cast_start'),
(2100372, 'spell_coa_cone_aimed_at_cast_start');
