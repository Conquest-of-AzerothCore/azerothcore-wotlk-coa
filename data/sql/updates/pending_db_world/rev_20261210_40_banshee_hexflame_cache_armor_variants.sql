-- The Banshee's Collections and the Rites of the Hexflame Coven gave only the nine pieces VanityCollection lists. Their
-- item sets (4736-4738, 40115-40119) also hold the alternative armor pieces, which nothing handed out: eight per
-- Banshee's Collection and the Adornment and Clasp per Rites box. Weapons and the Embrace backpacks are not included.
DELETE FROM `ethereal_bazaar_set_cache` WHERE (`cache_item`, `member_item`) IN (
  (720624, 720634), (720624, 720636), (720624, 720687), (720624, 720635), (720624, 720680), (720624, 720676),
  (720624, 720688), (720624, 720692),
  (720637, 720647), (720637, 720649), (720637, 720686), (720637, 720648), (720637, 720681), (720637, 720677),
  (720637, 720689), (720637, 720693),
  (720650, 720660), (720650, 720662), (720650, 720685), (720650, 720661), (720650, 720682), (720650, 720678),
  (720650, 720690), (720650, 720694),
  (298081, 298111), (298081, 298123), (298082, 298112), (298082, 298124), (298083, 298113), (298083, 298125),
  (298084, 298114), (298084, 298126), (298085, 298115), (298085, 298127));

INSERT INTO `ethereal_bazaar_set_cache` (`cache_item`, `member_item`, `idx`, `count`) VALUES
(720624, 720634, 9, 1),   -- Luminous Banshee's Epaulet (shoulders)
(720624, 720636, 10, 1),  -- Luminous Banshee's Garment (shirt)
(720624, 720687, 11, 1),  -- Luminous Banshee's Adornment (shirt)
(720624, 720635, 12, 1),  -- Luminous Banshee's Flowers (waist)
(720624, 720680, 13, 1),  -- Luminous Banshee's Belt (waist)
(720624, 720676, 14, 1),  -- Luminous Banshee's Skirt (legs)
(720624, 720688, 15, 1),  -- Luminous Banshee's Leglets (legs)
(720624, 720692, 16, 1),  -- Luminous Banshee's Shorts (legs)
(720637, 720647, 9, 1),   -- Sickly Banshee's Epaulet
(720637, 720649, 10, 1),  -- Sickly Banshee's Garment
(720637, 720686, 11, 1),  -- Sickly Banshee's Adornment
(720637, 720648, 12, 1),  -- Sickly Banshee's Flowers
(720637, 720681, 13, 1),  -- Sickly Banshee's Belt
(720637, 720677, 14, 1),  -- Sickly Banshee's Skirt
(720637, 720689, 15, 1),  -- Sickly Banshee's Leglets
(720637, 720693, 16, 1),  -- Sickly Banshee's Shorts
(720650, 720660, 9, 1),   -- Wailing Banshee's Epaulet
(720650, 720662, 10, 1),  -- Wailing Banshee's Garment
(720650, 720685, 11, 1),  -- Wailing Banshee's Adornment
(720650, 720661, 12, 1),  -- Wailing Banshee's Flowers
(720650, 720682, 13, 1),  -- Wailing Banshee's Belt
(720650, 720678, 14, 1),  -- Wailing Banshee's Skirt
(720650, 720690, 15, 1),  -- Wailing Banshee's Leglets
(720650, 720694, 16, 1),  -- Wailing Banshee's Shorts
(298081, 298111, 10, 1),  -- Twilight Adornment of the Hexflame Coven (robe)
(298081, 298123, 11, 1),  -- Twilight Clasp of the Hexflame Coven (waist)
(298082, 298112, 10, 1),  -- Esoteric Adornment
(298082, 298124, 11, 1),  -- Esoteric Clasp
(298083, 298113, 10, 1),  -- Sanguine Adornment
(298083, 298125, 11, 1),  -- Sanguine Clasp
(298084, 298114, 10, 1),  -- Eldritch Adornment
(298084, 298126, 11, 1),  -- Eldritch Clasp
(298085, 298115, 10, 1),  -- Gilded Adornment
(298085, 298127, 11, 1);  -- Gilded Clasp
