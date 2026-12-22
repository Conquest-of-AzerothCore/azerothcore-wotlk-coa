-- #12133: Savory Deviate Delight 6657 casts 553042 'Cooked Deviate Fish', a dummy copy of the stock spell 8213,
-- but only 8213 had the script that turns the eater into a ninja or a pirate.
DELETE FROM `spell_script_names` WHERE `spell_id` = 553042 AND `ScriptName` = 'spell_item_savory_deviate_delight';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(553042, 'spell_item_savory_deviate_delight');
