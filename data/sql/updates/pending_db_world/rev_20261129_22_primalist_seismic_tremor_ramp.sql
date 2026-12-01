-- Seismic Tremor "Damage is dealt slowly at first, and builds up over time": a linear ramp over the periodic
-- ticks that keeps the total, per owner ruling OD-17 (0.30x to 1.70x over 8 ticks).
DELETE FROM `spell_script_names` WHERE `spell_id` = -680442 AND `ScriptName` = 'aura_ascension_seismic_tremor_ramp';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (-680442, 'aura_ascension_seismic_tremor_ramp');
