-- Ruin 805198: "Using Doomrend on a target afflicted by Ruin will increase your haste by 15% for 5 sec."
-- Every Doomrend rank grants Ruinous Frenzy 524692 when it hits a target carrying the caster's Ruin 805199.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (800172, 502668, 502669, 502670, 502671, 567531, 567532)
  AND `ScriptName` = 'spell_ascension_reaper_ruinous_frenzy';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(800172, 'spell_ascension_reaper_ruinous_frenzy'),
(502668, 'spell_ascension_reaper_ruinous_frenzy'),
(502669, 'spell_ascension_reaper_ruinous_frenzy'),
(502670, 'spell_ascension_reaper_ruinous_frenzy'),
(502671, 'spell_ascension_reaper_ruinous_frenzy'),
(567531, 'spell_ascension_reaper_ruinous_frenzy'),
(567532, 'spell_ascension_reaper_ruinous_frenzy');
