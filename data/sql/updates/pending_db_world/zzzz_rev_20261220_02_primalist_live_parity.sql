-- Align Earthquake (520412) Nature spell power scaling while keeping AP scaling at 0,
-- and enable Seismic Tremor (680442) periodic Nature spell power scaling.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (520412, 680442);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(520412, 0, 0.3, 0, 0, 'Primalist: Earthquake - 0.30 Nature SP, 0 AP per Ascension live'),
(680442, 0.6, 0.55, 0, 0, 'Primalist: Seismic Tremor - direct 0.60 and periodic 0.55 Nature SP');

-- Totem Warrior (555732) procs from main-hand Wildclaw only, not Wildclaw (Offhand) (504240).
DELETE FROM `spell_script_names`
WHERE `spell_id` = 504240 AND `ScriptName` = 'spell_ascension_totem_warrior';

-- Savage Frenzy (806549) targets the pet (+20% damage) and casts Savage Frenzy (807286) on the
-- owner (+30% damage); move Son of Ursoc transformation tracking onto the owner aura (807286).
DELETE FROM `spell_script_names`
WHERE (`spell_id` = 806549 AND `ScriptName` IN ('spell_ascension_savage_frenzy', 'aura_ascension_son_of_ursoc'))
   OR (`spell_id` = 807286 AND `ScriptName` = 'aura_ascension_son_of_ursoc');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(806549, 'spell_ascension_savage_frenzy'),
(807286, 'aura_ascension_son_of_ursoc');
