-- Ranger Rapid Strikes 560341 (Ranger ADR 0012, owner Q-sql-1 rows 1-2): melee and Auto Shot procs, 1 s cooldown.
-- Chance 0 keeps the DBC ProcChance 25; SpellPhaseMask 2 lets Auto Shot's ranged auto attack flag through.
DELETE FROM `spell_script_names` WHERE `spell_id` = 560341 AND `ScriptName` = 'aura_ascension_ranger_rapid_strikes';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(560341, 'aura_ascension_ranger_rapid_strikes');

DELETE FROM `spell_proc` WHERE `SpellId` = 560341;
INSERT INTO `spell_proc`
    (`SpellId`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `Chance`, `Cooldown`)
VALUES
(560341, 68, 0, 2, 0, 0, 0, 1000);
