-- Juliette Livingston (991521) goes back to her shack by the river, at its alchemy table, across the road from
-- Romeno's (#14104). Her hilltop spot from #12738 was estimated from the terrain; no source placed her there.
UPDATE `creature` SET `position_x` = -445.7, `position_y` = -938.0, `position_z` = 38.26, `orientation` = 2.2
WHERE `guid` = 9951029 AND `id` = 991521;

-- The estimated quest markers that sat over her old spot follow her (1353, 1355, 1357, 1401).
UPDATE `quest_poi_points` SET `X` = -446, `Y` = -938
WHERE `QuestID` IN (1353, 1355, 1357, 1401) AND `X` = -232 AND `Y` = -1188;
