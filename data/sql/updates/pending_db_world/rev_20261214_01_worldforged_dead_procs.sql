-- Worldforged items whose procs never fired. Their proc auras carry Spell.dbc ProcFlags 0 and had no spell_proc row,
-- so the core never registered them. Every rank (base and tiers 1-3) gets a row; the flags follow each tooltip.

-- Ancient Dark Iron Mace (Sulfuron Fortitude): Fire damage to melee attackers.
DELETE FROM `spell_proc` WHERE `SpellId` IN (304045, 313054, 317054, 321054);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304045, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 100, 0, 0),
(313054, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 100, 0, 0),
(317054, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 100, 0, 0),
(321054, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 100, 0, 0);

-- Emberheart Talisman (Draconic Surge): direct damage abilities and spells add Fire damage.
DELETE FROM `spell_proc` WHERE `SpellId` IN (304072, 313105, 317105, 321105);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304072, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(313105, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(317105, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(321105, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0);

-- Poison Unguent Extract: abilities add Nature damage while the coating lasts (both item lines).
DELETE FROM `spell_proc` WHERE `SpellId` IN (303082, 312626, 316626, 320626, 312911, 316911, 320911);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(303082, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(312626, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(316626, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(320626, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(312911, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(316911, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(320911, 0, 0, 0, 0, 0, 69904, 1, 2, 0, 0, 0, 0, 100, 0, 0);

-- Oozling Thoughtcore (Conductive Slime): the next direct spells add Nature damage; charges come from Spell.dbc.
DELETE FROM `spell_proc` WHERE `SpellId` IN (304089, 313138, 317138, 321138);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304089, 0, 0, 0, 0, 0, 69632, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(313138, 0, 0, 0, 0, 0, 69632, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(317138, 0, 0, 0, 0, 0, 69632, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(321138, 0, 0, 0, 0, 0, 69632, 1, 2, 0, 0, 0, 0, 100, 0, 0);

-- Idol of the Broodmother: while empowered, melee attacks poison the target.
DELETE FROM `spell_proc` WHERE `SpellId` IN (304097, 313157, 317157, 321157);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304097, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(313157, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(317157, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(321157, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 100, 0, 0);

-- Zamael's Corrupted Twilight (Zamael's Corruption): auto attacks deal extra Fire damage while it lasts.
DELETE FROM `spell_proc` WHERE `SpellId` IN (201076, 312325, 316325, 320325);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201076, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0, 100, 0, 0),
(312325, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0, 100, 0, 0),
(316325, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0, 100, 0, 0),
(320325, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0, 100, 0, 0);

-- Stonewalker's Totem (Stonerender): the next melee swings add Nature damage; charges come from Spell.dbc.
DELETE FROM `spell_proc` WHERE `SpellId` IN (202035, 312539, 316539, 320539);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202035, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(312539, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(316539, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(320539, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 100, 0, 0);

-- Steam Pressure Totem: Flame Shock (family flag 0x10000000) or Lava Burst (0x1000) consumes a Water Shield orb.
DELETE FROM `spell_proc` WHERE `SpellId` IN (955231, 313786, 317786, 321786);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(955231, 0, 11, 268435456, 4096, 0, 65536, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(313786, 0, 11, 268435456, 4096, 0, 65536, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(317786, 0, 11, 268435456, 4096, 0, 65536, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(321786, 0, 11, 268435456, 4096, 0, 65536, 1, 2, 0, 0, 0, 0, 100, 0, 0);
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_steam_pressure'
    AND `spell_id` IN (955231, 313786, 317786, 321786);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(955231, 'aura_worldforged_steam_pressure'),
(313786, 'aura_worldforged_steam_pressure'),
(317786, 'aura_worldforged_steam_pressure'),
(321786, 'aura_worldforged_steam_pressure');

-- Infernal Fang: the code turns its Ascension aura 354 into a proc aura. Melee and ranged auto attacks, 0.5 PPM and a
-- 25 s cooldown from the tier tooltips; the base tooltip gives no rate, so it takes the tiers'.
DELETE FROM `spell_proc` WHERE `SpellId` IN (201106, 312368, 316368, 320368);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201106, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0.5, 0, 25000, 0),
(312368, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0.5, 0, 25000, 0),
(316368, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0.5, 0, 25000, 0),
(320368, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0.5, 0, 25000, 0);

-- Molten Fang: "every 10th attack" needs a counter, so Fiery Attack becomes an equip aura (the code makes it
-- permanent) that counts landed melee and ranged auto attacks and fires on every 10th.
UPDATE `item_template` SET `spelltrigger_1` = 1
    WHERE `spellid_1` IN (313810, 317810, 321810, 985810) AND `spelltrigger_1` = 2;
UPDATE `item_template` SET `spelltrigger_2` = 1
    WHERE `spellid_2` IN (313810, 317810, 321810, 985810) AND `spelltrigger_2` = 2;
UPDATE `item_template` SET `spelltrigger_3` = 1
    WHERE `spellid_3` IN (313810, 317810, 321810, 985810) AND `spelltrigger_3` = 2;
UPDATE `item_template` SET `spelltrigger_4` = 1
    WHERE `spellid_4` IN (313810, 317810, 321810, 985810) AND `spelltrigger_4` = 2;
UPDATE `item_template` SET `spelltrigger_5` = 1
    WHERE `spellid_5` IN (313810, 317810, 321810, 985810) AND `spelltrigger_5` = 2;
DELETE FROM `spell_proc` WHERE `SpellId` IN (313810, 317810, 321810, 985810);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(313810, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0, 100, 0, 0),
(317810, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0, 100, 0, 0),
(321810, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0, 100, 0, 0),
(985810, 0, 0, 0, 0, 0, 68, 0, 2, 0, 0, 0, 0, 100, 0, 0);
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_molten_fang_counter'
    AND `spell_id` IN (313810, 317810, 321810, 985810);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(313810, 'aura_worldforged_molten_fang_counter'),
(317810, 'aura_worldforged_molten_fang_counter'),
(321810, 'aura_worldforged_molten_fang_counter'),
(985810, 'aura_worldforged_molten_fang_counter');

-- Spirited Shard: the 1 PPM hit applied a proc aura without a trigger; it now grants the Spirit buff directly.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_worldforged_grant_next_spell'
    AND `spell_id` IN (901954, 313878, 317878, 321878);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(901954, 'spell_worldforged_grant_next_spell'),
(313878, 'spell_worldforged_grant_next_spell'),
(317878, 'spell_worldforged_grant_next_spell'),
(321878, 'spell_worldforged_grant_next_spell');

-- Heart of the Warpwood: the use applies a dummy aura to nearby enemies; it now casts Warpwood Spores on each.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_worldforged_grant_next_spell'
    AND `spell_id` IN (355092, 313572, 317572, 321572);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(355092, 'spell_worldforged_grant_next_spell'),
(313572, 'spell_worldforged_grant_next_spell'),
(317572, 'spell_worldforged_grant_next_spell'),
(321572, 'spell_worldforged_grant_next_spell');

-- Niby's Training Collar: the dummy now keeps the collar's spell power buff on the wearer's demon.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_niby_training_collar'
    AND `spell_id` IN (202070, 312599, 316599, 320599);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(202070, 'aura_worldforged_niby_training_collar'),
(312599, 'aura_worldforged_niby_training_collar'),
(316599, 'aura_worldforged_niby_training_collar'),
(320599, 'aura_worldforged_niby_training_collar');

-- Blaze Runners: fall damage grants Blaze Running (985806); its ticks deal the worn rank's Fire damage.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_worldforged_blaze_running' AND `spell_id` = 985806;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(985806, 'aura_worldforged_blaze_running');
