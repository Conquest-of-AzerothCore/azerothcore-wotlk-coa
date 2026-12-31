-- #16325: Revitalizing Coffee (558543) casts Drinking Coffee (255840), a dummy spell without a script.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_azzar_faire_coffee';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(255840, 'spell_azzar_faire_coffee');
