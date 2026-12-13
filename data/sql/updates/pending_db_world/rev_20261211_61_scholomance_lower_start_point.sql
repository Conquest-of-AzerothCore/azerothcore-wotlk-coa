-- Lower Scholomance (51, Heroic 52, Mythic 53) starts on the spot at the foot of the stairs taken in game by a tester;
-- the previous point was about a yard beside it.
UPDATE `lfg_dungeon_template` SET `position_x` = 178.20132, `position_y` = 44.359287, `position_z` = 88.753, `orientation` = 4.7416816
WHERE `dungeonId` IN (51, 52, 53);
