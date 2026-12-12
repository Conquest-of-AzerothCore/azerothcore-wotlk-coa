-- Vosh'gajin's Snakestone 13352 (#14876): quest Snakestone of the Shadow Huntress 5306 needs the snakestone from
-- Shadow Hunter Vosh'gajin. Her Normal loot 9236 drops it at 100% while the quest is active, but the Heroic and
-- Mythic lists 109236 and 209236 that rev_20261009_70 rewrote hold no snakestone, so a Heroic or Mythic kill never
-- drops it. Mirror the Normal row.
DELETE FROM `creature_loot_template` WHERE `Entry` IN (109236, 209236) AND `Item` = 13352;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(109236, 13352, 0, 100, 1, 1, 0, 1, 1, 'Shadow Hunter Vosh''gajin (Heroic) - Vosh''gajin''s Snakestone'),
(209236, 13352, 0, 100, 1, 1, 0, 1, 1, 'Shadow Hunter Vosh''gajin (Mythic) - Vosh''gajin''s Snakestone');
