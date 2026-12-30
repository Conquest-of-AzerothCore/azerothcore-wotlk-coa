-- Blackrock Caverns (#11649): the four quest markers offer their quest through the area quest offer script, so the player
-- accepts or declines it. They used to put it straight into the quest log.
UPDATE `creature_template` SET `ScriptName` = 'npc_coa_area_quest_offer' WHERE `entry` IN (49526, 49529, 49530, 49531);
DELETE FROM `creature_queststarter` WHERE `id` IN (49526, 49529, 49530, 49531);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(49526, 28737),
(49529, 28738),
(49530, 28740),
(49531, 28741);
