-- Curse of Thorns uses the client's 50% chance on damaging hits, including periodic damage.
-- Done melee and ranged attacks, damaging abilities, negative spells and periodic ticks.
DELETE FROM `spell_proc` WHERE `SpellId` = 2119428;
INSERT INTO `spell_proc` (`SpellId`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `Chance`)
VALUES (2119428, 332116, 1, 2, 0);

DELETE FROM `spell_script_names` WHERE `spell_id` = 2119428 AND `ScriptName` = 'spell_ysondre_curse_of_thorns_coa';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (2119428, 'spell_ysondre_curse_of_thorns_coa');
