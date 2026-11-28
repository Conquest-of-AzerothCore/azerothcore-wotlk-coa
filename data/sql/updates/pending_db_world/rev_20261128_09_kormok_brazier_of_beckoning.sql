-- Brazier of Beckoning: Kormok (22052): spell 27201 only has a dummy effect in the CoA DBC, so the Brazier of
-- Beckoning (181045) that calls Kormok never appeared. The spell script places it.
DELETE FROM `spell_script_names` WHERE `spell_id` = 27201 AND `ScriptName` = 'spell_kormok_brazier_of_beckoning';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
    (27201, 'spell_kormok_brazier_of_beckoning');
