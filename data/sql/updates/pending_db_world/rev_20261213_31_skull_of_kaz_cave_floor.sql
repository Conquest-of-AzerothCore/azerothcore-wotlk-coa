-- Coming into Demonhood (200022): the two Skull of Kaz spawns (9301201) rested on the rock roof of the cave beside
-- Grillok Morzog, so a Demon Hunter inside saw them stuck in the ceiling. They now lie on the cave floor below
-- (server map height measured at each point), and their QuestSuperTrack nodes follow them.
UPDATE `gameobject` SET `position_z` = 42.24 WHERE `guid` = 7912302 AND `id` = 9301201;
UPDATE `gameobject` SET `position_z` = 43.09 WHERE `guid` = 7912303 AND `id` = 9301201;
UPDATE `coa_client_super_track` SET `PositionZ` = 42.24 WHERE `ID` = 18632;
UPDATE `coa_client_super_track` SET `PositionZ` = 43.09 WHERE `ID` = 18633;
