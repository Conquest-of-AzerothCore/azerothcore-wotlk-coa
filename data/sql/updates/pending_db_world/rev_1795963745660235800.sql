-- Bubbling Blood of Heroes (410147 and its upgrade tiers): the on-use buff's proc-trigger aura has DBC ProcFlags 0,
-- so its extra Fire damage never fired. Proc on melee and ranged auto attacks that hit (0x4 | 0x40).
-- 201168 -> 201169, 312464 -> 312465, 316464 -> 316465, 320464 -> 320465
DELETE FROM `spell_proc` WHERE `SpellId` IN (201168, 312464, 316464, 320464);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
  `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
  `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(201168, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(312464, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(316464, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 100, 0, 0),
(320464, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 100, 0, 0);

-- Brazier of Beckoning: Kormok (22052): spell 27201 only has a dummy effect in the CoA DBC, so the brazier
-- (gameobject 181045) that calls Kormok never appeared. The spell script places it.
DELETE FROM `spell_script_names` WHERE `spell_id` = 27201 AND `ScriptName` = 'spell_kormok_brazier_of_beckoning';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(27201, 'spell_kormok_brazier_of_beckoning');

-- Firegut Emblem ranks 312480, 316480 and 320480 promise spell power and attack power scaling in their tooltips, but
-- their damage spells had no spell_bonus_data row and EffectBonusMultiplier 0. Coefficients are the tooltips' own.
-- Base rank 201178 (item 410210) has no scaling in its tooltip and stays flat.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312481, 316481, 320481);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312481, 0.04, 0, 0.026, 0, 'Firegut Emblem (312480)'),
(316481, 0.046, 0, 0.03, 0, 'Firegut Emblem (316480)'),
(320481, 0.052, 0, 0.034, 0, 'Firegut Emblem (320480)');
