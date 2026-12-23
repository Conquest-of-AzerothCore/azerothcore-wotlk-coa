-- Curse of Thorns uses the client's 50% chance on damaging hits, including periodic damage.
-- Done melee and ranged attacks, damaging abilities, negative spells and periodic ticks.
INSERT INTO `spell_proc` (`SpellId`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `Chance`)
VALUES (2119428, 332116, 1, 2, 0)
ON DUPLICATE KEY UPDATE `ProcFlags` = 332116, `SpellTypeMask` = 1, `SpellPhaseMask` = 2, `Chance` = 0;

INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (2119428, 'spell_ysondre_curse_of_thorns_coa')
ON DUPLICATE KEY UPDATE `ScriptName` = VALUES(`ScriptName`);
