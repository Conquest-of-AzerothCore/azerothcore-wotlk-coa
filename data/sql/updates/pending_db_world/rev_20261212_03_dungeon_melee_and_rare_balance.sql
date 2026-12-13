-- Dungeon Melee Calibration & Rare Boss Scaling (Point 2, pure numerical balance; no SmartAI/behavior changes):
-- 2.A Normalize 26 Razorfen Kraul (map 47) elite/rare-elite trash mobs and Dire Maul Gordok Mage-Lord (11444)
--     from M+/boss-median contamination to 19-dungeon (rank=1, unit_class) medians.
-- 2.B Fix 5 Heroic/Mythic/Normal DamageModifier inversions (Doom'rel, War Master Voone, Skeletal Berserker,
--     Smolderthorn Shadow Hunter, Eldreth Seether).
-- 2.C Correct BRS fast-swing boss melee DPS outliers (Halycon BAT=1100, Shadow Hunter Vosh'gajin BAT=1300)
--     to match peer BRS boss DPS (Creature::CalculateMinMaxDamage already multiplies per-hit by BAT/1000).
-- 2.D Restore lvl 63, class boss DamageModifier, and coa_dungeon_health on 7 killable vanilla rare bosses
--     plus companion pet-appropriate coa_dungeon_health/level on Ferra (14308, matching Pimgib 14349).

-- 2.A Razorfen Kraul (map 47) contaminated rank=1/2 elites -> (rank=1, unit_class) medians.
-- Class 1 (Warrior elites): Heroic = 4.37, Mythic = 11.14.
UPDATE `creature_template` SET `DamageModifier` = 4.37 WHERE `entry` IN (
  104436, 104442, 104511, 104531, 104538, 104539, 104541, 104623
);
UPDATE `creature_template` SET `DamageModifier` = 11.14 WHERE `entry` IN (
  204435, 204436, 204437, 204438, 204442, 204511, 204512, 204514,
  204530, 204531, 204538, 204539, 204541, 204623, 206035
);

-- Class 2 (Paladin elites): Heroic = 4.69, Mythic = 12.13.
UPDATE `creature_template` SET `DamageModifier` = 4.69 WHERE `entry` IN (104440, 104523, 104525);
UPDATE `creature_template` SET `DamageModifier` = 12.13 WHERE `entry` IN (
  204427, 204440, 204515, 204517, 204518, 204519, 204520, 204522, 204523, 204525
);

-- Class 8 (Mage elite Death's Head Adept): Heroic already 6.00, Mythic = 15.30.
UPDATE `creature_template` SET `DamageModifier` = 15.30 WHERE `entry` = 204516;

-- Dire Maul Gordok Mage-Lord (11444, rank=1, class=8; Live avg melee 124.6): Mage elite medians.
UPDATE `creature_template` SET `DamageModifier` = 6.00 WHERE `entry` = 111444;
UPDATE `creature_template` SET `DamageModifier` = 15.30 WHERE `entry` = 211444;

-- 2.B Heroic/Mythic/Normal DamageModifier inversions.
UPDATE `creature_template` SET `DamageModifier` = 9.68 WHERE `entry` = 109039; -- Doom'rel Heroic (was 26.02 > Mythic 20.61)
UPDATE `creature_template` SET `DamageModifier` = 13.47 WHERE `entry` = 109237; -- War Master Voone Heroic (was 7.398 < Normal 7.50)
UPDATE `creature_template` SET `DamageModifier` = 5.41 WHERE `entry` = 210391; -- Skeletal Berserker Mythic (was 1.28 < Heroic 2.12 < Normal 3.50)
UPDATE `creature_template` SET `DamageModifier` = 3.67 WHERE `entry` = 109265; -- Smolderthorn Shadow Hunter Heroic (was 1.77 < Normal 4.286)
UPDATE `creature_template` SET `DamageModifier` = 4.37 WHERE `entry` = 111469; -- Eldreth Seether Heroic (was 1.95 < Normal 5.00)
UPDATE `creature_template` SET `DamageModifier` = 11.14 WHERE `entry` = 211469; -- Eldreth Seether Mythic (was 15.46)

-- 2.C Fast-swing Blackrock Spire boss melee DPS outliers (remove 2000/BAT inflation).
UPDATE `creature_template` SET `DamageModifier` = 13.20 WHERE `entry` = 110220; -- Halycon Heroic (BAT=1100, was 23.59)
UPDATE `creature_template` SET `DamageModifier` = 45.00 WHERE `entry` = 210220; -- Halycon Mythic (BAT=1100, was 85.07)
UPDATE `creature_template` SET `DamageModifier` = 12.55 WHERE `entry` = 109236; -- Shadow Hunter Vosh'gajin Heroic (BAT=1300, was 19.305)
UPDATE `creature_template` SET `DamageModifier` = 47.75 WHERE `entry` = 209236; -- Shadow Hunter Vosh'gajin Mythic (BAT=1300, was 73.458)

-- 2.D Rare dungeon bosses + Ferra (14308): lvl 63 templates, class DamageModifier, and coa_dungeon_health.
UPDATE `creature_template` SET `minlevel` = 63, `maxlevel` = 63 WHERE `entry` IN (
  106228, 206228, -- Dark Iron Ambassador
  114686, 214686, -- Lady Falther'ess
  114308, 214308 -- Ferra
);

UPDATE `creature_template` SET `DamageModifier` = 18.69 WHERE `entry` IN (106228, 114686); -- Paladin boss Heroic median
UPDATE `creature_template` SET `DamageModifier` = 39.72 WHERE `entry` IN (206228, 214686); -- Paladin boss Mythic median
UPDATE `creature_template` SET `DamageModifier` = 11.35 WHERE `entry` = 108580; -- Atal'alarion Heroic (BAT=3000)
UPDATE `creature_template` SET `DamageModifier` = 25.25 WHERE `entry` = 208580; -- Atal'alarion Mythic (BAT=3000)
UPDATE `creature_template` SET `DamageModifier` = 17.03 WHERE `entry` = 110081; -- Dustwraith Heroic (Warrior boss median)
UPDATE `creature_template` SET `DamageModifier` = 37.87 WHERE `entry` = 210081; -- Dustwraith Mythic (Warrior boss median)
UPDATE `creature_template` SET `DamageModifier` = 11.85 WHERE `entry` = 109718; -- Ghok Bashguud Heroic (matches peer Bannok Grimaxe; keep logged Mythic 31.7)
UPDATE `creature_template` SET `DamageModifier` = 24.11 WHERE `entry` = 110393; -- Skul Heroic (Mage boss median)
UPDATE `creature_template` SET `DamageModifier` = 51.93 WHERE `entry` = 210393; -- Skul Mythic (Mage boss median)

DELETE FROM `coa_dungeon_health` WHERE (`map_id`, `difficulty`, `creature_entry`) IN (
  (90, 1, 6228), (90, 2, 6228),
  (109, 1, 8580), (109, 2, 8580),
  (129, 1, 14686), (129, 2, 14686),
  (209, 1, 10081), (209, 2, 10081),
  (229, 1, 9718), (229, 2, 9718),
  (230, 1, 8923), (230, 2, 8923),
  (329, 1, 10393), (329, 2, 10393),
  (429, 1, 14308), (429, 2, 14308)
);
INSERT INTO `coa_dungeon_health` (`map_id`, `difficulty`, `creature_entry`, `max_health`, `evidence`, `source`) VALUES
(90, 1, 6228, 377077, 'model', 'Heroic from Mythic; non-final rare boss model; Dark Iron Ambassador'),
(90, 2, 6228, 490200, 'model', 'non-final rare boss model; Dark Iron Ambassador'),
(109, 1, 8580, 377077, 'model', 'Heroic from Mythic; non-final rare boss model; Atal''alarion'),
(109, 2, 8580, 490200, 'model', 'non-final rare boss model; Atal''alarion'),
(129, 1, 14686, 377077, 'model', 'Heroic from Mythic; non-final rare boss model; Lady Falther''ess'),
(129, 2, 14686, 490200, 'model', 'non-final rare boss model; Lady Falther''ess'),
(209, 1, 10081, 377077, 'model', 'Heroic from Mythic; non-final rare boss model; Dustwraith'),
(209, 2, 10081, 490200, 'model', 'non-final rare boss model; Dustwraith'),
(229, 1, 9718, 377077, 'model', 'Heroic from Mythic; non-final rare boss model; Ghok Bashguud'),
(229, 2, 9718, 490200, 'model', 'non-final rare boss model; Ghok Bashguud'),
(230, 1, 8923, 377077, 'model', 'Heroic from Mythic; non-final rare boss model; Panzor the Invincible'),
(230, 2, 8923, 490200, 'model', 'non-final rare boss model; Panzor the Invincible'),
(329, 1, 10393, 377077, 'model', 'Heroic from Mythic; non-final rare boss model; Skul'),
(329, 2, 10393, 490200, 'model', 'non-final rare boss model; Skul'),
(429, 1, 14308, 72385, 'model', 'Heroic from Mythic; companion boss pet matching Pimgib; Ferra'),
(429, 2, 14308, 94100, 'model', 'companion boss pet matching Pimgib; Ferra');
