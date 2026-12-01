-- Requiem, Siphon Essence, Deathchaser and Spectre Stride name an attack power term in every rank's tooltip
-- (${$AP*0.4}, ${$AP*0.310294}, ${$AP*.08} per tick, ${$AP*0.5}), but none had a bonus row and every effect has
-- EffectBonusMultiplier 0, so Unit::SpellDamageBonusDone added no attack power: the hits stayed at their base roll at
-- 394 and at 1394 attack power. The first-rank rows cover the higher ranks through the first-rank lookup; Spectre
-- Stride deals its damage through 803742, which every rank triggers with its own Effect[0] value.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (805717, 806125, 805190, 803742);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(805717, 0, 0, 0.4, 0, 'Reaper - Requiem'),
(806125, 0, 0, 0.310294, 0, 'Reaper - Siphon Essence'),
(805190, 0, 0, 0, 0.08, 'Reaper - Deathchaser'),
(803742, 0, 0, 0.5, 0, 'Reaper - Spectre Stride damage');
