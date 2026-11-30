-- Wraithblade 805258 and its ranks name ${$m2+0+$sp*0.625+$ap*0.18} Shadow damage, but the chain had no bonus row and
-- Effect[1] has EffectBonusMultiplier 0, so Unit::SpellDamageBonusDone added no attack power to the Shadow part.
-- Live hits (2026-08-10) land about 0.18 x attack power above the weapon and base parts.
DELETE FROM `spell_bonus_data` WHERE `entry` = 805258;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(805258, 0, 0, 0.18, 0, 'Reaper - Wraithblade');
