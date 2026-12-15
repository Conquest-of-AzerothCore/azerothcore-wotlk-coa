-- Replenishment (1257670): a refresh keeps the pending 5 s tick instead of restarting the countdown (#12442).
DELETE FROM `spell_script_names` WHERE `spell_id` = 1257670
    AND `ScriptName` = 'aura_ascension_replenishment_keeps_pending_tick';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1257670, 'aura_ascension_replenishment_keeps_pending_tick');
