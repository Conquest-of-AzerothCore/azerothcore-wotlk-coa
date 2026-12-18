-- Add the 105 missing Epic Heroic/Mythic dungeon items (67 set pieces including
-- Scalemail of Tenacity and the 5 custom D1 sets, plus 38 non-set items) to
-- coa_dungeon_loot_variant, Dungeon Spoils pools, Heroic/Mythic boss loot,
-- Edrim Skysong, and Markus.

-- 1. coa_dungeon_loot_variant: map all 105 missing base -> heroic -> mythic triples.
DELETE FROM `coa_dungeon_loot_variant` WHERE `base_item` IN (
    11633, 11634, 11635, 11662, 11665, 11675, 11677, 11678, 11679, 11685,
    11686, 11702, 11703, 11722, 11768, 11824, 22257, 22266, 22270, 22271,
    22317, 22318, 22327, 22328, 22329, 22330, 22334, 273879, 273966, 274503,
    274663, 275506, 276132, 276243, 276483, 277569, 348799, 409469, 11726, 11728,
    11729, 11730, 11731, 99081, 99124, 99304, 99029, 99387, 99430, 99705,
    99790, 99835, 99222, 198367, 202982, 261475, 264794, 264935, 265127, 265170,
    267897, 268347, 269237, 22301, 22305, 54153, 54219, 54346, 56579, 56730,
    97953, 98013, 98099, 46567, 46610, 53162, 53309, 54110, 201774, 202325,
    202459, 98142, 98185, 98228, 98271, 98346, 99167, 194184, 194292, 98389,
    98491, 98589, 98632, 98675, 136455, 191643, 192589, 98718, 98761, 98805,
    98895, 98938, 99494, 99537, 99580
);
INSERT INTO `coa_dungeon_loot_variant` (`base_item`, `heroic_item`, `mythic_item`) VALUES
(11633, 213985, 213986), -- Spiderfang Carapace (non-set)
(11634, 213997, 213998), -- Silkweb Gloves (non-set)
(11635, 214011, 214012), -- Hookfang Shanker (non-set)
(11662, 214023, 214024), -- Ban''thok Sash (non-set)
(11665, 214035, 214036), -- Ogreseer Fists (non-set)
(11675, 214059, 214060), -- Shadefiend Boots (non-set)
(11677, 214071, 214072), -- Graverot Cape (non-set)
(11678, 214083, 214084), -- Carapace of Anub''shiah (non-set)
(11679, 214095, 214096), -- Rubicund Armguards (non-set)
(11685, 214119, 214120), -- Splinthide Shoulders (non-set)
(11686, 214131, 214132), -- Girdle of Beastial Fury (non-set)
(11702, 214143, 214144), -- Grizzle''s Skinner (non-set)
(11703, 214155, 214156), -- Stonewall Girdle (non-set)
(11722, 214167, 214168), -- Dregmetal Spaulders (non-set)
(11768, 214408, 214409), -- Incendic Bracers (non-set)
(11824, 214720, 214721), -- Cyclopean Band (non-set)
(22257, 260418, 260419), -- Bloodclot Band (non-set)
(22266, 260430, 260431), -- Flarethorn (non-set)
(22270, 260442, 260443), -- Entrenching Boots (non-set)
(22271, 260454, 260455), -- Leggings of Frenzied Magic (non-set)
(22317, 260610, 260611), -- Lefty''s Brass Knuckle (non-set)
(22318, 260622, 260623), -- Malgen''s Long Bow (non-set)
(22327, 260682, 260683), -- Amulet of the Redeemed (non-set)
(22328, 260694, 260695), -- Legplates of Vigilance (non-set)
(22329, 260706, 260707), -- Scepter of Interminable Focus (non-set)
(22330, 260718, 260719), -- Shroud of Arcane Mastery (non-set)
(22334, 260766, 260767), -- Band of Mending (non-set)
(273879, 273880, 273881), -- Angerforge''s Molten Totem (non-set)
(273966, 273967, 273968), -- Gordok Ritual Totem (non-set)
(274503, 274504, 274505), -- Wildwater Totem (non-set)
(274663, 274664, 274665), -- Remulos'' Restorative Rites (non-set)
(275506, 275507, 275508), -- Bloodthirsty Ravaging Claw (non-set)
(276132, 276133, 276134), -- Idol of Lunar Apparitions (non-set)
(276243, 276244, 276245), -- Petrified Codex (non-set)
(276483, 276484, 276485), -- Archived Record of Inquisition (non-set)
(277569, 277570, 277571), -- Reliquary Scripture (non-set)
(348799, 348800, 348801), -- Edge of Eternal Darkness (non-set)
(409469, 1559372, 1659372), -- Sul''thraze the Lasher (non-set)
(11726, 214179, 214180), -- Savage Gladiator Chain (set 1)
(11728, 214191, 214192), -- Savage Gladiator Leggings (set 1)
(11729, 214203, 214204), -- Savage Gladiator Helm (set 1)
(11730, 214215, 214216), -- Savage Gladiator Grips (set 1)
(11731, 214227, 214228), -- Savage Gladiator Greaves (set 1)
(99081, 99082, 99083), -- Cadaverous Cuffs (set 121)
(99124, 99125, 99126), -- Cadaverous Crown (set 121)
(99304, 99305, 99306), -- Cadaverous Shoulders (set 121)
(99029, 99030, 99031), -- Necropile Belt (set 122)
(99387, 99388, 99389), -- Necropile Crown (set 122)
(99430, 99431, 99432), -- Necropile Gloves (set 122)
(99705, 99706, 99707), -- Bloodmail Coif (set 123)
(99790, 99791, 99792), -- Bloodmail Pauldrons (set 123)
(99835, 99836, 99837), -- Bloodmail Wristguards (set 123)
(99222, 99223, 99224), -- Deathbone Wristguards (set 124)
(198367, 198368, 198369), -- Deathbone Pauldrons (set 124)
(202982, 202983, 202984), -- Deathbone Helmet (set 124)
(261475, 261476, 261477), -- Helm of Tenacity (set 190)
(264794, 264795, 264796), -- Pauldrons of Tenacity (set 190)
(264935, 264936, 264937), -- Hauberk of Tenacity (set 190)
(265127, 265128, 265129), -- Wristguards of Tenacity (set 190)
(265170, 265171, 265172), -- Gauntlets of Tenacity (set 190)
(267897, 267898, 267899), -- Waistguard of Tenacity (set 190)
(268347, 268348, 268349), -- Legguards of Tenacity (set 190)
(269237, 269238, 269239), -- Greaves of Tenacity (set 190)
(22301, 260514, 260515), -- Ironweave Robe (set 520)
(22305, 260562, 260563), -- Ironweave Mantle (set 520)
(54153, 54154, 54155), -- Thornheart Sash (set 1230)
(54219, 54220, 54221), -- Thornheart Treads (set 1230)
(54346, 54347, 54348), -- Thornheart Bands (set 1230)
(56579, 56580, 56581), -- Thornheart Cover (set 1230)
(56730, 56731, 56732), -- Thornheart Tunic (set 1230)
(97953, 97954, 97955), -- Thornheart Mantle (set 1230)
(98013, 98014, 98015), -- Thornheart Leggings (set 1230)
(98099, 98100, 98101), -- Thornheart Gauntlets (set 1230)
(46567, 46568, 46569), -- Lightborne Faceguard (set 1231)
(46610, 46611, 46612), -- Lightborne Shoulderguards (set 1231)
(53162, 53163, 53164), -- Lightborne Chestguard (set 1231)
(53309, 53310, 53311), -- Lightborne Legguards (set 1231)
(54110, 54111, 54112), -- Lightborne Handguards (set 1231)
(201774, 201775, 201776), -- Lightborne Wrists (set 1231)
(202325, 202326, 202327), -- Lightborne Cord (set 1231)
(202459, 202460, 202461), -- Lightborne Boots (set 1231)
(98142, 98143, 98144), -- Greathelm of Courage (set 1232)
(98185, 98186, 98187), -- Pauldrons of Courage (set 1232)
(98228, 98229, 98230), -- Chestplate of Courage (set 1232)
(98271, 98272, 98273), -- Legguards of Courage (set 1232)
(98346, 98347, 98348), -- Treads of Courage (set 1232)
(99167, 99168, 99169), -- Gauntlets of Courage (set 1232)
(194184, 194185, 194186), -- Bracers of Courage (set 1232)
(194292, 194293, 194294), -- Belt of Courage (set 1232)
(98389, 98390, 98391), -- Faceguard of Bravery (set 1233)
(98491, 98492, 98493), -- Shoulderpads of Bravery (set 1233)
(98589, 98590, 98591), -- Chestguard of Bravery (set 1233)
(98632, 98633, 98634), -- Leggings of Bravery (set 1233)
(98675, 98676, 98677), -- Stompers of Bravery (set 1233)
(136455, 136456, 136457), -- Bracers of Bravery (set 1233)
(191643, 191644, 191645), -- Belt of Bravery (set 1233)
(192589, 192590, 192591), -- Gauntlets of Bravery (set 1233)
(98718, 98719, 98720), -- Headdress of Currents (set 1234)
(98761, 98762, 98763), -- Shoulderpads of Currents (set 1234)
(98805, 98806, 98807), -- Tunic of Currents (set 1234)
(98895, 98896, 98897), -- Leggings of Currents (set 1234)
(98938, 98939, 98940), -- Gloves of Currents (set 1234)
(99494, 99495, 99496), -- Belt of Currents (set 1234)
(99537, 99538, 99539), -- Bracers of Currents (set 1234)
(99580, 99581, 99582); -- Boots of Currents (set 1234)

