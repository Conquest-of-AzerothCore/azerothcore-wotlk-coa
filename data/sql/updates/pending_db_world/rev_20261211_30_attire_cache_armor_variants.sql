-- The Spiritbringer, Soulbringer, Spiritrune and Soulrune Attires gave only the nine pieces VanityCollection lists. Their
-- item sets (5009-5012) also hold the alternative armor pieces, which nothing handed out: the Mantle, Buckle or Sash,
-- Halter and Cape of each set, and the Leggings of Spiritbringer and Soulbringer (#11600).
DELETE FROM `ethereal_bazaar_set_cache` WHERE (`cache_item`, `member_item`) IN (
  (299774, 295325), (299774, 295326), (299774, 295327), (299774, 295328), (299774, 295368),
  (299775, 295338), (299775, 295339), (299775, 295340), (299775, 295341), (299775, 295369),
  (299776, 295351), (299776, 295352), (299776, 295353), (299776, 295354),
  (299777, 295364), (299777, 295365), (299777, 295366), (299777, 295367));

INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(299774, 295325, 9, 1),   -- Spiritbringer Mantle (shoulders)
(299774, 295326, 10, 1),  -- Spiritbringer Buckle (waist)
(299774, 295327, 11, 1),  -- Spiritbringer Halter (shirt)
(299774, 295328, 12, 1),  -- Spiritbringer Cape (back)
(299774, 295368, 13, 1),  -- Spiritbringer Leggings (legs)
(299775, 295338, 9, 1),   -- Soulbringer Mantle
(299775, 295339, 10, 1),  -- Soulbringer Buckle
(299775, 295340, 11, 1),  -- Soulbringer Halter
(299775, 295341, 12, 1),  -- Soulbringer Cape
(299775, 295369, 13, 1),  -- Soulbringer Leggings
(299776, 295351, 9, 1),   -- Spiritrune Mantle
(299776, 295352, 10, 1),  -- Spiritrune Sash
(299776, 295353, 11, 1),  -- Spiritrune Halter
(299776, 295354, 12, 1),  -- Spiritrune Cape
(299777, 295364, 9, 1),   -- Soulrune Mantle
(299777, 295365, 10, 1),  -- Soulrune Sash
(299777, 295366, 11, 1),  -- Soulrune Halter
(299777, 295367, 12, 1);  -- Soulrune Cape
