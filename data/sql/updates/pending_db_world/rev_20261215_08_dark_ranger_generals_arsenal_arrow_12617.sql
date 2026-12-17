START TRANSACTION;
DELETE FROM `ethereal_bazaar_set_cache`
WHERE `cache_item` = 217560
  AND `member_item` = 217559;
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(217560, 217559, 1, 1);
COMMIT;
