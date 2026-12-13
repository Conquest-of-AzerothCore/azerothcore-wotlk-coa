-- Melt Reality (806335, ranks 503895-503899 and 572835): "While active, periodic damage dealt to the target is
-- replicated for $504727s1% of the value to all enemies near them." The replication read the periodic damage
-- result hook, which runs after Unit::DealDamage: Destiny Weaver's level scaling had already converted the logged
-- tick to real-pool damage (#15090) and npc_training_dummy had zeroed it (#13370). The tick's victim proc carries
-- the logged amount in its DamageInfo, so aura_ascension_melt_reality_replication replicates from it.
-- ProcFlags 524288 = PROC_FLAG_TAKEN_PERIODIC, SpellTypeMask 1 = damage, HitMask 0 = normal and critical ticks,
-- Chance 100: every damaging tick on the target, whoever cast it.
DELETE FROM `spell_proc` WHERE `SpellId` IN (-806335, 806335);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
`SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
`DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(-806335, 0, 0, 0, 0, 0, 524288, 1, 0, 0, 0, 0, 0, 100, 0, 0);

DELETE FROM `spell_script_names` WHERE `spell_id` = -806335 AND `ScriptName` = 'aura_ascension_melt_reality_replication';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(-806335, 'aura_ascension_melt_reality_replication');
