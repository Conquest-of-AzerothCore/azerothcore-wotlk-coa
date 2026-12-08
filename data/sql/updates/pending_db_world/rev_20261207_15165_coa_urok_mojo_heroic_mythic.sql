-- Warosh's Mojo 12712 (#15165): quest Urok Doomhowl 4867 needs the mojo from Urok Doomhowl. His Normal loot 10584
-- drops it at 100% while the quest is active, but the Heroic and Mythic lists 110584 and 210584 that rev_20261009_70
-- rewrote hold no mojo, so a Heroic or Mythic kill never drops it. Mirror the Normal row.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (110584, 210584) AND `Item` = 12712;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(110584, 12712, 0, 100, 1, 1, 0, 1, 1, 'Urok Doomhowl (Heroic) - Warosh''s Mojo'),
(210584, 12712, 0, 100, 1, 1, 0, 1, 1, 'Urok Doomhowl (Mythic) - Warosh''s Mojo');
