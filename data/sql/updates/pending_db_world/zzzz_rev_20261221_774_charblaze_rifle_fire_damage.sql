-- #16458: Charred Barrel (Charblaze Rifle, every tier) adds a share of each ranged auto attack as Fire damage, but its
-- aura had no proc flags. 64 = ranged auto attack done. The share takes no further stat bonus.
DELETE FROM `spell_proc` WHERE `SpellId` IN (201121, 312390, 316390, 320390);
INSERT INTO `spell_proc` (`SpellId`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `Chance`) VALUES
(201121, 64, 1, 2, 3, 2, 100),
(312390, 64, 1, 2, 3, 2, 100),
(316390, 64, 1, 2, 3, 2, 100),
(320390, 64, 1, 2, 3, 2, 100);

DELETE FROM `spell_bonus_data` WHERE `entry` = 201122;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201122, 0, 0, 0, 0, 'Charred Barrel - share of the auto shot, no extra stat coefficient');
