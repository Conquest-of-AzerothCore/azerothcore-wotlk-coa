-- 'Tactical' Advantage 706748 triggers its debuff 706749 at the unit each Knockout or Bushwhack hit strikes.
-- Bushwhack 557333's teleport effect targets the Ranger, so that hit cast the debuff on the Ranger too. The proc
-- check keeps the debuff on the enemy.
DELETE FROM `spell_script_names` WHERE `spell_id` = 706748 AND `ScriptName` = 'aura_ascension_ranger_tactical_advantage';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(706748, 'aura_ascension_ranger_tactical_advantage');
