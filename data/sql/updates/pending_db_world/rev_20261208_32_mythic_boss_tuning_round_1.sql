-- Mythic tuning round 1: boss abilities from the tuning sheet.
-- Mythic takes the asked factor. Heroic takes the same factor where it casts its own SpellDifficulty variant,
-- otherwise Mythic / 1.3. Normal keeps the Mythic ratio of ability to auto-hit, bounded to 1 .. the Mythic factor.
-- Manastorm keeps the factor it had.
DELETE FROM `coa_dungeon_creature_damage` WHERE (`entry`, `spell_id`) IN ((1763, 147282), (1763, 374633), (1853, 2100393), (1853, 2100394), (3669, 17330), (3669, 2102603), (3669, 2102604), (3670, 150216), (3670, 377567), (3671, 2102603), (3671, 2102604), (3673, 2102603), (3673, 2102604), (3673, 2102616), (3673, 2102617), (3674, 148323), (3674, 375674), (3976, 156587), (3976, 383938), (3977, 151550), (3977, 378901), (4274, 149194), (4274, 376545), (4275, 2102676), (4275, 2102677), (4421, 2102503), (4421, 2102504), (4428, 2102543), (4428, 2102544), (4542, 2100701), (4542, 2100702), (4543, 154539), (4543, 381890), (4543, 2102543), (4543, 2102544), (4842, 2102709), (4842, 2102710), (4854, 150361), (4854, 377712), (4854, 2102709), (4854, 2102710), (5709, 12884), (5710, 12468), (5712, 12058), (5719, 12884), (5722, 12884), (5775, 150211), (5775, 377562), (5775, 2102637), (5775, 2102638), (5775, 2102639), (6168, 151601), (6168, 378952), (6235, 15605), (6487, 2100693), (6487, 2100694), (6910, 2100079), (6910, 2100080), (6910, 2101310), (6910, 2101311), (6910, 2102709), (6910, 2102710), (7079, 2102616), (7079, 2102617), (7271, 2090112), (7271, 2090113), (7271, 2090114), (7271, 2102543), (7271, 2102544), (7273, 11131), (7273, 11836), (7275, 15537), (7291, 3356), (7291, 145425), (7291, 165107), (7291, 372776), (7291, 392458), (7354, 2102543), (7354, 2102544), (7355, 983062), (7357, 154535), (7357, 381886), (7358, 157599), (7358, 157600), (7358, 384950), (7358, 384951), (7604, 154239), (7604, 381590), (7795, 2102543), (7795, 2102544), (8127, 2100078), (8127, 2100079), (8127, 2100080), (8929, 10894), (8929, 10934), (8983, 15605), (8983, 2102709), (8983, 2102710), (9016, 13880), (9016, 13895), (9016, 350099), (9017, 13899), (9017, 13900), (9019, 11831), (9019, 153900), (9019, 381251), (9024, 15095), (9024, 15616), (9025, 13729), (9025, 155797), (9025, 383148), (9038, 12674), (9038, 15244), (9041, 12674), (9041, 12675), (9217, 2100073), (9217, 2100074), (9217, 2100075), (9237, 15615), (9237, 157684), (9237, 385035), (9319, 15615), (9319, 157684), (9319, 385035), (9499, 2102542), (9499, 2102543), (9499, 2102544), (9502, 17203), (9537, 9573), (9537, 26211), (9816, 13376), (10263, 15548), (10263, 16046), (10263, 157617), (10263, 384968), (10263, 2102825), (10263, 2102826), (10263, 2102827), (10363, 2100016), (10363, 2100017), (10436, 816867), (10438, 17503), (10439, 92578), (10440, 17393), (10505, 2100033), (10505, 2100034), (10508, 18099), (10516, 14907), (10558, 158169), (10558, 385520), (10809, 14331), (10811, 17293), (10811, 17366), (10812, 17281), (10812, 17284), (10812, 17286), (10812, 17287), (10812, 92573), (10813, 17287), (10813, 17399), (10813, 92573), (10917, 14517), (10917, 17149), (10917, 156586), (10917, 383937), (10997, 15615), (10997, 157684), (10997, 385035), (11082, 15618), (11261, 92625), (11486, 22920), (11486, 2100048), (11486, 2100049), (11486, 2100050), (11487, 17146), (11487, 2100199), (11487, 2100200), (11487, 2100240), (11487, 2100241), (11488, 22940), (11488, 2100048), (11488, 2100049), (11488, 2100050), (11490, 2100057), (11490, 2100058), (11490, 2100059), (11490, 2100216), (11492, 22662), (11517, 2102503), (11517, 2102504), (11519, 2818), (11519, 144887), (11519, 372238), (12201, 21832), (12201, 163901), (12201, 391252), (12225, 12747), (12225, 21793), (12225, 21807), (12225, 154816), (12225, 163876), (12225, 382167), (12225, 391227), (12258, 15976), (12258, 158045), (12258, 385396), (12902, 2102704), (12902, 2102705), (12902, 2102706), (12902, 2102709), (12902, 2102710), (13280, 22419), (13282, 2100914), (13596, 15976), (13596, 158045), (13596, 385396), (14324, 13745), (14324, 15531), (14324, 17194), (14324, 157600), (14324, 384951), (14349, 16046), (14349, 22713), (14354, 14145), (14506, 17146), (14506, 2101309), (14506, 2101310), (14506, 2101311), (14693, 15531), (14693, 157600), (14693, 384951), (39665, 5011008));
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(1763, 147282, 2, 3.0, 'Gilnid: Molten Metal x3'),
(1763, 374633, 4, 3.0, 'Gilnid: Molten Metal x3'),
(1853, 2100393, 2, 2.0, 'Darkmaster Gandling: Immolate x2'),
(1853, 2100394, 4, 2.0, 'Darkmaster Gandling: Immolate x2'),
(3669, 17330, 4, 8.0, 'Lord Cobrahn: Poison x8'),
(3669, 17330, 2, 6.1538, 'Lord Cobrahn: Poison x6.15'),
(3669, 2102603, 2, 4.0, 'Lord Cobrahn: Lightning Bolt x4'),
(3669, 2102604, 4, 4.0, 'Lord Cobrahn: Lightning Bolt x4'),
(3670, 150216, 2, 10.0, 'Lord Pythas: Thunderclap x10'),
(3670, 377567, 4, 10.0, 'Lord Pythas: Thunderclap x10'),
(3671, 2102603, 2, 3.0, 'Lady Anacondra: Lightning Bolt x3'),
(3671, 2102604, 4, 3.0, 'Lady Anacondra: Lightning Bolt x3'),
(3673, 2102603, 2, 3.0, 'Lord Serpentis: Lightning Bolt x3'),
(3673, 2102604, 4, 3.0, 'Lord Serpentis: Lightning Bolt x3'),
(3673, 2102616, 2, 3.0, 'Lord Serpentis: Poison Bolt Storm x3'),
(3673, 2102617, 4, 3.0, 'Lord Serpentis: Poison Bolt Storm x3'),
(3674, 148323, 2, 8.0, 'Skum: Chained Bolt x8'),
(3674, 375674, 4, 8.0, 'Skum: Chained Bolt x8'),
(3976, 156587, 2, 9.0, 'Scarlet Commander Mograine: Crusader Strike x9'),
(3976, 383938, 4, 9.0, 'Scarlet Commander Mograine: Crusader Strike x9'),
(3977, 151550, 2, 2.0, 'High Inquisitor Whitemane: Holy Smite x2'),
(3977, 378901, 4, 2.0, 'High Inquisitor Whitemane: Holy Smite x2'),
(4274, 149194, 2, 2.0, 'Fenrus the Devourer: Toxic Saliva x2'),
(4274, 376545, 4, 2.0, 'Fenrus the Devourer: Toxic Saliva x2'),
(4275, 2102676, 2, 1.7, 'Archmage Arugal: Wrath of Arugal x1.7'),
(4275, 2102677, 4, 1.7, 'Archmage Arugal: Wrath of Arugal x1.7'),
(4421, 2102503, 2, 2.0, 'Charlga Razorflank: Chain Lightning x2'),
(4421, 2102504, 4, 2.0, 'Charlga Razorflank: Chain Lightning x2'),
(4428, 2102543, 2, 3.0, 'Death Speaker Jargba: Shadow Bolt x3'),
(4428, 2102544, 4, 3.0, 'Death Speaker Jargba: Shadow Bolt x3'),
(4542, 2100701, 2, 3.0, 'High Inquisitor Fairbanks: Very Holy Fire x3'),
(4542, 2100702, 4, 3.0, 'High Inquisitor Fairbanks: Very Holy Fire x3'),
(4543, 154539, 2, 3.0, 'Bloodmage Thalnos: Fire Nova x3'),
(4543, 381890, 4, 3.0, 'Bloodmage Thalnos: Fire Nova x3'),
(4543, 2102543, 2, 3.0, 'Bloodmage Thalnos: Shadow Bolt x3'),
(4543, 2102544, 4, 3.0, 'Bloodmage Thalnos: Shadow Bolt x3'),
(4842, 2102709, 2, 3.0, 'Earthcaller Halmgar: Lightning Bolt x3'),
(4842, 2102710, 4, 3.0, 'Earthcaller Halmgar: Lightning Bolt x3'),
(4854, 150361, 2, 3.0, 'Grimlok: Chain Bolt x3'),
(4854, 377712, 4, 3.0, 'Grimlok: Chain Bolt x3'),
(4854, 2102709, 2, 3.0, 'Grimlok: Lightning Bolt x3'),
(4854, 2102710, 4, 3.0, 'Grimlok: Lightning Bolt x3'),
(5709, 12884, 4, 12.0, 'Shade of Eranikus: Acid Breath x12'),
(5709, 12884, 2, 9.2308, 'Shade of Eranikus: Acid Breath x9.23'),
(5709, 12884, 1, 1.3804, 'Shade of Eranikus: Acid Breath x1.38'),
(5710, 12468, 4, 12.0, 'Jammal''an the Prophet: Flamestrike x12'),
(5710, 12468, 2, 9.2308, 'Jammal''an the Prophet: Flamestrike x9.23'),
(5712, 12058, 4, 8.0, 'Zolo: Chain Lightning x8'),
(5712, 12058, 2, 6.1538, 'Zolo: Chain Lightning x6.15'),
(5719, 12884, 4, 12.0, 'Morphaz: Acid Breath x12'),
(5719, 12884, 2, 9.2308, 'Morphaz: Acid Breath x9.23'),
(5722, 12884, 4, 12.0, 'Hazzas: Acid Breath x12'),
(5722, 12884, 2, 9.2308, 'Hazzas: Acid Breath x9.23'),
(5775, 150211, 2, 6.0, 'Verdan the Everliving: Grasping Vines x6'),
(5775, 377562, 4, 6.0, 'Verdan the Everliving: Grasping Vines x6'),
(5775, 2102637, 1, 1.05, 'Verdan the Everliving: Acid Spray x1.05'),
(5775, 2102638, 2, 2.0, 'Verdan the Everliving: Acid Spray x2'),
(5775, 2102639, 4, 2.0, 'Verdan the Everliving: Acid Spray x2'),
(6168, 151601, 2, 3.0, 'Roogug: Lightning Bolt x3'),
(6168, 378952, 4, 3.0, 'Roogug: Lightning Bolt x3'),
(6235, 15605, 4, 4.0, 'Electrocutioner 6000: Shock x4'),
(6235, 15605, 2, 3.0769, 'Electrocutioner 6000: Shock x3.08'),
(6487, 2100693, 2, 4.0, 'Arcanist Doan: Arcanist''s Explosion x4'),
(6487, 2100694, 4, 4.0, 'Arcanist Doan: Arcanist''s Explosion x4'),
(6910, 2100079, 2, 1.5, 'Revelosh: Chain Lightning x1.5'),
(6910, 2100080, 4, 1.5, 'Revelosh: Chain Lightning x1.5'),
(6910, 2101310, 2, 3.0, 'Revelosh: Lightning Shield x3'),
(6910, 2101311, 4, 3.0, 'Revelosh: Lightning Shield x3'),
(6910, 2102709, 2, 3.0, 'Revelosh: Lightning Bolt x3'),
(6910, 2102710, 4, 3.0, 'Revelosh: Lightning Bolt x3'),
(7079, 2102616, 2, 4.0, 'Viscous Fallout: Poison Bolt Storm x4'),
(7079, 2102617, 4, 4.0, 'Viscous Fallout: Poison Bolt Storm x4'),
(7271, 2090112, 1, 1.7817, 'Witch Doctor Zum''rah: Shadow Bolt Volley x1.78'),
(7271, 2090113, 2, 2.0, 'Witch Doctor Zum''rah: Shadow Bolt Volley x2'),
(7271, 2090114, 4, 2.0, 'Witch Doctor Zum''rah: Shadow Bolt Volley x2'),
(7271, 2102543, 2, 4.0, 'Witch Doctor Zum''rah: Shadow Bolt x4'),
(7271, 2102544, 4, 4.0, 'Witch Doctor Zum''rah: Shadow Bolt x4'),
(7273, 11131, 4, 13.0, 'Gahz''rilla: Icicle x13'),
(7273, 11131, 2, 10.0, 'Gahz''rilla: Icicle x10'),
(7273, 11836, 4, 20.0, 'Gahz''rilla: Freeze Solid x20'),
(7273, 11836, 2, 15.3846, 'Gahz''rilla: Freeze Solid x15.4'),
(7273, 11836, 1, 1.1644, 'Gahz''rilla: Freeze Solid x1.16'),
(7275, 15537, 4, 4.0, 'Shadowpriest Sezz''ziz: Shadow Bolt x4'),
(7275, 15537, 2, 3.0769, 'Shadowpriest Sezz''ziz: Shadow Bolt x3.08'),
(7291, 3356, 1, 2.0, 'Galgann Firehammer: Flame Lash x2'),
(7291, 145425, 2, 2.0, 'Galgann Firehammer: Flame Lash x2'),
(7291, 165107, 2, 2.0, 'Galgann Firehammer: Flame Shock x2'),
(7291, 372776, 4, 2.0, 'Galgann Firehammer: Flame Lash x2'),
(7291, 392458, 4, 2.0, 'Galgann Firehammer: Flame Shock x2'),
(7354, 2102543, 2, 3.0, 'Ragglesnout: Shadow Bolt x3'),
(7354, 2102544, 4, 3.0, 'Ragglesnout: Shadow Bolt x3'),
(7355, 983062, 4, 10.0, 'Tuten''kash: Spiderbite x10'),
(7355, 983062, 2, 7.6923, 'Tuten''kash: Spiderbite x7.69'),
(7355, 983062, 1, 2.2899, 'Tuten''kash: Spiderbite x2.29'),
(7357, 154535, 2, 3.0, 'Mordresh Fire Eye: Fireball x3'),
(7357, 381886, 4, 3.0, 'Mordresh Fire Eye: Fireball x3'),
(7358, 157599, 2, 2.0, 'Amnennar the Coldbringer: Frostbolt x2'),
(7358, 157600, 2, 2.0, 'Amnennar the Coldbringer: Frost Nova x2'),
(7358, 384950, 4, 2.0, 'Amnennar the Coldbringer: Frostbolt x2'),
(7358, 384951, 4, 2.0, 'Amnennar the Coldbringer: Frost Nova x2'),
(7604, 154239, 2, 3.0, 'Sergeant Bly: Revenge x3'),
(7604, 381590, 4, 3.0, 'Sergeant Bly: Revenge x3'),
(7795, 2102543, 2, 1.2, 'Hydromancer Velratha: Shadow Bolt x1.2'),
(7795, 2102544, 4, 1.2, 'Hydromancer Velratha: Shadow Bolt x1.2'),
(8127, 2100078, 1, 1.4196, 'Antu''sul: Chain Lightning x1.42'),
(8127, 2100079, 2, 4.0, 'Antu''sul: Chain Lightning x4'),
(8127, 2100080, 4, 4.0, 'Antu''sul: Chain Lightning x4'),
(8929, 10894, 4, 4.0, 'Princess Moira Bronzebeard: Shadow Word: Pain x4'),
(8929, 10894, 2, 3.0769, 'Princess Moira Bronzebeard: Shadow Word: Pain x3.08'),
(8929, 10934, 4, 5.0, 'Princess Moira Bronzebeard: Smite x5'),
(8929, 10934, 2, 3.8462, 'Princess Moira Bronzebeard: Smite x3.85'),
(8929, 10934, 1, 1.0272, 'Princess Moira Bronzebeard: Smite x1.03'),
(8983, 15605, 4, 10.0, 'Golem Lord Argelmach: Shock x10'),
(8983, 15605, 2, 7.6923, 'Golem Lord Argelmach: Shock x7.69'),
(8983, 15605, 1, 1.4776, 'Golem Lord Argelmach: Shock x1.48'),
(8983, 2102709, 2, 2.0, 'Golem Lord Argelmach: Lightning Bolt x2'),
(8983, 2102710, 4, 2.0, 'Golem Lord Argelmach: Lightning Bolt x2'),
(9016, 13880, 2, 10.0, 'Bael''Gar: Magma Splash x10'),
(9016, 13880, 1, 1.9986, 'Bael''Gar: Magma Splash x2'),
(9016, 13895, 4, 3.0, 'Bael''Gar: Summon Spawn of Bael''Gar x3'),
(9016, 13895, 2, 2.3077, 'Bael''Gar: Summon Spawn of Bael''Gar x2.31'),
(9016, 350099, 4, 10.0, 'Bael''Gar: Magma Splash x10'),
(9017, 13899, 4, 5.0, 'Lord Incendius: Fire Storm x5'),
(9017, 13899, 2, 3.8462, 'Lord Incendius: Fire Storm x3.85'),
(9017, 13900, 4, 10.0, 'Lord Incendius: Fiery Burst x10'),
(9017, 13900, 2, 7.6923, 'Lord Incendius: Fiery Burst x7.69'),
(9017, 13900, 1, 1.1759, 'Lord Incendius: Fiery Burst x1.18'),
(9019, 11831, 1, 1.2751, 'Emperor Dagran Thaurissan: Frost Nova x1.28'),
(9019, 153900, 2, 14.0, 'Emperor Dagran Thaurissan: Frost Nova x14'),
(9019, 381251, 4, 14.0, 'Emperor Dagran Thaurissan: Frost Nova x14'),
(9024, 15095, 4, 10.0, 'Pyromancer Loregrain: Molten Blast x10'),
(9024, 15095, 2, 7.6923, 'Pyromancer Loregrain: Molten Blast x7.69'),
(9024, 15616, 4, 9.0, 'Pyromancer Loregrain: Flame Shock x9'),
(9024, 15616, 2, 6.9231, 'Pyromancer Loregrain: Flame Shock x6.92'),
(9025, 13729, 4, 15.0, 'Lord Roccor: Flame Shock x15'),
(9025, 13729, 2, 11.5385, 'Lord Roccor: Flame Shock x11.5'),
(9025, 13729, 1, 1.0579, 'Lord Roccor: Flame Shock x1.06'),
(9025, 155797, 2, 3.0, 'Lord Roccor: Earth Shock x3'),
(9025, 383148, 4, 3.0, 'Lord Roccor: Earth Shock x3'),
(9038, 12674, 4, 5.0, 'Seeth''rel: Frost Nova x5'),
(9038, 12674, 2, 3.8462, 'Seeth''rel: Frost Nova x3.85'),
(9038, 15244, 4, 5.0, 'Seeth''rel: Cone of Cold x5'),
(9038, 15244, 2, 3.8462, 'Seeth''rel: Cone of Cold x3.85'),
(9041, 12674, 4, 4.0, 'Warder Stilgiss: Frost Nova x4'),
(9041, 12674, 2, 3.0769, 'Warder Stilgiss: Frost Nova x3.08'),
(9041, 12675, 4, 12.0, 'Warder Stilgiss: Frostbolt x12'),
(9041, 12675, 2, 9.2308, 'Warder Stilgiss: Frostbolt x9.23'),
(9217, 2100073, 1, 1.0804, 'Wizz''Magg the Magus: Arcane Bolt x1.08'),
(9217, 2100074, 2, 3.0, 'Wizz''Magg the Magus: Arcane Bolt x3'),
(9217, 2100075, 4, 3.0, 'Wizz''Magg the Magus: Arcane Bolt x3'),
(9237, 15615, 1, 8.6045, 'War Master Voone: Pummel x8.6'),
(9237, 157684, 2, 9.0, 'War Master Voone: Pummel x9'),
(9237, 385035, 4, 9.0, 'War Master Voone: Pummel x9'),
(9319, 15615, 1, 4.994, 'Houndmaster Grebmar: Pummel x4.99'),
(9319, 157684, 2, 5.0, 'Houndmaster Grebmar: Pummel x5'),
(9319, 385035, 4, 5.0, 'Houndmaster Grebmar: Pummel x5'),
(9499, 2102542, 1, 1.1483, 'Plugger Spazzring: Shadow Bolt x1.15'),
(9499, 2102543, 2, 3.0, 'Plugger Spazzring: Shadow Bolt x3'),
(9499, 2102544, 4, 3.0, 'Plugger Spazzring: Shadow Bolt x3'),
(9502, 17203, 4, 20.0, 'Phalanx: Fireball Volley x20'),
(9502, 17203, 2, 15.3846, 'Phalanx: Fireball Volley x15.4'),
(9502, 17203, 1, 3.3716, 'Phalanx: Fireball Volley x3.37'),
(9537, 9573, 4, 10.0, 'Hurley Blackbreath: Flame Breath x10'),
(9537, 9573, 2, 7.6923, 'Hurley Blackbreath: Flame Breath x7.69'),
(9537, 9573, 1, 1.679, 'Hurley Blackbreath: Flame Breath x1.68'),
(9537, 26211, 4, 6.0, 'Hurley Blackbreath: Hamstring x6'),
(9537, 26211, 2, 4.6154, 'Hurley Blackbreath: Hamstring x4.62'),
(9537, 26211, 1, 1.0074, 'Hurley Blackbreath: Hamstring x1.01'),
(9816, 13376, 4, 8.0, 'Pyroguard Emberseer: Fire Shield x8'),
(9816, 13376, 2, 6.1538, 'Pyroguard Emberseer: Fire Shield x6.15'),
(10263, 15548, 1, 1.2367, 'Xot''hot the Burning: Thunderclap x1.24'),
(10263, 16046, 4, 6.0, 'Xot''hot the Burning: Blast Wave x6'),
(10263, 16046, 2, 4.6154, 'Xot''hot the Burning: Blast Wave x4.62'),
(10263, 157617, 2, 20.0, 'Xot''hot the Burning: Thunderclap x20'),
(10263, 384968, 4, 20.0, 'Xot''hot the Burning: Thunderclap x20'),
(10263, 2102825, 1, 1.1395, 'Xot''hot the Burning: Immolation x1.14'),
(10263, 2102826, 2, 4.0, 'Xot''hot the Burning: Immolation x4'),
(10263, 2102827, 4, 4.0, 'Xot''hot the Burning: Immolation x4'),
(10363, 2100016, 2, 2.0, 'General Drakkisath: Flamestrike x2'),
(10363, 2100017, 4, 2.0, 'General Drakkisath: Flamestrike x2'),
(10436, 816867, 4, 10.0, 'Baroness Anastari: Curse of the Baroness x10'),
(10436, 816867, 2, 7.6923, 'Baroness Anastari: Curse of the Baroness x7.69'),
(10436, 816867, 1, 1.3053, 'Baroness Anastari: Curse of the Baroness x1.31'),
(10438, 17503, 4, 12.0, 'Maleki the Pallid: Frostbolt x12'),
(10438, 17503, 2, 9.2308, 'Maleki the Pallid: Frostbolt x9.23'),
(10438, 17503, 1, 1.3793, 'Maleki the Pallid: Frostbolt x1.38'),
(10439, 92578, 4, 4.0, 'Ramstein the Gorger: Flesh Hook x4'),
(10439, 92578, 2, 3.0769, 'Ramstein the Gorger: Flesh Hook x3.08'),
(10439, 92578, 1, 3.9808, 'Ramstein the Gorger: Flesh Hook x3.98'),
(10440, 17393, 4, 8.0, 'Baron Rivendare: Shadow Bolt x8'),
(10440, 17393, 2, 6.1538, 'Baron Rivendare: Shadow Bolt x6.15'),
(10440, 17393, 1, 1.6589, 'Baron Rivendare: Shadow Bolt x1.66'),
(10505, 2100033, 2, 2.0, 'Instructor Malicia: Shadow Bolt x2'),
(10505, 2100034, 4, 2.0, 'Instructor Malicia: Shadow Bolt x2'),
(10508, 18099, 4, 10.0, 'Ras Frostwhisper: Chill Nova x10'),
(10508, 18099, 2, 7.6923, 'Ras Frostwhisper: Chill Nova x7.69'),
(10508, 18099, 1, 1.0393, 'Ras Frostwhisper: Chill Nova x1.04'),
(10516, 14907, 4, 20.0, 'The Unforgiven: Frost Nova x20'),
(10516, 14907, 2, 15.3846, 'The Unforgiven: Frost Nova x15.4'),
(10516, 14907, 1, 1.7553, 'The Unforgiven: Frost Nova x1.76'),
(10558, 158169, 2, 4.0, 'Hearthsinger Forresten: Shoot x4'),
(10558, 385520, 4, 4.0, 'Hearthsinger Forresten: Shoot x4'),
(10809, 14331, 4, 10.0, 'Stonespine: Vicious Rend x10'),
(10809, 14331, 2, 7.6923, 'Stonespine: Vicious Rend x7.69'),
(10811, 17293, 4, 5.0, 'Archivist Galford: Burning Winds x5'),
(10811, 17293, 2, 3.8462, 'Archivist Galford: Burning Winds x3.85'),
(10811, 17366, 4, 10.0, 'Archivist Galford: Fire Nova x10'),
(10811, 17366, 2, 7.6923, 'Archivist Galford: Fire Nova x7.69'),
(10811, 17366, 1, 1.5358, 'Archivist Galford: Fire Nova x1.54'),
(10812, 17281, 5, 4.0, 'Grand Crusader Dathrohan: Crusader Strike x4'),
(10812, 17281, 2, 3.0769, 'Grand Crusader Dathrohan: Crusader Strike x3.08'),
(10812, 17284, 5, 2.0, 'Grand Crusader Dathrohan: Holy Strike x2'),
(10812, 17284, 2, 1.5385, 'Grand Crusader Dathrohan: Holy Strike x1.54'),
(10812, 17286, 4, 66.6667, 'Grand Crusader Dathrohan: Crusader''s Hammer x66.7'),
(10812, 17286, 2, 51.2821, 'Grand Crusader Dathrohan: Crusader''s Hammer x51.3'),
(10812, 17286, 1, 13.9493, 'Grand Crusader Dathrohan: Crusader''s Hammer x13.9'),
(10812, 17287, 4, 2.0, 'Grand Crusader Dathrohan: Mind Blast x2'),
(10812, 17287, 2, 1.5385, 'Grand Crusader Dathrohan: Mind Blast x1.54'),
(10812, 92573, 4, 2.0, 'Grand Crusader Dathrohan: Carrion Swarm x2'),
(10812, 92573, 2, 1.5385, 'Grand Crusader Dathrohan: Carrion Swarm x1.54'),
(10813, 17287, 4, 2.0, 'Balnazzar: Mind Blast x2'),
(10813, 17287, 2, 1.5385, 'Balnazzar: Mind Blast x1.54'),
(10813, 17287, 1, 1.9632, 'Balnazzar: Mind Blast x1.96'),
(10813, 17399, 4, 3.0, 'Balnazzar: Shadow Shock x3'),
(10813, 17399, 2, 2.3077, 'Balnazzar: Shadow Shock x2.31'),
(10813, 17399, 1, 2.9448, 'Balnazzar: Shadow Shock x2.94'),
(10813, 92573, 5, 2.0, 'Balnazzar: Carrion Swarm x2'),
(10813, 92573, 2, 1.5385, 'Balnazzar: Carrion Swarm x1.54'),
(10917, 14517, 1, 1.4393, 'Aurius: Crusader Strike x1.44'),
(10917, 17149, 4, 10.0, 'Aurius: Exorcism x10'),
(10917, 17149, 2, 7.6923, 'Aurius: Exorcism x7.69'),
(10917, 156586, 2, 4.0, 'Aurius: Crusader Strike x4'),
(10917, 383937, 4, 4.0, 'Aurius: Crusader Strike x4'),
(10997, 15615, 1, 6.0, 'Cannon Master Willey: Pummel x6'),
(10997, 157684, 2, 6.0, 'Cannon Master Willey: Pummel x6'),
(10997, 385035, 4, 6.0, 'Cannon Master Willey: Pummel x6'),
(11082, 15618, 4, 20.0, 'Stratholme Courier: Snap Kick x20'),
(11082, 15618, 2, 15.3846, 'Stratholme Courier: Snap Kick x15.4'),
(11082, 15618, 1, 3.1548, 'Stratholme Courier: Snap Kick x3.15'),
(11261, 92625, 4, 15.0, 'Doctor Theolen Krastinov: Krastinov''s Acid Brew x15'),
(11261, 92625, 2, 11.5385, 'Doctor Theolen Krastinov: Krastinov''s Acid Brew x11.5'),
(11261, 92625, 1, 12.1624, 'Doctor Theolen Krastinov: Krastinov''s Acid Brew x12.2'),
(11486, 22920, 4, 3.0, 'Prince Tortheldrin: Arcane Blast x3'),
(11486, 22920, 2, 2.3077, 'Prince Tortheldrin: Arcane Blast x2.31'),
(11486, 2100048, 1, 3.0, 'Prince Tortheldrin: Arcane Shock x3'),
(11486, 2100049, 2, 3.0, 'Prince Tortheldrin: Arcane Shock x3'),
(11486, 2100050, 4, 3.0, 'Prince Tortheldrin: Arcane Shock x3'),
(11487, 17146, 4, 5.0, 'Magister Kalendris: Shadow Word: Pain x5'),
(11487, 17146, 2, 3.8462, 'Magister Kalendris: Shadow Word: Pain x3.85'),
(11487, 17146, 1, 1.0735, 'Magister Kalendris: Shadow Word: Pain x1.07'),
(11487, 2100199, 2, 1.35, 'Magister Kalendris: Mind Blast x3'),
(11487, 2100199, 8, 0.45, 'Manastorm keeps its factor'),
(11487, 2100200, 4, 1.725, 'Magister Kalendris: Mind Blast x3'),
(11487, 2100200, 8, 0.575, 'Manastorm keeps its factor'),
(11487, 2100240, 2, 1.011, 'Magister Kalendris: Mind Flay x3'),
(11487, 2100240, 8, 0.337, 'Manastorm keeps its factor'),
(11487, 2100241, 4, 1.881, 'Magister Kalendris: Mind Flay x3'),
(11487, 2100241, 8, 0.627, 'Manastorm keeps its factor'),
(11488, 22940, 4, 10.0, 'Illyanna Ravenoak: Arcane Blast x10'),
(11488, 22940, 2, 7.6923, 'Illyanna Ravenoak: Arcane Blast x7.69'),
(11488, 22940, 1, 1.5336, 'Illyanna Ravenoak: Arcane Blast x1.53'),
(11488, 2100048, 1, 2.0, 'Illyanna Ravenoak: Arcane Shock x2'),
(11488, 2100049, 2, 2.0, 'Illyanna Ravenoak: Arcane Shock x2'),
(11488, 2100050, 4, 2.0, 'Illyanna Ravenoak: Arcane Shock x2'),
(11490, 2100057, 1, 1.6989, 'Zevrim Thornhoof: Shadow Shock x1.7'),
(11490, 2100058, 2, 3.0, 'Zevrim Thornhoof: Shadow Shock x3'),
(11490, 2100059, 4, 3.0, 'Zevrim Thornhoof: Shadow Shock x3'),
(11490, 2100216, 4, 20.0, 'Zevrim Thornhoof: Sacrifice x20'),
(11490, 2100216, 2, 15.3846, 'Zevrim Thornhoof: Sacrifice x15.4'),
(11492, 22662, 4, 2.0, 'Alzzin the Wildshaper: Wither x2'),
(11492, 22662, 2, 1.5385, 'Alzzin the Wildshaper: Wither x1.54'),
(11517, 2102503, 2, 2.0, 'Oggleflint: Chain Lightning x2'),
(11517, 2102504, 4, 2.0, 'Oggleflint: Chain Lightning x2'),
(11519, 2818, 1, 2.0849, 'Bazzalan: Deadly Poison x2.08'),
(11519, 144887, 2, 250.0, 'Bazzalan: Deadly Poison x250'),
(11519, 372238, 4, 250.0, 'Bazzalan: Deadly Poison x250'),
(12201, 21832, 1, 4.0, 'Princess Theradras: Boulder x4'),
(12201, 163901, 2, 4.0, 'Princess Theradras: Boulder x4'),
(12201, 391252, 4, 4.0, 'Princess Theradras: Boulder x4'),
(12225, 12747, 1, 3.0592, 'Celebras the Cursed: Entangling Roots x3.06'),
(12225, 21793, 4, 8.0, 'Celebras the Cursed: Twisted Tranquility x8'),
(12225, 21793, 2, 6.1538, 'Celebras the Cursed: Twisted Tranquility x6.15'),
(12225, 21807, 1, 1.2393, 'Celebras the Cursed: Wrath x1.24'),
(12225, 154816, 2, 15.0, 'Celebras the Cursed: Entangling Roots x15'),
(12225, 163876, 2, 4.0, 'Celebras the Cursed: Wrath x4'),
(12225, 382167, 4, 15.0, 'Celebras the Cursed: Entangling Roots x15'),
(12225, 391227, 4, 4.0, 'Celebras the Cursed: Wrath x4'),
(12258, 15976, 1, 2.1741, 'Razorlash: Puncture x2.17'),
(12258, 158045, 2, 5.0, 'Razorlash: Puncture x5'),
(12258, 385396, 4, 5.0, 'Razorlash: Puncture x5'),
(12902, 2102704, 1, 1.0206, 'Lorgus Jett: Lightning Shield x1.02'),
(12902, 2102705, 2, 3.1674, 'Lorgus Jett: Lightning Shield x3.17'),
(12902, 2102706, 4, 3.1674, 'Lorgus Jett: Lightning Shield x3.17'),
(12902, 2102709, 2, 3.5524, 'Lorgus Jett: Lightning Bolt x3.55'),
(12902, 2102710, 4, 3.5524, 'Lorgus Jett: Lightning Bolt x3.55'),
(13280, 22419, 4, 15.0, 'Hydrospawn: Riptide x15'),
(13280, 22419, 2, 11.5385, 'Hydrospawn: Riptide x11.5'),
(13280, 22419, 1, 2.2304, 'Hydrospawn: Riptide x2.23'),
(13282, 2100914, 4, 20.0, 'Noxxion: Toxic Volley x20'),
(13282, 2100914, 2, 15.3846, 'Noxxion: Toxic Volley x15.4'),
(13282, 2100914, 1, 1.3528, 'Noxxion: Toxic Volley x1.35'),
(13596, 15976, 1, 7.0, 'Rotgrip: Puncture x7'),
(13596, 158045, 2, 7.0, 'Rotgrip: Puncture x7'),
(13596, 385396, 4, 7.0, 'Rotgrip: Puncture x7'),
(14324, 13745, 4, 10.0, 'Cho''Rush the Observer: Arcane Explosion x10'),
(14324, 13745, 2, 7.6923, 'Cho''Rush the Observer: Arcane Explosion x7.69'),
(14324, 15531, 1, 1.7451, 'Cho''Rush the Observer: Frost Nova x1.75'),
(14324, 17194, 4, 3.0, 'Cho''Rush the Observer: Mind Blast x3'),
(14324, 17194, 2, 2.3077, 'Cho''Rush the Observer: Mind Blast x2.31'),
(14324, 157600, 2, 3.0, 'Cho''Rush the Observer: Frost Nova x3'),
(14324, 384951, 4, 3.0, 'Cho''Rush the Observer: Frost Nova x3'),
(14349, 16046, 4, 2.5, 'Pimgib: Blast Wave x2.5'),
(14349, 16046, 2, 1.9231, 'Pimgib: Blast Wave x1.92'),
(14349, 22713, 4, 10.0, 'Pimgib: Flame Buffet x10'),
(14349, 22713, 2, 7.6923, 'Pimgib: Flame Buffet x7.69'),
(14349, 22713, 1, 1.5911, 'Pimgib: Flame Buffet x1.59'),
(14354, 14145, 4, 10.0, 'Pusillin: Fire Blast x10'),
(14354, 14145, 2, 7.6923, 'Pusillin: Fire Blast x7.69'),
(14354, 14145, 1, 1.5801, 'Pusillin: Fire Blast x1.58'),
(14506, 17146, 4, 4.0, 'Lord Hel''nurath: Shadow Word: Pain x4'),
(14506, 17146, 2, 3.0769, 'Lord Hel''nurath: Shadow Word: Pain x3.08'),
(14506, 17146, 1, 3.9284, 'Lord Hel''nurath: Shadow Word: Pain x3.93'),
(14506, 2101309, 1, 2.0, 'Lord Hel''nurath: Lightning Shield x2'),
(14506, 2101310, 2, 2.0, 'Lord Hel''nurath: Lightning Shield x2'),
(14506, 2101311, 4, 2.0, 'Lord Hel''nurath: Lightning Shield x2'),
(14693, 15531, 1, 1.1679, 'Scorn: Frost Nova x1.17'),
(14693, 157600, 2, 2.0, 'Scorn: Frost Nova x2'),
(14693, 384951, 4, 2.0, 'Scorn: Frost Nova x2'),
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
UPDATE `creature_template` SET `DamageModifier` = 35.12 WHERE `entry` = 106243; -- Gelihast Heroic auto-hit x2
UPDATE `creature_template` SET `DamageModifier` = 75.74 WHERE `entry` = 206243; -- Gelihast Mythic auto-hit x2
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
