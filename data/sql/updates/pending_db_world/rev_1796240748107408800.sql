-- Worldforged condition procs - health thresholds, undead, range, instant casts and
-- Lunar Eclipse. The checks are `conditions` rows (source type 24); only Mystic Druid Idol's instant-cast check
-- is a script (aura_worldforged_instant_cast_proc).
-- Chance 0 keeps the DBC ProcChance. Base versions use their tiers' cooldown. Steam Pressure Totem is not here.

-- Executioner's Axe - Physical damage to a target below 35%, 5 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (304190, 313343, 317343, 321343);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304190, 1, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(313343, 1, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(317343, 1, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(321343, 1, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 5000, 0);

-- Vilebranch Ritual Dagger - melee damage to a target below 35%, 5 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (304200, 313365, 317365, 321365);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304200, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(313365, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(317365, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 5000, 0),
(321365, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 0, 0, 0, 5000, 0);

-- The Final Strike - auto attacks against a target below 35%
DELETE FROM `spell_proc` WHERE `SpellId` IN (201118, 312386, 316386, 320386);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201118, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(312386, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(316386, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(320386, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0);

-- Idol of the Ocean's Depths - direct heals on a target below 35%
DELETE FROM `spell_proc` WHERE `SpellId` IN (201070, 312316, 316316, 320316);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201070, 0, 0, 0, 0, 0, 17408, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(312316, 0, 0, 0, 0, 0, 17408, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(316316, 0, 0, 0, 0, 0, 17408, 2, 2, 0, 0, 0, 0, 0, 0, 0),
(320316, 0, 0, 0, 0, 0, 17408, 2, 2, 0, 0, 0, 0, 0, 0, 0);

-- Desperate Defense - taking damage while below 35%, 45 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (304192, 313347, 317347, 321347);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304192, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 45000, 0),
(313347, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 45000, 0),
(317347, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 45000, 0),
(321347, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 45000, 0);

-- Fragment of K'aresh - creature damage that leaves you below 35%, 120 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (201136, 312413, 316413, 320413);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201136, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 120000, 0),
(312413, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 120000, 0),
(316413, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 120000, 0),
(320413, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 120000, 0);

-- Ragescorn Circlet - taking melee damage while below 50%, 60 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (201011, 312235, 316235, 320235);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201011, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 0, 60000, 0),
(312235, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 0, 60000, 0),
(316235, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 0, 60000, 0),
(320235, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 0, 60000, 0);

-- Winter's Last Embrace - taking damage while below 20%, 30 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (202112, 312668, 316668, 320668);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202112, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 30000, 0),
(312668, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 30000, 0),
(316668, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 30000, 0),
(320668, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 30000, 0);

-- Zipcoil's Zapper Cap - melee and ranged attacks while above 80%
DELETE FROM `spell_proc` WHERE `SpellId` IN (304178, 313316, 317316, 321316);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304178, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(313316, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317316, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321316, 0, 0, 0, 0, 0, 340, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- Bastion of the Fallen - taking damage from undead, 8 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (201151, 312437, 316437, 320437);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201151, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 8000, 0),
(312437, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 8000, 0),
(316437, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 8000, 0),
(320437, 0, 0, 0, 0, 0, 139944, 1, 0, 0, 0, 0, 0, 0, 8000, 0);

-- Scarlet Doctrine - Judgement against undead
DELETE FROM `spell_proc` WHERE `SpellId` IN (202140, 312737, 316737, 320737);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(202140, 0, 10, 8388608, 0, 0, 87312, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(312737, 0, 10, 8388608, 0, 0, 87312, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(316737, 0, 10, 8388608, 0, 0, 87312, 7, 2, 0, 0, 0, 0, 0, 0, 0),
(320737, 0, 10, 8388608, 0, 0, 87312, 7, 2, 0, 0, 0, 0, 0, 0, 0);

-- Overwatch Longrifle - damage to creatures more than 30 yards away
DELETE FROM `spell_proc` WHERE `SpellId` IN (304204, 313372, 317372, 321372);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304204, 0, 0, 0, 0, 0, 65876, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(313372, 0, 0, 0, 0, 0, 65876, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317372, 0, 0, 0, 0, 0, 65876, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321372, 0, 0, 0, 0, 0, 65876, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- Mystic Druid Idol - instant damaging or healing spells, 45 sec cooldown
DELETE FROM `spell_proc` WHERE `SpellId` IN (304108, 313173, 317173, 321173);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304108, 0, 0, 0, 0, 0, 87040, 3, 2, 0, 0, 0, 0, 0, 45000, 0),
(313173, 0, 0, 0, 0, 0, 87040, 3, 2, 0, 0, 0, 0, 0, 45000, 0),
(317173, 0, 0, 0, 0, 0, 87040, 3, 2, 0, 0, 0, 0, 0, 45000, 0),
(321173, 0, 0, 0, 0, 0, 87040, 3, 2, 0, 0, 0, 0, 0, 45000, 0);

-- Noon's Shade Relic - Moonfire during Lunar Eclipse
DELETE FROM `spell_proc` WHERE `SpellId` IN (304163, 313284, 317284, 321284);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(304163, 0, 7, 2, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(313284, 0, 7, 2, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(317284, 0, 7, 2, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0),
(321284, 0, 7, 2, 0, 0, 65536, 1, 2, 0, 0, 0, 0, 0, 0, 0);

-- Proc conditions (ConditionTarget 0 = the unit acting, 1 = the unit acted on)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 24 AND `SourceEntry` IN (304190, 313343, 317343, 321343,
  304200, 313365, 317365, 321365, 201118, 312386, 316386, 320386, 201070, 312316, 316316, 320316, 304192, 313347,
  317347, 321347, 201136, 312413, 316413, 320413, 201011, 312235, 316235, 320235, 202112, 312668, 316668, 320668,
  304178, 313316, 317316, 321316, 201151, 312437, 316437, 320437, 202140, 312737, 316737, 320737, 304204, 313372,
  317372, 321372, 304163, 313284, 317284, 321284);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
  `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
  `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(24, 0, 304190, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Executioner''s Axe: target below 35 percent health'),
(24, 0, 313343, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Executioner''s Axe: target below 35 percent health'),
(24, 0, 317343, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Executioner''s Axe: target below 35 percent health'),
(24, 0, 321343, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Executioner''s Axe: target below 35 percent health'),
(24, 0, 304200, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Vilebranch Ritual Dagger: target below 35 percent health'),
(24, 0, 313365, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Vilebranch Ritual Dagger: target below 35 percent health'),
(24, 0, 317365, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Vilebranch Ritual Dagger: target below 35 percent health'),
(24, 0, 321365, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Vilebranch Ritual Dagger: target below 35 percent health'),
(24, 0, 201118, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'The Final Strike: target below 35 percent health'),
(24, 0, 312386, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'The Final Strike: target below 35 percent health'),
(24, 0, 316386, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'The Final Strike: target below 35 percent health'),
(24, 0, 320386, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'The Final Strike: target below 35 percent health'),
(24, 0, 201070, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Idol of the Ocean''s Depths: healed target below 35 percent'),
(24, 0, 312316, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Idol of the Ocean''s Depths: healed target below 35 percent'),
(24, 0, 316316, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Idol of the Ocean''s Depths: healed target below 35 percent'),
(24, 0, 320316, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Idol of the Ocean''s Depths: healed target below 35 percent'),
(24, 0, 304192, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Desperate Defense: wearer below 35 percent health'),
(24, 0, 313347, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Desperate Defense: wearer below 35 percent health'),
(24, 0, 317347, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Desperate Defense: wearer below 35 percent health'),
(24, 0, 321347, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Desperate Defense: wearer below 35 percent health'),
(24, 0, 201136, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Fragment of K''aresh: wearer below 35 percent health'),
(24, 0, 201136, 0, 0, 32, 0, 16, 0, 0, 1, 0, 0, '', 'Fragment of K''aresh: attacker is not a player'),
(24, 0, 312413, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Fragment of K''aresh: wearer below 35 percent health'),
(24, 0, 312413, 0, 0, 32, 0, 16, 0, 0, 1, 0, 0, '', 'Fragment of K''aresh: attacker is not a player'),
(24, 0, 316413, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Fragment of K''aresh: wearer below 35 percent health'),
(24, 0, 316413, 0, 0, 32, 0, 16, 0, 0, 1, 0, 0, '', 'Fragment of K''aresh: attacker is not a player'),
(24, 0, 320413, 0, 0, 38, 1, 35, 2, 0, 0, 0, 0, '', 'Fragment of K''aresh: wearer below 35 percent health'),
(24, 0, 320413, 0, 0, 32, 0, 16, 0, 0, 1, 0, 0, '', 'Fragment of K''aresh: attacker is not a player'),
(24, 0, 201011, 0, 0, 38, 1, 50, 2, 0, 0, 0, 0, '', 'Ragescorn Circlet: wearer below 50 percent health'),
(24, 0, 312235, 0, 0, 38, 1, 50, 2, 0, 0, 0, 0, '', 'Ragescorn Circlet: wearer below 50 percent health'),
(24, 0, 316235, 0, 0, 38, 1, 50, 2, 0, 0, 0, 0, '', 'Ragescorn Circlet: wearer below 50 percent health'),
(24, 0, 320235, 0, 0, 38, 1, 50, 2, 0, 0, 0, 0, '', 'Ragescorn Circlet: wearer below 50 percent health'),
(24, 0, 202112, 0, 0, 38, 1, 20, 2, 0, 0, 0, 0, '', 'Winter''s Last Embrace: wearer below 20 percent health'),
(24, 0, 312668, 0, 0, 38, 1, 20, 2, 0, 0, 0, 0, '', 'Winter''s Last Embrace: wearer below 20 percent health'),
(24, 0, 316668, 0, 0, 38, 1, 20, 2, 0, 0, 0, 0, '', 'Winter''s Last Embrace: wearer below 20 percent health'),
(24, 0, 320668, 0, 0, 38, 1, 20, 2, 0, 0, 0, 0, '', 'Winter''s Last Embrace: wearer below 20 percent health'),
(24, 0, 304178, 0, 0, 38, 0, 80, 1, 0, 0, 0, 0, '', 'Zipcoil''s Zapper Cap: wearer above 80 percent health'),
(24, 0, 313316, 0, 0, 38, 0, 80, 1, 0, 0, 0, 0, '', 'Zipcoil''s Zapper Cap: wearer above 80 percent health'),
(24, 0, 317316, 0, 0, 38, 0, 80, 1, 0, 0, 0, 0, '', 'Zipcoil''s Zapper Cap: wearer above 80 percent health'),
(24, 0, 321316, 0, 0, 38, 0, 80, 1, 0, 0, 0, 0, '', 'Zipcoil''s Zapper Cap: wearer above 80 percent health'),
(24, 0, 201151, 0, 0, 24, 0, 6, 0, 0, 0, 0, 0, '', 'Bastion of the Fallen: attacker is undead'),
(24, 0, 312437, 0, 0, 24, 0, 6, 0, 0, 0, 0, 0, '', 'Bastion of the Fallen: attacker is undead'),
(24, 0, 316437, 0, 0, 24, 0, 6, 0, 0, 0, 0, 0, '', 'Bastion of the Fallen: attacker is undead'),
(24, 0, 320437, 0, 0, 24, 0, 6, 0, 0, 0, 0, 0, '', 'Bastion of the Fallen: attacker is undead'),
(24, 0, 202140, 0, 0, 24, 1, 6, 0, 0, 0, 0, 0, '', 'Scarlet Doctrine: target is undead'),
(24, 0, 312737, 0, 0, 24, 1, 6, 0, 0, 0, 0, 0, '', 'Scarlet Doctrine: target is undead'),
(24, 0, 316737, 0, 0, 24, 1, 6, 0, 0, 0, 0, 0, '', 'Scarlet Doctrine: target is undead'),
(24, 0, 320737, 0, 0, 24, 1, 6, 0, 0, 0, 0, 0, '', 'Scarlet Doctrine: target is undead'),
(24, 0, 304204, 0, 0, 32, 1, 16, 0, 0, 1, 0, 0, '', 'Overwatch Longrifle: target is not a player'),
(24, 0, 304204, 0, 0, 35, 0, 1, 30, 1, 0, 0, 0, '', 'Overwatch Longrifle: target beyond 30 yards'),
(24, 0, 313372, 0, 0, 32, 1, 16, 0, 0, 1, 0, 0, '', 'Overwatch Longrifle: target is not a player'),
(24, 0, 313372, 0, 0, 35, 0, 1, 30, 1, 0, 0, 0, '', 'Overwatch Longrifle: target beyond 30 yards'),
(24, 0, 317372, 0, 0, 32, 1, 16, 0, 0, 1, 0, 0, '', 'Overwatch Longrifle: target is not a player'),
(24, 0, 317372, 0, 0, 35, 0, 1, 30, 1, 0, 0, 0, '', 'Overwatch Longrifle: target beyond 30 yards'),
(24, 0, 321372, 0, 0, 32, 1, 16, 0, 0, 1, 0, 0, '', 'Overwatch Longrifle: target is not a player'),
(24, 0, 321372, 0, 0, 35, 0, 1, 30, 1, 0, 0, 0, '', 'Overwatch Longrifle: target beyond 30 yards'),
(24, 0, 304163, 0, 0, 1, 0, 48518, 0, 0, 0, 0, 0, '', 'Noon''s Shade Relic: wearer has Eclipse (Lunar)'),
(24, 0, 304163, 0, 1, 1, 0, 1148518, 0, 0, 0, 0, 0, '', 'Noon''s Shade Relic: wearer has Lunar Eclipse'),
(24, 0, 313284, 0, 0, 1, 0, 48518, 0, 0, 0, 0, 0, '', 'Noon''s Shade Relic: wearer has Eclipse (Lunar)'),
(24, 0, 313284, 0, 1, 1, 0, 1148518, 0, 0, 0, 0, 0, '', 'Noon''s Shade Relic: wearer has Lunar Eclipse'),
(24, 0, 317284, 0, 0, 1, 0, 48518, 0, 0, 0, 0, 0, '', 'Noon''s Shade Relic: wearer has Eclipse (Lunar)'),
(24, 0, 317284, 0, 1, 1, 0, 1148518, 0, 0, 0, 0, 0, '', 'Noon''s Shade Relic: wearer has Lunar Eclipse'),
(24, 0, 321284, 0, 0, 1, 0, 48518, 0, 0, 0, 0, 0, '', 'Noon''s Shade Relic: wearer has Eclipse (Lunar)'),
(24, 0, 321284, 0, 1, 1, 0, 1148518, 0, 0, 0, 0, 0, '', 'Noon''s Shade Relic: wearer has Lunar Eclipse');

-- Script bindings: only Mystic Druid Idol needs one; the others drop the binding the first version added
DELETE FROM `spell_script_names` WHERE `spell_id` IN (304190, 313343, 317343, 321343, 304200, 313365, 317365, 321365,
  201118, 312386, 316386, 320386, 201070, 312316, 316316, 320316, 304192, 313347, 317347, 321347, 201136, 312413,
  316413, 320413, 201011, 312235, 316235, 320235, 202112, 312668, 316668, 320668, 304178, 313316, 317316, 321316,
  201151, 312437, 316437, 320437, 202140, 312737, 316737, 320737, 304204, 313372, 317372, 321372, 304108, 313173,
  317173, 321173, 304163, 313284, 317284, 321284);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(304108, 'aura_worldforged_instant_cast_proc'),
(313173, 'aura_worldforged_instant_cast_proc'),
(317173, 'aura_worldforged_instant_cast_proc'),
(321173, 'aura_worldforged_instant_cast_proc');
