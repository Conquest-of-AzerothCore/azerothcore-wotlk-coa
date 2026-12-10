-- Timerend (owner card Q-ch-23 = C, value 0.19 per tick): Infinite Horizon 560528 states that Timerend gains bonus
-- spell scaling, but no rank had a spell power term on this server. Rank 1 801291 holds EffectBonusMultiplier[0] 0.1
-- in Spell.dbc, which AscensionStockCoefficients.cpp clears at load (801291 is in AscensionStockCoefficientData.h),
-- and spell_bonus_data had no row for the chain. 0.19 is the card's estimate: the live Timerend to Unmake ratio (about
-- 1.6, one rank-7 caster) times Unmake's 0.12 per tick. A spell_bonus_data row replaces the cleared column in
-- Unit::SpellDamageBonusDone, and SpellMgr::GetSpellBonusData falls back to the chain head, so one row on 801291
-- covers the seven ranks (801291, 501831-501835, 572578).
DELETE FROM `spell_bonus_data` WHERE `entry` = 801291;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(801291, 0, 0.19, 0, 0, 'Local Chronomancer: Timerend chain head - damage per tick, owner card Q-ch-23 C');
