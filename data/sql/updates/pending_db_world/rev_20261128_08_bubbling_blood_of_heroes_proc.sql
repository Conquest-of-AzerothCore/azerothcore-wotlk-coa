-- Bubbling Blood of Heroes (410147 and its upgrade tiers): the on-use buff's "auto attacks deal additional Fire
-- damage" effect is a proc-trigger aura whose DBC ProcFlags are 0, so it never fired. Proc on melee and ranged
-- auto attacks (0x4 | 0x40) that hit.
-- 201168 -> 201169 (410147), 312464 -> 312465, 316464 -> 316465, 320464 -> 320465 (upgrade tiers)
DELETE FROM `spell_proc` WHERE `SpellId` IN (201168, 312464, 316464, 320464);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
    (201168, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 100, 0, 0),
    (312464, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 100, 0, 0),
    (316464, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 100, 0, 0),
    (320464, 0, 0, 0, 0, 0, 68, 1, 2, 0, 0, 0, 0, 100, 0, 0);

