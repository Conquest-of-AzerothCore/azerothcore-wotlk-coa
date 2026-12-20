-- Arkorius (254029), from World Edit: turned to face 2.8581 at his spot
UPDATE `creature` SET `orientation` = 2.8581 WHERE `guid` = 12105104 AND `id` = 254029;

-- Night of the Eclipse (254065): the Curse-Binding Rod (12105113) moved by the contributor from the mill's attic crate
-- (its recorded live spot) to a building in Ambermill (World Edit), lying on its side.
UPDATE `gameobject` SET `position_x` = 41.644, `position_y` = 794.531, `position_z` = 71.093, `orientation` = 1.4852,
    `rotation0` = -0.520936, `rotation1` = -0.478151, `rotation2` = -0.478149, `rotation3` = -0.520934 WHERE `guid` = 12105113 AND `id` = 254681;

-- The quest map marker for the rod follows it.
UPDATE `quest_poi_points` SET `X` = 42, `Y` = 795 WHERE `QuestID` = 254065 AND `Idx1` = 1 AND `Idx2` = 0;

-- The in-world diamond: the client's QuestSuperTrack row 32497 points the rod objective at SuperTrack node 8565, the
-- old attic spot, and node positions now ship only in the client's data. The core streams a replacement row only when
-- it carries race masks, so this all-race row keeps the crystal (8566), dreamcatcher (8567) and turn-in (8568) nodes
-- and leaves the rod objective without a node; the client then points at the rod's quest map marker instead.
DELETE FROM `coa_client_quest_super_track` WHERE `ID` = 32497;
INSERT INTO `coa_client_quest_super_track` (`ID`, `QuestID`, `ObjectiveIndex`, `NodeIndex`, `SuperTrackID`, `AllowableRaces`) VALUES
(32497, 254065, 1, 0, 8566, 4294967295),
(32497, 254065, 2, 0, 8567, 4294967295),
(32497, 254065, -1, 0, 8568, 4294967295);

-- Night of the Eclipse: the Collector's Chest (12105112) nudged and turned with World Edit
UPDATE `gameobject` SET `position_x` = -217.014, `position_y` = 813.564, `position_z` = 75.416, `orientation` = 4.3158,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.832549, `rotation3` = 0.553952 WHERE `guid` = 12105112 AND `id` = 254680;
