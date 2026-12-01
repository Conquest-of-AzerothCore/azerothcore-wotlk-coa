-- Doctor Theolen Krastinov's Ghoulish Potion (92624) charms only one player of its splash: the one closest to the
-- impact, never Krastinov's current target, and only while another player still fights him (#13937).
DELETE FROM `spell_script_names` WHERE `spell_id` = 92624 AND `ScriptName` = 'spell_coa_krastinov_ghoulish_potion';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(92624, 'spell_coa_krastinov_ghoulish_potion');
