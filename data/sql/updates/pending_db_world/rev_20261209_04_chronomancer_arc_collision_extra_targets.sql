-- Arc Collision 524853 ("causes them and up to $i nearby enemies", $i = 2) strikes its explicit target (TargetA 6) and
-- an area around it (TargetB 16). The area search includes the explicit target, so the MaxAffectedTargets draw could
-- pick it and strike one enemy fewer. spell_ascension_arc_collision_extra_targets removes the explicit target from the
-- area candidates before the cap, so the cap counts the nearby enemies only (owner card Q-ch-21 = B, Chronomancer
-- ADR 0047). One rank, no chain; no other binding existed.
DELETE FROM `spell_script_names`
WHERE `spell_id` = 524853 AND `ScriptName` = 'spell_ascension_arc_collision_extra_targets';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(524853, 'spell_ascension_arc_collision_extra_targets');
