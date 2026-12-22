-- Azzar Faire Trash 2300135 and Beer Mug 2300146 named only the first-time quest in Data8, so the client refused the daily.
-- Ascension's gameobject cache (hertigservices/ascension-data, captured 2026-09-04) has Data8 = 0 for both.
UPDATE `gameobject_template` SET `Data8` = 0 WHERE `entry` IN (2300135, 2300146) AND `type` = 3;
