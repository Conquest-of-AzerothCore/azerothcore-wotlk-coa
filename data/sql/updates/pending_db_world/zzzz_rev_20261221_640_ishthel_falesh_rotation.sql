-- Ish'thel Falesh, Gaze of Eldara (#15820, #16501): each school buff cast the next one itself while the staff cast
-- Fire Power every 10 seconds too, so chains piled up and outlived the staff. Only the equip aura now casts them.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_ishthel_falesh_rotation'
    AND `spell_id` IN (201091, 312349, 316349, 320349);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(201091, 'aura_worldforged_ishthel_falesh_rotation'),
(312349, 'aura_worldforged_ishthel_falesh_rotation'),
(316349, 'aura_worldforged_ishthel_falesh_rotation'),
(320349, 'aura_worldforged_ishthel_falesh_rotation');

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_ishthel_falesh_school'
    AND (`spell_id` BETWEEN 201092 AND 201097 OR `spell_id` BETWEEN 312350 AND 312355
    OR `spell_id` BETWEEN 316350 AND 316355 OR `spell_id` BETWEEN 320350 AND 320355);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(201092, 'aura_worldforged_ishthel_falesh_school'),
(201093, 'aura_worldforged_ishthel_falesh_school'),
(201094, 'aura_worldforged_ishthel_falesh_school'),
(201095, 'aura_worldforged_ishthel_falesh_school'),
(201096, 'aura_worldforged_ishthel_falesh_school'),
(201097, 'aura_worldforged_ishthel_falesh_school'),
(312350, 'aura_worldforged_ishthel_falesh_school'),
(312351, 'aura_worldforged_ishthel_falesh_school'),
(312352, 'aura_worldforged_ishthel_falesh_school'),
(312353, 'aura_worldforged_ishthel_falesh_school'),
(312354, 'aura_worldforged_ishthel_falesh_school'),
(312355, 'aura_worldforged_ishthel_falesh_school'),
(316350, 'aura_worldforged_ishthel_falesh_school'),
(316351, 'aura_worldforged_ishthel_falesh_school'),
(316352, 'aura_worldforged_ishthel_falesh_school'),
(316353, 'aura_worldforged_ishthel_falesh_school'),
(316354, 'aura_worldforged_ishthel_falesh_school'),
(316355, 'aura_worldforged_ishthel_falesh_school'),
(320350, 'aura_worldforged_ishthel_falesh_school'),
(320351, 'aura_worldforged_ishthel_falesh_school'),
(320352, 'aura_worldforged_ishthel_falesh_school'),
(320353, 'aura_worldforged_ishthel_falesh_school'),
(320354, 'aura_worldforged_ishthel_falesh_school'),
(320355, 'aura_worldforged_ishthel_falesh_school');
