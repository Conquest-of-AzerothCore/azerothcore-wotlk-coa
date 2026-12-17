-- Fix 28 Kalimdor Worldforged pickups and misplaced/floating/buried spawns (Batch 7)
-- Issues: #15744, #15175, #15168, #15587, #15245, #14942, #14475, #14349, #15979, #14626,
--         #15079, #15174, #15965, #15318, #15077, #15404, #13739, #15081, #15246, #14906,
--         #15870, #15962, #14361, #15967, #13900, #15496, #13749, #15812

-- #15744: Restore Lakebottom Treads (96113) in Feralas to catalog sighting 6901357.
UPDATE `gameobject` SET `position_x` = -4598.242, `position_y` = -25.242, `position_z` = 89.516 WHERE `guid` = 6941897 AND `id` = 96113 AND `map` = 1;

-- #15175: Lower Ember Crown (95933) in Un'Goro Crater to terrain height.
UPDATE `gameobject` SET `position_z` = -183.678 WHERE `guid` = 6941686 AND `id` = 95933 AND `map` = 1;

-- #15168: Lower Shellsplitter Girdle (515727) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = 9.948 WHERE `guid` = 6942164 AND `id` = 515727 AND `map` = 1;

-- #15587: Lower Stuck Scimitar (90562) in Teldrassil cave to floor height.
UPDATE `gameobject` SET `position_z` = 1276.871 WHERE `guid` = 6941560 AND `id` = 90562 AND `map` = 1;

-- #15245: Lower Crystalized Shield (254453) in Azshara to terrain height.
UPDATE `gameobject` SET `position_z` = 96.193 WHERE `guid` = 6941597 AND `id` = 254453 AND `map` = 1;

-- #14942: Restore Ambercoil Pendant (96138) in Feralas to catalog sighting 6901380.
UPDATE `gameobject` SET `position_x` = -5274.760, `position_y` = 1.115, `position_z` = 20.753 WHERE `guid` = 6940038 AND `id` = 96138 AND `map` = 1;

-- #14475: Restore Cursed Fire Scar Pendant (90384) in Ashenvale to catalog sighting 6900936.
UPDATE `gameobject` SET `position_x` = 2365.863, `position_y` = 252.844, `position_z` = 157.131 WHERE `guid` = 6941600 AND `id` = 90384 AND `map` = 1;

-- #14349: Lower Crown of the Great Khan (254296) in Desolace to terrain height.
UPDATE `gameobject` SET `position_z` = 91.554 WHERE `guid` = 6941591 AND `id` = 254296 AND `map` = 1;

-- #15979: Lower Ancient Horde Blade (515741) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = 10.505 WHERE `guid` = 6941396 AND `id` = 515741 AND `map` = 1;

-- #14626: Lower Busted Buckler (96125) in Feralas to terrain height.
UPDATE `gameobject` SET `position_z` = 10.762 WHERE `guid` = 6942254 AND `id` = 96125 AND `map` = 1;

-- #15079: Lower Dunemaul Crusher (515838) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = 7.571 WHERE `guid` = 6941657 AND `id` = 515838 AND `map` = 1;

-- #15174: Lower Dinosaur Tranquilizer (96168) in Un'Goro Crater to terrain height.
UPDATE `gameobject` SET `position_z` = -191.004 WHERE `guid` = 6941635 AND `id` = 96168 AND `map` = 1;

-- #15965: Restore Shorebreeze Sabatons (518302) in Darkshore to catalog sighting 6900679.
UPDATE `gameobject` SET `position_x` = 4908.610, `position_y` = 604.064, `position_z` = 2.140 WHERE `guid` = 6942172 AND `id` = 518302 AND `map` = 1;

-- #15318: Lower Woodbreaker Mallet (90391) in Ashenvale to terrain height.
UPDATE `gameobject` SET `position_z` = 165.481 WHERE `guid` = 6942438 AND `id` = 90391 AND `map` = 1;

-- #15077: Lower Last Stand (515782) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = -37.457 WHERE `guid` = 6941902 AND `id` = 515782 AND `map` = 1;

-- #15404: Lower Bravecrest Chain (518162) in Silithus to terrain height.
UPDATE `gameobject` SET `position_z` = 3.644 WHERE `guid` = 6941492 AND `id` = 518162 AND `map` = 1;

-- #13739: Lower Caravan Guard's Supplies (254274) in Desolace to terrain height.
UPDATE `gameobject` SET `position_z` = 61.198 WHERE `guid` = 6941532 AND `id` = 254274 AND `map` = 1;

-- #15081: Lower Dustwhisper Legguards (515747) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = 30.791 WHERE `guid` = 6941668 AND `id` = 515747 AND `map` = 1;

-- #15246: Lower Spitelash Supply Barrel (254436) in Azshara to terrain height (after Rexxar spawn rebuild).
UPDATE `gameobject` SET `position_z` = 101.553 WHERE `guid` = 6942226 AND `id` = 254436 AND `map` = 1;

-- #14906: Lower Crown of Stone (96112) in Feralas to terrain height.
UPDATE `gameobject` SET `position_z` = 72.622 WHERE `guid` = 6941590 AND `id` = 96112 AND `map` = 1;

-- #15870: Lower Standard Cenarion Spear (356436) in Silithus to terrain height.
UPDATE `gameobject` SET `position_z` = 53.801 WHERE `guid` = 6942235 AND `id` = 356436 AND `map` = 1;

-- #15962: Lower Sun Ritual Necklace (515797) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = 14.955 WHERE `guid` = 6941453 AND `id` = 515797 AND `map` = 1;

-- #14361: Lower Pilfered Crate (515829) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = 3.869 WHERE `guid` = 6942220 AND `id` = 515829 AND `map` = 1;

-- #15967: Lower Sky Guard's Cuirass (1345133) in Tanaris to terrain height.
UPDATE `gameobject` SET `position_z` = 12.063 WHERE `guid` = 6942197 AND `id` = 1345133 AND `map` = 1;

-- #13900: Lower Scorpion Corpse (518464) in Silithus to terrain height.
UPDATE `gameobject` SET `position_z` = -2.305 WHERE `guid` = 6941526 AND `id` = 518464 AND `map` = 1;

-- #15496: Raise Submerged Crescent Blade (515435) in Teldrassil to terrain height.
UPDATE `gameobject` SET `position_z` = 1319.586 WHERE `guid` = 6941448 AND `id` = 515435 AND `map` = 1;

-- #13749: Lower Abandoned Fishing Rod (515441) in Ashenvale to terrain height.
UPDATE `gameobject` SET `position_z` = 107.089 WHERE `guid` = 6941377 AND `id` = 515441 AND `map` = 1;

-- #15812: Restore Claws of the Bear (254472) in Azshara to catalog sighting 6900220.
UPDATE `gameobject` SET `position_x` = 3101.734, `position_y` = -4569.123, `position_z` = 192.032 WHERE `guid` = 6941572 AND `id` = 254472 AND `map` = 1;
