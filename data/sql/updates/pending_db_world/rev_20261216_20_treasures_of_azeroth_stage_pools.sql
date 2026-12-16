-- The Treasures of Azeroth chests (1615011, 978059) roll one world boss item pool per release stage: 978060 (Setis and
-- Azuregos) at the Mythic Dungeons and Zul'Gurub stages, 978064 (every world boss) from the Molten Core stage on.
-- The boss migrations merged after rev_20261113_21 put Lord Kazzak's, The Will of Soggoth's and Kaldros' items back
-- in 978060 and dropped 978064 from chest 1615011. The server picks the pool (AscensionRaidRelease.cpp): conditions
-- on a loot row that points at a reference are never read, so those rows go.
DELETE `dest` FROM `reference_loot_template` `dest`
JOIN `reference_loot_template` `src` ON `src`.`Item` = `dest`.`Item` AND `src`.`Entry` = 978060
WHERE `dest`.`Entry` = 978064;

INSERT IGNORE INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
  `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 978064, `Item`, 0, 0, 0, 1, 1, 1, 1, 'Treasures of Azeroth - Molten Core stage world boss item'
FROM `reference_loot_template` WHERE `Entry` = 978060;

DELETE FROM `reference_loot_template` WHERE `Entry` = 978060 AND `Item` NOT IN (17365, 17366, 17367, 17334, 17243,
  17244, 17356, 17357, 17358, 18202, 18208, 19132, 18542, 18545, 19131, 17070, 19130, 18541, 18547);

DELETE FROM `item_loot_template` WHERE `Entry` IN (978059, 1615011) AND `Item` = 978064;
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
  `MinCount`, `MaxCount`, `Comment`) VALUES
(978059, 978064, 978064, 5, 0, 1, 0, 1, 1, 'Treasures of Azeroth - 5% a world boss item (Molten Core stage)'),
(1615011, 978064, 978064, 5, 0, 1, 0, 1, 1, 'Treasures of Azeroth - 5% a world boss item (Molten Core stage)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 5 AND `SourceGroup` IN (978059, 1615011)
  AND `SourceEntry` IN (978060, 978064);
