START TRANSACTION;
DELETE FROM `ethereal_bazaar_set_cache`
WHERE `cache_item` = 331102
    AND `member_item` = 345741;
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(331102, 345741, 11, 1);
COMMIT;
