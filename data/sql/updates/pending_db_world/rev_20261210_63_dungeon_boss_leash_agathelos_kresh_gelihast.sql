-- Agathelos the Raging (4422), Kresh (3653), Gelihast (6243) and Overlord Ramtusk (4420) reset while still being fought
-- inside their own cave, pool or camp: their leash of 40 to 55 yards from the spawn is shorter than the area they move
-- through. 125, 150, 70 and 100 yards.
UPDATE `coa_boss_leash` SET `radius` = 125 WHERE `entry` = 4422;
UPDATE `coa_boss_leash` SET `radius` = 150 WHERE `entry` = 3653;
UPDATE `coa_boss_leash` SET `radius` = 70 WHERE `entry` = 6243;
UPDATE `coa_boss_leash` SET `radius` = 100 WHERE `entry` = 4420;
