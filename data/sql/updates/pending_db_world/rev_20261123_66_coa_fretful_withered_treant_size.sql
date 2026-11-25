-- Fretful Withered Treant (161787): about 1.15 times a night elf, as next to players in CoA live footage
-- (fGNEWbBTCIk 00:04:06, 00:10:17), instead of the 2.3 times the Ent display 6351 (scale 1.75) gave on its own
UPDATE `creature_template_model` SET `DisplayScale` = 0.5 WHERE `CreatureID` = 161787 AND `CreatureDisplayID` = 6351;
