-- Worldforged balance pass 2 (audit follow-up).
-- Needs the worldserver built with the Scalding Shells / Arcane Bolt ranged attack power fixes
-- (SpellInfoCorrections.cpp) and spell_worldforged_item_level_damage (AscensionWorldforgedItemProcs.cpp).

-- Kire, Exaltation of the Ancient Ones: every rank (base included) uses the strongest rank's 26.7% SP per Soul Schism
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201149);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201149, 0, 0.266666, 0, 0, 'Kire, Exaltation of the Ancient Ones (201148) - strongest rank scaling');

-- Vuna'thell tiers had no scaling: 2.6% SP and 1.3% AP (the base keeps its 6% SP+AP)
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313563, 317563, 321563);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313563, 0.026, 0, 0.013, 0, 'Vuna''thell Arcane Surge (T1) - 2.6% SP, 1.3% AP'),
(317563, 0.026, 0, 0.013, 0, 'Vuna''thell Arcane Surge (T2) - 2.6% SP, 1.3% AP'),
(321563, 0.026, 0, 0.013, 0, 'Vuna''thell Arcane Surge (T3) - 2.6% SP, 1.3% AP');

-- Elune's Glow (Volley of Arrows, hunter family so ranged attack power) and Singed Flintlock (Scalding Shells,
-- ranged attack power through the C++ list): 2.6% SP and 4.1% RAP on every rank
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202066, 202024);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202066, 0.026, 0, 0.041, 0, 'Elune''s Glow Volley of Arrows - 2.6% SP, 4.1% RAP'),
(202024, 0.026, 0, 0.041, 0, 'Singed Flintlock Scalding Shells - 2.6% SP, 4.1% RAP');

-- Shen'Dralar Longbow Arcane Bolt: 4.1% RAP; the script adds 2 damage per item level above 47 (30 at 47)
DELETE FROM `spell_bonus_data` WHERE `entry` IN (901964, 313894, 317894, 321894);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(901964, 0, 0, 0.041, 0, 'Shen''Dralar Longbow Arcane Bolt - 4.1% RAP'),
(313894, 0, 0, 0.041, 0, 'Shen''Dralar Longbow Arcane Bolt (T1) - 4.1% RAP'),
(317894, 0, 0, 0.041, 0, 'Shen''Dralar Longbow Arcane Bolt (T2) - 4.1% RAP'),
(321894, 0, 0, 0.041, 0, 'Shen''Dralar Longbow Arcane Bolt (T3) - 4.1% RAP');
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_worldforged_item_level_damage' AND `spell_id` IN (901964,
  313894, 317894, 321894);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(901964, 'spell_worldforged_item_level_damage'),
(313894, 'spell_worldforged_item_level_damage'),
(317894, 'spell_worldforged_item_level_damage'),
(321894, 'spell_worldforged_item_level_damage');
