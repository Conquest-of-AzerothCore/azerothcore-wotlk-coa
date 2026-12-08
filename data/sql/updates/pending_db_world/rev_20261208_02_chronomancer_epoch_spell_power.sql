-- Epoch (chain head 801270; ranks 501779-501784 and 504575 through spell_ranks) states its heal as
-- "${($m1+0+$SP*0.5)*((100+$887010ppl3)/100)}" on all eight ranks. No spell_bonus_data row existed for the chain and
-- these CoA class spells take their coefficient from spell_bonus_data only, so the heal ignored spell power.
-- The class tuning factor (100+$887010ppl3)/100 is the class aura 887010 effect 2 (SPELL_AURA_MOD_HEALING_DONE_PERCENT,
-- -20% at level 60), which Unit::SpellHealingBonusDone already applies to the whole heal, spell power term included;
-- the row therefore carries the text's 0.5, as Correct the Mistake 572352 carries its "$BH*0.42" under the same factor.
-- SpellMgr::GetSpellBonusData falls back to the chain's first rank, so one row on 801270 covers every rank.
DELETE FROM `spell_bonus_data` WHERE `entry` = 801270;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(801270, 0.5, 0, 0, 0, 'Local Chronomancer: Epoch chain head - heal, "$SP*0.5"');
