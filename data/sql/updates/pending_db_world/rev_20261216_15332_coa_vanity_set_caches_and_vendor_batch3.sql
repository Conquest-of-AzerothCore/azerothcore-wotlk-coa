-- #15332: Eagletalon Arsenal boxes (410239-410245, excluding 410242 which has no template script/row)
-- advertise 2 Bows and 1 Arrow Incarnation in VanityCollection.dbc (rows 100902-100908), but only listed
-- the Recurve at idx 0.
DELETE FROM `ethereal_bazaar_set_cache`
WHERE (`cache_item` = 410239 AND `member_item` IN (399226, 399240))
   OR (`cache_item` = 410240 AND `member_item` IN (399227, 399241))
   OR (`cache_item` = 410241 AND `member_item` IN (399228, 399242))
   OR (`cache_item` = 410243 AND `member_item` IN (399230, 399244))
   OR (`cache_item` = 410244 AND `member_item` IN (399231, 399245))
   OR (`cache_item` = 410245 AND `member_item` IN (399232, 399246));
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(410239, 399226, 1, 1),
(410239, 399240, 2, 1),
(410240, 399227, 1, 1),
(410240, 399241, 2, 1),
(410241, 399228, 1, 1),
(410241, 399242, 2, 1),
(410243, 399230, 1, 1),
(410243, 399244, 2, 1),
(410244, 399231, 1, 1),
(410244, 399245, 2, 1),
(410245, 399232, 1, 1),
(410245, 399246, 2, 1);

-- #13560: Oathsworn Arsenal boxes (262646-262649) state they contain a Bow and 1 Arrow Incarnation,
-- but omitted the matching Incarnation: * Oathsworn Arrow at idx 1.
DELETE FROM `ethereal_bazaar_set_cache`
WHERE (`cache_item` = 262646 AND `member_item` = 124524)
   OR (`cache_item` = 262647 AND `member_item` = 124525)
   OR (`cache_item` = 262648 AND `member_item` = 124526)
   OR (`cache_item` = 262649 AND `member_item` = 124527);
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(262646, 124524, 1, 1),
(262647, 124525, 1, 1),
(262648, 124526, 1, 1),
(262649, 124527, 1, 1);

-- #15385: Thirsty Gladiator's Chain Armorset (1005774, ItemSet 60022) listed non-existent 1005764 at idx 0
-- and omitted Thirsty Gladiator's Chain Spaulders (1005772).
DELETE FROM `ethereal_bazaar_set_cache`
WHERE `cache_item` = 1005774 AND `member_item` IN (1005764, 1005772);
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(1005774, 1005772, 8, 1);

-- #15988: Matriarch's Ceremonial Regalia boxes (406315, 406316, 406317, 406319, 406320) omitted six alternate
-- set pieces from their ItemSet (branches/flowers/garment/diadem/skirt/breeches) and their Blooming Wake.
DELETE FROM `ethereal_bazaar_set_cache`
WHERE (`cache_item` = 406315 AND `member_item` IN (406339, 406340, 406341, 406402, 406408, 406414, 300107))
   OR (`cache_item` = 406316 AND `member_item` IN (406351, 406352, 406353, 406403, 406409, 406415, 300112))
   OR (`cache_item` = 406317 AND `member_item` IN (406363, 406364, 406365, 406404, 406410, 406416, 300110))
   OR (`cache_item` = 406319 AND `member_item` IN (406387, 406388, 406389, 406406, 406412, 406418, 300111))
   OR (`cache_item` = 406320 AND `member_item` IN (406399, 406400, 406401, 406407, 406413, 406419, 300109));
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(406315, 406339, 9, 1),
(406315, 406340, 10, 1),
(406315, 406341, 11, 1),
(406315, 406402, 12, 1),
(406315, 406408, 13, 1),
(406315, 406414, 14, 1),
(406315, 300107, 15, 1),
(406316, 406351, 9, 1),
(406316, 406352, 10, 1),
(406316, 406353, 11, 1),
(406316, 406403, 12, 1),
(406316, 406409, 13, 1),
(406316, 406415, 14, 1),
(406316, 300112, 15, 1),
(406317, 406363, 9, 1),
(406317, 406364, 10, 1),
(406317, 406365, 11, 1),
(406317, 406404, 12, 1),
(406317, 406410, 13, 1),
(406317, 406416, 14, 1),
(406317, 300110, 15, 1),
(406319, 406387, 9, 1),
(406319, 406388, 10, 1),
(406319, 406389, 11, 1),
(406319, 406406, 12, 1),
(406319, 406412, 13, 1),
(406319, 406418, 14, 1),
(406319, 300111, 15, 1),
(406320, 406399, 9, 1),
(406320, 406400, 10, 1),
(406320, 406401, 11, 1),
(406320, 406407, 12, 1),
(406320, 406413, 13, 1),
(406320, 406419, 14, 1),
(406320, 300109, 15, 1);

-- #11629: Fireplume Regalia (299773, ItemSet 2506) omitted the six alternate pieces 393629-393634.
DELETE FROM `ethereal_bazaar_set_cache`
WHERE `cache_item` = 299773 AND `member_item` IN (393629, 393630, 393631, 393632, 393633, 393634);
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(299773, 393629, 8, 1),
(299773, 393630, 9, 1),
(299773, 393631, 10, 1),
(299773, 393632, 11, 1),
(299773, 393633, 12, 1),
(299773, 393634, 13, 1);

-- Refs #15314: Untethered Oracle's Vestiture (295311, ItemSet 1648) omitted alternate pieces 393547-393549,
-- 393599, and Untethered Oracle's Shirt (393605).
DELETE FROM `ethereal_bazaar_set_cache`
WHERE `cache_item` = 295311 AND `member_item` IN (393547, 393548, 393549, 393599, 393605);
INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(295311, 393547, 9, 1),
(295311, 393548, 10, 1),
(295311, 393549, 11, 1),
(295311, 393599, 12, 1),
(295311, 393605, 13, 1);

-- #15972: Rektha Gruff (449290) in Tanaris should not sell Mystic Scrolls on CoA (rev_20261101_30).
DELETE FROM `npc_vendor` WHERE `entry` = 449290 AND `item` IN (201005, 201450);
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~128 WHERE `entry` = 449290;
