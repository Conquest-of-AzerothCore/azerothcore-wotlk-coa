-- Fabric of Time, Timeblender rank 572378 (owner card Q-ch-17 = A): "healing an ally for
-- ${($m2+0+$BH*0.85)*((100+$887010ppl3)/100)}", the same term as the chain ranks. The chain head row 806299
-- (direct_bonus 0.85) covers ranks 806299, 570177-570179, 572361-572363 through spell_ranks, but 572378 is no rank of
-- that chain and had no row of its own, so Unit::SpellHealingBonusDone used Spell.dbc EffectBonusMultiplier[1] 1.61
-- (572378 is not in AscensionStockCoefficientData.h). Live logs heal like the chain ranks (mentor M-3b-1).
-- The class tuning factor is the class aura 887010, applied to the whole heal, so the row carries the text's 0.85.
DELETE FROM `spell_bonus_data` WHERE `entry` = 572378;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(572378, 0.85, 0, 0, 0, 'Local Chronomancer: Fabric of Time Timeblender rank - heal, "$BH*0.85"');
