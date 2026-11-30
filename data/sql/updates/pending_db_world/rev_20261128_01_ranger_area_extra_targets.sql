-- Incendiary Shot 524870 ("an enemy and up to $i enemies within $a1 yds", $i = 5) and Fire Arrows 681109 (Searing
-- Quiver 500103: "your target and up to $681109i nearby enemies", $i = 3) strike their explicit target (TargetA 6) and
-- an area around it (TargetB 16). The area search includes the explicit target, so the MaxAffectedTargets draw could
-- pick it and strike one enemy fewer. spell_ascension_ranger_area_extra_targets removes the explicit target from the
-- area candidates before the cap, so the cap counts the extra enemies only (Ranger ADR 0028).
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (524870, 681109) AND `ScriptName` = 'spell_ascension_ranger_area_extra_targets';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(524870, 'spell_ascension_ranger_area_extra_targets'),
(681109, 'spell_ascension_ranger_area_extra_targets');
