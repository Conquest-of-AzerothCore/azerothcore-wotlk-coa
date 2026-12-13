-- Accounts that already own or opened a Spiritbringer, Soulbringer, Spiritrune or Soulrune Attire get the appearances of
-- the armor pieces added to it by world rev_20261211_30. An account owns a cache when account_vanity_collection lists it,
-- coa_economy_log holds a cache_open (event 8) of it, or it collected the appearance of one of the nine pieces the cache
-- always gave. Those pieces come from nowhere else and share no appearance with another item, so the last rule covers
-- buyers who opened the cache before it bound on pickup and before the economy log began. Appearance ids are
-- ItemAppearances.dbc's. INSERT IGNORE keeps a reapply harmless.
INSERT IGNORE INTO `account_appearance_collection` (`account_id`, `appearance_id`, `source_item`)
SELECT DISTINCT `o`.`account_id`, `p`.`appearance_id`, `p`.`item`
FROM (VALUES
  ROW(299774, 295325, 8537), ROW(299774, 295326, 8538), ROW(299774, 295327, 8540), ROW(299774, 295328, 8553),
  ROW(299774, 295368, 8715),
  ROW(299775, 295338, 8620), ROW(299775, 295339, 8621), ROW(299775, 295340, 8626), ROW(299775, 295341, 8630),
  ROW(299775, 295369, 8716),
  ROW(299776, 295351, 8675), ROW(299776, 295352, 8676), ROW(299776, 295353, 8677), ROW(299776, 295354, 8683),
  ROW(299777, 295364, 8710), ROW(299777, 295365, 8711), ROW(299777, 295366, 8713), ROW(299777, 295367, 8714)
) `p` (`cache_item`, `item`, `appearance_id`)
JOIN (
  SELECT `account_id`, `item_id` AS `cache_item` FROM `account_vanity_collection`
  WHERE `item_id` IN (299774, 299775, 299776, 299777)
  UNION
  SELECT `account`, `source` FROM `coa_economy_log`
  WHERE `event` = 8
    AND `source` IN (299774, 299775, 299776, 299777)
  UNION
  SELECT `c`.`account_id`, `b`.`cache_item`
  FROM `account_appearance_collection` `c`
  JOIN (VALUES
    ROW(299774, 8522), ROW(299774, 8524), ROW(299774, 8530), ROW(299774, 8531), ROW(299774, 8532),
    ROW(299774, 8533), ROW(299774, 8534), ROW(299774, 8535), ROW(299774, 8536),
    ROW(299775, 8557), ROW(299775, 8564), ROW(299775, 8587), ROW(299775, 8588), ROW(299775, 8611),
    ROW(299775, 8613), ROW(299775, 8614), ROW(299775, 8616), ROW(299775, 8617),
    ROW(299776, 8635), ROW(299776, 8647), ROW(299776, 8668), ROW(299776, 8669), ROW(299776, 8670),
    ROW(299776, 8671), ROW(299776, 8672), ROW(299776, 8673), ROW(299776, 8674),
    ROW(299777, 8695), ROW(299777, 8696), ROW(299777, 8697), ROW(299777, 8699), ROW(299777, 8701),
    ROW(299777, 8703), ROW(299777, 8704), ROW(299777, 8705), ROW(299777, 8709)
  ) `b` (`cache_item`, `appearance_id`) ON `b`.`appearance_id` = `c`.`appearance_id`
) `o` ON `o`.`cache_item` = `p`.`cache_item`;
