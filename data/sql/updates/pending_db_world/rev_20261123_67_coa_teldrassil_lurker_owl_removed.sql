-- A Webwood Lurker (1998) and a Strigid Owl (1995) on Teldrassil removed in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` IN (47378, 47520);
DELETE FROM `creature` WHERE (`guid` = 47520 AND `id` = 1998) OR (`guid` = 47378 AND `id` = 1995);
