-- Upper Blackrock Spire bosses as a 15-player raid (#12360, #12936). Ascension's Dungeon Finder lists UBRS as a raid.
-- Raid flex health per player is base health x 6.92 / 20 on Normal, with Normal : Heroic : Mythic = 0.75 : 1 : 1.505.
-- For 15 players: Normal = base health x 5.19, Heroic x 6.92, Mythic x 10.41. Map 229 multiplies Normal health by 4.0
-- for UBRS and LBRS alike, so the UBRS bosses' own health modifiers carry the rest (x 5.19 / 4.0). The Beast and General
-- Drakkisath had twice Rend's modifier (62.5) and use his 30 as their base. Heroic and Mythic come from coa_dungeon_health.
UPDATE `creature_template` SET `HealthModifier` = 37.6275 WHERE `entry` = 9816;
UPDATE `creature_template` SET `HealthModifier` = 37.6275 WHERE `entry` = 10264;
UPDATE `creature_template` SET `HealthModifier` = 33.735 WHERE `entry` = 10509;
UPDATE `creature_template` SET `HealthModifier` = 35.0325 WHERE `entry` = 10899;
UPDATE `creature_template` SET `HealthModifier` = 38.925 WHERE `entry` = 10429;
UPDATE `creature_template` SET `HealthModifier` = 38.925 WHERE `entry` = 10430;
UPDATE `creature_template` SET `HealthModifier` = 38.925 WHERE `entry` = 10363;
DELETE FROM `coa_dungeon_health` WHERE `map_id` = 229 AND `difficulty` IN (1, 2) AND `creature_entry` IN (9816, 10264, 10509, 10899, 10429, 10430, 10363);
INSERT INTO `coa_dungeon_health` (`map_id`, `difficulty`, `creature_entry`, `max_health`, `evidence`, `source`) VALUES
(229, 1, 9816, 612475, 'model', 'UBRS as a 15-player raid: base health x 6.92; Pyroguard Emberseer'),
(229, 2, 9816, 921775, 'model', 'UBRS as a 15-player raid: base health x 10.41; Pyroguard Emberseer'),
(229, 1, 10264, 612475, 'model', 'UBRS as a 15-player raid: base health x 6.92; Solakar Flamewreath'),
(229, 2, 10264, 921775, 'model', 'UBRS as a 15-player raid: base health x 10.41; Solakar Flamewreath'),
(229, 1, 10509, 532743, 'model', 'UBRS as a 15-player raid: base health x 6.92; Jed Runewatcher'),
(229, 2, 10509, 801778, 'model', 'UBRS as a 15-player raid: base health x 10.41; Jed Runewatcher'),
(229, 1, 10899, 587425, 'model', 'UBRS as a 15-player raid: base health x 6.92; Goraluk Anvilcrack'),
(229, 2, 10899, 884075, 'model', 'UBRS as a 15-player raid: base health x 10.41; Goraluk Anvilcrack'),
(229, 1, 10429, 672001, 'model', 'UBRS as a 15-player raid: base health x 6.92; Warchief Rend Blackhand'),
(229, 2, 10429, 1011362, 'model', 'UBRS as a 15-player raid: base health x 10.41; Warchief Rend Blackhand'),
(229, 1, 10430, 672001, 'model', 'UBRS as a 15-player raid: base health x 6.92; The Beast'),
(229, 2, 10430, 1011362, 'model', 'UBRS as a 15-player raid: base health x 10.41; The Beast'),
(229, 1, 10363, 672001, 'model', 'UBRS as a 15-player raid: base health x 6.92; General Drakkisath'),
(229, 2, 10363, 1011362, 'model', 'UBRS as a 15-player raid: base health x 10.41; General Drakkisath');
