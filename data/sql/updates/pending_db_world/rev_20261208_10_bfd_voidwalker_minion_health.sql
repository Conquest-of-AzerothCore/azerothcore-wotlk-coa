-- Blackfathom Deeps: the Voidwalker Minions (8996) of the Twilight Shadowmages (4813) had no coa_dungeon_health row,
-- so on Heroic and Mythic they kept their template health (335 on Mythic) and died to one hit. They now have 35 % of
-- their summoner's health (Shadowmage 43993 on Mythic), Heroic from Mythic / 1.30.
DELETE FROM `coa_dungeon_health` WHERE `map_id` = 48 AND `creature_entry` = 8996;
INSERT INTO `coa_dungeon_health` (`map_id`, `difficulty`, `creature_entry`, `max_health`, `evidence`, `source`) VALUES
(48, 2, 8996, 15398, 'tuning', '35 % of Twilight Shadowmage 4813 (43993); Voidwalker Minion'),
(48, 1, 8996, 11845, 'tuning', 'Heroic from Mythic; 35 % of Twilight Shadowmage 4813; Voidwalker Minion');
