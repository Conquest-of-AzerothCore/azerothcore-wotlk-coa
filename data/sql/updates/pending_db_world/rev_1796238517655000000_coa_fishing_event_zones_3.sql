DELETE FROM `coa_fishing_event` WHERE `zone_or_area` IN (16, 28, 47, 139, 357, 361, 440, 490, 618);
INSERT INTO `coa_fishing_event`
    (`zone_or_area`, `event_type`, `entry`, `weight`, `duration_s`, `reward_tokens`, `reward_runes`, `comment`) VALUES
(16, 0, 13887, 2, 0, 2, 100, 'Azshara: 52 Pound Redgill'),
(16, 1, 6349, 1, 60, 4, 200, 'Azshara: Great Wavethrasher'),
(16, 2, 180712, 2, 120, 2, 100, 'Azshara: Stonescale Eel Swarm'),
(28, 0, 13887, 2, 0, 2, 100, 'Western Plaguelands: 52 Pound Redgill'),
(47, 0, 13887, 2, 0, 2, 100, 'The Hinterlands: 52 Pound Redgill'),
(139, 0, 13905, 2, 0, 2, 100, 'Eastern Plaguelands: 29 Pound Salmon'),
(139, 1, 8519, 1, 60, 4, 200, 'Eastern Plaguelands: Blighted Surge'),
(357, 0, 13887, 2, 0, 2, 100, 'Feralas: 52 Pound Redgill'),
(357, 1, 5331, 1, 60, 4, 200, 'Feralas: Hatecrest Warrior'),
(357, 2, 180752, 2, 120, 2, 100, 'Feralas: Teeming Firefin Snapper School'),
(361, 0, 13887, 2, 0, 2, 100, 'Felwood: 52 Pound Redgill'),
(361, 1, 7132, 1, 60, 4, 200, 'Felwood: Toxic Horror'),
(440, 0, 13880, 2, 0, 2, 100, 'Tanaris: 68 Pound Grouper'),
(440, 1, 5431, 1, 60, 4, 200, 'Tanaris: Surf Glider'),
(440, 2, 180712, 2, 120, 2, 100, 'Tanaris: Stonescale Eel Swarm'),
(490, 0, 13887, 2, 0, 2, 100, 'Un''Goro Crater: 52 Pound Redgill'),
(618, 0, 13905, 2, 0, 2, 100, 'Winterspring: 29 Pound Salmon');
