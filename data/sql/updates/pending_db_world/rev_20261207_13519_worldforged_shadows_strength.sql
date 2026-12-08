-- Shadow's Strength (Shiv of Warm Greetings and its tiers, #13519) refreshes its attack power buff only while the
-- wearer is stealthed.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_shadows_strength'
  AND `spell_id` IN (304111, 313177, 317177, 321177);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(304111, 'aura_worldforged_shadows_strength'),
(313177, 'aura_worldforged_shadows_strength'),
(317177, 'aura_worldforged_shadows_strength'),
(321177, 'aura_worldforged_shadows_strength');
