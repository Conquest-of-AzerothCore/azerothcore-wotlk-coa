-- Fix 32 Eastern Kingdoms Worldforged pickups and misplaced/floating/buried spawns (Batch 6)
-- Issues: #14683, #15475, #14589, #14488, #14381, #14628, #13908, #15258, #14796, #14235,
--         #14607, #15506, #14376, #14382, #15451, #12404, #13898, #14334, #15477, #13903,
--         #14568, #7602, #13904, #13906, #13916, #13951, #14508, #15709, #13934, #14506,
--         #14631, #13936

-- #14683: Restore Frozen Finger (95515) to grounded Old Icebeard's cave sighting in Dun Morogh.
UPDATE `gameobject` SET `position_x` = -5658.703, `position_y` = -94.848, `position_z` = 419.892 WHERE `guid` = 6940517 AND `id` = 95515 AND `map` = 0;

-- #15475: Lower Barnacle-Crusted Boarder's Axe (95867) in Arathi Highlands seafloor to measured floorZ.
UPDATE `gameobject` SET `position_z` = -34.512 WHERE `guid` = 6940162 AND `id` = 95867 AND `map` = 0;

-- #14589: Lower The Scorched Runeblade (90497) in Eastern Plaguelands to terrain height.
UPDATE `gameobject` SET `position_z` = 163.872 WHERE `guid` = 6941029 AND `id` = 90497 AND `map` = 0;

-- #14488: Lower Mystic Druid Idol (95766) in Stranglethorn Vale to terrain height.
UPDATE `gameobject` SET `position_z` = 30.046 WHERE `guid` = 6940793 AND `id` = 95766 AND `map` = 0;

-- #14381: Lower Blackrock Shiv (686918) in Burning Steppes to terrain height.
UPDATE `gameobject` SET `position_z` = 137.443 WHERE `guid` = 6941356 AND `id` = 686918 AND `map` = 0;

-- #14628: Lower Blood Drinker (95912) in The Hinterlands to floor height.
UPDATE `gameobject` SET `position_z` = 238.349 WHERE `guid` = 6940142 AND `id` = 95912 AND `map` = 0;

-- #13908: Lower Choker of Hakkar (254393) in Swamp of Sorrows to terrain height.
UPDATE `gameobject` SET `position_z` = 21.003 WHERE `guid` = 6940252 AND `id` = 254393 AND `map` = 0;

-- #15258: Lower Nightmare's Edge (254562) in Swamp of Sorrows to terrain height.
UPDATE `gameobject` SET `position_z` = 24.413 WHERE `guid` = 6940809 AND `id` = 254562 AND `map` = 0;

-- #14796: Lower The Well-Worn Hat (95846) in Arathi Highlands to floor height.
UPDATE `gameobject` SET `position_z` = 80.734 WHERE `guid` = 6941324 AND `id` = 95846 AND `map` = 0;

-- #14235: Lower Syndicate Chopping Axe (254321) in Alterac Mountains to floor height.
UPDATE `gameobject` SET `position_z` = 158.460 WHERE `guid` = 6941187 AND `id` = 254321 AND `map` = 0;

-- #14607: Lower Caretaker's Burden (95840) in Arathi Highlands to floor height.
UPDATE `gameobject` SET `position_z` = 47.338 WHERE `guid` = 6940218 AND `id` = 95840 AND `map` = 0;

-- #15506: Lower Lost Mail Armor (158307) in Searing Gorge to terrain height.
UPDATE `gameobject` SET `position_z` = 144.818 WHERE `guid` = 6941028 AND `id` = 158307 AND `map` = 0;

-- #14376: Lower The Ironjaw (95758) in Stranglethorn Vale to terrain height.
UPDATE `gameobject` SET `position_z` = 12.588 WHERE `guid` = 6941214 AND `id` = 95758 AND `map` = 0;

-- #14382: Lower Radiating Charred Branch (686889) in Burning Steppes to floor height.
UPDATE `gameobject` SET `position_z` = 136.011 WHERE `guid` = 6941043 AND `id` = 686889 AND `map` = 0;

