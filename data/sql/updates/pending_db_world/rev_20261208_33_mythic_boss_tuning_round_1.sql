-- Mythic tuning round 1: boss abilities from the tuning sheet.
-- Mythic takes the asked factor. Heroic takes the same factor where it casts its own SpellDifficulty variant,
-- otherwise Mythic / 1.3. Normal keeps the Mythic ratio of ability to auto-hit, bounded to 1 .. the Mythic factor.
-- Manastorm keeps the factor it had.
DELETE FROM `coa_dungeon_creature_damage` WHERE (`entry`, `spell_id`) IN ((1763, 147282), (1763, 374633), (1853, 2100393), (1853, 2100394), (3669, 17330), (3669, 2102603), (3669, 2102604), (3670, 150216), (3670, 377567), (3671, 2102603), (3671, 2102604), (3673, 2102603), (3673, 2102604), (3673, 2102616), (3673, 2102617), (3674, 148323), (3674, 375674), (3976, 156587), (3976, 383938), (3977, 151550), (3977, 378901), (4274, 149194), (4274, 376545), (4275, 2102676), (4275, 2102677), (4421, 2102503), (4421, 2102504), (4428, 2102543), (4428, 2102544), (4542, 2100701), (4542, 2100702), (4543, 154539), (4543, 381890), (4543, 2102543), (4543, 2102544), (4832, 2102721), (4832, 2102722), (4832, 2102725), (4832, 2102726), (4842, 2102709), (4842, 2102710), (4854, 150361), (4854, 377712), (4854, 2102709), (4854, 2102710), (5709, 12884), (5710, 12468), (5712, 12058), (5719, 12884), (5722, 12884), (5775, 150211), (5775, 377562), (5775, 2102637), (5775, 2102638), (5775, 2102639), (6168, 151601), (6168, 378952), (6235, 15605), (6487, 2100693), (6487, 2100694), (6910, 2100079), (6910, 2100080), (6910, 2101310), (6910, 2101311), (6910, 2102709), (6910, 2102710), (7079, 2102616), (7079, 2102617), (7271, 2090112), (7271, 2090113), (7271, 2090114), (7271, 2102543), (7271, 2102544), (7273, 11131), (7273, 11836), (7275, 15537), (7291, 145425), (7291, 165107), (7291, 372776), (7291, 392458), (7354, 2102543), (7354, 2102544), (7355, 983062), (7357, 154535), (7357, 381886), (7358, 157599), (7358, 157600), (7358, 384950), (7358, 384951), (7604, 154239), (7604, 381590), (7795, 2102543), (7795, 2102544), (8127, 2100078), (8127, 2100079), (8127, 2100080), (8929, 10894), (8929, 10934), (8983, 15605), (8983, 2102709), (8983, 2102710), (9016, 13880), (9016, 13895), (9016, 350099), (9017, 13899), (9017, 13900), (9019, 153900), (9019, 381251), (9024, 15095), (9024, 15616), (9025, 13728), (9025, 13729), (9025, 155797), (9025, 383148), (9038, 12674), (9038, 15244), (9041, 12674), (9041, 12675), (9217, 2100073), (9217, 2100074), (9217, 2100075), (9237, 15615), (9237, 157684), (9237, 385035), (9319, 15615), (9319, 157684), (9319, 385035), (9499, 2102543), (9499, 2102544), (9502, 17203), (9537, 9573), (9537, 26211), (9816, 13376), (10263, 15548), (10263, 16046), (10263, 157617), (10263, 384968), (10263, 2102825), (10263, 2102826), (10263, 2102827), (10363, 2100016), (10363, 2100017), (10436, 816867), (10438, 17503), (10439, 92578), (10440, 17393), (10505, 2100033), (10505, 2100034), (10508, 18099), (10516, 14907), (10558, 158169), (10558, 385520), (10809, 14331), (10811, 17293), (10811, 17366), (10812, 17281), (10812, 17284), (10812, 17286), (10812, 17287), (10812, 92573), (10813, 17287), (10813, 17399), (10813, 92573), (10917, 14517), (10917, 17149), (10917, 156586), (10917, 383937), (10997, 15615), (10997, 157684), (10997, 385035), (11082, 15618), (11261, 92625), (11486, 22920), (11486, 2100048), (11486, 2100049), (11486, 2100050), (11487, 17146), (11487, 2100199), (11487, 2100200), (11487, 2100240), (11487, 2100241), (11488, 22940), (11488, 2100049), (11488, 2100050), (11490, 2100057), (11490, 2100058), (11490, 2100059), (11490, 2100216), (11492, 22662), (11517, 2102503), (11517, 2102504), (11519, 144887), (11519, 372238), (12201, 21832), (12201, 163901), (12201, 391252), (12225, 21793), (12225, 154816), (12225, 163876), (12225, 382167), (12225, 391227), (12258, 158045), (12258, 385396), (12902, 2102704), (12902, 2102705), (12902, 2102706), (12902, 2102709), (12902, 2102710), (13280, 22419), (13282, 2100914), (13596, 15976), (13596, 158045), (13596, 385396), (14324, 13745), (14324, 17194), (14324, 157600), (14324, 384951), (14349, 16046), (14349, 22713), (14354, 14145), (14506, 17146), (14506, 2101309), (14506, 2101310), (14506, 2101311), (14693, 157600), (14693, 384951), (39665, 5011008));
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(1763, 147282, 2, 2.9632, 'Gilnid: Molten Metal x2.96'),
(1763, 374633, 4, 2.9632, 'Gilnid: Molten Metal x2.96'),
(1853, 2100393, 2, 2.0, 'Darkmaster Gandling: Immolate x2'),
(1853, 2100394, 4, 2.0, 'Darkmaster Gandling: Immolate x2'),
(3669, 17330, 4, 8.0, 'Lord Cobrahn: Poison x8'),
(3669, 17330, 2, 6.1538, 'Lord Cobrahn: Poison x6.15'),
(3669, 2102603, 2, 4.0, 'Lord Cobrahn: Lightning Bolt x4'),
(3669, 2102604, 4, 4.0, 'Lord Cobrahn: Lightning Bolt x4'),
(3670, 150216, 2, 10.094, 'Lord Pythas: Thunderclap x10.1'),
(3670, 377567, 4, 10.094, 'Lord Pythas: Thunderclap x10.1'),
(3671, 2102603, 2, 3.0169, 'Lady Anacondra: Lightning Bolt x3.02'),
(3671, 2102604, 4, 3.0169, 'Lady Anacondra: Lightning Bolt x3.02'),
(3673, 2102603, 2, 2.9151, 'Lord Serpentis: Lightning Bolt x2.92'),
(3673, 2102604, 4, 2.9151, 'Lord Serpentis: Lightning Bolt x2.92'),
(3673, 2102616, 2, 2.9108, 'Lord Serpentis: Poison Bolt Storm x2.91'),
(3673, 2102617, 4, 2.9108, 'Lord Serpentis: Poison Bolt Storm x2.91'),
(3674, 148323, 2, 7.9005, 'Skum: Chained Bolt x7.9'),
(3674, 375674, 4, 7.9005, 'Skum: Chained Bolt x7.9'),
(3976, 156587, 2, 9.3144, 'Scarlet Commander Mograine: Crusader Strike x9.31'),
(3976, 383938, 4, 9.3144, 'Scarlet Commander Mograine: Crusader Strike x9.31'),
(3977, 151550, 2, 2.0341, 'High Inquisitor Whitemane: Holy Smite x2.03'),
(3977, 378901, 4, 2.0341, 'High Inquisitor Whitemane: Holy Smite x2.03'),
(4274, 149194, 2, 2.0, 'Fenrus the Devourer: Toxic Saliva x2'),
(4274, 376545, 4, 2.0, 'Fenrus the Devourer: Toxic Saliva x2'),
(4275, 2102676, 2, 1.7, 'Archmage Arugal: Wrath of Arugal x1.7'),
(4275, 2102677, 4, 1.7, 'Archmage Arugal: Wrath of Arugal x1.7'),
(4421, 2102503, 2, 2.0259, 'Charlga Razorflank: Chain Lightning x2.03'),
(4421, 2102504, 4, 2.0259, 'Charlga Razorflank: Chain Lightning x2.03'),
(4428, 2102543, 2, 3.0211, 'Death Speaker Jargba: Shadow Bolt x3.02'),
(4428, 2102544, 4, 3.0211, 'Death Speaker Jargba: Shadow Bolt x3.02'),
(4542, 2100701, 2, 2.9894, 'High Inquisitor Fairbanks: Very Holy Fire x2.99'),
(4542, 2100702, 4, 2.9894, 'High Inquisitor Fairbanks: Very Holy Fire x2.99'),
(4543, 154539, 2, 3.0545, 'Bloodmage Thalnos: Fire Nova x3.05'),
(4543, 381890, 4, 3.0545, 'Bloodmage Thalnos: Fire Nova x3.05'),
(4543, 2102543, 2, 3.0, 'Bloodmage Thalnos: Shadow Bolt x3'),
(4543, 2102544, 4, 3.0, 'Bloodmage Thalnos: Shadow Bolt x3'),
(4832, 2102721, 2, 2.0, 'Twilight Lord Kelris: Mind Blast x2'),
(4832, 2102722, 4, 2.0, 'Twilight Lord Kelris: Mind Blast x2'),
(4832, 2102725, 2, 1.25, 'Twilight Lord Kelris: Shadow Word: Pain x1.25'),
(4832, 2102726, 4, 1.25, 'Twilight Lord Kelris: Shadow Word: Pain x1.25'),
(4842, 2102709, 2, 3.0206, 'Earthcaller Halmgar: Lightning Bolt x3.02'),
(4842, 2102710, 4, 3.0206, 'Earthcaller Halmgar: Lightning Bolt x3.02'),
(4854, 150361, 2, 3.0649, 'Grimlok: Chain Bolt x3.06'),
(4854, 377712, 4, 3.0649, 'Grimlok: Chain Bolt x3.06'),
(4854, 2102709, 2, 2.9755, 'Grimlok: Lightning Bolt x2.98'),
(4854, 2102710, 4, 2.9755, 'Grimlok: Lightning Bolt x2.98'),
(5709, 12884, 4, 3.1653, 'Shade of Eranikus: Acid Breath x3.17'),
(5709, 12884, 2, 2.4349, 'Shade of Eranikus: Acid Breath x2.43'),
(5710, 12468, 4, 3.2614, 'Jammal''an the Prophet: Flamestrike x3.26'),
(5710, 12468, 2, 2.5088, 'Jammal''an the Prophet: Flamestrike x2.51'),
(5712, 12058, 4, 8.1595, 'Zolo: Chain Lightning x8.16'),
(5712, 12058, 2, 6.2765, 'Zolo: Chain Lightning x6.28'),
(5719, 12884, 4, 3.1653, 'Morphaz: Acid Breath x3.17'),
(5719, 12884, 2, 2.4349, 'Morphaz: Acid Breath x2.43'),
(5722, 12884, 4, 3.1653, 'Hazzas: Acid Breath x3.17'),
(5722, 12884, 2, 2.4349, 'Hazzas: Acid Breath x2.43'),
(5775, 150211, 2, 6.0201, 'Verdan the Everliving: Grasping Vines x6.02'),
(5775, 377562, 4, 6.0201, 'Verdan the Everliving: Grasping Vines x6.02'),
(5775, 2102637, 1, 1.0258, 'Verdan the Everliving: Acid Spray x1.03'),
(5775, 2102638, 2, 1.9239, 'Verdan the Everliving: Acid Spray x1.92'),
(5775, 2102639, 4, 1.9239, 'Verdan the Everliving: Acid Spray x1.92'),
(6168, 151601, 2, 3.0176, 'Roogug: Lightning Bolt x3.02'),
(6168, 378952, 4, 3.0176, 'Roogug: Lightning Bolt x3.02'),
(6235, 15605, 4, 1.0746, 'Electrocutioner 6000: Shock x1.07'),
(6235, 15605, 2, 0.8266, 'Electrocutioner 6000: Shock x0.827'),
(6487, 2100693, 2, 4.2376, 'Arcanist Doan: Arcanist''s Explosion x4.24'),
(6487, 2100694, 4, 4.2376, 'Arcanist Doan: Arcanist''s Explosion x4.24'),
(6910, 2100079, 2, 1.4767, 'Revelosh: Chain Lightning x1.48'),
(6910, 2100080, 4, 1.4767, 'Revelosh: Chain Lightning x1.48'),
(6910, 2101310, 2, 3.1532, 'Revelosh: Lightning Shield x3.15'),
(6910, 2101311, 4, 3.1532, 'Revelosh: Lightning Shield x3.15'),
(6910, 2102709, 2, 3.0, 'Revelosh: Lightning Bolt x3'),
(6910, 2102710, 4, 3.0, 'Revelosh: Lightning Bolt x3'),
(7079, 2102616, 2, 4.0072, 'Viscous Fallout: Poison Bolt Storm x4.01'),
(7079, 2102617, 4, 4.0072, 'Viscous Fallout: Poison Bolt Storm x4.01'),
(7271, 2090112, 1, 1.7817, 'Witch Doctor Zum''rah: Shadow Bolt Volley x1.78'),
(7271, 2090113, 2, 2.0, 'Witch Doctor Zum''rah: Shadow Bolt Volley x2'),
(7271, 2090114, 4, 2.0, 'Witch Doctor Zum''rah: Shadow Bolt Volley x2'),
(7271, 2102543, 2, 4.0, 'Witch Doctor Zum''rah: Shadow Bolt x4'),
(7271, 2102544, 4, 4.0, 'Witch Doctor Zum''rah: Shadow Bolt x4'),
(7273, 11131, 4, 3.4848, 'Gahz''rilla: Icicle x3.48'),
(7273, 11131, 2, 2.6806, 'Gahz''rilla: Icicle x2.68'),
(7273, 11836, 4, 5.4661, 'Gahz''rilla: Freeze Solid x5.47'),
(7273, 11836, 2, 4.2047, 'Gahz''rilla: Freeze Solid x4.2'),
(7275, 15537, 4, 4.0, 'Shadowpriest Sezz''ziz: Shadow Bolt x4'),
(7275, 15537, 2, 3.0769, 'Shadowpriest Sezz''ziz: Shadow Bolt x3.08'),
(7291, 145425, 2, 1.9568, 'Galgann Firehammer: Flame Lash x1.96'),
(7291, 165107, 2, 1.8092, 'Galgann Firehammer: Flame Shock x1.81'),
(7291, 372776, 4, 1.9568, 'Galgann Firehammer: Flame Lash x1.96'),
(7291, 392458, 4, 1.8092, 'Galgann Firehammer: Flame Shock x1.81'),
(7354, 2102543, 2, 3.0021, 'Ragglesnout: Shadow Bolt x3'),
(7354, 2102544, 4, 3.0021, 'Ragglesnout: Shadow Bolt x3'),
(7355, 983062, 4, 2.6182, 'Tuten''kash: Spiderbite x2.62'),
(7355, 983062, 2, 2.014, 'Tuten''kash: Spiderbite x2.01'),
(7355, 983062, 1, 1.2781, 'Tuten''kash: Spiderbite x1.28'),
(7357, 154535, 2, 3.0488, 'Mordresh Fire Eye: Fireball x3.05'),
(7357, 381886, 4, 3.0488, 'Mordresh Fire Eye: Fireball x3.05'),
(7358, 157599, 2, 2.0334, 'Amnennar the Coldbringer: Frostbolt x2.03'),
(7358, 157600, 2, 2.0369, 'Amnennar the Coldbringer: Frost Nova x2.04'),
(7358, 384950, 4, 2.0334, 'Amnennar the Coldbringer: Frostbolt x2.03'),
(7358, 384951, 4, 2.0369, 'Amnennar the Coldbringer: Frost Nova x2.04'),
(7604, 154239, 2, 3.0, 'Sergeant Bly: Revenge x3'),
(7604, 381590, 4, 3.0, 'Sergeant Bly: Revenge x3'),
(7795, 2102543, 2, 1.2356, 'Hydromancer Velratha: Shadow Bolt x1.24'),
(7795, 2102544, 4, 1.2356, 'Hydromancer Velratha: Shadow Bolt x1.24'),
(8127, 2100078, 1, 1.4196, 'Antu''sul: Chain Lightning x1.42'),
(8127, 2100079, 2, 4.0, 'Antu''sul: Chain Lightning x4'),
(8127, 2100080, 4, 4.0, 'Antu''sul: Chain Lightning x4'),
(8929, 10894, 4, 4.0, 'Princess Moira Bronzebeard: Shadow Word: Pain x4'),
(8929, 10894, 2, 3.0769, 'Princess Moira Bronzebeard: Shadow Word: Pain x3.08'),
(8929, 10934, 4, 4.9138, 'Princess Moira Bronzebeard: Smite x4.91'),
(8929, 10934, 2, 3.7798, 'Princess Moira Bronzebeard: Smite x3.78'),
(8983, 15605, 4, 2.8848, 'Golem Lord Argelmach: Shock x2.88'),
(8983, 15605, 2, 2.2191, 'Golem Lord Argelmach: Shock x2.22'),
(8983, 2102709, 2, 1.9367, 'Golem Lord Argelmach: Lightning Bolt x1.94'),
(8983, 2102710, 4, 1.9367, 'Golem Lord Argelmach: Lightning Bolt x1.94'),
(9016, 13880, 2, 10.0, 'Bael''Gar: Magma Splash x10'),
(9016, 13880, 1, 2.0072, 'Bael''Gar: Magma Splash x2.01'),
(9016, 13895, 4, 3.0, 'Bael''Gar: Summon Spawn of Bael''Gar x3'),
(9016, 13895, 2, 2.3077, 'Bael''Gar: Summon Spawn of Bael''Gar x2.31'),
(9016, 350099, 4, 10.0, 'Bael''Gar: Magma Splash x10'),
(9017, 13899, 4, 1.3396, 'Lord Incendius: Fire Storm x1.34'),
(9017, 13899, 2, 1.0304, 'Lord Incendius: Fire Storm x1.03'),
(9017, 13900, 4, 2.7545, 'Lord Incendius: Fiery Burst x2.75'),
(9017, 13900, 2, 2.1189, 'Lord Incendius: Fiery Burst x2.12'),
(9019, 153900, 2, 14.3889, 'Emperor Dagran Thaurissan: Frost Nova x14.4'),
(9019, 381251, 4, 14.3889, 'Emperor Dagran Thaurissan: Frost Nova x14.4'),
(9024, 15095, 4, 2.5702, 'Pyromancer Loregrain: Molten Blast x2.57'),
(9024, 15095, 2, 1.9771, 'Pyromancer Loregrain: Molten Blast x1.98'),
(9024, 15616, 4, 2.2378, 'Pyromancer Loregrain: Flame Shock x2.24'),
(9024, 15616, 2, 1.7214, 'Pyromancer Loregrain: Flame Shock x1.72'),
(9025, 13728, 1, 1.0083, 'Lord Roccor: Earth Shock x1.01'),
(9025, 13729, 4, 4.1625, 'Lord Roccor: Flame Shock x4.16'),
(9025, 13729, 2, 3.2019, 'Lord Roccor: Flame Shock x3.2'),
(9025, 155797, 2, 3.0486, 'Lord Roccor: Earth Shock x3.05'),
(9025, 383148, 4, 3.0486, 'Lord Roccor: Earth Shock x3.05'),
(9038, 12674, 4, 5.0949, 'Seeth''rel: Frost Nova x5.09'),
(9038, 12674, 2, 3.9192, 'Seeth''rel: Frost Nova x3.92'),
(9038, 15244, 4, 5.0, 'Seeth''rel: Cone of Cold x5'),
(9038, 15244, 2, 3.8462, 'Seeth''rel: Cone of Cold x3.85'),
(9041, 12674, 4, 4.0759, 'Warder Stilgiss: Frost Nova x4.08'),
(9041, 12674, 2, 3.1353, 'Warder Stilgiss: Frost Nova x3.14'),
(9041, 12675, 4, 3.2384, 'Warder Stilgiss: Frostbolt x3.24'),
(9041, 12675, 2, 2.4911, 'Warder Stilgiss: Frostbolt x2.49'),
(9217, 2100073, 1, 1.0804, 'Wizz''Magg the Magus: Arcane Bolt x1.08'),
(9217, 2100074, 2, 3.0, 'Wizz''Magg the Magus: Arcane Bolt x3'),
(9217, 2100075, 4, 3.0, 'Wizz''Magg the Magus: Arcane Bolt x3'),
(9237, 15615, 1, 8.8609, 'War Master Voone: Pummel x8.86'),
(9237, 157684, 2, 9.258, 'War Master Voone: Pummel x9.26'),
(9237, 385035, 4, 9.258, 'War Master Voone: Pummel x9.26'),
(9319, 15615, 1, 5.1293, 'Houndmaster Grebmar: Pummel x5.13'),
(9319, 157684, 2, 5.1437, 'Houndmaster Grebmar: Pummel x5.14'),
(9319, 385035, 4, 5.1437, 'Houndmaster Grebmar: Pummel x5.14'),
(9499, 2102543, 2, 2.9018, 'Plugger Spazzring: Shadow Bolt x2.9'),
(9499, 2102544, 4, 2.9018, 'Plugger Spazzring: Shadow Bolt x2.9'),
(9502, 17203, 4, 5.4831, 'Phalanx: Fireball Volley x5.48'),
(9502, 17203, 2, 4.2178, 'Phalanx: Fireball Volley x4.22'),
(9502, 17203, 1, 1.1083, 'Phalanx: Fireball Volley x1.11'),
(9537, 9573, 4, 10.0, 'Hurley Blackbreath: Flame Breath x10'),
(9537, 9573, 2, 7.6923, 'Hurley Blackbreath: Flame Breath x7.69'),
(9537, 9573, 1, 1.679, 'Hurley Blackbreath: Flame Breath x1.68'),
(9537, 26211, 4, 6.0, 'Hurley Blackbreath: Hamstring x6'),
(9537, 26211, 2, 4.6154, 'Hurley Blackbreath: Hamstring x4.62'),
(9537, 26211, 1, 1.0074, 'Hurley Blackbreath: Hamstring x1.01'),
(9816, 13376, 4, 8.0, 'Pyroguard Emberseer: Fire Shield x8'),
(9816, 13376, 2, 6.1538, 'Pyroguard Emberseer: Fire Shield x6.15'),
(10263, 15548, 1, 1.2367, 'Xot''hot the Burning: Thunderclap x1.24'),
(10263, 16046, 4, 6.1145, 'Xot''hot the Burning: Blast Wave x6.11'),
(10263, 16046, 2, 4.7035, 'Xot''hot the Burning: Blast Wave x4.7'),
(10263, 157617, 2, 20.0, 'Xot''hot the Burning: Thunderclap x20'),
(10263, 384968, 4, 20.0, 'Xot''hot the Burning: Thunderclap x20'),
(10263, 2102825, 1, 1.1395, 'Xot''hot the Burning: Immolation x1.14'),
(10263, 2102826, 2, 4.0, 'Xot''hot the Burning: Immolation x4'),
(10263, 2102827, 4, 4.0, 'Xot''hot the Burning: Immolation x4'),
(10363, 2100016, 2, 2.0, 'General Drakkisath: Flamestrike x2'),
(10363, 2100017, 4, 2.0, 'General Drakkisath: Flamestrike x2'),
(10436, 816867, 4, 2.6031, 'Baroness Anastari: Curse of the Baroness x2.6'),
(10436, 816867, 2, 2.0024, 'Baroness Anastari: Curse of the Baroness x2'),
(10438, 17503, 4, 3.3575, 'Maleki the Pallid: Frostbolt x3.36'),
(10438, 17503, 2, 2.5827, 'Maleki the Pallid: Frostbolt x2.58'),
(10439, 92578, 4, 4.0, 'Ramstein the Gorger: Flesh Hook x4'),
(10439, 92578, 2, 3.0769, 'Ramstein the Gorger: Flesh Hook x3.08'),
(10439, 92578, 1, 3.9808, 'Ramstein the Gorger: Flesh Hook x3.98'),
(10440, 17393, 4, 2.2278, 'Baron Rivendare: Shadow Bolt x2.23'),
(10440, 17393, 2, 1.7137, 'Baron Rivendare: Shadow Bolt x1.71'),
(10505, 2100033, 2, 2.002, 'Instructor Malicia: Shadow Bolt x2'),
(10505, 2100034, 4, 2.002, 'Instructor Malicia: Shadow Bolt x2'),
(10508, 18099, 4, 2.9, 'Ras Frostwhisper: Chill Nova x2.9'),
(10508, 18099, 2, 2.2307, 'Ras Frostwhisper: Chill Nova x2.23'),
(10516, 14907, 4, 5.2669, 'The Unforgiven: Frost Nova x5.27'),
(10516, 14907, 2, 4.0514, 'The Unforgiven: Frost Nova x4.05'),
(10558, 158169, 2, 4.0, 'Hearthsinger Forresten: Shoot x4'),
(10558, 385520, 4, 4.0, 'Hearthsinger Forresten: Shoot x4'),
(10809, 14331, 4, 10.0, 'Stonespine: Vicious Rend x10'),
(10809, 14331, 2, 7.6923, 'Stonespine: Vicious Rend x7.69'),
(10811, 17293, 4, 1.3713, 'Archivist Galford: Burning Winds x1.37'),
(10811, 17293, 2, 1.0549, 'Archivist Galford: Burning Winds x1.05'),
(10811, 17366, 4, 2.7341, 'Archivist Galford: Fire Nova x2.73'),
(10811, 17366, 2, 2.1031, 'Archivist Galford: Fire Nova x2.1'),
(10812, 17281, 5, 4.0, 'Grand Crusader Dathrohan: Crusader Strike x4'),
(10812, 17281, 2, 3.0769, 'Grand Crusader Dathrohan: Crusader Strike x3.08'),
(10812, 17284, 5, 2.0, 'Grand Crusader Dathrohan: Holy Strike x2'),
(10812, 17284, 2, 1.5385, 'Grand Crusader Dathrohan: Holy Strike x1.54'),
(10812, 17286, 4, 67.6104, 'Grand Crusader Dathrohan: Crusader''s Hammer x67.6'),
(10812, 17286, 2, 52.008, 'Grand Crusader Dathrohan: Crusader''s Hammer x52'),
(10812, 17286, 1, 14.4373, 'Grand Crusader Dathrohan: Crusader''s Hammer x14.4'),
(10812, 17287, 4, 2.0348, 'Grand Crusader Dathrohan: Mind Blast x2.03'),
(10812, 17287, 2, 1.5652, 'Grand Crusader Dathrohan: Mind Blast x1.57'),
(10812, 92573, 4, 2.0, 'Grand Crusader Dathrohan: Carrion Swarm x2'),
(10812, 92573, 2, 1.5385, 'Grand Crusader Dathrohan: Carrion Swarm x1.54'),
(10813, 17287, 4, 2.0348, 'Balnazzar: Mind Blast x2.03'),
(10813, 17287, 2, 1.5652, 'Balnazzar: Mind Blast x1.57'),
(10813, 17287, 1, 1.9978, 'Balnazzar: Mind Blast x2'),
(10813, 17399, 4, 3.0528, 'Balnazzar: Shadow Shock x3.05'),
(10813, 17399, 2, 2.3483, 'Balnazzar: Shadow Shock x2.35'),
(10813, 17399, 1, 2.9971, 'Balnazzar: Shadow Shock x3'),
(10813, 92573, 5, 2.0, 'Balnazzar: Carrion Swarm x2'),
(10813, 92573, 2, 1.5385, 'Balnazzar: Carrion Swarm x1.54'),
(10917, 14517, 1, 1.4393, 'Aurius: Crusader Strike x1.44'),
(10917, 17149, 4, 10.0, 'Aurius: Exorcism x10'),
(10917, 17149, 2, 7.6923, 'Aurius: Exorcism x7.69'),
(10917, 156586, 2, 4.0, 'Aurius: Crusader Strike x4'),
(10917, 383937, 4, 4.0, 'Aurius: Crusader Strike x4'),
(10997, 15615, 1, 6.1731, 'Cannon Master Willey: Pummel x6.17'),
(10997, 157684, 2, 6.1731, 'Cannon Master Willey: Pummel x6.17'),
(10997, 385035, 4, 6.1731, 'Cannon Master Willey: Pummel x6.17'),
(11082, 15618, 4, 5.7437, 'Stratholme Courier: Snap Kick x5.74'),
(11082, 15618, 2, 4.4182, 'Stratholme Courier: Snap Kick x4.42'),
(11261, 92625, 4, 4.1129, 'Doctor Theolen Krastinov: Krastinov''s Acid Brew x4.11'),
(11261, 92625, 2, 3.1638, 'Doctor Theolen Krastinov: Krastinov''s Acid Brew x3.16'),
(11261, 92625, 1, 3.5073, 'Doctor Theolen Krastinov: Krastinov''s Acid Brew x3.51'),
(11486, 22920, 4, 2.9326, 'Prince Tortheldrin: Arcane Blast x2.93'),
(11486, 22920, 2, 2.2558, 'Prince Tortheldrin: Arcane Blast x2.26'),
(11486, 2100048, 1, 1.8971, 'Prince Tortheldrin: Arcane Shock x1.9'),
(11486, 2100049, 2, 3.0562, 'Prince Tortheldrin: Arcane Shock x3.06'),
(11486, 2100050, 4, 3.0562, 'Prince Tortheldrin: Arcane Shock x3.06'),
(11487, 17146, 4, 1.2474, 'Magister Kalendris: Shadow Word: Pain x1.25'),
(11487, 17146, 2, 0.9595, 'Magister Kalendris: Shadow Word: Pain x0.96'),
(11487, 2100199, 2, 1.1267, 'Magister Kalendris: Mind Blast x2.5'),
(11487, 2100199, 8, 0.45, 'Manastorm keeps its factor'),
(11487, 2100200, 4, 1.4396, 'Magister Kalendris: Mind Blast x2.5'),
(11487, 2100200, 8, 0.575, 'Manastorm keeps its factor'),
(11487, 2100240, 2, 0.9203, 'Magister Kalendris: Mind Flay x2.73'),
(11487, 2100240, 8, 0.337, 'Manastorm keeps its factor'),
(11487, 2100241, 4, 1.7123, 'Magister Kalendris: Mind Flay x2.73'),
(11487, 2100241, 8, 0.627, 'Manastorm keeps its factor'),
(11488, 22940, 4, 9.3349, 'Illyanna Ravenoak: Arcane Blast x9.33'),
(11488, 22940, 2, 7.1807, 'Illyanna Ravenoak: Arcane Blast x7.18'),
(11488, 22940, 1, 1.5575, 'Illyanna Ravenoak: Arcane Blast x1.56'),
(11488, 2100049, 2, 1.9346, 'Illyanna Ravenoak: Arcane Shock x1.93'),
(11488, 2100050, 4, 1.9346, 'Illyanna Ravenoak: Arcane Shock x1.93'),
(11490, 2100057, 1, 1.6989, 'Zevrim Thornhoof: Shadow Shock x1.7'),
(11490, 2100058, 2, 3.0, 'Zevrim Thornhoof: Shadow Shock x3'),
(11490, 2100059, 4, 3.0, 'Zevrim Thornhoof: Shadow Shock x3'),
(11490, 2100216, 4, 20.0, 'Zevrim Thornhoof: Sacrifice x20'),
(11490, 2100216, 2, 15.3846, 'Zevrim Thornhoof: Sacrifice x15.4'),
(11492, 22662, 4, 2.1039, 'Alzzin the Wildshaper: Wither x2.1'),
(11492, 22662, 2, 1.6184, 'Alzzin the Wildshaper: Wither x1.62'),
(11517, 2102503, 2, 2.0, 'Oggleflint: Chain Lightning x2'),
(11517, 2102504, 4, 2.0, 'Oggleflint: Chain Lightning x2'),
(11519, 144887, 2, 142.8571, 'Bazzalan: Deadly Poison x143'),
(11519, 372238, 4, 142.8571, 'Bazzalan: Deadly Poison x143'),
(12201, 21832, 1, 4.0, 'Princess Theradras: Boulder x4'),
(12201, 163901, 2, 4.0, 'Princess Theradras: Boulder x4'),
(12201, 391252, 4, 4.0, 'Princess Theradras: Boulder x4'),
(12225, 21793, 4, 2.1992, 'Celebras the Cursed: Twisted Tranquility x2.2'),
(12225, 21793, 2, 1.6917, 'Celebras the Cursed: Twisted Tranquility x1.69'),
(12225, 154816, 2, 15.0, 'Celebras the Cursed: Entangling Roots x15'),
(12225, 163876, 2, 3.9981, 'Celebras the Cursed: Wrath x4'),
(12225, 382167, 4, 15.0, 'Celebras the Cursed: Entangling Roots x15'),
(12225, 391227, 4, 3.9981, 'Celebras the Cursed: Wrath x4'),
(12258, 158045, 2, 2.0833, 'Razorlash: Puncture x2.08'),
(12258, 385396, 4, 2.0833, 'Razorlash: Puncture x2.08'),
(12902, 2102704, 1, 1.5309, 'Lorgus Jett: Lightning Shield x1.53'),
(12902, 2102705, 2, 4.7511, 'Lorgus Jett: Lightning Shield x4.75'),
(12902, 2102706, 4, 4.7511, 'Lorgus Jett: Lightning Shield x4.75'),
(12902, 2102709, 2, 5.3286, 'Lorgus Jett: Lightning Bolt x5.33'),
(12902, 2102710, 4, 5.3286, 'Lorgus Jett: Lightning Bolt x5.33'),
(13280, 22419, 4, 15.1899, 'Hydrospawn: Riptide x15.2'),
(13280, 22419, 2, 11.6845, 'Hydrospawn: Riptide x11.7'),
(13280, 22419, 1, 2.4445, 'Hydrospawn: Riptide x2.44'),
(13282, 2100914, 4, 5.1566, 'Noxxion: Toxic Volley x5.16'),
(13282, 2100914, 2, 3.9666, 'Noxxion: Toxic Volley x3.97'),
(13596, 15976, 1, 1.2963, 'Rotgrip: Puncture x1.3'),
(13596, 158045, 2, 3.8889, 'Rotgrip: Puncture x3.89'),
(13596, 385396, 4, 3.8889, 'Rotgrip: Puncture x3.89'),
(14324, 13745, 4, 2.7907, 'Cho''Rush the Observer: Arcane Explosion x2.79'),
(14324, 13745, 2, 2.1467, 'Cho''Rush the Observer: Arcane Explosion x2.15'),
(14324, 17194, 4, 3.0532, 'Cho''Rush the Observer: Mind Blast x3.05'),
(14324, 17194, 2, 2.3486, 'Cho''Rush the Observer: Mind Blast x2.35'),
(14324, 157600, 2, 3.0536, 'Cho''Rush the Observer: Frost Nova x3.05'),
(14324, 384951, 4, 3.0536, 'Cho''Rush the Observer: Frost Nova x3.05'),
(14349, 16046, 4, 2.5477, 'Pimgib: Blast Wave x2.55'),
(14349, 16046, 2, 1.9598, 'Pimgib: Blast Wave x1.96'),
(14349, 22713, 4, 5.0079, 'Pimgib: Flame Buffet x5.01'),
(14349, 22713, 2, 3.8523, 'Pimgib: Flame Buffet x3.85'),
(14354, 14145, 4, 2.674, 'Pusillin: Fire Blast x2.67'),
(14354, 14145, 2, 2.0569, 'Pusillin: Fire Blast x2.06'),
(14506, 17146, 4, 1.0977, 'Lord Hel''nurath: Shadow Word: Pain x1.1'),
(14506, 17146, 2, 0.8444, 'Lord Hel''nurath: Shadow Word: Pain x0.844'),
(14506, 17146, 1, 1.0937, 'Lord Hel''nurath: Shadow Word: Pain x1.09'),
(14506, 2101309, 1, 1.9928, 'Lord Hel''nurath: Lightning Shield x1.99'),
(14506, 2101310, 2, 1.9928, 'Lord Hel''nurath: Lightning Shield x1.99'),
(14506, 2101311, 4, 1.9928, 'Lord Hel''nurath: Lightning Shield x1.99'),
(14693, 157600, 2, 2.0369, 'Scorn: Frost Nova x2.04'),
(14693, 384951, 4, 2.0369, 'Scorn: Frost Nova x2.04'),
(39665, 5011008, 5, 1.5, 'Rom''ogg Bonecrusher: Wounding Strike x1.5'),
(39665, 5011008, 2, 1.1538, 'Rom''ogg Bonecrusher: Wounding Strike x1.15');

