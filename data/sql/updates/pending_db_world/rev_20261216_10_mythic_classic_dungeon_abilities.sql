-- Mythic extra abilities for classic dungeons: helper creatures, loot, leash and SmartAI adjustments.

INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(9980001, 0, 0, 0, 0, 0, 'Ancestral Servant', '', NULL, 0, 61, 61, 0, 24, 0, 0.2, 0.2, 1, 1, 20, 1, 0, 0.1, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, -114, 0, '', 12340),
(9980002, 0, 0, 0, 0, 0, 'Shadow Worg Pup', '', NULL, 0, 61, 61, 0, 24, 0, 1, 1.14286, 1, 1, 20, 1, 0, 0.1, 2000, 2000, 1, 1, 1, 64, 2048, 0, 1, 1, 1, 0, 0, 0, 13050, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, -6, 0, '', 12340),
(9980003, 0, 0, 0, 0, 0, 'Defias Rioter', '', NULL, 0, 61, 61, 0, 17, 0, 1, 1.14286, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980004, 0, 0, 0, 0, 0, 'Greenskin''s Parrot', '', NULL, 0, 61, 61, 0, 24, 0, 2, 2, 1, 1, 20, 1, 0, 0.1, 2000, 2000, 1, 1, 1, 64, 2048, 0, 1, 8, 1, 0, 0, 0, 13050, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, -6, 0, '', 12340),
(9980005, 0, 0, 0, 0, 0, 'Plaguebound Totem', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980006, 0, 0, 0, 0, 0, 'Grasp of Decay', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980007, 0, 0, 0, 0, 0, 'Tidal Murloc', '', NULL, 0, 61, 61, 0, 18, 0, 1, 1.14286, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980008, 0, 0, 0, 0, 0, 'Corrupted Lightning Totem', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980009, 0, 0, 0, 0, 0, 'Trogg Ancestor Spirit', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980010, 0, 0, 0, 0, 0, 'Volatile Fire Keg', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980011, 0, 0, 0, 0, 0, 'Bloodlust Totem', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980012, 0, 0, 0, 0, 0, 'Overloaded Capacitor', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980013, 0, 0, 0, 0, 0, 'Sunken Spirit', '', NULL, 0, 61, 61, 0, 14, 0, 1, 1.14286, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980014, 0, 0, 0, 0, 0, 'Blood Slime', '', NULL, 0, 61, 61, 0, 14, 0, 1, 1.14286, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980015, 0, 0, 0, 0, 0, 'Corrupted Essence', '', NULL, 0, 61, 61, 0, 35, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980016, 0, 0, 0, 0, 0, 'Cocoon Web', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980017, 0, 0, 0, 0, 0, 'Sanguine Orb', '', NULL, 0, 61, 61, 0, 14, 0, 1, 1.14286, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980018, 0, 0, 0, 0, 0, 'Animated Tome', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980019, 0, 0, 0, 0, 0, 'Scarlet Bloodhound', '', NULL, 0, 33, 34, 0, 67, 0, 1, 1.14286, 1, 1, 20, 1, 0, 2.4, 1500, 2000, 1, 1, 1, 64, 2048, 0, 25, 1, 1, 0, 0, 0, 8287, 0, 0, 0, '', 1, 1, 1, 2, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980020, 0, 0, 0, 0, 0, 'Sul''lithuz Hatchling', '', NULL, 0, 47, 47, 0, 16, 0, 1.11111, 1.14286, 1, 1, 20, 1, 0, 2.4, 2000, 2000, 1, 1, 1, 832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980021, 0, 0, 0, 0, 0, 'Risen Zul''Farrak Zombie', '', NULL, 0, 47, 47, 0, 16, 0, 1, 1.14286, 1, 1, 20, 1, 0, 2.4, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 1, 1, 1, 1, 0, 0, 1, -93, 0, '', 12340),
(9980022, 0, 0, 0, 0, 0, 'Sandstorm Vortex', '', NULL, 0, 47, 47, 0, 14, 0, 1, 1.14286, 1, 1, 18, 0, 3, 1, 2000, 2000, 1, 1, 1, 0, 2048, 0, 301, 4, 2147483649, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 1, 1, 1, 1, 0, 0, 1, -5, 0, '', 12340),
(9980023, 0, 0, 0, 0, 0, 'Spirit of Chief Ukorz Sandscalp', '', NULL, 0, 47, 47, 0, 37, 0, 1, 1.14286, 1, 1, 20, 3, 0, 2.4, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 17.472, 2, 1, 2, 0, 0, 1, -325, 0, '', 12340),
(9980024, 0, 0, 0, 0, 0, 'Spirit of Ruuzlu', '', NULL, 0, 47, 47, 0, 37, 0, 1, 1.14286, 1, 1, 20, 3, 0, 3.615, 2600, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 12.48, 2, 1, 2, 0, 0, 1, -325, 0, '', 12340),
(9980025, 0, 0, 0, 0, 0, 'Stampeding Basilisk', '', NULL, 0, 47, 47, 0, 37, 0, 1.11111, 1.14286, 1, 1, 20, 1, 0, 2.4, 2000, 2000, 1, 1, 1, 64, 2048, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980026, 0, 0, 0, 0, 0, 'Tidecaller Elemental', '', NULL, 0, 47, 47, 0, 91, 0, 1, 1.28968, 1, 1, 18, 0, 4, 1.075, 2000, 2000, 1, 1, 2, 32784, 2048, 0, 304, 4, 1, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 1.184, 1, 1, 1, 0, 0, 1, -302, 0, '', 12340),
(9980027, 0, 0, 0, 0, 0, 'Acid-Soaked Web', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980028, 0, 0, 0, 0, 0, 'Unstable Magma Crystal', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980029, 108921, 208921, 0, 0, 0, 'Grebmar''s Bloodhound', NULL, NULL, 0, 49, 50, 0, 54, 0, 1, 1.42857, 1, 1, 18, 0, 0, 3.5, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 1.1, 1, 1, 1, 0, 144, 1, 0, 0, '', 12340),
(9980030, 0, 0, 0, 0, 0, 'Magma Shell', '', NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980031, 0, 0, 0, 0, 0, 'Rolling Boulder', '', NULL, 0, 47, 47, 0, 37, 0, 1.11111, 3, 1, 1, 20, 1, 0, 2.4, 2000, 2000, 1, 1, 1, 64, 2048, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980032, 0, 0, 0, 0, 0, 'Mirror Image of Jandice', '', NULL, 0, 61, 61, 0, 14, 0, 1, 1.14286, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980033, 111318, 211318, 0, 0, 0, 'Oggleflint''s Follower', NULL, NULL, 0, 13, 15, 0, 14, 0, 1, 1.14286, 1, 1, 20, 1, 0, 2.04, 2000, 2000, 1, 1, 1, 64, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980034, 0, 0, 0, 0, 0, 'Fel Eye', NULL, NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 33555264, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980035, 0, 0, 0, 0, 0, 'Lethtendris'' Voidwalker', NULL, '', 0, 24, 24, 0, 14, 0, 1, 1.14286, 1, 1, 18, 0, 0, 1, 2000, 2000, 1, 1, 2, 0, 2048, 0, 16, 3, 1, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1.21, 0.77, 1, 1, 0, 121, 1, 0, 0, '', 12340),
(9980036, 0, 0, 0, 0, 0, 'Lethtendris'' Succubus', NULL, '', 0, 24, 24, 0, 14, 0, 1, 1.14286, 1, 1, 18, 0, 0, 1, 2000, 2000, 1, 1, 2, 0, 2048, 0, 17, 3, 1, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 0.81, 0.77, 1, 1, 0, 121, 1, 0, 0, '', 12340),
(9980037, 0, 0, 0, 0, 0, 'Lethtendris'' Felhunter', NULL, '', 0, 80, 80, 2, 14, 0, 1, 1.14286, 1, 1, 18, 0, 0, 1, 2000, 2000, 1, 1, 2, 0, 2048, 0, 15, 3, 1, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 0.855, 0.77, 1, 1, 0, 121, 1, 0, 0, '', 12340),
(9980038, 0, 0, 0, 0, 0, 'Living Root', NULL, NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980039, 0, 0, 0, 0, 0, 'Phantasmal Clone', NULL, NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980040, 0, 0, 0, 0, 0, 'Arcane Orb', NULL, NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 33555264, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980041, 0, 0, 0, 0, 0, 'Book of Flames', NULL, NULL, 0, 47, 47, 0, 14, 0, 1, 1.28968, 1, 1, 18, 0, 4, 1.075, 2000, 2000, 1, 1, 2, 0, 2048, 0, 304, 7, 1, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 1.184, 1, 1, 1, 0, 0, 1, -302, 0, '', 12340),
(9980042, 0, 0, 0, 0, 0, 'Book of Silence', NULL, NULL, 0, 47, 47, 0, 14, 0, 1, 1.28968, 1, 1, 18, 0, 4, 1.075, 2000, 2000, 1, 1, 2, 0, 2048, 0, 304, 7, 1, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 1.184, 1, 1, 1, 0, 0, 1, -302, 0, '', 12340),
(9980043, 0, 0, 0, 0, 0, 'Book of Decay', NULL, NULL, 0, 47, 47, 0, 14, 0, 1, 1.28968, 1, 1, 18, 0, 4, 1.075, 2000, 2000, 1, 1, 2, 0, 2048, 0, 304, 7, 1, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 1.184, 1, 1, 1, 0, 0, 1, -302, 0, '', 12340),
(9980044, 0, 0, 0, 0, 0, 'Red Brew', NULL, NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980045, 0, 0, 0, 0, 0, 'Green Brew', NULL, NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980046, 0, 0, 0, 0, 0, 'Blue Brew', NULL, NULL, 0, 61, 61, 0, 14, 0, 0, 0, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980047, 111441, 211441, 0, 0, 0, 'Gordok Executioner', NULL, NULL, 5746, 57, 58, 0, 14, 1, 1, 1.14286, 1, 1, 20, 1, 0, 6.5, 2500, 2000, 1, 1, 1, 33555264, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 2, 1, 1, 0, 0, 1, 0, 0, '', 12340),
(9980048, 0, 0, 0, 0, 0, 'Screeching Bat', '', NULL, 0, 61, 61, 0, 14, 0, 1, 1.14286, 1, 1, 20, 1, 0, 11.14, 2000, 2000, 1, 1, 1, 32832, 2048, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'NullCreatureAI', 1, 1, 4, 1, 1, 1, 0, 0, 1, 0, 0, '', 12340) ON DUPLICATE KEY UPDATE `difficulty_entry_1` = VALUES(`difficulty_entry_1`), `difficulty_entry_2` = VALUES(`difficulty_entry_2`), `difficulty_entry_3` = VALUES(`difficulty_entry_3`), `KillCredit1` = VALUES(`KillCredit1`), `KillCredit2` = VALUES(`KillCredit2`), `name` = VALUES(`name`), `subname` = VALUES(`subname`), `IconName` = VALUES(`IconName`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`), `speed_swim` = VALUES(`speed_swim`), `speed_flight` = VALUES(`speed_flight`), `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `dmgschool` = VALUES(`dmgschool`), `DamageModifier` = VALUES(`DamageModifier`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `BaseVariance` = VALUES(`BaseVariance`), `RangeVariance` = VALUES(`RangeVariance`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `dynamicflags` = VALUES(`dynamicflags`), `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `pickpocketloot` = VALUES(`pickpocketloot`), `skinloot` = VALUES(`skinloot`), `PetSpellDataId` = VALUES(`PetSpellDataId`), `VehicleId` = VALUES(`VehicleId`), `mingold` = VALUES(`mingold`), `maxgold` = VALUES(`maxgold`), `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HoverHeight` = VALUES(`HoverHeight`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `ArmorModifier` = VALUES(`ArmorModifier`), `ExperienceModifier` = VALUES(`ExperienceModifier`), `RacialLeader` = VALUES(`RacialLeader`), `movementId` = VALUES(`movementId`), `RegenHealth` = VALUES(`RegenHealth`), `CreatureImmunitiesId` = VALUES(`CreatureImmunitiesId`), `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 9980001 AND 9980048;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(9980001, 0, 3226, 1.2, 1, 0),
(9980002, 0, 801, 0.55, 1, 0),
(9980003, 0, 2145, 1, 1, 0),
(9980003, 1, 2146, 1, 1, 0),
(9980003, 2, 2147, 1, 1, 0),
(9980003, 3, 2148, 1, 1, 0),
(9980004, 0, 8816, 1.5, 1, 0),
(9980005, 0, 4590, 1, 1, 0),
(9980006, 0, 19029, 0.6, 1, 0),
(9980007, 0, 4920, 0.8, 1, 0),
(9980008, 0, 4588, 1, 1, 0),
(9980009, 0, 11165, 0.5, 1, 0),
(9980010, 0, 26252, 1.5, 1, 0),
(9980011, 0, 4590, 1, 1, 0),
(9980012, 0, 406700, 1, 1, 0),
(9980013, 0, 525, 0.7, 1, 0),
(9980014, 0, 11138, 0.8, 1, 0),
(9980015, 0, 7806, 0.4, 1, 0),
(9980016, 0, 16213, 1, 1, 0),
(9980017, 0, 64748, 1, 1, 0),
(9980018, 0, 48505, 2, 1, 0),
(9980018, 1, 48506, 2, 1, 0),
(9980018, 2, 48507, 2, 1, 0),
(9980018, 3, 48653, 2, 1, 0),
(9980019, 0, 2709, 1, 1, 0),
(9980020, 0, 1073, 1, 1, 0),
(9980021, 0, 6417, 1, 1, 0),
(9980021, 1, 6418, 1, 1, 0),
(9980022, 0, 5327, 1, 1, 0),
(9980023, 0, 6439, 1, 1, 0),
(9980024, 0, 6687, 1, 1, 0),
(9980025, 0, 7345, 0.4, 1, 0),
(9980025, 1, 141, 0.4, 1, 0),
(9980025, 2, 2743, 0.4, 1, 0),
(9980025, 3, 2173, 0.727, 1, 0),
(9980026, 0, 5561, 1, 1, 0),
(9980027, 0, 16213, 1, 1, 0),
(9980028, 0, 17200, 3, 1, 0),
(9980029, 0, 8180, 1, 1, 0),
(9980030, 0, 15435, 1.6, 1, 0),
(9980031, 0, 15435, 1.4, 1, 0),
(9980032, 0, 11073, 1, 1, 0),
(9980033, 0, 11609, 0.8, 1, 0),
(9980034, 0, 2421, 2.5, 1, 0),
(9980035, 0, 1132, 1.2, 1, 0),
(9980036, 0, 4162, 1.1, 1, 0),
(9980037, 0, 850, 1.2, 1, 0),
(9980038, 0, 28634, 1, 1, 0),
(9980039, 0, 14384, 1, 1, 0),
(9980040, 0, 128971, 0.5, 1, 0),
(9980041, 0, 48506, 1.5, 1, 0),
(9980042, 0, 48503, 1.5, 1, 0),
(9980043, 0, 48505, 1.5, 1, 0),
(9980044, 0, 129309, 2, 1, 0),
(9980045, 0, 129303, 2, 1, 0),
(9980046, 0, 129301, 2, 1, 0),
(9980047, 0, 12473, 1.1, 1, 0),
(9980048, 0, 1955, 0.6, 1, 0);

UPDATE `smart_scripts` SET `action_param2` = `action_param2` & ~64 WHERE `entryorguid` = 4831 AND `source_type` = 0 AND `id` IN (2, 9010);
UPDATE `creature_template` SET `HealthModifier` = 10.2312 WHERE `entry` IN (5719, 105719, 205719, 5722, 105722, 205722);
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 208437;
UPDATE `creature_template` SET `DamageModifier` = 50.47 WHERE `entry` = 208580;
UPDATE `creature_template` SET `DamageModifier` = 38.82 WHERE `entry` = 108580;
UPDATE `coa_boss_leash` SET `radius` = 100 WHERE `entry` = 8580;
UPDATE `coa_boss_leash` SET `radius` = 125 WHERE `entry` = 7079;
UPDATE `coa_boss_leash` SET `radius` = 100 WHERE `entry` = 6228;
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` = 207267;

DROP TEMPORARY TABLE IF EXISTS `tmp_zf_loot`;
CREATE TEMPORARY TABLE `tmp_zf_loot` AS
SELECT 207797 AS `Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, REPLACE(`Comment`, 'Chief Ukorz Sandscalp', 'Ruuzlu') AS `Comment`
FROM `creature_loot_template` WHERE `Entry` = 207267 AND `Item` NOT IN (SELECT `Item` FROM (SELECT `Item` FROM `creature_loot_template` WHERE `Entry` = 207797) AS `ruuzlu`)
UNION ALL
SELECT 207267, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, REPLACE(`Comment`, 'Ruuzlu', 'Chief Ukorz Sandscalp')
FROM `creature_loot_template` WHERE `Entry` = 207797 AND `Item` NOT IN (SELECT `Item` FROM (SELECT `Item` FROM `creature_loot_template` WHERE `Entry` = 207267) AS `ukorz`);
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN (SELECT `Entry`, `Item` FROM `tmp_zf_loot`);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment` FROM `tmp_zf_loot`;
DROP TEMPORARY TABLE `tmp_zf_loot`;

DELETE FROM `reference_loot_template` WHERE `Entry` IN (9980348, 9980349, 9980350);
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 9980348, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, 'Pimgib pool (normal)' FROM `creature_loot_template` WHERE `Entry` = 14349
UNION ALL
SELECT 9980349, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, 'Pimgib pool (heroic)' FROM `creature_loot_template` WHERE `Entry` = 114349
UNION ALL
SELECT 9980350, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, 'Pimgib pool (mythic)' FROM `creature_loot_template` WHERE `Entry` = 214349;
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN ((14327, 9980348), (114327, 9980349), (214327, 9980350));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(14327, 9980348, 9980348, 100, 0, 1, 0, 1, 1, 'Lethtendris - Pimgib loot pool'),
(114327, 9980349, 9980349, 100, 0, 1, 0, 1, 1, 'Lethtendris - Pimgib loot pool'),
(214327, 9980350, 9980350, 100, 0, 1, 0, 1, 1, 'Lethtendris - Pimgib loot pool');
DELETE FROM `creature_loot_template` WHERE `Entry` = 14327 AND `Item` = 18354;
UPDATE `creature_template` SET `lootid` = 0, `mingold` = 0, `maxgold` = 0 WHERE `entry` IN (14349, 114349, 214349);

UPDATE `creature_template_addon` SET `auras` = '2101364' WHERE `entry` IN (11320, 111320, 211320);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 11320 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(11320, 0, 9000, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 2101364, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Earthborer - Ascension kit - On Aggro - Remove Aura ''Tunneling'''),
(11320, 0, 9001, 0, 0, 0, 100, 2, 0, 0, 7000, 9000, 0, 0, 11, 2101371, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Earthborer - Ascension kit - In Combat (first 0 s, then every 7-9 s) - Cast ''Corrosive Acid'' (Normal)'),
(11320, 0, 9002, 0, 0, 0, 100, 4, 0, 0, 7000, 9000, 0, 0, 11, 2101372, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Earthborer - Ascension kit - In Combat (first 0 s, then every 7-9 s) - Cast ''Corrosive Acid'' (Heroic)'),
(11320, 0, 9003, 0, 0, 0, 100, 8, 0, 0, 7000, 9000, 0, 0, 11, 2101373, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Earthborer - Ascension kit - In Combat (first 0 s, then every 7-9 s) - Cast ''Corrosive Acid'' (Mythic)');
