-- #12925: the bosses still on the 30-yard default circle of rev_20261110_11 get 55 yards on Heroic and Mythic.
-- Bosses with a measured radius or a leash area keep theirs.
DELETE FROM `coa_boss_leash` WHERE `entry` IN (
    644, 1666, 1696, 1717, 3975, 3981, 4274, 4424, 4428, 4542, 4842, 6229, 7023, 7291, 7354, 7356, 7358, 9018,
    9033, 9196, 9219, 9237, 9736, 9816, 10220, 10263, 10376, 10432, 10433, 10503, 10506, 10596, 10811, 10812,
    10813, 11032, 11489, 11517, 11519, 11520, 12258, 12902, 14861
);
INSERT INTO `coa_boss_leash` (`entry`, `radius`, `target`) VALUES
(644, 55, 0), -- Rhahk'Zor
(1666, 55, 0), -- Kam Deepfury
(1696, 55, 0), -- Targorr the Dread
(1717, 55, 0), -- Hamhock
(3975, 55, 0), -- Herod
(3981, 55, 0), -- Vorrel Sengutz
(4274, 55, 0), -- Fenrus the Devourer
(4424, 55, 0), -- Aggem Thorncurse
(4428, 55, 0), -- Death Speaker Jargba
(4542, 55, 0), -- High Inquisitor Fairbanks
(4842, 55, 0), -- Earthcaller Halmgar
(6229, 55, 0), -- Crowd Pummeler 9-60
(7023, 55, 0), -- Obsidian Sentinel
(7291, 55, 0), -- Galgann Firehammer
(7354, 55, 0), -- Ragglesnout
(7356, 55, 0), -- Plaguemaw the Rotting
(7358, 55, 0), -- Amnennar the Coldbringer
(9018, 55, 0), -- High Interrogator Gerstahn
(9033, 55, 0), -- General Angerforge
(9196, 55, 0), -- Highlord Omokk
(9219, 55, 0), -- Chop'gog the Butcher
(9237, 55, 0), -- War Master Voone
(9736, 55, 0), -- Quartermaster Zigris
(9816, 55, 0), -- Pyroguard Emberseer
(10220, 55, 0), -- Halycon
(10263, 55, 0), -- Xot'hot the Burning
(10376, 55, 0), -- Crystal Fang
(10432, 55, 0), -- Vectus
(10433, 55, 0), -- Marduk Blackpool
(10503, 55, 0), -- Jandice Barov
(10506, 55, 0), -- Kirtonos the Herald
(10596, 55, 0), -- Mother Smolderweb
(10811, 55, 0), -- Archivist Galford
(10812, 55, 0), -- Grand Crusader Dathrohan
(10813, 55, 0), -- Balnazzar
(11032, 55, 0), -- Malor the Zealous
(11489, 55, 0), -- Tendris Warpwood
(11517, 55, 0), -- Oggleflint
(11519, 55, 0), -- Bazzalan
(11520, 55, 0), -- Taragaman the Hungerer
(12258, 55, 0), -- Razorlash
(12902, 55, 0), -- Lorgus Jett
(14861, 55, 0); -- Blood Steward of Kirtonos
