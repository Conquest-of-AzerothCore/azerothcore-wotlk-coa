-- Qiraji Stinger (item 515380, level 52) lay in the Valley of Trials, a level 1-10 zone (#9746, #12588). Its spawn
-- there (guid 6942050) is removed until its live position is known; the Un'Goro Crater spawn (6942049) stays.
DELETE FROM `gameobject` WHERE `guid` = 6942050 AND `id` = 95938 AND `map` = 1;
