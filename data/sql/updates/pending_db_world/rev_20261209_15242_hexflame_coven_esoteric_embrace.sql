-- #15242: Esoteric Rites of the Hexflame Coven (298082) also hands out Esoteric Embrace of the Hexflame Coven
-- (298154). VanityCollection.dbc row 64803 names 298154 as part of the Esoteric set; the store sells it alone for 0.
DELETE FROM `ethereal_bazaar_set_cache` WHERE `cache_item` = 298082 AND `member_item` = 298154;
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`)
VALUES (298082, 298154, 9, 1);
