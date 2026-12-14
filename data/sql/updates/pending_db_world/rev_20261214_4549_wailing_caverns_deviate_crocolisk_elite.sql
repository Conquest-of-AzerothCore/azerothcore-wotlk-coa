-- Deviate Crocolisk (5053) and its Heroic (105053) and Mythic (205053) copies are elite on Ascension
-- (db.exil.es export of 2026-09-13: rank 1; AzerothCore data: rank 0).
UPDATE `creature_template` SET `rank` = 1 WHERE `entry` IN (5053, 105053, 205053);
