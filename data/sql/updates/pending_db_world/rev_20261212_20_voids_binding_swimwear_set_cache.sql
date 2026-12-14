-- Void's Binding Swimwear (279480) had no contents, no cache script and no source, so the set could not be collected.
-- It now hands out the eleven armor pieces of item set 19287, binds on pickup like the other set caches and joins the
-- Ethereal Bazaar pool at the price most set caches have there.
UPDATE `item_template` SET `ScriptName` = 'item_ethereal_set_cache', `bonding` = 1 WHERE `entry` = 279480;

DELETE FROM `ethereal_bazaar_set_cache` WHERE `cache_item` = 279480;
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(279480, 278768, 0, 1),
(279480, 278766, 1, 1),
(279480, 278771, 2, 1),
(279480, 278772, 3, 1),
(279480, 278765, 4, 1),
(279480, 278770, 5, 1),
(279480, 278764, 6, 1),
(279480, 278769, 7, 1),
(279480, 278767, 8, 1),
(279480, 278762, 9, 1),
(279480, 278763, 10, 1);

DELETE FROM `ethereal_bazaar_pool` WHERE `item` = 279480;
INSERT INTO `ethereal_bazaar_pool` (`item`, `extended_cost`, `price`, `band`) VALUES
(279480, 10355, 2600, 1);
