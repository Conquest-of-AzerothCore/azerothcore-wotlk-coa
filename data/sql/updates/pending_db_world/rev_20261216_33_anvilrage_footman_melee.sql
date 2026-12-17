-- The Anvilrage Footman calibration mixed his main swing with much weaker hits (#14793). Ascension's combat logs
-- (2026-07-12 to 2026-08-29) put his main swing at 0.95 to 1.16 times the Anvilrage Guardsman's: use the Guardsman's.
UPDATE `creature_template` SET `DamageModifier` = 5.17 WHERE `entry` = 108892;
UPDATE `creature_template` SET `DamageModifier` = 11.09 WHERE `entry` = 208892;
