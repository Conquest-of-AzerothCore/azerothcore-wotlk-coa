-- #16646: Azurite Ore from the Forsaken Combatants in Azurelode Mine for Stone for Southshore (255141).
DELETE FROM `creature_loot_template` WHERE `Entry` = 41756 AND `Item` = 355224;
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(41756, 355224, 0, 75, 1, 1, 0, 1, 1, 'Forsaken Combatant - Azurite Ore');
