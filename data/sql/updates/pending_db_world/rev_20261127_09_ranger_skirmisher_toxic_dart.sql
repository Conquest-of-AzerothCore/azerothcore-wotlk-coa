-- Ranger Skirmisher 92115 (Ranger ADR 0013, owner Q-sql-1 row 12): "Increases the damage and tick rate of Toxic Dart
-- by $500022s1%." The talent carries the aura 500022 (activation time -30%, periodic damage +30%) while it is known.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 92115 AND `spell_effect` = 500022 AND `type` = 2;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(92115, 500022, 2, 'Ranger Skirmisher - Toxic Dart damage and tick rate');
