-- Guardian Heavy Blow Rank 1: the tooltip is $m1 + AP*0.37 with no Spell Power term, like Ranks 2-9.
-- The 0.75 came from Rank 1's lone Spell.dbc BonusMultiplier.
UPDATE `spell_bonus_data` SET `direct_bonus` = 0, `comments` = 'Guardian heavy-blow: explicit AP, no SP' WHERE `entry` = 803129;