-- 2. Rebuild Dungeon Spoils (Heroic 1202039) and (Mythic 1027965) from coa_dungeon_loot_variant.
DELETE FROM `reference_loot_template` WHERE `Entry` = 1202039;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT DISTINCT 1202039, `v`.`heroic_item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon Spoils (Heroic) - Heroic dungeon item'
FROM `coa_dungeon_loot_variant` `v`
JOIN `item_template` `i` ON `i`.`entry` = `v`.`heroic_item`
WHERE `v`.`heroic_item` > 0 AND `i`.`Quality` >= 4;

DELETE FROM `reference_loot_template` WHERE `Entry` = 1027965;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT DISTINCT 1027965, `v`.`mythic_item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon Spoils (Mythic) - Mythic dungeon item'
FROM `coa_dungeon_loot_variant` `v`
JOIN `item_template` `i` ON `i`.`entry` = `v`.`mythic_item`
WHERE `v`.`mythic_item` > 0 AND `i`.`Quality` >= 4;

-- 3. Heroic and Mythic boss creature_loot_template drops (Lord Incendius,
-- Princess Theradras, 6 Scholomance mini-bosses, and D1 slot bosses for the 6 missing 8-piece sets).
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN (
    (101853, 46568), (101853, 56580), (101853, 98143), (101853, 98390), (101853, 98719),
    (101853, 261476), (109017, 214408), (109196, 98347), (109236, 99168), (109237, 192590),
    (109568, 98492), (109736, 265128), (109816, 265171), (110220, 54347), (110264, 97954),
    (110268, 264795), (110363, 53163), (110363, 56731), (110363, 98229), (110363, 98590),
    (110363, 98806), (110363, 264936), (110429, 194185), (110430, 98186), (110432, 267898),
    (110433, 54154), (110435, 202326), (110436, 202460), (110437, 99581), (110438, 99495),
    (110439, 194293), (110440, 53310), (110440, 98014), (110440, 98272), (110440, 98633),
    (110440, 98896), (110440, 268348), (110502, 99030), (110502, 99082), (110502, 99125),
    (110502, 99223), (110502, 99305), (110502, 99388), (110502, 99431), (110502, 99706),
    (110502, 99791), (110502, 99836), (110502, 198368), (110502, 202983), (110503, 98762),
    (110504, 99030), (110504, 99082), (110504, 99125), (110504, 99223), (110504, 99305),
    (110504, 99388), (110504, 99431), (110504, 99706), (110504, 99791), (110504, 99836),
    (110504, 198368), (110504, 202983), (110505, 99030), (110505, 99082), (110505, 99125),
    (110505, 99223), (110505, 99305), (110505, 99388), (110505, 99431), (110505, 99706),
    (110505, 99791), (110505, 99836), (110505, 198368), (110505, 202983), (110506, 191644),
    (110507, 99030), (110507, 99082), (110507, 99125), (110507, 99223), (110507, 99305),
    (110507, 99388), (110507, 99431), (110507, 99706), (110507, 99791), (110507, 99836),
    (110507, 198368), (110507, 202983), (110508, 136456), (110516, 98100), (110558, 54220),
    (110596, 269238), (110808, 54111), (110811, 98939), (110813, 201775), (110901, 99030),
    (110901, 99082), (110901, 99125), (110901, 99223), (110901, 99305), (110901, 99388),
    (110901, 99431), (110901, 99706), (110901, 99791), (110901, 99836), (110901, 198368),
    (110901, 202983), (110997, 46611), (111261, 99030), (111261, 99082), (111261, 99125),
    (111261, 99223), (111261, 99305), (111261, 99388), (111261, 99431), (111261, 99706),
    (111261, 99791), (111261, 99836), (111261, 198368), (111261, 202983), (111622, 98676),
    (112201, 348800), (114861, 99538), (201853, 46569), (201853, 56581), (201853, 98144),
    (201853, 98391), (201853, 98720), (201853, 261477), (209017, 214409), (209196, 98348),
    (209236, 99169), (209237, 192591), (209568, 98493), (209736, 265129), (209816, 265172),
    (210220, 54348), (210264, 97955), (210268, 264796), (210363, 53164), (210363, 56732),
    (210363, 98230), (210363, 98591), (210363, 98807), (210363, 264937), (210429, 194186),
    (210430, 98187), (210432, 267899), (210433, 54155), (210435, 202327), (210436, 202461),
    (210437, 99582), (210438, 99496), (210439, 194294), (210440, 53311), (210440, 98015),
    (210440, 98273), (210440, 98634), (210440, 98897), (210440, 268349), (210502, 99031),
    (210502, 99083), (210502, 99126), (210502, 99224), (210502, 99306), (210502, 99389),
    (210502, 99432), (210502, 99707), (210502, 99792), (210502, 99837), (210502, 198369),
    (210502, 202984), (210503, 98763), (210504, 99031), (210504, 99083), (210504, 99126),
    (210504, 99224), (210504, 99306), (210504, 99389), (210504, 99432), (210504, 99707),
    (210504, 99792), (210504, 99837), (210504, 198369), (210504, 202984), (210505, 99031),
    (210505, 99083), (210505, 99126), (210505, 99224), (210505, 99306), (210505, 99389),
    (210505, 99432), (210505, 99707), (210505, 99792), (210505, 99837), (210505, 198369),
    (210505, 202984), (210506, 191645), (210507, 99031), (210507, 99083), (210507, 99126),
    (210507, 99224), (210507, 99306), (210507, 99389), (210507, 99432), (210507, 99707),
    (210507, 99792), (210507, 99837), (210507, 198369), (210507, 202984), (210508, 136457),
    (210516, 98101), (210558, 54221), (210596, 269239), (210808, 54112), (210811, 98940),
    (210813, 201776), (210901, 99031), (210901, 99083), (210901, 99126), (210901, 99224),
    (210901, 99306), (210901, 99389), (210901, 99432), (210901, 99707), (210901, 99792),
    (210901, 99837), (210901, 198369), (210901, 202984), (210997, 46612), (211261, 99031),
    (211261, 99083), (211261, 99126), (211261, 99224), (211261, 99306), (211261, 99389),
    (211261, 99432), (211261, 99707), (211261, 99792), (211261, 99837), (211261, 198369),
    (211261, 202984), (211622, 98677), (212201, 348801), (214861, 99539)
);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(101853, 46568, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Heroic) - Lightborne Faceguard'),
(101853, 56580, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Heroic) - Thornheart Cover'),
(101853, 98143, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Heroic) - Greathelm of Courage'),
(101853, 98390, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Heroic) - Faceguard of Bravery'),
(101853, 98719, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Heroic) - Headdress of Currents'),
(101853, 261476, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Heroic) - Helm of Tenacity'),
(109017, 214408, 0, 0, 0, 1, 1, 1, 1, 'Lord Incendius (Heroic) - Incendic Bracers'),
(109196, 98347, 0, 0, 0, 1, 1, 1, 1, 'Highlord Omokk (Heroic) - Treads of Courage'),
(109236, 99168, 0, 0, 0, 1, 1, 1, 1, 'Shadow Hunter Vosh''gajin (Heroic) - Gauntlets of Courage'),
(109237, 192590, 0, 0, 0, 1, 1, 1, 1, 'War Master Voone (Heroic) - Gauntlets of Bravery'),
(109568, 98492, 0, 0, 0, 1, 1, 1, 1, 'Overlord Wyrmthalak (Heroic) - Shoulderpads of Bravery'),
(109736, 265128, 0, 0, 0, 1, 1, 1, 1, 'Quartermaster Zigris (Heroic) - Wristguards of Tenacity'),
(109816, 265171, 0, 0, 0, 1, 1, 1, 1, 'Pyroguard Emberseer (Heroic) - Gauntlets of Tenacity'),
(110220, 54347, 0, 0, 0, 1, 1, 1, 1, 'Halycon (Heroic) - Thornheart Bands'),
(110264, 97954, 0, 0, 0, 1, 1, 1, 1, 'Solakar Flamewreath (Heroic) - Thornheart Mantle'),
(110268, 264795, 0, 0, 0, 1, 1, 1, 1, 'Gizrul the Slavener (Heroic) - Pauldrons of Tenacity'),
(110363, 53163, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Heroic) - Lightborne Chestguard'),
(110363, 56731, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Heroic) - Thornheart Tunic'),
(110363, 98229, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Heroic) - Chestplate of Courage'),
(110363, 98590, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Heroic) - Chestguard of Bravery'),
(110363, 98806, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Heroic) - Tunic of Currents'),
(110363, 264936, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Heroic) - Hauberk of Tenacity'),
(110429, 194185, 0, 0, 0, 1, 1, 1, 1, 'Warchief Rend Blackhand (Heroic) - Bracers of Courage'),
(110430, 98186, 0, 0, 0, 1, 1, 1, 1, 'The Beast (Heroic) - Pauldrons of Courage'),
(110432, 267898, 0, 0, 0, 1, 1, 1, 1, 'Vectus (Heroic) - Waistguard of Tenacity'),
(110433, 54154, 0, 0, 0, 1, 1, 1, 1, 'Marduk Blackpool (Heroic) - Thornheart Sash'),
(110435, 202326, 0, 0, 0, 1, 1, 1, 1, 'Magistrate Barthilas (Heroic) - Lightborne Cord'),
(110436, 202460, 0, 0, 0, 1, 1, 1, 1, 'Baroness Anastari (Heroic) - Lightborne Boots'),
(110437, 99581, 0, 0, 0, 1, 1, 1, 1, 'Nerub''enkan (Heroic) - Boots of Currents'),
(110438, 99495, 0, 0, 0, 1, 1, 1, 1, 'Maleki the Pallid (Heroic) - Belt of Currents'),
(110439, 194293, 0, 0, 0, 1, 1, 1, 1, 'Ramstein the Gorger (Heroic) - Belt of Courage'),
(110440, 53310, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Heroic) - Lightborne Legguards'),
(110440, 98014, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Heroic) - Thornheart Leggings'),
(110440, 98272, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Heroic) - Legguards of Courage'),
(110440, 98633, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Heroic) - Leggings of Bravery'),
(110440, 98896, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Heroic) - Leggings of Currents'),
(110440, 268348, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Heroic) - Legguards of Tenacity'),
(110502, 99030, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Necropile Belt'),
(110502, 99082, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Cadaverous Cuffs'),
(110502, 99125, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Cadaverous Crown'),
(110502, 99223, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Deathbone Wristguards'),
(110502, 99305, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Cadaverous Shoulders'),
(110502, 99388, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Necropile Crown'),
(110502, 99431, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Necropile Gloves'),
(110502, 99706, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Bloodmail Coif'),
(110502, 99791, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Bloodmail Pauldrons'),
(110502, 99836, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Bloodmail Wristguards'),
(110502, 198368, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Deathbone Pauldrons'),
(110502, 202983, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Heroic) - Deathbone Helmet'),
(110503, 98762, 0, 0, 0, 1, 1, 1, 1, 'Jandice Barov (Heroic) - Shoulderpads of Currents'),
(110504, 99030, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Necropile Belt'),
(110504, 99082, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Cadaverous Cuffs'),
(110504, 99125, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Cadaverous Crown'),
(110504, 99223, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Deathbone Wristguards'),
(110504, 99305, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Cadaverous Shoulders'),
(110504, 99388, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Necropile Crown'),
(110504, 99431, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Necropile Gloves'),
(110504, 99706, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Bloodmail Coif'),
(110504, 99791, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Bloodmail Pauldrons'),
(110504, 99836, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Bloodmail Wristguards'),
(110504, 198368, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Deathbone Pauldrons'),
(110504, 202983, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Heroic) - Deathbone Helmet'),
(110505, 99030, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Necropile Belt'),
(110505, 99082, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Cadaverous Cuffs'),
(110505, 99125, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Cadaverous Crown'),
(110505, 99223, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Deathbone Wristguards'),
(110505, 99305, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Cadaverous Shoulders'),
(110505, 99388, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Necropile Crown'),
(110505, 99431, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Necropile Gloves'),
(110505, 99706, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Bloodmail Coif'),
(110505, 99791, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Bloodmail Pauldrons'),
(110505, 99836, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Bloodmail Wristguards'),
(110505, 198368, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Deathbone Pauldrons'),
(110505, 202983, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Heroic) - Deathbone Helmet'),
(110506, 191644, 0, 0, 0, 1, 1, 1, 1, 'Kirtonos the Herald (Heroic) - Belt of Bravery'),
(110507, 99030, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Necropile Belt'),
(110507, 99082, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Cadaverous Cuffs'),
(110507, 99125, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Cadaverous Crown'),
(110507, 99223, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Deathbone Wristguards'),
(110507, 99305, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Cadaverous Shoulders'),
(110507, 99388, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Necropile Crown'),
(110507, 99431, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Necropile Gloves'),
(110507, 99706, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Bloodmail Coif'),
(110507, 99791, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Bloodmail Pauldrons'),
(110507, 99836, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Bloodmail Wristguards'),
(110507, 198368, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Deathbone Pauldrons'),
(110507, 202983, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Heroic) - Deathbone Helmet'),
(110508, 136456, 0, 0, 0, 1, 1, 1, 1, 'Ras Frostwhisper (Heroic) - Bracers of Bravery'),
(110516, 98100, 0, 0, 0, 1, 1, 1, 1, 'The Unforgiven (Heroic) - Thornheart Gauntlets'),
(110558, 54220, 0, 0, 0, 1, 1, 1, 1, 'Hearthsinger Forresten (Heroic) - Thornheart Treads'),
(110596, 269238, 0, 0, 0, 1, 1, 1, 1, 'Mother Smolderweb (Heroic) - Greaves of Tenacity'),
(110808, 54111, 0, 0, 0, 1, 1, 1, 1, 'Timmy the Cruel (Heroic) - Lightborne Handguards'),
(110811, 98939, 0, 0, 0, 1, 1, 1, 1, 'Archivist Galford (Heroic) - Gloves of Currents'),
(110813, 201775, 0, 0, 0, 1, 1, 1, 1, 'Balnazzar (Heroic) - Lightborne Wrists'),
(110901, 99030, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Necropile Belt'),
(110901, 99082, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Cadaverous Cuffs'),
(110901, 99125, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Cadaverous Crown'),
(110901, 99223, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Deathbone Wristguards'),
(110901, 99305, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Cadaverous Shoulders'),
(110901, 99388, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Necropile Crown'),
(110901, 99431, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Necropile Gloves'),
(110901, 99706, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Bloodmail Coif'),
(110901, 99791, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Bloodmail Pauldrons'),
(110901, 99836, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Bloodmail Wristguards'),
(110901, 198368, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Deathbone Pauldrons'),
(110901, 202983, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Heroic) - Deathbone Helmet'),
(110997, 46611, 0, 0, 0, 1, 1, 1, 1, 'Cannon Master Willey (Heroic) - Lightborne Shoulderguards'),
(111261, 99030, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Necropile Belt'),
(111261, 99082, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Cadaverous Cuffs'),
(111261, 99125, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Cadaverous Crown'),
(111261, 99223, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Deathbone Wristguards'),
(111261, 99305, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Cadaverous Shoulders'),
(111261, 99388, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Necropile Crown'),
(111261, 99431, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Necropile Gloves'),
(111261, 99706, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Bloodmail Coif'),
(111261, 99791, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Bloodmail Pauldrons'),
(111261, 99836, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Bloodmail Wristguards'),
(111261, 198368, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Deathbone Pauldrons'),
(111261, 202983, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Heroic) - Deathbone Helmet'),
(111622, 98676, 0, 0, 0, 1, 1, 1, 1, 'Rattlegore (Heroic) - Stompers of Bravery'),
(112201, 348800, 0, 0, 0, 1, 1, 1, 1, 'Princess Theradras (Heroic) - Edge of Eternal Darkness'),
(114861, 99538, 0, 0, 0, 1, 1, 1, 1, 'Blood Steward of Kirtonos (Heroic) - Bracers of Currents'),
(201853, 46569, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Mythic) - Lightborne Faceguard'),
(201853, 56581, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Mythic) - Thornheart Cover'),
(201853, 98144, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Mythic) - Greathelm of Courage'),
(201853, 98391, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Mythic) - Faceguard of Bravery'),
(201853, 98720, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Mythic) - Headdress of Currents'),
(201853, 261477, 0, 0, 0, 1, 1, 1, 1, 'Darkmaster Gandling (Mythic) - Helm of Tenacity'),
(209017, 214409, 0, 0, 0, 1, 1, 1, 1, 'Lord Incendius (Mythic) - Incendic Bracers'),
(209196, 98348, 0, 0, 0, 1, 1, 1, 1, 'Highlord Omokk (Mythic) - Treads of Courage'),
(209236, 99169, 0, 0, 0, 1, 1, 1, 1, 'Shadow Hunter Vosh''gajin (Mythic) - Gauntlets of Courage'),
(209237, 192591, 0, 0, 0, 1, 1, 1, 1, 'War Master Voone (Mythic) - Gauntlets of Bravery'),
(209568, 98493, 0, 0, 0, 1, 1, 1, 1, 'Overlord Wyrmthalak (Mythic) - Shoulderpads of Bravery'),
(209736, 265129, 0, 0, 0, 1, 1, 1, 1, 'Quartermaster Zigris (Mythic) - Wristguards of Tenacity'),
(209816, 265172, 0, 0, 0, 1, 1, 1, 1, 'Pyroguard Emberseer (Mythic) - Gauntlets of Tenacity'),
(210220, 54348, 0, 0, 0, 1, 1, 1, 1, 'Halycon (Mythic) - Thornheart Bands'),
(210264, 97955, 0, 0, 0, 1, 1, 1, 1, 'Solakar Flamewreath (Mythic) - Thornheart Mantle'),
(210268, 264796, 0, 0, 0, 1, 1, 1, 1, 'Gizrul the Slavener (Mythic) - Pauldrons of Tenacity'),
(210363, 53164, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Mythic) - Lightborne Chestguard'),
(210363, 56732, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Mythic) - Thornheart Tunic'),
(210363, 98230, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Mythic) - Chestplate of Courage'),
(210363, 98591, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Mythic) - Chestguard of Bravery'),
(210363, 98807, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Mythic) - Tunic of Currents'),
(210363, 264937, 0, 0, 0, 1, 1, 1, 1, 'General Drakkisath (Mythic) - Hauberk of Tenacity'),
(210429, 194186, 0, 0, 0, 1, 1, 1, 1, 'Warchief Rend Blackhand (Mythic) - Bracers of Courage'),
(210430, 98187, 0, 0, 0, 1, 1, 1, 1, 'The Beast (Mythic) - Pauldrons of Courage'),
(210432, 267899, 0, 0, 0, 1, 1, 1, 1, 'Vectus (Mythic) - Waistguard of Tenacity'),
(210433, 54155, 0, 0, 0, 1, 1, 1, 1, 'Marduk Blackpool (Mythic) - Thornheart Sash'),
(210435, 202327, 0, 0, 0, 1, 1, 1, 1, 'Magistrate Barthilas (Mythic) - Lightborne Cord'),
(210436, 202461, 0, 0, 0, 1, 1, 1, 1, 'Baroness Anastari (Mythic) - Lightborne Boots'),
(210437, 99582, 0, 0, 0, 1, 1, 1, 1, 'Nerub''enkan (Mythic) - Boots of Currents'),
(210438, 99496, 0, 0, 0, 1, 1, 1, 1, 'Maleki the Pallid (Mythic) - Belt of Currents'),
(210439, 194294, 0, 0, 0, 1, 1, 1, 1, 'Ramstein the Gorger (Mythic) - Belt of Courage'),
(210440, 53311, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Mythic) - Lightborne Legguards'),
(210440, 98015, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Mythic) - Thornheart Leggings'),
(210440, 98273, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Mythic) - Legguards of Courage'),
(210440, 98634, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Mythic) - Leggings of Bravery'),
(210440, 98897, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Mythic) - Leggings of Currents'),
(210440, 268349, 0, 0, 0, 1, 1, 1, 1, 'Baron Rivendare (Mythic) - Legguards of Tenacity'),
(210502, 99031, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Necropile Belt'),
(210502, 99083, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Cadaverous Cuffs'),
(210502, 99126, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Cadaverous Crown'),
(210502, 99224, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Deathbone Wristguards'),
(210502, 99306, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Cadaverous Shoulders'),
(210502, 99389, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Necropile Crown'),
(210502, 99432, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Necropile Gloves'),
(210502, 99707, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Bloodmail Coif'),
(210502, 99792, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Bloodmail Pauldrons'),
(210502, 99837, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Bloodmail Wristguards'),
(210502, 198369, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Deathbone Pauldrons'),
(210502, 202984, 0, 0, 0, 1, 1, 1, 1, 'Lady Illucia Barov (Mythic) - Deathbone Helmet'),
(210503, 98763, 0, 0, 0, 1, 1, 1, 1, 'Jandice Barov (Mythic) - Shoulderpads of Currents'),
(210504, 99031, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Necropile Belt'),
(210504, 99083, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Cadaverous Cuffs'),
(210504, 99126, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Cadaverous Crown'),
(210504, 99224, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Deathbone Wristguards'),
(210504, 99306, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Cadaverous Shoulders'),
(210504, 99389, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Necropile Crown'),
(210504, 99432, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Necropile Gloves'),
(210504, 99707, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Bloodmail Coif'),
(210504, 99792, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Bloodmail Pauldrons'),
(210504, 99837, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Bloodmail Wristguards'),
(210504, 198369, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Deathbone Pauldrons'),
(210504, 202984, 0, 0, 0, 1, 1, 1, 1, 'Lord Alexei Barov (Mythic) - Deathbone Helmet'),
(210505, 99031, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Necropile Belt'),
(210505, 99083, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Cadaverous Cuffs'),
(210505, 99126, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Cadaverous Crown'),
(210505, 99224, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Deathbone Wristguards'),
(210505, 99306, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Cadaverous Shoulders'),
(210505, 99389, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Necropile Crown'),
(210505, 99432, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Necropile Gloves'),
(210505, 99707, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Bloodmail Coif'),
(210505, 99792, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Bloodmail Pauldrons'),
(210505, 99837, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Bloodmail Wristguards'),
(210505, 198369, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Deathbone Pauldrons'),
(210505, 202984, 0, 0, 0, 1, 1, 1, 1, 'Instructor Malicia (Mythic) - Deathbone Helmet'),
(210506, 191645, 0, 0, 0, 1, 1, 1, 1, 'Kirtonos the Herald (Mythic) - Belt of Bravery'),
(210507, 99031, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Necropile Belt'),
(210507, 99083, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Cadaverous Cuffs'),
(210507, 99126, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Cadaverous Crown'),
(210507, 99224, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Deathbone Wristguards'),
(210507, 99306, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Cadaverous Shoulders'),
(210507, 99389, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Necropile Crown'),
(210507, 99432, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Necropile Gloves'),
(210507, 99707, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Bloodmail Coif'),
(210507, 99792, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Bloodmail Pauldrons'),
(210507, 99837, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Bloodmail Wristguards'),
(210507, 198369, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Deathbone Pauldrons'),
(210507, 202984, 0, 0, 0, 1, 1, 1, 1, 'The Ravenian (Mythic) - Deathbone Helmet'),
(210508, 136457, 0, 0, 0, 1, 1, 1, 1, 'Ras Frostwhisper (Mythic) - Bracers of Bravery'),
(210516, 98101, 0, 0, 0, 1, 1, 1, 1, 'The Unforgiven (Mythic) - Thornheart Gauntlets'),
(210558, 54221, 0, 0, 0, 1, 1, 1, 1, 'Hearthsinger Forresten (Mythic) - Thornheart Treads'),
(210596, 269239, 0, 0, 0, 1, 1, 1, 1, 'Mother Smolderweb (Mythic) - Greaves of Tenacity'),
(210808, 54112, 0, 0, 0, 1, 1, 1, 1, 'Timmy the Cruel (Mythic) - Lightborne Handguards'),
(210811, 98940, 0, 0, 0, 1, 1, 1, 1, 'Archivist Galford (Mythic) - Gloves of Currents'),
(210813, 201776, 0, 0, 0, 1, 1, 1, 1, 'Balnazzar (Mythic) - Lightborne Wrists'),
(210901, 99031, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Necropile Belt'),
(210901, 99083, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Cadaverous Cuffs'),
(210901, 99126, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Cadaverous Crown'),
(210901, 99224, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Deathbone Wristguards'),
(210901, 99306, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Cadaverous Shoulders'),
(210901, 99389, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Necropile Crown'),
(210901, 99432, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Necropile Gloves'),
(210901, 99707, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Bloodmail Coif'),
(210901, 99792, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Bloodmail Pauldrons'),
(210901, 99837, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Bloodmail Wristguards'),
(210901, 198369, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Deathbone Pauldrons'),
(210901, 202984, 0, 0, 0, 1, 1, 1, 1, 'Lorekeeper Polkelt (Mythic) - Deathbone Helmet'),
(210997, 46612, 0, 0, 0, 1, 1, 1, 1, 'Cannon Master Willey (Mythic) - Lightborne Shoulderguards'),
(211261, 99031, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Necropile Belt'),
(211261, 99083, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Cadaverous Cuffs'),
(211261, 99126, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Cadaverous Crown'),
(211261, 99224, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Deathbone Wristguards'),
(211261, 99306, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Cadaverous Shoulders'),
(211261, 99389, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Necropile Crown'),
(211261, 99432, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Necropile Gloves'),
(211261, 99707, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Bloodmail Coif'),
(211261, 99792, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Bloodmail Pauldrons'),
(211261, 99837, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Bloodmail Wristguards'),
(211261, 198369, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Deathbone Pauldrons'),
(211261, 202984, 0, 0, 0, 1, 1, 1, 1, 'Doctor Theolen Krastinov (Mythic) - Deathbone Helmet'),
(211622, 98677, 0, 0, 0, 1, 1, 1, 1, 'Rattlegore (Mythic) - Stompers of Bravery'),
(212201, 348801, 0, 0, 0, 1, 1, 1, 1, 'Princess Theradras (Mythic) - Edge of Eternal Darkness'),
(214861, 99539, 0, 0, 0, 1, 1, 1, 1, 'Blood Steward of Kirtonos (Mythic) - Bracers of Currents');

-- 4. Edrim Skysong (npc_vendor 9416001-9416016): add all 105 missing Epic Mythic items.
DELETE FROM `npc_vendor` WHERE `entry` BETWEEN 9416001 AND 9416016 AND `item` IN (
    46569, 46612, 53164, 53311, 54112, 54155, 54221, 54348, 56581, 56732,
    97955, 98015, 98101, 98144, 98187, 98230, 98273, 98348, 98391, 98493,
    98591, 98634, 98677, 98720, 98763, 98807, 98897, 98940, 99031, 99083,
    99126, 99169, 99224, 99306, 99389, 99432, 99496, 99539, 99582, 99707,
    99792, 99837, 136457, 191645, 192591, 194186, 194294, 198369, 201776, 202327,
    202461, 202984, 213986, 213998, 214012, 214024, 214036, 214060, 214072, 214084,
    214096, 214120, 214132, 214144, 214156, 214168, 214180, 214192, 214204, 214216,
    214228, 214409, 214721, 260419, 260431, 260443, 260455, 260515, 260563, 260611,
    260623, 260683, 260695, 260707, 260719, 260767, 261477, 264796, 264937, 265129,
    265172, 267899, 268349, 269239, 273881, 273968, 274505, 274665, 275508, 276134,
    276245, 276485, 277571, 348801, 1659372
);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(9416001, 401, 46569, 0, 0, 11105, NULL), -- Lightborne Faceguard
(9416003, 401, 46612, 0, 0, 11105, NULL), -- Lightborne Shoulderguards
(9416005, 401, 53164, 0, 0, 11105, NULL), -- Lightborne Chestguard
(9416013, 401, 53311, 0, 0, 11105, NULL), -- Lightborne Legguards
(9416011, 401, 54112, 0, 0, 11085, NULL), -- Lightborne Handguards
(9416012, 401, 54155, 0, 0, 11085, NULL), -- Thornheart Sash
(9416014, 401, 54221, 0, 0, 11085, NULL), -- Thornheart Treads
(9416006, 401, 54348, 0, 0, 11085, NULL), -- Thornheart Bands
(9416001, 402, 56581, 0, 0, 11105, NULL), -- Thornheart Cover
(9416005, 402, 56732, 0, 0, 11105, NULL), -- Thornheart Tunic
(9416003, 402, 97955, 0, 0, 11105, NULL), -- Thornheart Mantle
(9416013, 402, 98015, 0, 0, 11105, NULL), -- Thornheart Leggings
(9416011, 402, 98101, 0, 0, 11085, NULL), -- Thornheart Gauntlets
(9416001, 403, 98144, 0, 0, 11105, NULL), -- Greathelm of Courage
(9416003, 403, 98187, 0, 0, 11105, NULL), -- Pauldrons of Courage
(9416005, 403, 98230, 0, 0, 11105, NULL), -- Chestplate of Courage
(9416013, 403, 98273, 0, 0, 11105, NULL), -- Legguards of Courage
(9416014, 402, 98348, 0, 0, 11085, NULL), -- Treads of Courage
(9416001, 404, 98391, 0, 0, 11105, NULL), -- Faceguard of Bravery
(9416003, 404, 98493, 0, 0, 11105, NULL), -- Shoulderpads of Bravery
(9416005, 404, 98591, 0, 0, 11105, NULL), -- Chestguard of Bravery
(9416013, 404, 98634, 0, 0, 11105, NULL), -- Leggings of Bravery
(9416014, 403, 98677, 0, 0, 11085, NULL), -- Stompers of Bravery
(9416001, 405, 98720, 0, 0, 11105, NULL), -- Headdress of Currents
(9416003, 405, 98763, 0, 0, 11105, NULL), -- Shoulderpads of Currents
(9416005, 405, 98807, 0, 0, 11105, NULL), -- Tunic of Currents
(9416013, 405, 98897, 0, 0, 11105, NULL), -- Leggings of Currents
(9416011, 403, 98940, 0, 0, 11085, NULL), -- Gloves of Currents
(9416012, 402, 99031, 0, 0, 11085, NULL), -- Necropile Belt
(9416006, 402, 99083, 0, 0, 11085, NULL), -- Cadaverous Cuffs
(9416001, 406, 99126, 0, 0, 11105, NULL), -- Cadaverous Crown
(9416011, 404, 99169, 0, 0, 11085, NULL), -- Gauntlets of Courage
(9416006, 403, 99224, 0, 0, 11085, NULL), -- Deathbone Wristguards
(9416003, 406, 99306, 0, 0, 11105, NULL), -- Cadaverous Shoulders
(9416001, 407, 99389, 0, 0, 11105, NULL), -- Necropile Crown
(9416011, 405, 99432, 0, 0, 11085, NULL), -- Necropile Gloves
(9416012, 403, 99496, 0, 0, 11085, NULL), -- Belt of Currents
(9416006, 404, 99539, 0, 0, 11085, NULL), -- Bracers of Currents
(9416014, 404, 99582, 0, 0, 11085, NULL), -- Boots of Currents
(9416001, 408, 99707, 0, 0, 11105, NULL), -- Bloodmail Coif
(9416003, 407, 99792, 0, 0, 11105, NULL), -- Bloodmail Pauldrons
(9416006, 405, 99837, 0, 0, 11085, NULL), -- Bloodmail Wristguards
(9416006, 406, 136457, 0, 0, 11085, NULL), -- Bracers of Bravery
(9416012, 404, 191645, 0, 0, 11085, NULL), -- Belt of Bravery
(9416011, 406, 192591, 0, 0, 11085, NULL), -- Gauntlets of Bravery
(9416006, 407, 194186, 0, 0, 11085, NULL), -- Bracers of Courage
(9416012, 405, 194294, 0, 0, 11085, NULL), -- Belt of Courage
(9416003, 408, 198369, 0, 0, 11105, NULL), -- Deathbone Pauldrons
(9416006, 408, 201776, 0, 0, 11085, NULL), -- Lightborne Wrists
(9416012, 406, 202327, 0, 0, 11085, NULL), -- Lightborne Cord
(9416014, 405, 202461, 0, 0, 11085, NULL), -- Lightborne Boots
(9416001, 409, 202984, 0, 0, 11105, NULL), -- Deathbone Helmet
(9416005, 406, 213986, 0, 0, 11105, NULL), -- Spiderfang Carapace
(9416011, 407, 213998, 0, 0, 11085, NULL), -- Silkweb Gloves
(9416007, 401, 214012, 0, 0, 11120, NULL), -- Hookfang Shanker
(9416012, 407, 214024, 0, 0, 11085, NULL), -- Ban''thok Sash
(9416011, 408, 214036, 0, 0, 11085, NULL), -- Ogreseer Fists
(9416014, 406, 214060, 0, 0, 11085, NULL), -- Shadefiend Boots
(9416004, 401, 214072, 0, 0, 11085, NULL), -- Graverot Cape
(9416005, 407, 214084, 0, 0, 11105, NULL), -- Carapace of Anub''shiah
(9416006, 409, 214096, 0, 0, 11085, NULL), -- Rubicund Armguards
(9416003, 409, 214120, 0, 0, 11105, NULL), -- Splinthide Shoulders
(9416012, 408, 214132, 0, 0, 11085, NULL), -- Girdle of Beastial Fury
(9416007, 402, 214144, 0, 0, 11120, NULL), -- Grizzle''s Skinner
(9416012, 409, 214156, 0, 0, 11085, NULL), -- Stonewall Girdle
(9416003, 410, 214168, 0, 0, 11105, NULL), -- Dregmetal Spaulders
(9416005, 408, 214180, 0, 0, 11105, NULL), -- Savage Gladiator Chain
(9416013, 406, 214192, 0, 0, 11105, NULL), -- Savage Gladiator Leggings
(9416001, 410, 214204, 0, 0, 11105, NULL), -- Savage Gladiator Helm
(9416011, 409, 214216, 0, 0, 11085, NULL), -- Savage Gladiator Grips
(9416014, 407, 214228, 0, 0, 11085, NULL), -- Savage Gladiator Greaves
(9416006, 410, 214409, 0, 0, 11085, NULL), -- Incendic Bracers
(9416015, 401, 214721, 0, 0, 11095, NULL), -- Cyclopean Band
(9416015, 402, 260419, 0, 0, 11095, NULL), -- Bloodclot Band
(9416007, 403, 260431, 0, 0, 11120, NULL), -- Flarethorn
(9416014, 408, 260443, 0, 0, 11085, NULL), -- Entrenching Boots
(9416013, 407, 260455, 0, 0, 11105, NULL), -- Leggings of Frenzied Magic
(9416005, 409, 260515, 0, 0, 11105, NULL), -- Ironweave Robe
(9416003, 411, 260563, 0, 0, 11105, NULL), -- Ironweave Mantle
(9416007, 404, 260611, 0, 0, 11120, NULL), -- Lefty''s Brass Knuckle
(9416010, 401, 260623, 0, 0, 11120, NULL), -- Malgen''s Long Bow
(9416002, 401, 260683, 0, 0, 11095, NULL), -- Amulet of the Redeemed
(9416013, 408, 260695, 0, 0, 11105, NULL), -- Legplates of Vigilance
(9416009, 401, 260707, 0, 0, 11120, NULL), -- Scepter of Interminable Focus
(9416004, 402, 260719, 0, 0, 11085, NULL), -- Shroud of Arcane Mastery
(9416015, 403, 260767, 0, 0, 11095, NULL), -- Band of Mending
(9416001, 411, 261477, 0, 0, 11105, NULL), -- Helm of Tenacity
(9416003, 412, 264796, 0, 0, 11105, NULL), -- Pauldrons of Tenacity
(9416005, 410, 264937, 0, 0, 11105, NULL), -- Hauberk of Tenacity
(9416006, 411, 265129, 0, 0, 11085, NULL), -- Wristguards of Tenacity
(9416011, 410, 265172, 0, 0, 11085, NULL), -- Gauntlets of Tenacity
(9416012, 410, 267899, 0, 0, 11085, NULL), -- Waistguard of Tenacity
(9416013, 409, 268349, 0, 0, 11105, NULL), -- Legguards of Tenacity
(9416014, 409, 269239, 0, 0, 11085, NULL), -- Greaves of Tenacity
(9416010, 402, 273881, 0, 0, 11120, NULL), -- Angerforge''s Molten Totem
(9416010, 403, 273968, 0, 0, 11120, NULL), -- Gordok Ritual Totem
(9416010, 404, 274505, 0, 0, 11120, NULL), -- Wildwater Totem
(9416010, 405, 274665, 0, 0, 11120, NULL), -- Remulos'' Restorative Rites
(9416010, 406, 275508, 0, 0, 11120, NULL), -- Bloodthirsty Ravaging Claw
(9416010, 407, 276134, 0, 0, 11120, NULL), -- Idol of Lunar Apparitions
(9416010, 408, 276245, 0, 0, 11120, NULL), -- Petrified Codex
(9416010, 409, 276485, 0, 0, 11120, NULL), -- Archived Record of Inquisition
(9416010, 410, 277571, 0, 0, 11120, NULL), -- Reliquary Scripture
(9416007, 405, 348801, 0, 0, 11120, NULL), -- Edge of Eternal Darkness
(9416008, 401, 1659372, 0, 0, 11240, NULL); -- Sul''thraze the Lasher

-- 5. Markus (npc_vendor 9414507-9414508): add the 2 missing Epic Heroic weapons.
DELETE FROM `npc_vendor` WHERE `entry` IN (9414507, 9414508) AND `item` IN (348800, 1559372);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(9414507, 202, 348800, 0, 0, 16040, NULL), -- Edge of Eternal Darkness
(9414508, 44, 1559372, 0, 0, 16080, NULL); -- Sul''thraze the Lasher
