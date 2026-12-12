-- Dungeon Stat Parity (Point 1):
-- 1.A Remove passive out-of-combat Evasion (4086, +25% Dodge) from Blood Steward of Kirtonos (14861).
-- 1.B Fix Ghamoo-ra (4887, 104887, 204887) ArmorModifier from 20 to 1 (92,820 -> 4,641 armor at lvl 63).
-- 1.C Fix Doctor Theolen Krastinov Heroic (111261) DamageModifier from 52.68 to 17.56 (fixes accidental 3x above Mythic 37.8).
-- 1.D Rebalance extreme/non-blizzlike 5-man dungeon creature_template_resistance values to Ascension Live logs.

-- 1.A Blood Steward of Kirtonos (14861): full-block smart_scripts rewrite removing id=0 (Cast Evasion 4086 OOC).
DELETE FROM `smart_scripts` WHERE `entryorguid` = 14861 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(14861, 0, 1, 0, 0, 0, 100, 16, 10000, 13000, 25000, 25000, 0, 0, 11, 22371, 32, 0, 0, 0, 0, 6, 20, 0, 1, 22371, 0.0, 0.0, 0.0, 0.0, 'Blood Steward of Kirtonos - In Combat - Cast Curse of Impotence'),
(14861, 0, 2, 0, 0, 0, 100, 16, 5000, 5000, 25000, 25000, 0, 0, 11, 12493, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Blood Steward of Kirtonos - In Combat - Cast Curse of Weakness'),
(14861, 0, 3, 0, 0, 0, 100, 16, 7000, 7000, 20000, 20000, 0, 0, 11, 3609, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Blood Steward of Kirtonos - In Combat - Cast Paralyzing Poison'),
(14861, 0, 9000, 0, 0, 0, 100, 0, 6000, 8000, 15000, 17000, 0, 0, 11, 2100174, 2, 0, 0, 0, 0, 5, 0, 1, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Blood Steward of Kirtonos - Ascension kit - In Combat (first 6-8 s, then every 15-17 s) - Cast ''Curse of Impotence'''),
(14861, 0, 9001, 0, 0, 0, 100, 0, 6900, 8900, 15000, 17000, 0, 0, 11, 2100175, 2, 0, 0, 0, 0, 5, 0, 1, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Blood Steward of Kirtonos - Ascension kit - In Combat (first 6.9-8.9 s, then every 15-17 s) - Cast ''Curse of Weakness'''),
(14861, 0, 9002, 0, 0, 0, 100, 0, 6000, 9000, 18000, 22000, 0, 0, 11, 3609, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 'Blood Steward of Kirtonos - Ascension kit - In Combat (first 6-9 s, then every 18-22 s) - Cast ''Paralyzing Poison''');

-- 1.B Ghamoo-ra (Blackfathom Deeps): normalize ArmorModifier from 20 to 1 across Normal/Heroic/Mythic.
UPDATE `creature_template` SET `ArmorModifier` = 1 WHERE `entry` IN (4887, 104887, 204887);

-- 1.C Doctor Theolen Krastinov (Scholomance Heroic): restore Heroic DamageModifier from 52.68 to 17.56.
UPDATE `creature_template` SET `DamageModifier` = 17.56 WHERE `entry` = 111261;

-- 1.D 5-man dungeon creature_template_resistance parity (Ascension Live logs).
-- Remove zeroed resistance rows (ObjectMgr::LoadCreatureTemplateResistances defaults missing schools to 0).

-- Stratholme: Hearthsinger Forresten, The Unforgiven, Spectral Citizen, Ghostly Citizen (all schools 168-171 -> 0).
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (
  10558, 110558, 210558,
  10516, 110516, 210516,
  10384, 110384, 210384,
  10385, 110385, 210385
);

-- Blackrock Depths: zero out non-thematic / inflated resistances.
-- Golem Lord Argelmach (Nature 174 -> 0); Warbringer Construct (all 270/108 -> 0).
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (
  8983, 108983, 208983,
  8905, 108905, 208905
);
-- Anvilrage trash (Fire 100 -> 0, keeping Shadow 20); Ragereaver Golem (Nat/Fro/Sha/Arc 110 -> 0, Fire capped below).
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (
  8889, 108889, 208889,
  8890, 108890, 208890,
  8891, 108891, 208891,
  8892, 108892, 208892,
  8893, 108893, 208893,
  8894, 108894, 208894
) AND `School` = 2;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (8906, 108906, 208906) AND `School` IN (3, 4, 5, 6);
UPDATE `creature_template_resistance` SET `Resistance` = 55 WHERE `CreatureID` IN (8906, 108906, 208906) AND `School` = 2;
-- Lord Incendius & Fireguard Destroyer (Fire 275 -> 75, off-schools 55 -> 0).
UPDATE `creature_template_resistance` SET `Resistance` = 75 WHERE `CreatureID` IN (9017, 109017, 209017, 8911, 208911) AND `School` = 2;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (9017, 109017, 209017, 8911, 208911) AND `School` IN (3, 4, 5, 6);
-- Molten War Golem (Fire 280 -> 135, keeping Frost -140 vulnerability).
UPDATE `creature_template_resistance` SET `Resistance` = 135 WHERE `CreatureID` IN (8908, 108908, 208908) AND `School` = 2;
-- Ironhand Guardian (D0 only: Nature 290 -> 75, off-schools 58 -> 0).
UPDATE `creature_template_resistance` SET `Resistance` = 75 WHERE `CreatureID` = 8982 AND `School` = 3;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` = 8982 AND `School` IN (2, 4, 5, 6);

-- Dire Maul: remove off-school/inflated resistances and cap thematic schools to Ascension Live (~6.7-18.4%).
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (14506, 114506, 214506) AND `School` = 6;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (13196, 113196, 213196) AND `School` = 5;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (13285, 113285) AND `School` IN (2, 4, 5, 6);
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (13276, 113276) AND `School` = 2;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (11484, 111484, 211484) AND `School` IN (2, 3, 4, 5);
UPDATE `creature_template_resistance` SET `Resistance` = 65 WHERE `CreatureID` IN (11484, 111484, 211484) AND `School` = 6;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (14399, 114399, 214399) AND `School` IN (2, 4, 5);
UPDATE `creature_template_resistance` SET `Resistance` = 65 WHERE `CreatureID` IN (14399, 114399, 214399) AND `School` = 6;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` = 14690;
UPDATE `creature_template_resistance` SET `Resistance` = 75 WHERE `CreatureID` IN (11489, 111489, 211489) AND `School` = 3;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (11489, 111489, 211489) AND `School` IN (2, 4, 5, 6);
UPDATE `creature_template_resistance` SET `Resistance` = 25 WHERE `CreatureID` IN (11492, 111492, 211492) AND `School` = 3;
UPDATE `creature_template_resistance` SET `Resistance` = 65 WHERE `CreatureID` IN (11480, 111480, 211480, 11483, 111483, 211483, 11453, 111453, 211453) AND `School` = 6;
UPDATE `creature_template_resistance` SET `Resistance` = 65 WHERE `CreatureID` IN (11455, 111455, 211455) AND `School` = 5;
UPDATE `creature_template_resistance` SET `Resistance` = 65 WHERE `CreatureID` IN (11457, 111457, 211457) AND `School` = 2;

-- Sunken Temple: Nightmare dragons/whelps (Nature 200 & Shadow 147-204 -> 0).
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (
  5277, 105277, 205277,
  5280, 105280, 205280,
  5283, 105283, 205283,
  8319, 108319, 208319
);

-- Wailing Caverns: Deviate Shambler (Fir/Fro/Sha/Arc 100 -> 0, Nature 100 -> 85).
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (5761, 105761, 205761) AND `School` IN (2, 4, 5, 6);
UPDATE `creature_template_resistance` SET `Resistance` = 85 WHERE `CreatureID` IN (5761, 105761, 205761) AND `School` = 3;

-- Razorfen Kraul: Earthbreaker & Beast Trainer (Fire 70, Shadow 100 -> 0).
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (
  4525, 104525, 204525,
  4531, 104531, 204531
);

-- Gnomeregan: Dark Iron Agent & Ambassador (Arcane 100 -> 0); Irradiated Horror (Nature 145 -> 70, keeping 29 others).
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (6212, 106212, 206212, 6228) AND `School` = 6;
UPDATE `creature_template_resistance` SET `Resistance` = 70 WHERE `CreatureID` IN (6220, 106220, 206220) AND `School` = 3;

-- Upper Blackrock Spire: Emberseer & Blackrock/Chromatic dragonkin Fire/all-school resistance caps.
UPDATE `creature_template_resistance` SET `Resistance` = 70 WHERE `CreatureID` IN (9816, 109816, 209816) AND `School` = 2;
UPDATE `creature_template_resistance` SET `Resistance` = 65 WHERE `CreatureID` IN (10366, 110366, 210366, 10371, 110371, 210371) AND `School` = 2;
UPDATE `creature_template_resistance` SET `Resistance` = 35 WHERE `CreatureID` IN (9096, 109096, 209096) AND `School` = 2;
UPDATE `creature_template_resistance` SET `Resistance` = 15 WHERE `CreatureID` IN (10083, 110083, 210083, 10372, 110372, 210372) AND `School` = 2;
-- Chromatic dragonkin (D0 only: Heroic/Mythic templates 110447/210447, 110814/210814, 110442/210442 already have 0 resistance).
UPDATE `creature_template_resistance` SET `Resistance` = 35 WHERE `CreatureID` IN (10447, 10814) AND `School` IN (2, 3, 4, 5, 6);
UPDATE `creature_template_resistance` SET `Resistance` = 15 WHERE `CreatureID` = 10442 AND `School` IN (2, 3, 4, 5, 6);

-- Scholomance: Ras Frostwhisper, Vectus, Marduk Blackpool, Plagued Hatchling caps.
UPDATE `creature_template_resistance` SET `Resistance` = 70 WHERE `CreatureID` IN (10508, 110508, 210508, 10432, 110432, 210432) AND `School` = 4;
UPDATE `creature_template_resistance` SET `Resistance` = 70 WHERE `CreatureID` IN (10433, 110433, 210433) AND `School` = 5;
UPDATE `creature_template_resistance` SET `Resistance` = 70 WHERE `CreatureID` IN (10678, 110678, 210678) AND `School` = 6;

-- Maraudon: Noxxion, Lord Vyletongue, Theradrim Guardian.
UPDATE `creature_template_resistance` SET `Resistance` = 75 WHERE `CreatureID` IN (13282, 113282, 213282) AND `School` = 3;
UPDATE `creature_template_resistance` SET `Resistance` = 60 WHERE `CreatureID` IN (13282, 113282, 213282) AND `School` = 4;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (13282, 113282, 213282) AND `School` IN (2, 5, 6);
UPDATE `creature_template_resistance` SET `Resistance` = 70 WHERE `CreatureID` IN (12236, 112236, 212236) AND `School` = 6;
UPDATE `creature_template_resistance` SET `Resistance` = 25 WHERE `CreatureID` IN (11784, 111784, 211784) AND `School` = 3;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` IN (11784, 111784, 211784) AND `School` IN (2, 4, 5, 6);

-- Razorfen Downs: Skeletal Frostweaver (Frost 190 -> 55).
UPDATE `creature_template_resistance` SET `Resistance` = 55 WHERE `CreatureID` IN (7341, 107341, 207341) AND `School` = 4;
