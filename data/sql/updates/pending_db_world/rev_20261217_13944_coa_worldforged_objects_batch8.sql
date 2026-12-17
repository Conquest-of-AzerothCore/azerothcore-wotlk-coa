-- Worldforged pickups batch 8 (#13944, #13952, #14686, #15933, #15868, #14991, #16054,
-- #15429, #14383, #14507, #13943, #14765, #15406, #15433, #15939, #15434, #15970, #10114,
-- #15037, #15227, #15940, #15960): idempotent placement, height, model, scale, and duplicate fixes.

-- #13944: Ancient Wand (entry 254565, guid 6941319, Badlands) floating +0.489 yd above floor (241.666)
UPDATE `gameobject`
SET `position_z` = 241.666
WHERE `guid` = 6941319 AND `id` = 254565 AND `map` = 0 AND `position_z` BETWEEN 242.15 AND 242.16;

-- #13952: Havenfire Crown (entry 90623, guid 6940602, Eastern Plaguelands) floating +0.695 yd above floor (146.791)
UPDATE `gameobject`
SET `position_z` = 146.791
WHERE `guid` = 6940602 AND `id` = 90623 AND `map` = 0 AND `position_z` BETWEEN 147.48 AND 147.49;

-- #14686: Rot Hide Harness (entry 90317, guid 6940976, Fenris Keep) stuck in wall (clr 0.078)
UPDATE `gameobject`
SET `position_x` = 992.323, `position_y` = 599.010, `position_z` = 54.950
WHERE `guid` = 6940976 AND `id` = 90317 AND `map` = 0
  AND `position_x` BETWEEN 993.60 AND 993.62 AND `position_y` BETWEEN 595.57 AND 595.59;

-- #15933: Forgotten Shipment (entry 95807, guid 6940500, Westfall) clipped into tree (clr 0.274)
UPDATE `gameobject`
SET `position_x` = -9901.212, `position_y` = 810.274, `position_z` = 22.930
WHERE `guid` = 6940500 AND `id` = 95807 AND `map` = 0
  AND `position_x` BETWEEN -9903.82 AND -9903.80 AND `position_y` BETWEEN 809.43 AND 809.45;

-- #15868: Minstrel's Banjo / Minstrel's Magic (entry 517223, guid 6941957, Felwood) clipped into trees (clr 0.142)
UPDATE `gameobject`
SET `position_x` = 4144.851, `position_y` = -839.236, `position_z` = 256.609
WHERE `guid` = 6941957 AND `id` = 517223 AND `map` = 1
  AND `position_x` BETWEEN 4141.69 AND 4141.71 AND `position_y` BETWEEN -836.21 AND -836.19;

-- #14991: Fine Silk Wraps (entry 1345053, guid 6941732, Nightsong Woods) buried -0.965 yd below floor
UPDATE `gameobject`
SET `position_z` = 175.546
WHERE `guid` = 6941732 AND `id` = 1345053 AND `map` = 1 AND `position_z` BETWEEN 174.58 AND 174.59;

-- #16054: Zamael's Corrupted Twilight (entry 68379, guid 6941365, Searing Gorge) buried -2.048 yd below floor
UPDATE `gameobject`
SET `position_z` = 337.532
WHERE `guid` = 6941365 AND `id` = 68379 AND `map` = 0 AND `position_z` BETWEEN 335.48 AND 335.49;

-- #15429: Ogre Fire Poker (entry 518063, guid 6940822, Badlands) floating +0.523 yd above floor
UPDATE `gameobject`
SET `position_z` = 241.681
WHERE `guid` = 6940822 AND `id` = 518063 AND `map` = 0 AND `position_z` BETWEEN 242.20 AND 242.21;

-- #14383: Old Ogre Relic (entry 254669, guid 6940837, Burning Steppes) floating +0.199 yd above floor
UPDATE `gameobject`
SET `position_z` = 164.401
WHERE `guid` = 6940837 AND `id` = 254669 AND `map` = 0 AND `position_z` BETWEEN 164.59 AND 164.61;

-- #14507: Scarlet Knight Sword (entry 340061, guid 6941024, Western Plaguelands) floating +0.179 yd above floor
UPDATE `gameobject`
SET `position_z` = 91.028
WHERE `guid` = 6941024 AND `id` = 340061 AND `map` = 0 AND `position_z` BETWEEN 91.20 AND 91.21;

-- #13943: Half Buried Chest (entry 518086, guid 6940493, Badlands) floating +0.148 yd above floor
UPDATE `gameobject`
SET `position_z` = 233.409
WHERE `guid` = 6940493 AND `id` = 518086 AND `map` = 0 AND `position_z` BETWEEN 233.55 AND 233.56;

-- #14765: Fragment of K'aresh (entry 1345056, guid 6940506, Deadwind Pass) on surface +81.6 yd above Master's Cellar
UPDATE `gameobject`
SET `position_x` = -11182.752, `position_y` = -1922.750, `position_z` = -14.683
WHERE `guid` = 6940506 AND `id` = 1345056 AND `map` = 0
  AND `position_x` BETWEEN -11189.61 AND -11189.59 AND `position_z` BETWEEN 66.93 AND 66.94;

-- #15406, #15433: Embershard Choker (entry 254668, guid 6940425, Burning Steppes) -63 yd below Blackrock bridge
UPDATE `gameobject`
SET `position_x` = -7885.941, `position_y` = -1141.911, `position_z` = 198.098
WHERE `guid` = 6940425 AND `id` = 254668 AND `map` = 0
  AND `position_x` BETWEEN -7889.91 AND -7889.89 AND `position_z` BETWEEN 135.32 AND 135.33;

-- #15939: Muckrake's Soup Bowl (entry 254341, guid 6940777, Alterac Mountains) trapped under floor (hd 1.905)
UPDATE `gameobject`
SET `position_x` = 630.426, `position_y` = -302.707, `position_z` = 152.887
WHERE `guid` = 6940777 AND `id` = 254341 AND `map` = 0
  AND `position_x` BETWEEN 628.79 AND 628.81 AND `position_z` BETWEEN 150.68 AND 150.69;

-- #15434: Gordunni Thumbtack (entry 1345062, guid 6941998, Feralas) snapped 109 yd above Gordunni Outpost cave
UPDATE `gameobject`
SET `position_z` = 149.909
WHERE `guid` = 6941998 AND `id` = 1345062 AND `map` = 1 AND `position_z` BETWEEN 259.03 AND 259.04;

-- #15970: Infiltrator's Shield (entry 95940, guid 6941868, Ashenvale) placed 54 yd above Dor'Danil Barrow Den
UPDATE `gameobject`
SET `position_x` = 1820.317, `position_y` = -2748.491, `position_z` = 47.790
WHERE `guid` = 6941868 AND `id` = 95940 AND `map` = 1
  AND `position_x` BETWEEN 1797.43 AND 1797.45 AND `position_z` BETWEEN 102.10 AND 102.11;

-- #10114: Ogre Cloth (entry 1345102, guid 6940819, Badlands) duplicate open-wilderness spawn 93 yd from Ogre Camp 6940590
DELETE FROM `gameobject`
WHERE `guid` = 6940819 AND `id` = 1345102 AND `map` = 0
  AND `position_x` BETWEEN -7056.21 AND -7056.19 AND `position_y` BETWEEN -2464.21 AND -2464.19;

-- #15037: The One Candle (entry 90239, guid 6941210, Fargodeep Mine) oversized 2.58 yd tall at size 1.0 and buried -0.210 yd
UPDATE `gameobject_template`
SET `size` = 0.35
WHERE `entry` = 90239 AND `displayId` = 1049447 AND `size` BETWEEN 0.99 AND 1.01;

UPDATE `gameobject`
SET `position_z` = 26.324
WHERE `guid` = 6941210 AND `id` = 90239 AND `map` = 0 AND `position_z` BETWEEN 26.11 AND 26.12;

-- #15227: Dead Slave (entry 68406, guid 6941099, Searing Gorge) rendered with loose-paper display 1015781 and floated +0.159 yd
UPDATE `gameobject_template`
SET `displayId` = 2612, `size` = 1.00
WHERE `entry` = 68406 AND `displayId` = 1015781;

UPDATE `gameobject`
SET `position_z` = 178.119
WHERE `guid` = 6941099 AND `id` = 68406 AND `map` = 0 AND `position_z` BETWEEN 178.27 AND 178.28;

-- #15940: Earth Infused Offering (entry 95763, guid 6940407, Arathi Highlands) used giant display 63518 and floated +0.147 yd
UPDATE `gameobject_template`
SET `displayId` = 1070109, `size` = 0.25
WHERE `entry` = 95763 AND `displayId` = 63518;

UPDATE `gameobject`
SET `position_z` = 17.370, `rotation0` = 0, `rotation1` = 0.707107, `rotation2` = 0, `rotation3` = 0.707107
WHERE `guid` = 6940407 AND `id` = 95763 AND `map` = 0 AND `position_z` BETWEEN 17.51 AND 17.52;

-- #15960: Fisher's Misfortune (entry 515834, guid 6941737, Steamwheedle Port dock) used giant display 63518
UPDATE `gameobject_template`
SET `displayId` = 1070109, `size` = 0.25
WHERE `entry` = 515834 AND `displayId` = 63518;

UPDATE `gameobject`
SET `rotation0` = 0, `rotation1` = 0.707107, `rotation2` = 0, `rotation3` = 0.707107
WHERE `guid` = 6941737 AND `id` = 515834 AND `map` = 1
  AND `position_x` BETWEEN -6930.30 AND -6930.28 AND `position_y` BETWEEN -4925.21 AND -4925.19;
