-- Aspiring Aspirant's Vestments (1001854) held the eight pieces of its client VanityCollection row 68644. Its item set
-- 61732 has a ninth piece the cache never gave: the Robe (1001804) (#14894). Add it after the eight it has, like
-- rev_20261111_91 did for the Dark Ranger General's Kit. A reapply leaves the result unchanged.
DELETE FROM `ethereal_bazaar_set_cache` WHERE `cache_item` = 1001854 AND `member_item` = 1001804;
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`)
SELECT `p`.`cache_item`, `p`.`member_item`, `p`.`idx`, 1
FROM (VALUES
  ROW(1001854, 1001804, 8)   -- Aspiring Aspirant's Robe
) `p` (`cache_item`, `member_item`, `idx`);
