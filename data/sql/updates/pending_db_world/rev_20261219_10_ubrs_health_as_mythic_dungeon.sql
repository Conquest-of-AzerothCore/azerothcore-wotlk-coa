-- Upper Blackrock Spire is a regular Mythic dungeon, not a 15-player raid: the rules of Lower Blackrock Spire apply.
-- Normal: the bosses' own health modifiers times the map 229 multiplier, as before #14422; The Beast and General Drakkisath take Rend's modifier instead of twice it, so Normal stays below Heroic as in LBRS.
UPDATE `creature_template` SET `HealthModifier` = 29 WHERE `entry` IN (9816, 10264);
UPDATE `creature_template` SET `HealthModifier` = 26 WHERE `entry` = 10509;
UPDATE `creature_template` SET `HealthModifier` = 27 WHERE `entry` = 10899;
UPDATE `creature_template` SET `HealthModifier` = 30 WHERE `entry` IN (10429, 10430, 10363);
-- Heroic and Mythic: the dungeon health model, as for every LBRS boss and all UBRS trash. Bosses 490,200 on Mythic,
-- the final boss 535,900, elites level-60 class base x 20.81, others x 10.09, Heroic = Mythic / 1.3. The creatures
-- the encounters summon had no row (the export only covered spawns) and get one the same way.
DELETE FROM `coa_dungeon_health` WHERE `map_id` = 229 AND `difficulty` IN (1, 2) AND `creature_entry` IN
(9816, 10264, 10509, 10899, 10429, 10430, 10363, 10339, 10683, 10258, 10161, 10680, 10681, 10742, 16066);
INSERT INTO `coa_dungeon_health` (`map_id`, `difficulty`, `creature_entry`, `max_health`, `evidence`, `source`) VALUES
(229, 1, 9816, 377077, 'model', 'Heroic from Mythic; model accepted, 0 records; Pyroguard Emberseer'),
(229, 2, 9816, 490200, 'model', 'model accepted, 0 records; Pyroguard Emberseer'),
(229, 1, 10264, 377077, 'model', 'Heroic from Mythic; model accepted, 0 records; Solakar Flamewreath'),
(229, 2, 10264, 490200, 'model', 'model accepted, 0 records; Solakar Flamewreath'),
(229, 1, 10509, 377077, 'model', 'Heroic from Mythic; model accepted, 0 records; Jed Runewatcher'),
(229, 2, 10509, 490200, 'model', 'model accepted, 0 records; Jed Runewatcher'),
(229, 1, 10899, 377077, 'model', 'Heroic from Mythic; model accepted, 0 records; Goraluk Anvilcrack'),
(229, 2, 10899, 490200, 'model', 'model accepted, 0 records; Goraluk Anvilcrack'),
(229, 1, 10429, 377077, 'model', 'Heroic from Mythic; model accepted, 0 records; Warchief Rend Blackhand'),
(229, 2, 10429, 490200, 'model', 'model accepted, 0 records; Warchief Rend Blackhand'),
(229, 1, 10430, 377077, 'model', 'Heroic from Mythic; model accepted, 0 records; The Beast'),
(229, 2, 10430, 490200, 'model', 'model accepted, 0 records; The Beast'),
(229, 1, 10363, 412231, 'model', 'Heroic from Mythic; model accepted, 0 records; General Drakkisath'),
(229, 2, 10363, 535900, 'model', 'model accepted, 0 records; General Drakkisath'),
(229, 1, 10339, 377077, 'model', 'Heroic from Mythic; model accepted, 0 records; Gyth'),
(229, 2, 10339, 490200, 'model', 'model accepted, 0 records; Gyth'),
(229, 1, 10683, 48855, 'model', 'Heroic from Mythic; model accepted, 0 records; Rookery Hatcher'),
(229, 2, 10683, 63512, 'model', 'model accepted, 0 records; Rookery Hatcher'),
(229, 1, 10258, 48855, 'model', 'Heroic from Mythic; model accepted, 0 records; Rookery Guardian'),
(229, 2, 10258, 63512, 'model', 'model accepted, 0 records; Rookery Guardian'),
(229, 1, 10161, 23688, 'model', 'Heroic from Mythic; model accepted, 0 records; Rookery Whelp'),
(229, 2, 10161, 30795, 'model', 'model accepted, 0 records; Rookery Whelp'),
(229, 1, 10680, 39091, 'model', 'Heroic from Mythic; model accepted, 0 records; Summoned Blackhand Dreadweaver'),
(229, 2, 10680, 50818, 'model', 'model accepted, 0 records; Summoned Blackhand Dreadweaver'),
(229, 1, 10681, 48855, 'model', 'Heroic from Mythic; model accepted, 0 records; Summoned Blackhand Veteran'),
(229, 2, 10681, 63512, 'model', 'model accepted, 0 records; Summoned Blackhand Veteran'),
(229, 1, 10742, 48855, 'model', 'Heroic from Mythic; model accepted, 0 records; Blackhand Dragon Handler'),
(229, 2, 10742, 63512, 'model', 'model accepted, 0 records; Blackhand Dragon Handler'),
(229, 1, 16066, 23688, 'model', 'Heroic from Mythic; model accepted, 0 records; Spectral Assassin'),
(229, 2, 16066, 30795, 'model', 'model accepted, 0 records; Spectral Assassin');
