-- Reborn Preparation (1114185) has its own spell_script_names row (the Glyph of Preparation extras), so the twin
-- loader no longer copies stock Preparation's spell_rog_preparation to it and the Evasion / Sprint / Vanish /
-- Cold Blood / Shadowstep reset never runs (#14883). Bind the stock script to the twin explicitly.
DELETE FROM `spell_script_names` WHERE `spell_id` = 1114185 AND `ScriptName` = 'spell_rog_preparation';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1114185, 'spell_rog_preparation');
