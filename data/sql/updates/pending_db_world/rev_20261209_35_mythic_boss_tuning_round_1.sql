-- Mythic tuning round 1: boss abilities from the tuning sheet.
-- Mythic takes the asked factor. Heroic takes the same factor where it casts its own SpellDifficulty variant,
-- otherwise Mythic / 1.3. Normal keeps the Mythic ratio of ability to auto-hit, bounded to 1 .. the Mythic factor.
-- Manastorm keeps the factor it had.
DELETE FROM `coa_dungeon_creature_damage` WHERE (`entry`, `spell_id`) IN ((1763, 147282), (1763, 374633), (1853, 15791), (1853, 2100393), (1853, 2100394), (3669, 17330), (3669, 2102603), (3669, 2102604), (3670, 150216), (3670, 377567), (3671, 2102603), (3671, 2102604), (3673, 2102603), (3673, 2102604), (3673, 2102616), (3673, 2102617), (3674, 148323), (3674, 375674), (3976, 156587), (3976, 383938), (3977, 151550), (3977, 378901), (4274, 149194), (4274, 376545), (4275, 2102676), (4275, 2102677), (4421, 2102503), (4421, 2102504), (4428, 2102543), (4428, 2102544), (4542, 2100701), (4542, 2100702), (4543, 154539), (4543, 381890), (4543, 2102543), (4543, 2102544), (4831, 150504), (4831, 377855), (4832, 2102721), (4832, 2102722), (4832, 2102725), (4832, 2102726), (4842, 2102709), (4842, 2102710), (4854, 150361), (4854, 377712), (4854, 2102709), (4854, 2102710), (5709, 12884), (5710, 12468), (5712, 12058), (5719, 12884), (5722, 12884), (5775, 150211), (5775, 377562), (5775, 2102637), (5775, 2102638), (5775, 2102639), (6168, 151601), (6168, 378952), (6235, 15605), (6487, 2100693), (6487, 2100694), (6910, 2100079), (6910, 2100080), (6910, 2101310), (6910, 2101311), (6910, 2102709), (6910, 2102710), (7079, 2102616), (7079, 2102617), (7271, 2090112), (7271, 2090113), (7271, 2090114), (7271, 2102542), (7271, 2102543), (7271, 2102544), (7273, 11131), (7273, 11836), (7275, 15537), (7291, 145425), (7291, 165107), (7291, 372776), (7291, 392458), (7354, 2102543), (7354, 2102544), (7355, 983062), (7357, 154535), (7357, 381886), (7358, 157599), (7358, 157600), (7358, 384950), (7358, 384951), (7604, 12170), (7604, 154239), (7604, 381590), (7795, 2102543), (7795, 2102544), (8127, 2100078), (8127, 2100079), (8127, 2100080), (8929, 10894), (8929, 10934), (8983, 15605), (8983, 2102709), (8983, 2102710), (9016, 13880), (9016, 350099), (9017, 13899), (9017, 13900), (9019, 11831), (9019, 153900), (9019, 381251), (9024, 15095), (9024, 15616), (9025, 13728), (9025, 13729), (9025, 155797), (9025, 383148), (9038, 12674), (9038, 15244), (9041, 12674), (9041, 12675), (9217, 2100073), (9217, 2100074), (9217, 2100075), (9237, 15615), (9237, 157684), (9237, 385035), (9319, 15615), (9319, 157684), (9319, 385035), (9499, 2102543), (9499, 2102544), (9502, 17203), (9537, 9573), (9537, 26211), (9816, 13376), (10263, 15548), (10263, 16046), (10263, 157617), (10263, 384968), (10263, 2102825), (10263, 2102826), (10263, 2102827), (10363, 2100016), (10363, 2100017), (10363, 2102501), (10436, 16565), (10436, 92431), (10436, 816867), (10438, 17503), (10439, 92578), (10440, 17393), (10505, 2100033), (10505, 2100034), (10508, 18099), (10508, 2100008), (10508, 2100009), (10508, 2100367), (10508, 2100368), (10516, 14907), (10558, 158169), (10558, 385520), (10809, 14331), (10811, 17293), (10811, 17366), (10812, 17281), (10812, 17284), (10812, 17286), (10812, 17287), (10812, 92573), (10813, 17287), (10813, 17399), (10813, 92573), (10917, 14517), (10917, 17149), (10917, 156586), (10917, 383937), (10997, 15615), (10997, 157684), (10997, 385035), (11054, 17353), (11082, 15618), (11261, 92625), (11486, 22920), (11486, 2100048), (11486, 2100049), (11486, 2100050), (11487, 17146), (11487, 2100199), (11487, 2100200), (11487, 2100240), (11487, 2100241), (11488, 22940), (11488, 2100049), (11488, 2100050), (11490, 2100057), (11490, 2100058), (11490, 2100059), (11517, 2102503), (11517, 2102504), (11519, 2818), (11519, 144887), (11519, 372238), (12201, 21832), (12201, 163901), (12201, 391252), (12225, 21793), (12225, 154816), (12225, 163876), (12225, 382167), (12225, 391227), (12258, 158045), (12258, 182573), (12258, 385396), (12258, 409924), (12902, 2102704), (12902, 2102705), (12902, 2102706), (12902, 2102709), (12902, 2102710), (13280, 22419), (13282, 2100914), (13596, 15976), (13596, 158045), (13596, 385396), (14324, 13745), (14324, 17194), (14324, 157600), (14324, 384951), (14349, 16046), (14349, 22713), (14354, 14145), (14506, 17146), (14506, 2101309), (14506, 2101310), (14506, 2101311), (14693, 157600), (14693, 384951), (39665, 5011008), (9780720, 17353));
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(1763, 147282, 2, 3.5559, 'Gilnid: Molten Metal x3.56'),
(1763, 374633, 4, 3.5559, 'Gilnid: Molten Metal x3.56'),
(1853, 15791, 4, 8.0, 'Darkmaster Gandling: Arcane Missiles x8'),
(1853, 15791, 2, 6.1538, 'Darkmaster Gandling: Arcane Missiles x6.15'),
(1853, 15791, 1, 1.0327, 'Darkmaster Gandling: Arcane Missiles x1.03'),
(1853, 2100393, 2, 2.4, 'Darkmaster Gandling: Immolate x2.4'),
(1853, 2100394, 4, 2.4, 'Darkmaster Gandling: Immolate x2.4'),
(3669, 17330, 4, 9.6, 'Lord Cobrahn: Poison x9.6'),
(3669, 17330, 2, 7.3846, 'Lord Cobrahn: Poison x7.38'),
(3669, 2102603, 2, 4.8, 'Lord Cobrahn: Lightning Bolt x4.8'),
(3669, 2102604, 4, 4.8, 'Lord Cobrahn: Lightning Bolt x4.8'),
(3670, 150216, 2, 12.1129, 'Lord Pythas: Thunderclap x12.1'),
(3670, 377567, 4, 12.1129, 'Lord Pythas: Thunderclap x12.1'),
(3671, 2102603, 2, 3.6203, 'Lady Anacondra: Lightning Bolt x3.62'),
(3671, 2102604, 4, 3.6203, 'Lady Anacondra: Lightning Bolt x3.62'),
(3673, 2102603, 2, 3.4982, 'Lord Serpentis: Lightning Bolt x3.5'),
(3673, 2102604, 4, 3.4982, 'Lord Serpentis: Lightning Bolt x3.5'),
(3673, 2102616, 2, 3.4929, 'Lord Serpentis: Poison Bolt Storm x3.49'),
(3673, 2102617, 4, 3.4929, 'Lord Serpentis: Poison Bolt Storm x3.49'),
(3674, 148323, 2, 9.4806, 'Skum: Chained Bolt x9.48'),
(3674, 375674, 4, 9.4806, 'Skum: Chained Bolt x9.48'),
(3976, 156587, 2, 11.1773, 'Scarlet Commander Mograine: Crusader Strike x11.2'),
(3976, 383938, 4, 11.1773, 'Scarlet Commander Mograine: Crusader Strike x11.2'),
(3977, 151550, 2, 2.4409, 'High Inquisitor Whitemane: Holy Smite x2.44'),
(3977, 378901, 4, 2.4409, 'High Inquisitor Whitemane: Holy Smite x2.44'),
(4274, 149194, 2, 2.4, 'Fenrus the Devourer: Toxic Saliva x2.4'),
(4274, 376545, 4, 2.4, 'Fenrus the Devourer: Toxic Saliva x2.4'),
(4275, 2102676, 2, 2.04, 'Archmage Arugal: Wrath of Arugal x2.04'),
(4275, 2102677, 4, 2.04, 'Archmage Arugal: Wrath of Arugal x2.04'),
(4421, 2102503, 2, 2.4311, 'Charlga Razorflank: Chain Lightning x2.43'),
(4421, 2102504, 4, 2.4311, 'Charlga Razorflank: Chain Lightning x2.43'),
(4428, 2102543, 2, 3.6253, 'Death Speaker Jargba: Shadow Bolt x3.63'),
(4428, 2102544, 4, 3.6253, 'Death Speaker Jargba: Shadow Bolt x3.63'),
(4542, 2100701, 2, 3.5873, 'High Inquisitor Fairbanks: Very Holy Fire x3.59'),
(4542, 2100702, 4, 3.5873, 'High Inquisitor Fairbanks: Very Holy Fire x3.59'),
(4543, 154539, 2, 6.4093, 'Bloodmage Thalnos: Fire Nova x6.41'),
(4543, 381890, 4, 6.4093, 'Bloodmage Thalnos: Fire Nova x6.41'),
(4543, 2102543, 2, 3.6, 'Bloodmage Thalnos: Shadow Bolt x3.6'),
(4543, 2102544, 4, 3.6, 'Bloodmage Thalnos: Shadow Bolt x3.6'),
(4831, 150504, 2, 4.8, 'Lady Sarevess: Forked Lightning x4.8'),
(4831, 377855, 4, 4.8, 'Lady Sarevess: Forked Lightning x4.8'),
(4832, 2102721, 2, 2.4, 'Twilight Lord Kelris: Mind Blast x2.4'),
(4832, 2102722, 4, 2.4, 'Twilight Lord Kelris: Mind Blast x2.4'),
(4832, 2102725, 2, 1.5, 'Twilight Lord Kelris: Shadow Word: Pain x1.5'),
(4832, 2102726, 4, 1.5, 'Twilight Lord Kelris: Shadow Word: Pain x1.5'),
(4842, 2102709, 2, 3.6248, 'Earthcaller Halmgar: Lightning Bolt x3.62'),
(4842, 2102710, 4, 3.6248, 'Earthcaller Halmgar: Lightning Bolt x3.62'),
(4854, 150361, 2, 3.6779, 'Grimlok: Chain Bolt x3.68'),
(4854, 377712, 4, 3.6779, 'Grimlok: Chain Bolt x3.68'),
(4854, 2102709, 2, 3.5706, 'Grimlok: Lightning Bolt x3.57'),
(4854, 2102710, 4, 3.5706, 'Grimlok: Lightning Bolt x3.57'),
(5709, 12884, 4, 3.7984, 'Shade of Eranikus: Acid Breath x3.8'),
(5709, 12884, 2, 2.9218, 'Shade of Eranikus: Acid Breath x2.92'),
(5710, 12468, 4, 3.9137, 'Jammal''an the Prophet: Flamestrike x3.91'),
(5710, 12468, 2, 3.0106, 'Jammal''an the Prophet: Flamestrike x3.01'),
(5712, 12058, 4, 9.7914, 'Zolo: Chain Lightning x9.79'),
(5712, 12058, 2, 7.5318, 'Zolo: Chain Lightning x7.53'),
(5719, 12884, 4, 3.7984, 'Morphaz: Acid Breath x3.8'),
(5719, 12884, 2, 2.9218, 'Morphaz: Acid Breath x2.92'),
(5722, 12884, 4, 3.7984, 'Hazzas: Acid Breath x3.8'),
(5722, 12884, 2, 2.9218, 'Hazzas: Acid Breath x2.92'),
(5775, 150211, 2, 7.2241, 'Verdan the Everliving: Grasping Vines x7.22'),
(5775, 377562, 4, 7.2241, 'Verdan the Everliving: Grasping Vines x7.22'),
(5775, 2102637, 1, 1.231, 'Verdan the Everliving: Acid Spray x1.23'),
(5775, 2102638, 2, 2.3087, 'Verdan the Everliving: Acid Spray x2.31'),
(5775, 2102639, 4, 2.3087, 'Verdan the Everliving: Acid Spray x2.31'),
(6168, 151601, 2, 3.6212, 'Roogug: Lightning Bolt x3.62'),
(6168, 378952, 4, 3.6212, 'Roogug: Lightning Bolt x3.62'),
(6235, 15605, 4, 3.8687, 'Electrocutioner 6000: Shock x3.87'),
(6235, 15605, 2, 2.9759, 'Electrocutioner 6000: Shock x2.98'),
(6487, 2100693, 2, 5.0851, 'Arcanist Doan: Arcanist''s Explosion x5.09'),
(6487, 2100694, 4, 5.0851, 'Arcanist Doan: Arcanist''s Explosion x5.09'),
(6910, 2100079, 2, 1.772, 'Revelosh: Chain Lightning x1.77'),
(6910, 2100080, 4, 1.772, 'Revelosh: Chain Lightning x1.77'),
(6910, 2101310, 2, 3.7839, 'Revelosh: Lightning Shield x3.78'),
(6910, 2101311, 4, 3.7839, 'Revelosh: Lightning Shield x3.78'),
(6910, 2102709, 2, 3.6, 'Revelosh: Lightning Bolt x3.6'),
(6910, 2102710, 4, 3.6, 'Revelosh: Lightning Bolt x3.6'),
(7079, 2102616, 2, 4.8087, 'Viscous Fallout: Poison Bolt Storm x4.81'),
(7079, 2102617, 4, 4.8087, 'Viscous Fallout: Poison Bolt Storm x4.81'),
(7271, 2090112, 1, 2.138, 'Witch Doctor Zum''rah: Shadow Bolt Volley x2.14'),
(7271, 2090113, 2, 2.4, 'Witch Doctor Zum''rah: Shadow Bolt Volley x2.4'),
(7271, 2090114, 4, 2.4, 'Witch Doctor Zum''rah: Shadow Bolt Volley x2.4'),
(7271, 2102542, 1, 1.052, 'Witch Doctor Zum''rah: Shadow Bolt x1.05'),
(7271, 2102543, 2, 4.8, 'Witch Doctor Zum''rah: Shadow Bolt x4.8'),
(7271, 2102544, 4, 4.8, 'Witch Doctor Zum''rah: Shadow Bolt x4.8'),
(7273, 11131, 4, 4.1818, 'Gahz''rilla: Icicle x4.18'),
(7273, 11131, 2, 3.2168, 'Gahz''rilla: Icicle x3.22'),
(7273, 11836, 4, 6.5593, 'Gahz''rilla: Freeze Solid x6.56'),
(7273, 11836, 2, 5.0456, 'Gahz''rilla: Freeze Solid x5.05'),
(7275, 15537, 4, 4.8, 'Shadowpriest Sezz''ziz: Shadow Bolt x4.8'),
(7275, 15537, 2, 3.6923, 'Shadowpriest Sezz''ziz: Shadow Bolt x3.69'),
(7291, 145425, 2, 2.3482, 'Galgann Firehammer: Flame Lash x2.35'),
(7291, 165107, 2, 2.1711, 'Galgann Firehammer: Flame Shock x2.17'),
(7291, 372776, 4, 2.3482, 'Galgann Firehammer: Flame Lash x2.35'),
(7291, 392458, 4, 2.1711, 'Galgann Firehammer: Flame Shock x2.17'),
(7354, 2102543, 2, 3.6025, 'Ragglesnout: Shadow Bolt x3.6'),
(7354, 2102544, 4, 3.6025, 'Ragglesnout: Shadow Bolt x3.6'),
(7355, 983062, 4, 3.1418, 'Tuten''kash: Spiderbite x3.14'),
(7355, 983062, 2, 2.4168, 'Tuten''kash: Spiderbite x2.42'),
(7355, 983062, 1, 1.5337, 'Tuten''kash: Spiderbite x1.53'),
(7357, 154535, 2, 3.6585, 'Mordresh Fire Eye: Fireball x3.66'),
(7357, 381886, 4, 3.6585, 'Mordresh Fire Eye: Fireball x3.66'),
(7358, 157599, 2, 2.4401, 'Amnennar the Coldbringer: Frostbolt x2.44'),
(7358, 157600, 2, 2.4443, 'Amnennar the Coldbringer: Frost Nova x2.44'),
(7358, 384950, 4, 2.4401, 'Amnennar the Coldbringer: Frostbolt x2.44'),
(7358, 384951, 4, 2.4443, 'Amnennar the Coldbringer: Frost Nova x2.44'),
(7604, 12170, 1, 1.0144, 'Sergeant Bly: Revenge x1.01'),
(7604, 154239, 2, 3.6, 'Sergeant Bly: Revenge x3.6'),
(7604, 381590, 4, 3.6, 'Sergeant Bly: Revenge x3.6'),
(7795, 2102543, 2, 5.9308, 'Hydromancer Velratha: Shadow Bolt x5.93'),
(7795, 2102544, 4, 5.9308, 'Hydromancer Velratha: Shadow Bolt x5.93'),
(8127, 2100078, 1, 1.4991, 'Antu''sul: Chain Lightning x1.5'),
(8127, 2100079, 2, 4.224, 'Antu''sul: Chain Lightning x4.22'),
(8127, 2100080, 4, 4.224, 'Antu''sul: Chain Lightning x4.22'),
(8929, 10894, 4, 4.8, 'Princess Moira Bronzebeard: Shadow Word: Pain x4.8'),
(8929, 10894, 2, 3.6923, 'Princess Moira Bronzebeard: Shadow Word: Pain x3.69'),
(8929, 10934, 4, 5.8965, 'Princess Moira Bronzebeard: Smite x5.9'),
(8929, 10934, 2, 4.5358, 'Princess Moira Bronzebeard: Smite x4.54'),
(8983, 15605, 4, 3.4618, 'Golem Lord Argelmach: Shock x3.46'),
(8983, 15605, 2, 2.6629, 'Golem Lord Argelmach: Shock x2.66'),
(8983, 2102709, 2, 2.324, 'Golem Lord Argelmach: Lightning Bolt x2.32'),
(8983, 2102710, 4, 2.324, 'Golem Lord Argelmach: Lightning Bolt x2.32'),
(9016, 13880, 2, 12.0, 'Bael''Gar: Magma Splash x12'),
(9016, 13880, 1, 2.4086, 'Bael''Gar: Magma Splash x2.41'),
(9016, 350099, 4, 12.0, 'Bael''Gar: Magma Splash x12'),
(9017, 13899, 4, 1.6075, 'Lord Incendius: Fire Storm x1.61'),
(9017, 13899, 2, 1.2365, 'Lord Incendius: Fire Storm x1.24'),
(9017, 13900, 4, 3.3055, 'Lord Incendius: Fiery Burst x3.31'),
(9017, 13900, 2, 2.5427, 'Lord Incendius: Fiery Burst x2.54'),
(9019, 11831, 1, 1.0663, 'Emperor Dagran Thaurissan: Frost Nova x1.07'),
(9019, 153900, 2, 17.2667, 'Emperor Dagran Thaurissan: Frost Nova x17.3'),
(9019, 381251, 4, 17.2667, 'Emperor Dagran Thaurissan: Frost Nova x17.3'),
(9024, 15095, 4, 3.0842, 'Pyromancer Loregrain: Molten Blast x3.08'),
(9024, 15095, 2, 2.3725, 'Pyromancer Loregrain: Molten Blast x2.37'),
(9024, 15616, 4, 2.6854, 'Pyromancer Loregrain: Flame Shock x2.69'),
(9024, 15616, 2, 2.0657, 'Pyromancer Loregrain: Flame Shock x2.07'),
(9025, 13728, 1, 1.21, 'Lord Roccor: Earth Shock x1.21'),
(9025, 13729, 4, 4.995, 'Lord Roccor: Flame Shock x4.99'),
(9025, 13729, 2, 3.8423, 'Lord Roccor: Flame Shock x3.84'),
(9025, 155797, 2, 3.6583, 'Lord Roccor: Earth Shock x3.66'),
(9025, 383148, 4, 3.6583, 'Lord Roccor: Earth Shock x3.66'),
(9038, 12674, 4, 6.1139, 'Seeth''rel: Frost Nova x6.11'),
(9038, 12674, 2, 4.703, 'Seeth''rel: Frost Nova x4.7'),
(9038, 15244, 4, 6.0, 'Seeth''rel: Cone of Cold x6'),
(9038, 15244, 2, 4.6154, 'Seeth''rel: Cone of Cold x4.62'),
(9041, 12674, 4, 4.8911, 'Warder Stilgiss: Frost Nova x4.89'),
(9041, 12674, 2, 3.7624, 'Warder Stilgiss: Frost Nova x3.76'),
(9041, 12675, 4, 3.8861, 'Warder Stilgiss: Frostbolt x3.89'),
(9041, 12675, 2, 2.9893, 'Warder Stilgiss: Frostbolt x2.99'),
(9217, 2100073, 1, 1.2965, 'Wizz''Magg the Magus: Arcane Bolt x1.3'),
(9217, 2100074, 2, 3.6, 'Wizz''Magg the Magus: Arcane Bolt x3.6'),
(9217, 2100075, 4, 3.6, 'Wizz''Magg the Magus: Arcane Bolt x3.6'),
(9237, 15615, 1, 10.633, 'War Master Voone: Pummel x10.6'),
(9237, 157684, 2, 11.1096, 'War Master Voone: Pummel x11.1'),
(9237, 385035, 4, 11.1096, 'War Master Voone: Pummel x11.1'),
(9319, 15615, 1, 6.1552, 'Houndmaster Grebmar: Pummel x6.16'),
(9319, 157684, 2, 6.1724, 'Houndmaster Grebmar: Pummel x6.17'),
(9319, 385035, 4, 6.1724, 'Houndmaster Grebmar: Pummel x6.17'),
(9499, 2102543, 2, 3.4821, 'Plugger Spazzring: Shadow Bolt x3.48'),
(9499, 2102544, 4, 3.4821, 'Plugger Spazzring: Shadow Bolt x3.48'),
(9502, 17203, 4, 6.5797, 'Phalanx: Fireball Volley x6.58'),
(9502, 17203, 2, 5.0613, 'Phalanx: Fireball Volley x5.06'),
(9502, 17203, 1, 1.33, 'Phalanx: Fireball Volley x1.33'),
(9537, 9573, 4, 12.0, 'Hurley Blackbreath: Flame Breath x12'),
(9537, 9573, 2, 9.2308, 'Hurley Blackbreath: Flame Breath x9.23'),
(9537, 9573, 1, 2.0148, 'Hurley Blackbreath: Flame Breath x2.01'),
(9537, 26211, 4, 7.2, 'Hurley Blackbreath: Hamstring x7.2'),
(9537, 26211, 2, 5.5385, 'Hurley Blackbreath: Hamstring x5.54'),
(9537, 26211, 1, 1.2089, 'Hurley Blackbreath: Hamstring x1.21'),
(9816, 13376, 4, 9.6, 'Pyroguard Emberseer: Fire Shield x9.6'),
(9816, 13376, 2, 7.3846, 'Pyroguard Emberseer: Fire Shield x7.38'),
(10263, 15548, 1, 1.484, 'Xot''hot the Burning: Thunderclap x1.48'),
(10263, 16046, 4, 7.3374, 'Xot''hot the Burning: Blast Wave x7.34'),
(10263, 16046, 2, 5.6442, 'Xot''hot the Burning: Blast Wave x5.64'),
(10263, 157617, 2, 24.0, 'Xot''hot the Burning: Thunderclap x24'),
(10263, 384968, 4, 24.0, 'Xot''hot the Burning: Thunderclap x24'),
(10263, 2102825, 1, 1.3674, 'Xot''hot the Burning: Immolation x1.37'),
(10263, 2102826, 2, 4.8, 'Xot''hot the Burning: Immolation x4.8'),
(10263, 2102827, 4, 4.8, 'Xot''hot the Burning: Immolation x4.8'),
(10363, 2100016, 2, 2.4, 'General Drakkisath: Flamestrike x2.4'),
(10363, 2100017, 4, 2.4, 'General Drakkisath: Flamestrike x2.4'),
(10363, 2102501, 6, 0.5, 'General Drakkisath: Cleave x0.5'),
(10436, 16565, 2, 3.0, 'Baroness Anastari: Banshee Wail x3'),
(10436, 92431, 4, 3.0, 'Baroness Anastari: Banshee Wail x3'),
(10436, 816867, 4, 3.1238, 'Baroness Anastari: Curse of the Baroness x3.12'),
(10436, 816867, 2, 2.4029, 'Baroness Anastari: Curse of the Baroness x2.4'),
(10438, 17503, 4, 4.0289, 'Maleki the Pallid: Frostbolt x4.03'),
(10438, 17503, 2, 3.0992, 'Maleki the Pallid: Frostbolt x3.1'),
(10439, 92578, 4, 4.8, 'Ramstein the Gorger: Flesh Hook x4.8'),
(10439, 92578, 2, 3.6923, 'Ramstein the Gorger: Flesh Hook x3.69'),
(10439, 92578, 1, 4.777, 'Ramstein the Gorger: Flesh Hook x4.78'),
(10440, 17393, 4, 2.6734, 'Baron Rivendare: Shadow Bolt x2.67'),
(10440, 17393, 2, 2.0564, 'Baron Rivendare: Shadow Bolt x2.06'),
(10505, 2100033, 2, 2.4024, 'Instructor Malicia: Shadow Bolt x2.4'),
(10505, 2100034, 4, 2.4024, 'Instructor Malicia: Shadow Bolt x2.4'),
(10508, 18099, 4, 3.4799, 'Ras Frostwhisper: Chill Nova x3.48'),
(10508, 18099, 2, 2.6769, 'Ras Frostwhisper: Chill Nova x2.68'),
(10508, 2100008, 2, 2.25, 'Ras Frostwhisper: Frostbolt x2.25'),
(10508, 2100009, 4, 2.25, 'Ras Frostwhisper: Frostbolt x2.25'),
(10508, 2100367, 2, 2.25, 'Ras Frostwhisper: Frostbolt Volley x2.25'),
(10508, 2100368, 4, 2.25, 'Ras Frostwhisper: Frostbolt Volley x2.25'),
(10516, 14907, 4, 6.3202, 'The Unforgiven: Frost Nova x6.32'),
(10516, 14907, 2, 4.8617, 'The Unforgiven: Frost Nova x4.86'),
(10558, 158169, 2, 4.8, 'Hearthsinger Forresten: Shoot x4.8'),
(10558, 385520, 4, 4.8, 'Hearthsinger Forresten: Shoot x4.8'),
(10809, 14331, 4, 4.0, 'Stonespine: Vicious Rend x4'),
(10809, 14331, 2, 3.0769, 'Stonespine: Vicious Rend x3.08'),
(10811, 17293, 4, 1.6456, 'Archivist Galford: Burning Winds x1.65'),
(10811, 17293, 2, 1.2658, 'Archivist Galford: Burning Winds x1.27'),
(10811, 17366, 4, 3.2809, 'Archivist Galford: Fire Nova x3.28'),
(10811, 17366, 2, 2.5237, 'Archivist Galford: Fire Nova x2.52'),
(10812, 17281, 5, 4.8, 'Grand Crusader Dathrohan: Crusader Strike x4.8'),
(10812, 17281, 2, 3.6923, 'Grand Crusader Dathrohan: Crusader Strike x3.69'),
(10812, 17284, 5, 2.4, 'Grand Crusader Dathrohan: Holy Strike x2.4'),
(10812, 17284, 2, 1.8462, 'Grand Crusader Dathrohan: Holy Strike x1.85'),
(10812, 17286, 4, 81.1325, 'Grand Crusader Dathrohan: Crusader''s Hammer x81.1'),
(10812, 17286, 2, 62.4096, 'Grand Crusader Dathrohan: Crusader''s Hammer x62.4'),
(10812, 17286, 1, 17.3248, 'Grand Crusader Dathrohan: Crusader''s Hammer x17.3'),
(10812, 17287, 4, 2.4418, 'Grand Crusader Dathrohan: Mind Blast x2.44'),
(10812, 17287, 2, 1.8783, 'Grand Crusader Dathrohan: Mind Blast x1.88'),
(10812, 92573, 4, 2.4, 'Grand Crusader Dathrohan: Carrion Swarm x2.4'),
(10812, 92573, 2, 1.8462, 'Grand Crusader Dathrohan: Carrion Swarm x1.85'),
(10813, 17287, 4, 2.4418, 'Balnazzar: Mind Blast x2.44'),
(10813, 17287, 2, 1.8783, 'Balnazzar: Mind Blast x1.88'),
(10813, 17287, 1, 2.3974, 'Balnazzar: Mind Blast x2.4'),
(10813, 17399, 4, 3.6633, 'Balnazzar: Shadow Shock x3.66'),
(10813, 17399, 2, 2.818, 'Balnazzar: Shadow Shock x2.82'),
(10813, 17399, 1, 3.5965, 'Balnazzar: Shadow Shock x3.6'),
(10813, 92573, 5, 2.4, 'Balnazzar: Carrion Swarm x2.4'),
(10813, 92573, 2, 1.8462, 'Balnazzar: Carrion Swarm x1.85'),
(10917, 14517, 1, 1.7272, 'Aurius: Crusader Strike x1.73'),
(10917, 17149, 4, 12.0, 'Aurius: Exorcism x12'),
(10917, 17149, 2, 9.2308, 'Aurius: Exorcism x9.23'),
(10917, 156586, 2, 4.8, 'Aurius: Crusader Strike x4.8'),
(10917, 383937, 4, 4.8, 'Aurius: Crusader Strike x4.8'),
(10997, 15615, 1, 7.4077, 'Cannon Master Willey: Pummel x7.41'),
(10997, 157684, 2, 7.4077, 'Cannon Master Willey: Pummel x7.41'),
(10997, 385035, 4, 7.4077, 'Cannon Master Willey: Pummel x7.41'),
(11054, 17353, 4, 3.0, 'Crimson Rifleman: Shoot x3'),
(11054, 17353, 2, 2.3077, 'Crimson Rifleman: Shoot x2.31'),
(11082, 15618, 4, 6.8925, 'Stratholme Courier: Snap Kick x6.89'),
(11082, 15618, 2, 5.3019, 'Stratholme Courier: Snap Kick x5.3'),
(11261, 92625, 4, 4.9355, 'Doctor Theolen Krastinov: Krastinov''s Acid Brew x4.94'),
(11261, 92625, 2, 3.7965, 'Doctor Theolen Krastinov: Krastinov''s Acid Brew x3.8'),
(11261, 92625, 1, 4.2087, 'Doctor Theolen Krastinov: Krastinov''s Acid Brew x4.21'),
(11486, 22920, 4, 3.5191, 'Prince Tortheldrin: Arcane Blast x3.52'),
(11486, 22920, 2, 2.707, 'Prince Tortheldrin: Arcane Blast x2.71'),
(11486, 2100048, 1, 2.2766, 'Prince Tortheldrin: Arcane Shock x2.28'),
(11486, 2100049, 2, 3.6674, 'Prince Tortheldrin: Arcane Shock x3.67'),
(11486, 2100050, 4, 3.6674, 'Prince Tortheldrin: Arcane Shock x3.67'),
(11487, 17146, 4, 1.4968, 'Magister Kalendris: Shadow Word: Pain x1.5'),
(11487, 17146, 2, 1.1514, 'Magister Kalendris: Shadow Word: Pain x1.15'),
(11487, 2100199, 2, 1.352, 'Magister Kalendris: Mind Blast x3'),
(11487, 2100199, 8, 0.45, 'Manastorm keeps its factor'),
(11487, 2100200, 4, 1.7276, 'Magister Kalendris: Mind Blast x3'),
(11487, 2100200, 8, 0.575, 'Manastorm keeps its factor'),
(11487, 2100240, 2, 1.1044, 'Magister Kalendris: Mind Flay x3.28'),
(11487, 2100240, 8, 0.337, 'Manastorm keeps its factor'),
(11487, 2100241, 4, 2.0547, 'Magister Kalendris: Mind Flay x3.28'),
(11487, 2100241, 8, 0.627, 'Manastorm keeps its factor'),
(11488, 22940, 4, 11.2019, 'Illyanna Ravenoak: Arcane Blast x11.2'),
(11488, 22940, 2, 8.6168, 'Illyanna Ravenoak: Arcane Blast x8.62'),
(11488, 22940, 1, 1.869, 'Illyanna Ravenoak: Arcane Blast x1.87'),
(11488, 2100049, 2, 2.3216, 'Illyanna Ravenoak: Arcane Shock x2.32'),
(11488, 2100050, 4, 2.3216, 'Illyanna Ravenoak: Arcane Shock x2.32'),
(11490, 2100057, 1, 2.0387, 'Zevrim Thornhoof: Shadow Shock x2.04'),
(11490, 2100058, 2, 3.6, 'Zevrim Thornhoof: Shadow Shock x3.6'),
(11490, 2100059, 4, 3.6, 'Zevrim Thornhoof: Shadow Shock x3.6'),
(11517, 2102503, 2, 2.4, 'Oggleflint: Chain Lightning x2.4'),
(11517, 2102504, 4, 2.4, 'Oggleflint: Chain Lightning x2.4'),
(11519, 2818, 1, 2.9326, 'Bazzalan: Deadly Poison x2.93'),
(11519, 144887, 2, 465.8385, 'Bazzalan: Deadly Poison x466'),
(11519, 372238, 4, 465.8385, 'Bazzalan: Deadly Poison x466'),
(12201, 21832, 1, 4.8, 'Princess Theradras: Boulder x4.8'),
(12201, 163901, 2, 4.8, 'Princess Theradras: Boulder x4.8'),
(12201, 391252, 4, 4.8, 'Princess Theradras: Boulder x4.8'),
(12225, 21793, 4, 2.639, 'Celebras the Cursed: Twisted Tranquility x2.64'),
(12225, 21793, 2, 2.03, 'Celebras the Cursed: Twisted Tranquility x2.03'),
(12225, 154816, 2, 18.0, 'Celebras the Cursed: Entangling Roots x18'),
(12225, 163876, 2, 4.7977, 'Celebras the Cursed: Wrath x4.8'),
(12225, 382167, 4, 18.0, 'Celebras the Cursed: Entangling Roots x18'),
(12225, 391227, 4, 4.7977, 'Celebras the Cursed: Wrath x4.8'),
(12258, 158045, 2, 1.625, 'Razorlash: Puncture x1.62'),
(12258, 182573, 2, 0.65, 'Razorlash: Cleave x0.65'),
(12258, 385396, 4, 1.625, 'Razorlash: Puncture x1.62'),
(12258, 409924, 4, 0.65, 'Razorlash: Cleave x0.65'),
(12902, 2102704, 1, 1.8371, 'Lorgus Jett: Lightning Shield x1.84'),
(12902, 2102705, 2, 5.7014, 'Lorgus Jett: Lightning Shield x5.7'),
(12902, 2102706, 4, 5.7014, 'Lorgus Jett: Lightning Shield x5.7'),
(12902, 2102709, 2, 6.3943, 'Lorgus Jett: Lightning Bolt x6.39'),
(12902, 2102710, 4, 6.3943, 'Lorgus Jett: Lightning Bolt x6.39'),
(13280, 22419, 4, 18.2278, 'Hydrospawn: Riptide x18.2'),
(13280, 22419, 2, 14.0214, 'Hydrospawn: Riptide x14'),
(13280, 22419, 1, 2.9334, 'Hydrospawn: Riptide x2.93'),
(13282, 2100914, 4, 6.188, 'Noxxion: Toxic Volley x6.19'),
(13282, 2100914, 2, 4.76, 'Noxxion: Toxic Volley x4.76'),
(13596, 15976, 1, 1.5555, 'Rotgrip: Puncture x1.56'),
(13596, 158045, 2, 4.6667, 'Rotgrip: Puncture x4.67'),
(13596, 385396, 4, 4.6667, 'Rotgrip: Puncture x4.67'),
(14324, 13745, 4, 3.3488, 'Cho''Rush the Observer: Arcane Explosion x3.35'),
(14324, 13745, 2, 2.576, 'Cho''Rush the Observer: Arcane Explosion x2.58'),
(14324, 17194, 4, 3.6638, 'Cho''Rush the Observer: Mind Blast x3.66'),
(14324, 17194, 2, 2.8183, 'Cho''Rush the Observer: Mind Blast x2.82'),
(14324, 157600, 2, 3.6643, 'Cho''Rush the Observer: Frost Nova x3.66'),
(14324, 384951, 4, 3.6643, 'Cho''Rush the Observer: Frost Nova x3.66'),
(14349, 16046, 4, 3.0573, 'Pimgib: Blast Wave x3.06'),
(14349, 16046, 2, 2.3517, 'Pimgib: Blast Wave x2.35'),
(14349, 22713, 4, 6.0095, 'Pimgib: Flame Buffet x6.01'),
(14349, 22713, 2, 4.6227, 'Pimgib: Flame Buffet x4.62'),
(14354, 14145, 4, 3.2088, 'Pusillin: Fire Blast x3.21'),
(14354, 14145, 2, 2.4683, 'Pusillin: Fire Blast x2.47'),
(14506, 17146, 4, 1.3172, 'Lord Hel''nurath: Shadow Word: Pain x1.32'),
(14506, 17146, 2, 1.0132, 'Lord Hel''nurath: Shadow Word: Pain x1.01'),
(14506, 17146, 1, 1.3125, 'Lord Hel''nurath: Shadow Word: Pain x1.31'),
(14506, 2101309, 1, 2.3914, 'Lord Hel''nurath: Lightning Shield x2.39'),
(14506, 2101310, 2, 2.3914, 'Lord Hel''nurath: Lightning Shield x2.39'),
(14506, 2101311, 4, 2.3914, 'Lord Hel''nurath: Lightning Shield x2.39'),
(14693, 157600, 2, 2.4443, 'Scorn: Frost Nova x2.44'),
(14693, 384951, 4, 2.4443, 'Scorn: Frost Nova x2.44'),
(39665, 5011008, 5, 1.8, 'Rom''ogg Bonecrusher: Wounding Strike x1.8'),
(39665, 5011008, 2, 1.3846, 'Rom''ogg Bonecrusher: Wounding Strike x1.38'),
(9780720, 17353, 4, 3.0, 'Crimson Rifleman: Shoot x3'),
(9780720, 17353, 2, 2.3077, 'Crimson Rifleman: Shoot x2.31');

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
UPDATE `creature_template` SET `DamageModifier` = 14.28 WHERE `entry` = 262988; -- Vol'zeen Heroic auto-hit x10
UPDATE `creature_template` SET `DamageModifier` = 35.68 WHERE `entry` = 362988; -- Vol'zeen Mythic auto-hit x10
UPDATE `creature_template` SET `DamageModifier` = 18.683 WHERE `entry` = 103872; -- Captain Midwinter Heroic auto-hit x0.824
UPDATE `creature_template` SET `DamageModifier` = 44.052 WHERE `entry` = 203872; -- Captain Midwinter Mythic auto-hit x0.824
UPDATE `creature_template` SET `DamageModifier` = 11.807 WHERE `entry` = 100644; -- Rhahk'Zor Heroic auto-hit x0.683
UPDATE `creature_template` SET `DamageModifier` = 25.403 WHERE `entry` = 200644; -- Rhahk'Zor Mythic auto-hit x0.683
UPDATE `creature_template` SET `DamageModifier` = 11.961 WHERE `entry` = 105775; -- Verdan the Everliving Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 25.776 WHERE `entry` = 205775; -- Verdan the Everliving Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 13.979 WHERE `entry` = 104421; -- Charlga Razorflank Heroic auto-hit x0.74
UPDATE `creature_template` SET `DamageModifier` = 47.58 WHERE `entry` = 204421; -- Charlga Razorflank Mythic auto-hit x0.74
UPDATE `creature_template` SET `DamageModifier` = 18.988 WHERE `entry` = 104422; -- Agathelos the Raging Heroic auto-hit x0.656
UPDATE `creature_template` SET `DamageModifier` = 44.776 WHERE `entry` = 204422; -- Agathelos the Raging Mythic auto-hit x0.656
UPDATE `creature_template` SET `DamageModifier` = 19.31 WHERE `entry` = 104424; -- Aggem Thorncurse Heroic auto-hit x0.708
UPDATE `creature_template` SET `DamageModifier` = 45.536 WHERE `entry` = 204424; -- Aggem Thorncurse Mythic auto-hit x0.708
UPDATE `creature_template` SET `DamageModifier` = 12.547 WHERE `entry` = 104425; -- Blind Hunter Heroic auto-hit x0.715
UPDATE `creature_template` SET `DamageModifier` = 42.772 WHERE `entry` = 204425; -- Blind Hunter Mythic auto-hit x0.715
UPDATE `creature_template` SET `DamageModifier` = 14.346 WHERE `entry` = 104428; -- Death Speaker Jargba Heroic auto-hit x0.759
UPDATE `creature_template` SET `DamageModifier` = 48.829 WHERE `entry` = 204428; -- Death Speaker Jargba Mythic auto-hit x0.759
UPDATE `creature_template` SET `DamageModifier` = 13.112 WHERE `entry` = 104842; -- Earthcaller Halmgar Heroic auto-hit x0.694
UPDATE `creature_template` SET `DamageModifier` = 44.628 WHERE `entry` = 204842; -- Earthcaller Halmgar Mythic auto-hit x0.694
UPDATE `creature_template` SET `DamageModifier` = 13.245 WHERE `entry` = 106168; -- Roogug Heroic auto-hit x0.701
UPDATE `creature_template` SET `DamageModifier` = 45.082 WHERE `entry` = 206168; -- Roogug Mythic auto-hit x0.701
UPDATE `creature_template` SET `DamageModifier` = 14.552 WHERE `entry` = 108567; -- Glutton Heroic auto-hit x0.829
UPDATE `creature_template` SET `DamageModifier` = 31.382 WHERE `entry` = 208567; -- Glutton Mythic auto-hit x0.829
UPDATE `creature_template` SET `DamageModifier` = 16.821 WHERE `entry` = 107272; -- Theka the Martyr Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 39.663 WHERE `entry` = 207272; -- Theka the Martyr Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 21.699 WHERE `entry` = 107795; -- Hydromancer Velratha Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 59.994 WHERE `entry` = 207795; -- Hydromancer Velratha Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 7.729 WHERE `entry` = 109196; -- Highlord Omokk Heroic auto-hit x0.564
UPDATE `creature_template` SET `DamageModifier` = 26.27 WHERE `entry` = 209196; -- Highlord Omokk Mythic auto-hit x0.564
UPDATE `creature_template` SET `DamageModifier` = 11.952 WHERE `entry` = 109217; -- Wizz'Magg the Magus Heroic auto-hit x0.691
UPDATE `creature_template` SET `DamageModifier` = 45.423 WHERE `entry` = 209217; -- Wizz'Magg the Magus Mythic auto-hit x0.691
UPDATE `creature_template` SET `DamageModifier` = 12.555 WHERE `entry` = 109218; -- Razmorg the Decapitator Heroic auto-hit x0.768
UPDATE `creature_template` SET `DamageModifier` = 42.667 WHERE `entry` = 209218; -- Razmorg the Decapitator Mythic auto-hit x0.768
UPDATE `creature_template` SET `DamageModifier` = 13.887 WHERE `entry` = 109219; -- Chop'gog the Butcher Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 47.196 WHERE `entry` = 209219; -- Chop'gog the Butcher Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 19.305 WHERE `entry` = 109236; -- Shadow Hunter Vosh'gajin Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 73.458 WHERE `entry` = 209236; -- Shadow Hunter Vosh'gajin Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 7.398 WHERE `entry` = 109237; -- War Master Voone Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 45.801 WHERE `entry` = 209237; -- War Master Voone Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 12.593 WHERE `entry` = 109568; -- Overlord Wyrmthalak Heroic auto-hit x0.603
UPDATE `creature_template` SET `DamageModifier` = 43.929 WHERE `entry` = 209568; -- Overlord Wyrmthalak Mythic auto-hit x0.603
UPDATE `creature_template` SET `DamageModifier` = 11.85 WHERE `entry` = 109596; -- Bannok Grimaxe Heroic auto-hit x0.703
UPDATE `creature_template` SET `DamageModifier` = 44.356 WHERE `entry` = 209596; -- Bannok Grimaxe Mythic auto-hit x0.703
UPDATE `creature_template` SET `DamageModifier` = 13.383 WHERE `entry` = 109736; -- Quartermaster Zigris Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 45.477 WHERE `entry` = 209736; -- Quartermaster Zigris Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 10.895 WHERE `entry` = 110263; -- Xot'hot the Burning Heroic auto-hit x0.802
UPDATE `creature_template` SET `DamageModifier` = 38.198 WHERE `entry` = 210263; -- Xot'hot the Burning Mythic auto-hit x0.802
UPDATE `creature_template` SET `DamageModifier` = 12.727 WHERE `entry` = 110363; -- General Drakkisath Heroic auto-hit x0.792
UPDATE `creature_template` SET `DamageModifier` = 48.455 WHERE `entry` = 210363; -- General Drakkisath Mythic auto-hit x0.792
UPDATE `creature_template` SET `DamageModifier` = 15.027 WHERE `entry` = 110376; -- Crystal Fang Heroic auto-hit x0.809
UPDATE `creature_template` SET `DamageModifier` = 57.164 WHERE `entry` = 210376; -- Crystal Fang Mythic auto-hit x0.809
UPDATE `creature_template` SET `DamageModifier` = 9.586 WHERE `entry` = 110429; -- Warchief Rend Blackhand Heroic auto-hit x0.653
UPDATE `creature_template` SET `DamageModifier` = 36.521 WHERE `entry` = 210429; -- Warchief Rend Blackhand Mythic auto-hit x0.653
UPDATE `creature_template` SET `DamageModifier` = 11.762 WHERE `entry` = 110430; -- The Beast Heroic auto-hit x0.732
UPDATE `creature_template` SET `DamageModifier` = 44.779 WHERE `entry` = 210430; -- The Beast Mythic auto-hit x0.732
UPDATE `creature_template` SET `DamageModifier` = 11.152 WHERE `entry` = 110509; -- Jed Runewatcher Heroic auto-hit x0.694
UPDATE `creature_template` SET `DamageModifier` = 42.455 WHERE `entry` = 210509; -- Jed Runewatcher Mythic auto-hit x0.694
UPDATE `creature_template` SET `DamageModifier` = 15.139 WHERE `entry` = 110596; -- Mother Smolderweb Heroic auto-hit x0.776
UPDATE `creature_template` SET `DamageModifier` = 55.478 WHERE `entry` = 210596; -- Mother Smolderweb Mythic auto-hit x0.776
UPDATE `creature_template` SET `DamageModifier` = 11.485 WHERE `entry` = 110899; -- Goraluk Anvilcrack Heroic auto-hit x0.715
UPDATE `creature_template` SET `DamageModifier` = 43.723 WHERE `entry` = 210899; -- Goraluk Anvilcrack Mythic auto-hit x0.715
UPDATE `creature_template` SET `DamageModifier` = 20.736 WHERE `entry` = 110436; -- Baroness Anastari Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 48.888 WHERE `entry` = 210436; -- Baroness Anastari Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 20.646 WHERE `entry` = 110437; -- Nerub'enkan Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 42.894 WHERE `entry` = 210437; -- Nerub'enkan Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 19.759 WHERE `entry` = 111501; -- King Gordok Heroic auto-hit x0.779
UPDATE `creature_template` SET `DamageModifier` = 41.504 WHERE `entry` = 211501; -- King Gordok Mythic auto-hit x0.779
UPDATE `creature_template` SET `DamageModifier` = 22.518 WHERE `entry` = 114321; -- Guard Fengus Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 47.304 WHERE `entry` = 214321; -- Guard Fengus Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 22.482 WHERE `entry` = 114322; -- Stomper Kreeg Heroic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 47.232 WHERE `entry` = 214322; -- Stomper Kreeg Mythic auto-hit x0.9
UPDATE `creature_template` SET `DamageModifier` = 15.471 WHERE `entry` = 111519; -- Bazzalan Heroic auto-hit x1.19
UPDATE `creature_template` SET `DamageModifier` = 33.33 WHERE `entry` = 211519; -- Bazzalan Mythic auto-hit x1.19
UPDATE `creature_template` SET `DamageModifier` = 52.68 WHERE `entry` = 111261; -- Doctor Theolen Krastinov Heroic auto-hit x3
UPDATE `creature_template` SET `DamageModifier` = 37.8 WHERE `entry` = 211261; -- Doctor Theolen Krastinov Mythic auto-hit x3
UPDATE `creature_template` SET `DamageModifier` = 21.53 WHERE `entry` = 114323; -- Guard Slip'kik Heroic auto-hit x0.85
UPDATE `creature_template` SET `DamageModifier` = 35.377 WHERE `entry` = 214323; -- Guard Slip'kik Mythic auto-hit x0.85
UPDATE `creature_template` SET `DamageModifier` = 15.564 WHERE `entry` = 139700; -- Beauty Heroic auto-hit x1.9
UPDATE `creature_template` SET `DamageModifier` = 33.463 WHERE `entry` = 239700; -- Beauty Mythic auto-hit x1.9
UPDATE `creature_template` SET `DamageModifier` = 14.926 WHERE `entry` = 113282; -- Noxxion Heroic auto-hit x0.85
UPDATE `creature_template` SET `DamageModifier` = 32.189 WHERE `entry` = 213282; -- Noxxion Mythic auto-hit x0.85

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
DROP TEMPORARY TABLE IF EXISTS `coa_tuning_copy`;
CREATE TEMPORARY TABLE `coa_tuning_copy` AS SELECT * FROM `creature_template` WHERE `entry` = 4978;
UPDATE `coa_tuning_copy` SET `entry` = `entry` + 100000;
INSERT INTO `creature_template` SELECT * FROM `coa_tuning_copy`
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`);
UPDATE `coa_tuning_copy` SET `entry` = `entry` + 100000;
INSERT INTO `creature_template` SELECT * FROM `coa_tuning_copy`
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`);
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
