-- Butterflies (161847) freed for A Trail of Petals (1660017) follow at one of twelve spots around the player
-- instead of all at the same distance and angle, where they stacked on one point
DELETE FROM `smart_scripts` WHERE `entryorguid` = 161847 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`,
    `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`,
    `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
    `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
    `target_y`, `target_z`, `target_o`, `comment`) VALUES
(161847, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - On Just Summoned - Store the summoner'),
(161847, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 31, 1, 12, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Linked - Pick one of twelve places around the summoner'),
(161847, 0, 2, 0, 1, 1, 100, 1, 0, 0, 0, 0, 0, 0, 29, 2, 100, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 1 - Follow the summoner 2 yd away at 100 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 3, 0, 1, 2, 100, 1, 0, 0, 0, 0, 0, 0, 29, 3, 115, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 2 - Follow the summoner 3 yd away at 115 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 4, 0, 1, 4, 100, 1, 0, 0, 0, 0, 0, 0, 29, 4, 130, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 3 - Follow the summoner 4 yd away at 130 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 5, 0, 1, 8, 100, 1, 0, 0, 0, 0, 0, 0, 29, 2, 145, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 4 - Follow the summoner 2 yd away at 145 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 6, 0, 1, 16, 100, 1, 0, 0, 0, 0, 0, 0, 29, 3, 160, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 5 - Follow the summoner 3 yd away at 160 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 7, 0, 1, 32, 100, 1, 0, 0, 0, 0, 0, 0, 29, 4, 175, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 6 - Follow the summoner 4 yd away at 175 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 8, 0, 1, 64, 100, 1, 0, 0, 0, 0, 0, 0, 29, 2, 190, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 7 - Follow the summoner 2 yd away at 190 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 9, 0, 1, 128, 100, 1, 0, 0, 0, 0, 0, 0, 29, 3, 205, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 8 - Follow the summoner 3 yd away at 205 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 10, 0, 1, 256, 100, 1, 0, 0, 0, 0, 0, 0, 29, 4, 220, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 9 - Follow the summoner 4 yd away at 220 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 11, 0, 1, 512, 100, 1, 0, 0, 0, 0, 0, 0, 29, 2, 235, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 10 - Follow the summoner 2 yd away at 235 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 12, 0, 1, 1024, 100, 1, 0, 0, 0, 0, 0, 0, 29, 3, 250, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 11 - Follow the summoner 3 yd away at 250 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn'),
(161847, 0, 13, 0, 1, 2048, 100, 1, 0, 0, 0, 0, 0, 0, 29, 4, 265, 161848, 161847, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Butterfly - Place 12 - Follow the summoner 4 yd away at 265 degrees; within 5.5 yd of Eldya credit Butterflies delivered and despawn');
