-- Juliette Livingston (991521) goes back to her shack by the river, beside its alchemy table, across the road from
-- Romeno's (#14104). Her hilltop spot from #12738 was estimated from the terrain; no source placed her there.
UPDATE `creature` SET `position_x` = -448.176, `position_y` = -940.342, `position_z` = 37.434, `orientation` = 2.588
WHERE `guid` = 9951029 AND `id` = 991521;

-- The estimated quest markers that sat over her old spot follow her (1353, 1355, 1357, 1401).
UPDATE `quest_poi_points` SET `X` = -448, `Y` = -940
WHERE `QuestID` IN (1353, 1355, 1357, 1401) AND `X` = -232 AND `Y` = -1188;
