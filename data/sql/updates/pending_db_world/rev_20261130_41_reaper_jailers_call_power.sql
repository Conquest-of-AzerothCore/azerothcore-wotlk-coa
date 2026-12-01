-- The Jailer's Call 805195 names ${$704299m1*$<scalingbp>+$AP*0.18} Shadow damage, but its hit 704299 had no bonus row
-- and Effect[0] has EffectBonusMultiplier 0, so Unit::SpellDamageBonusDone added no attack power: every hit stayed at
-- the scaled base 138 at 394 and at 1394 attack power. Live hits (2026-07-12) land at 425-430 non-critical.
DELETE FROM `spell_bonus_data` WHERE `entry` = 704299;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(704299, 0, 0, 0.18, 0, 'Reaper - The Jailer''s Call');
