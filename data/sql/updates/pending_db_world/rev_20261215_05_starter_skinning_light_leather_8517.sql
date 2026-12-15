START TRANSACTION;
DELETE FROM `skinning_loot_template`
WHERE `Entry` = 100001
    AND `Item` = 783;

DELETE FROM `skinning_loot_template`
WHERE `Entry` = 100001
    AND `Item` = 2318;
INSERT INTO `skinning_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(100001, 2318, 0, 20, 0, 1, 1, 1, 1, NULL);
COMMIT;