-- Auto-hits: the asked factor on the Heroic and Mythic templates; Normal keeps its damage.
UPDATE `creature_template` SET `DamageModifier` = 24.224 WHERE `entry` = 107355; -- Tuten'kash Heroic auto-hit x6.21
UPDATE `creature_template` SET `DamageModifier` = 31.677 WHERE `entry` = 207355; -- Tuten'kash Mythic auto-hit x6.21
UPDATE `creature_template` SET `DamageModifier` = 59.227 WHERE `entry` = 110813; -- Balnazzar Heroic auto-hit x3.83
UPDATE `creature_template` SET `DamageModifier` = 59.227 WHERE `entry` = 210813; -- Balnazzar Mythic auto-hit x3.83
UPDATE `creature_template` SET `DamageModifier` = 32.448 WHERE `entry` = 100643; -- Sneed Heroic auto-hit x8.3
UPDATE `creature_template` SET `DamageModifier` = 42.241 WHERE `entry` = 200643; -- Sneed Mythic auto-hit x8.3
UPDATE `creature_template` SET `DamageModifier` = 22.001 WHERE `entry` = 111467; -- Tsu'zee Heroic auto-hit x4.04
UPDATE `creature_template` SET `DamageModifier` = 46.223 WHERE `entry` = 211467; -- Tsu'zee Mythic auto-hit x4.04
UPDATE `creature_template` SET `DamageModifier` = 15.76 WHERE `entry` = 114325; -- Captain Kromcrush Heroic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 33.12 WHERE `entry` = 214325; -- Captain Kromcrush Mythic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 16.6 WHERE `entry` = 114326; -- Guard Mol'dar Heroic auto-hit x2.5
UPDATE `creature_template` SET `DamageModifier` = 34.85 WHERE `entry` = 214326; -- Guard Mol'dar Mythic auto-hit x2.5
UPDATE `creature_template` SET `DamageModifier` = 32.332 WHERE `entry` = 114506; -- Lord Hel'nurath Heroic auto-hit x4
UPDATE `creature_template` SET `DamageModifier` = 32.332 WHERE `entry` = 214506; -- Lord Hel'nurath Mythic auto-hit x4
UPDATE `creature_template` SET `DamageModifier` = 21.95 WHERE `entry` = 106243; -- Gelihast Heroic auto-hit x1.25
UPDATE `creature_template` SET `DamageModifier` = 47.337 WHERE `entry` = 206243; -- Gelihast Mythic auto-hit x1.25
UPDATE `creature_template` SET `DamageModifier` = 13.977 WHERE `entry` = 139665; -- Rom'ogg Bonecrusher Heroic auto-hit x3
UPDATE `creature_template` SET `DamageModifier` = 30.051 WHERE `entry` = 239665; -- Rom'ogg Bonecrusher Mythic auto-hit x3
UPDATE `creature_template` SET `DamageModifier` = 15.278 WHERE `entry` = 139679; -- Corla, Herald of Twilight Heroic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 32.846 WHERE `entry` = 239679; -- Corla, Herald of Twilight Mythic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 11.668 WHERE `entry` = 139705; -- Ascendant Lord Obsidius Heroic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 25.086 WHERE `entry` = 239705; -- Ascendant Lord Obsidius Mythic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 14.868 WHERE `entry` = 262700; -- Merciless Echo Heroic auto-hit x3
UPDATE `creature_template` SET `DamageModifier` = 31.974 WHERE `entry` = 362700; -- Merciless Echo Mythic auto-hit x3
UPDATE `creature_template` SET `DamageModifier` = 16.084 WHERE `entry` = 262703; -- His Majesty Darkandle Heroic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 34.574 WHERE `entry` = 362703; -- His Majesty Darkandle Mythic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 15.892 WHERE `entry` = 262704; -- The Deceiver's Presence Heroic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 34.178 WHERE `entry` = 362704; -- The Deceiver's Presence Mythic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 12.528 WHERE `entry` = 262711; -- Muzah, the Shadow Hunter Heroic auto-hit x4
UPDATE `creature_template` SET `DamageModifier` = 26.944 WHERE `entry` = 362711; -- Muzah, the Shadow Hunter Mythic auto-hit x4
UPDATE `creature_template` SET `DamageModifier` = 14.815 WHERE `entry` = 262715; -- Drak'math the Sinister King Heroic auto-hit x5
UPDATE `creature_template` SET `DamageModifier` = 31.86 WHERE `entry` = 362715; -- Drak'math the Sinister King Mythic auto-hit x5
UPDATE `creature_template` SET `DamageModifier` = 14.394 WHERE `entry` = 262716; -- Chimeric Embryo Heroic auto-hit x3
UPDATE `creature_template` SET `DamageModifier` = 30.948 WHERE `entry` = 362716; -- Chimeric Embryo Mythic auto-hit x3
UPDATE `creature_template` SET `DamageModifier` = 14.28 WHERE `entry` = 262988; -- Vol?zeen Heroic auto-hit x10
UPDATE `creature_template` SET `DamageModifier` = 35.68 WHERE `entry` = 362988; -- Vol?zeen Mythic auto-hit x10


