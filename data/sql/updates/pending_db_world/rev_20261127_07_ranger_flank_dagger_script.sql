-- Ranger Flank 804940, ranks 805082-805088 and 582530 (Ranger ADR 0004, owner Q-sql-1 rows 3-11): dagger bonus script.
-- One row per id accepted by spell_ascension_ranger_flank::Validate; 582531 (above level 60) stays unbound.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_ascension_ranger_flank' AND `spell_id` IN
    (804940, 805082, 805083, 805084, 805085, 805086, 805087, 805088, 582530);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(804940, 'spell_ascension_ranger_flank'),
(805082, 'spell_ascension_ranger_flank'),
(805083, 'spell_ascension_ranger_flank'),
(805084, 'spell_ascension_ranger_flank'),
(805085, 'spell_ascension_ranger_flank'),
(805086, 'spell_ascension_ranger_flank'),
(805087, 'spell_ascension_ranger_flank'),
(805088, 'spell_ascension_ranger_flank'),
(582530, 'spell_ascension_ranger_flank');
