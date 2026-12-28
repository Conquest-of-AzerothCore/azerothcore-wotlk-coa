-- Shadowhunting Witch Doctor live-parity fixes (2026-12-19 owner ruling).
-- Hexfire Mass (807450): match direct and periodic Hex of Malice damage (ProcFlags 65536 | 262144 = 327680),
-- keeping Chance = 0 so Spell.dbc ProcChance = 30 applies (rev_20260919_20_coa_proc_chance_parity.sql).
-- Spirit Volley (504582): exclude the explicit primary target from TargetB area selection so MaxAffectedTargets = 3
-- hits the primary target plus up to 3 additional nearby enemies.
-- Update client descriptions for Spirit Eclipse (801607, 811111-811115, 811117) and Call of Sseratus (681222)
-- to match archived Ascension 2026-08 live combat logs.
START TRANSACTION;
DELETE FROM `spell_proc` WHERE `SpellId` = 807450;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(807450, 0, 0, 0, 0, 0, 327680, 1, 2, 3, 2, 0, 0, 0, 3000, 0);
DELETE FROM `spell_script_names` WHERE `spell_id` = 504582 AND `ScriptName` = 'spell_ascension_witch_doctor_spirit_volley';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(504582, 'spell_ascension_witch_doctor_spirit_volley');
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (801607, 811111, 811112, 811113, 811114, 811115, 811117, 681222);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(801607, 'Unleash your |cffffffffSpirits|r on an enemy, dealing ${$m1+0+$RAP*.07+$sps*.15} Shadow damage every $t1 sec for each active |cffffffffSpirit|r.\r\n\r\nEach |cffffffffSpirit|r explodes on impact, dealing ${$802712m1*$<scalingbp>+$sps*.15+$RAP*.15} Shadow damage to the target and nearby enemies within $802712a1 yds.', 'Bombarded by spirit eclipse.'),
(811111, 'Unleash your |cffffffffSpirits|r on an enemy, dealing ${$m1+0+$RAP*.07+$sps*.15} Shadow damage every $t1 sec for each active |cffffffffSpirit|r.\r\n\r\nEach |cffffffffSpirit|r explodes on impact, dealing ${$802712m1*$<scalingbp>+$sps*.15+$RAP*.15} Shadow damage to the target and nearby enemies within $802712a1 yds.', 'Bombarded by spirit eclipse.'),
(811112, 'Unleash your |cffffffffSpirits|r on an enemy, dealing ${$m1+0+$RAP*.07+$sps*.15} Shadow damage every $t1 sec for each active |cffffffffSpirit|r.\r\n\r\nEach |cffffffffSpirit|r explodes on impact, dealing ${$802712m1*$<scalingbp>+$sps*.15+$RAP*.15} Shadow damage to the target and nearby enemies within $802712a1 yds.', 'Bombarded by spirit eclipse.'),
(811113, 'Unleash your |cffffffffSpirits|r on an enemy, dealing ${$m1+0+$RAP*.07+$sps*.15} Shadow damage every $t1 sec for each active |cffffffffSpirit|r.\r\n\r\nEach |cffffffffSpirit|r explodes on impact, dealing ${$802712m1*$<scalingbp>+$sps*.15+$RAP*.15} Shadow damage to the target and nearby enemies within $802712a1 yds.', 'Bombarded by spirit eclipse.'),
(811114, 'Unleash your |cffffffffSpirits|r on an enemy, dealing ${$m1+0+$RAP*.07+$sps*.15} Shadow damage every $t1 sec for each active |cffffffffSpirit|r.\r\n\r\nEach |cffffffffSpirit|r explodes on impact, dealing ${$802712m1*$<scalingbp>+$sps*.15+$RAP*.15} Shadow damage to the target and nearby enemies within $802712a1 yds.', 'Bombarded by spirit eclipse.'),
(811115, 'Unleash your |cffffffffSpirits|r on an enemy, dealing ${$m1+0+$RAP*.07+$sps*.15} Shadow damage every $t1 sec for each active |cffffffffSpirit|r.\r\n\r\nEach |cffffffffSpirit|r explodes on impact, dealing ${$802712m1*$<scalingbp>+$sps*.15+$RAP*.15} Shadow damage to the target and nearby enemies within $802712a1 yds.', 'Bombarded by spirit eclipse.'),
(811117, 'Unleash your |cffffffffSpirits|r on an enemy, dealing ${$m1+0+$RAP*.07+$sps*.15} Shadow damage every $t1 sec for each active |cffffffffSpirit|r.\r\n\r\nEach |cffffffffSpirit|r explodes on impact, dealing ${$802712m1*$<scalingbp>+$sps*.15+$RAP*.15} Shadow damage to the target and nearby enemies within $802712a1 yds.', 'Bombarded by spirit eclipse.'),
(681222, 'Summon 5 |cFFFFFFFFSerpent Wards|r near you for $572899d.\r\n\r\nScales with modifiers to |cffffffffSerpent Ward|r.', '');
COMMIT;