-- Scarlet Monastery: Herod's Mythic health down to 812k; Heroic stays Mythic / 1.3.
UPDATE `coa_dungeon_health` SET `max_health` = 812000, `evidence` = 'tuning', `source` = 'Herod lowered to 812k on Mythic, tuning round 1'
WHERE `map_id` = 189 AND `difficulty` = 2 AND `creature_entry` = 3975;
UPDATE `coa_dungeon_health` SET `max_health` = 624615, `evidence` = 'tuning', `source` = 'Heroic from Mythic / 1.3; Herod, tuning round 1'
WHERE `map_id` = 189 AND `difficulty` = 1 AND `creature_entry` = 3975;

-- Zul'Farrak: Gahz'rilla's Mythic template (#14823) hits about 3.7k; the tuning sheet asks for about 4k.
UPDATE `creature_template` SET `DamageModifier` = 42.15 WHERE `entry` = 207273;
UPDATE `creature_template` SET `DamageModifier` = 19.7 WHERE `entry` = 107273;

-- Blackfathom Deeps: the Aku'mai Servants had no Heroic or Mythic template and hit for 90 on Mythic. They get the elites'
-- level 61 templates and DamageModifier (Heroic 4.37, Mythic 11.14), about 950 a hit on Mythic, the dungeon's median.
DELETE FROM `creature_template` WHERE `entry` IN (104978, 204978);
DROP TEMPORARY TABLE IF EXISTS `coa_tuning_copy`;
CREATE TEMPORARY TABLE `coa_tuning_copy` AS SELECT * FROM `creature_template` WHERE `entry` = 4978;
UPDATE `coa_tuning_copy` SET `entry` = `entry` + 100000;
INSERT INTO `creature_template` SELECT * FROM `coa_tuning_copy`;
UPDATE `coa_tuning_copy` SET `entry` = `entry` + 100000;
INSERT INTO `creature_template` SELECT * FROM `coa_tuning_copy`;
DROP TEMPORARY TABLE `coa_tuning_copy`;
UPDATE `creature_template` SET `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0, `AIName` = '', `ScriptName` = ''
WHERE `entry` IN (104978, 204978);
UPDATE `creature_template` SET `minlevel` = 61, `maxlevel` = 61, `DamageModifier` = 4.37 WHERE `entry` = 104978;
UPDATE `creature_template` SET `minlevel` = 61, `maxlevel` = 61, `DamageModifier` = 11.14 WHERE `entry` = 204978;

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (104978, 204978);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT `CreatureID` + `o`.`offset`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`
FROM `creature_template_model` JOIN (SELECT 100000 AS `offset` UNION ALL SELECT 200000) AS `o`
WHERE `CreatureID` = 4978;

DELETE FROM `creature_template_addon` WHERE `entry` IN (104978, 204978);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
SELECT `entry` + `o`.`offset`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`
FROM `creature_template_addon` JOIN (SELECT 100000 AS `offset` UNION ALL SELECT 200000) AS `o`
WHERE `entry` = 4978;

DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (104978, 204978);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`)
SELECT `CreatureID` + `o`.`offset`, `Index`, `Spell`, `VerifiedBuild`
FROM `creature_template_spell` JOIN (SELECT 100000 AS `offset` UNION ALL SELECT 200000) AS `o`
WHERE `CreatureID` = 4978;

UPDATE `creature_template` SET `difficulty_entry_1` = 104978, `difficulty_entry_2` = 204978 WHERE `entry` = 4978;
