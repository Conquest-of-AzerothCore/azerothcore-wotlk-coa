-- Chronomancer power terms (owner card Q-ch-10 = A). Every rank of the five chains below states its power term in
-- its tooltip, but no spell_bonus_data row existed for any rank and Spell.dbc clears EffectBonusMultiplier, so
-- Unit::SpellHealingBonusDone and Unit::SpellDamageBonusDone added nothing for spell power or bonus healing:
--   Reverse Wound, chain head 801303 (501805-501811, 572628): "${($m1+0+$bh*0.9)*((100+$887010ppl3)/100)}"
--   Accelerated Recovery, chain head 800857 (501772-501778), per tick:
--     "${(($d*1000/$T1)*($m1+0+$bh*0.23))*((100+$887010ppl3)/100)}"
--   Fortify Timeline, chain head 804491 (807455-807458): "${($m1+0+$SP*0.4)*((100+$887010ppl3)/100)}"
--   Arc Collision 524853 (one rank, no chain), per tick: "${($d*1000/$T1)*($m1+0+$SP*0.12)}"
--   Discordance, chain head 503875 (503876-503880, 582758-582760): "${$m1+0+$SP*0.250505}"
-- The class tuning factor (100+$887010ppl3)/100 is the class aura 887010 effect 2 (SPELL_AURA_MOD_HEALING_DONE_PERCENT,
-- -20% at level 60), which Unit::SpellHealingBonusDone already applies to the whole heal, power term included; the
-- rows therefore carry the text's coefficients, as Epoch 801270 and Correct the Mistake 572352 do. A periodic
-- coefficient is per tick in SpellDamageBonusDone / SpellHealingBonusDone, as the two "per tick" texts state.
-- SpellMgr::GetSpellBonusData falls back to the chain's first rank, so one row per chain head covers every rank.
DELETE FROM `spell_bonus_data` WHERE `entry` IN (801303, 800857, 804491, 524853, 503875);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(801303, 0.9, 0, 0, 0, 'Local Chronomancer: Reverse Wound chain head - heal, "$bh*0.9"'),
(800857, 0, 0.23, 0, 0, 'Local Chronomancer: Accelerated Recovery chain head - heal per tick, "$bh*0.23"'),
(804491, 0.4, 0, 0, 0, 'Local Chronomancer: Fortify Timeline chain head - heal, "$SP*0.4"'),
(524853, 0, 0.12, 0, 0, 'Local Chronomancer: Arc Collision - damage per tick, "$SP*0.12"'),
(503875, 0.250505, 0, 0, 0, 'Local Chronomancer: Discordance chain head - damage, "$SP*0.250505"');
