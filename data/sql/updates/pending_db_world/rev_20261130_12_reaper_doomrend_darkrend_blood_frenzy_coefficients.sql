-- Doomrend (${$m1+0+$AP*.35}), the Darkrend Scythe bleed 704256 (${...+$AP*0.085} per tick), the Blood Frenzy tick
-- 530295 (${$m1+0+$AP*.36}) and its end hit 530296 (${...+$AP*.45}) name an attack power term, but none of these
-- damage spells had a bonus row and their school damage effects have EffectBonusMultiplier 0, so
-- Unit::SpellDamageBonusDone added no attack power. Every Doomrend rank (800172 to 567532) states the same term:
-- 567532 is the level-60 rank and 800172 serves the lower ranks through the first-rank fallback.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (800172, 567532, 704256, 530295, 530296);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(800172, 0, 0, 0.35, 0, 'Reaper - Doomrend'),
(567532, 0, 0, 0.35, 0, 'Reaper - Doomrend'),
(704256, 0, 0, 0, 0.085, 'Reaper - Darkrend Scythe bleed'),
(530295, 0, 0, 0.36, 0, 'Reaper - Blood Frenzy'),
(530296, 0, 0, 0.45, 0, 'Reaper - Blood Frenzy end damage');
