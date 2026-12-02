-- Smuggled Arcane Crystal - Corrupted Essence stacks.
-- The Use buff (901981 and tiers) has a proc-trigger effect that applies a stack of Corrupted Essence
-- (-20 SP, up to 5), but no proc flags, so it never fired. It now procs on damaging or healing spells that land
-- (magic and no-class, positive and negative). At 5 stacks the next cast clears them and applies a fresh
-- first stack (script).
DELETE FROM `spell_proc` WHERE `SpellId` IN (901981, 313918, 317918, 321918);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(901981, 0, 0, 0, 0, 0, 87040, 3, 2, 0, 0, 0, 0, 0, 0, 0),
(313918, 0, 0, 0, 0, 0, 87040, 3, 2, 0, 0, 0, 0, 0, 0, 0),
(317918, 0, 0, 0, 0, 0, 87040, 3, 2, 0, 0, 0, 0, 0, 0, 0),
(321918, 0, 0, 0, 0, 0, 87040, 3, 2, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_corrupted_essence' AND `spell_id` IN (901981,
  313918, 317918, 321918);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(901981, 'aura_worldforged_corrupted_essence'),
(313918, 'aura_worldforged_corrupted_essence'),
(317918, 'aura_worldforged_corrupted_essence'),
(321918, 'aura_worldforged_corrupted_essence');