-- #15451: Restore Cursed Drape (96205) in Stranglethorn Vale to its grounded sighting.
UPDATE `gameobject` SET `position_x` = -11505.100, `position_y` = -2685.780, `position_z` = 7.361 WHERE `guid` = 6940286 AND `id` = 96205 AND `map` = 0;

-- #12404, #13898: Lower Fire Poker (95605) in Dun Morogh to floor height.
UPDATE `gameobject` SET `position_z` = 396.098 WHERE `guid` = 6940474 AND `id` = 95605 AND `map` = 0;

-- #14334: Lower Ebonblight Slippers (340123) in Western Plaguelands to terrain height.
UPDATE `gameobject` SET `position_z` = 62.662 WHERE `guid` = 6940414 AND `id` = 340123 AND `map` = 0;

-- #15477: Raise Tracker's Scope (254332) in Hillsbrad Foothills to terrain height.
UPDATE `gameobject` SET `position_z` = 134.062 WHERE `guid` = 6941269 AND `id` = 254332 AND `map` = 0;

-- #13903: Lower Lazy Hat (515600) in Stranglethorn Vale to terrain height.
UPDATE `gameobject` SET `position_z` = 16.628 WHERE `guid` = 6940693 AND `id` = 515600 AND `map` = 0;

-- #14568: Lower Scarlet Chest (518354) in Western Plaguelands to floor height.
UPDATE `gameobject` SET `position_z` = 146.505 WHERE `guid` = 6941020 AND `id` = 518354 AND `map` = 0;

-- #7602: Restore Giant Ruby Eye (254400) in Swamp of Sorrows to its grounded marsh sighting.
UPDATE `gameobject` SET `position_x` = -10427.400, `position_y` = -3662.970, `position_z` = 16.744 WHERE `guid` = 6940540 AND `id` = 254400 AND `map` = 0;

-- #13904: Raise Wizard Cuffs (95733) in Stranglethorn Vale to terrain height.
UPDATE `gameobject` SET `position_z` = 4.260 WHERE `guid` = 6941349 AND `id` = 95733 AND `map` = 0;

-- #13906: Lower Planned Strike Cord (518344) in Swamp of Sorrows to terrain height.
UPDATE `gameobject` SET `position_z` = 22.063 WHERE `guid` = 6940900 AND `id` = 518344 AND `map` = 0;

-- #13916: Lower Drumstick (95604) in Dun Morogh to floor height.
UPDATE `gameobject` SET `position_z` = 386.211 WHERE `guid` = 6940387 AND `id` = 95604 AND `map` = 0;

-- #13951: Lower Sorrow Leggings (90607) in Eastern Plaguelands to terrain height.
UPDATE `gameobject` SET `position_z` = 176.562 WHERE `guid` = 6941114 AND `id` = 90607 AND `map` = 0;

-- #14508: Lower The Sentinel Sharpshooter (340126) in Western Plaguelands to floor height.
UPDATE `gameobject` SET `position_z` = 132.183 WHERE `guid` = 6941045 AND `id` = 340126 AND `map` = 0;

-- #15709: Lower Deathstalker Cape (515367) in Silverpine Forest to terrain height.
UPDATE `gameobject` SET `position_z` = 87.458 WHERE `guid` = 6940325 AND `id` = 515367 AND `map` = 0;

-- #13934: Lower Magmaweave Pantaloons (254643) in Burning Steppes to floor height.
UPDATE `gameobject` SET `position_z` = 133.116 WHERE `guid` = 6940737 AND `id` = 254643 AND `map` = 0;

-- #14506: Lower The Charred Slicer (340120) in Western Plaguelands to terrain height.
UPDATE `gameobject` SET `position_z` = 57.242 WHERE `guid` = 6940242 AND `id` = 340120 AND `map` = 0;

-- #14631: Lower Salvaged Goods (95815) in Westfall to terrain height.
UPDATE `gameobject` SET `position_z` = 11.285 WHERE `guid` = 6940488 AND `id` = 95815 AND `map` = 0;

-- #13936: Lower Freedom Falchion (159997) in Searing Gorge to terrain height.
UPDATE `gameobject` SET `position_z` = 265.388 WHERE `guid` = 6940509 AND `id` = 159997 AND `map` = 0;
