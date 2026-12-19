-- Upper Blackrock Spire bosses on Mythic: auto-attacks of 4,000 - 4,400 per hit for the melee bosses (aimed at 4,200),
-- 3,400 - 3,900 for the caster Lord Valthalak (aimed at 3,650), before armor. Measured before: Rend 5,589,
-- The Beast 5,698, Pyroguard Emberseer 5,387, Solakar Flamewreath 787, Jed Runewatcher 4,060, Goraluk Anvilcrack 5,582,
-- General Drakkisath 6,193, Gyth 626, Lord Valthalak 214.
UPDATE `creature_template` SET `DamageModifier` = 27.445 WHERE `entry` = 210429;
UPDATE `creature_template` SET `DamageModifier` = 33.006 WHERE `entry` = 210430;
UPDATE `creature_template` SET `DamageModifier` = 32.8 WHERE `entry` = 209816;
UPDATE `creature_template` SET `DamageModifier` = 32.82 WHERE `entry` = 210264;
UPDATE `creature_template` SET `DamageModifier` = 43.919 WHERE `entry` = 210509;
UPDATE `creature_template` SET `DamageModifier` = 32.898 WHERE `entry` = 210899;
UPDATE `creature_template` SET `DamageModifier` = 32.861 WHERE `entry` = 210363;
UPDATE `creature_template` SET `DamageModifier` = 30.87 WHERE `entry` = 216042;
-- Gyth has no Mythic template: a Mythic-only creature multiplier for his melee, with his spells held at their damage.
DELETE FROM `coa_dungeon_creature_damage` WHERE `entry` = 10339;
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(10339, 0, 4, 6.709, 'Gyth: Mythic auto-attack 4,200'),
(10339, 16359, 4, 0.149054, 'Gyth: Corrosive Acid Breath keeps its damage'),
(10339, 16390, 4, 0.149054, 'Gyth: Flame Breath keeps its damage'),
(10339, 16350, 4, 0.149054, 'Gyth: Freeze keeps its damage'),
(10339, 10101, 4, 0.149054, 'Gyth: Knock Away keeps its damage'),
(10339, 379521, 4, 0.149054, 'Gyth: Knock Away keeps its damage');
