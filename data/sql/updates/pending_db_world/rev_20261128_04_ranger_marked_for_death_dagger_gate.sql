-- Marked for Death 806973 ("While you have daggers equipped, direct critical strikes on enemies below 35% health ...")
-- has no weapon test of its own: its proc grants 806974, whose item gate (EquippedItemClass 2, dagger) the engine
-- bypasses for a non-passive aura with aura effects when no dagger is worn at all (Player::HasItemFitToSpellRequirements).
-- aura_ascension_ranger_marked_for_death refuses the proc without a dagger in either hand (Ranger ADR 0037).
DELETE FROM `spell_script_names`
WHERE `spell_id` = 806973 AND `ScriptName` = 'aura_ascension_ranger_marked_for_death';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(806973, 'aura_ascension_ranger_marked_for_death');
