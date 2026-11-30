-- Freedom 520628 ("Free up to $i nearby allies within $a1 yds of you", $i = 10) applies three
-- SPELL_EFFECT_APPLY_AREA_AURA_RAID effects. The area aura target map ignores MaxAffectedTargets, so every grouped unit
-- in range was freed. aura_ascension_ranger_freedom_recipients keeps the caster and its nearest grouped units, 10 in
-- all (Ranger ADR 0031).
DELETE FROM `spell_script_names`
WHERE `spell_id` = 520628 AND `ScriptName` = 'aura_ascension_ranger_freedom_recipients';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(520628, 'aura_ascension_ranger_freedom_recipients');
