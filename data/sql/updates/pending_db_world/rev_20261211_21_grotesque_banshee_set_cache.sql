-- Grotesque Banshee's Collection (720663) had no contents and no cache script, so opening it did nothing. It now hands
-- out all seventeen armor pieces of item set 4739 like the other Banshee's Collections, the eight alternative pieces
-- included, and binds on pickup like them.
UPDATE `item_template` SET `ScriptName` = 'item_ethereal_set_cache', `bonding` = 1 WHERE `entry` = 720663;

DELETE FROM `ethereal_bazaar_set_cache` WHERE `cache_item` = 720663;
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(720663, 720664, 0, 1),
(720663, 720665, 1, 1),
(720663, 720666, 2, 1),
(720663, 720667, 3, 1),
(720663, 720668, 4, 1),
(720663, 720669, 5, 1),
(720663, 720670, 6, 1),
(720663, 720671, 7, 1),
(720663, 720672, 8, 1),
(720663, 720673, 9, 1),
(720663, 720675, 10, 1),
(720663, 720684, 11, 1),
(720663, 720674, 12, 1),
(720663, 720683, 13, 1),
(720663, 720679, 14, 1),
(720663, 720691, 15, 1),
(720663, 720695, 16, 1);
