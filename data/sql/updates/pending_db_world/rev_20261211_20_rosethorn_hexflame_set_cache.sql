-- Rosethorn Rites of the Hexflame Coven (157158) had no contents and no cache script, so opening it did nothing. It now
-- hands out the eleven armor pieces of item set 61212 like its Hexflame siblings, Adornment and Clasp included, and binds
-- on pickup like them.
UPDATE `item_template` SET `ScriptName` = 'item_ethereal_set_cache', `bonding` = 1 WHERE `entry` = 157158;

DELETE FROM `ethereal_bazaar_set_cache` WHERE `cache_item` = 157158;
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(157158, 157159, 0, 1),
(157158, 157160, 1, 1),
(157158, 157166, 2, 1),
(157158, 157162, 3, 1),
(157158, 157164, 4, 1),
(157158, 157161, 5, 1),
(157158, 157171, 6, 1),
(157158, 157168, 7, 1),
(157158, 157167, 8, 1),
(157158, 157163, 9, 1),
(157158, 157165, 10, 1);
