-- Storm Alert Rank 3 (707906, SpellLevel 56) follows Rank 2 (707905) in the Storm Alert chain.
DELETE FROM `spell_ranks` WHERE `spell_id` = 707906;
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
(707044, 707906, 3);
