-- Omokk's Head 12534 (#14997): the Urok Doomhowl summoning needs the head from Highlord Omokk. His Normal loot 9196
-- drops it at 100%, but the Heroic and Mythic lists 109196 and 209196 that rev_20261009_70 rewrote hold no head, so a
-- Heroic or Mythic kill never drops it. Mirror the Normal row.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (109196, 209196) AND `Item` = 12534;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(109196, 12534, 0, 100, 0, 1, 0, 1, 1, 'Highlord Omokk (Heroic) - Omokk''s Head'),
(209196, 12534, 0, 100, 0, 1, 0, 1, 1, 'Highlord Omokk (Mythic) - Omokk''s Head');
