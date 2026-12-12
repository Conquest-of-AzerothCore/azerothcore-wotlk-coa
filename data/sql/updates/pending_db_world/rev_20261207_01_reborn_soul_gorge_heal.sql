-- Reborn Soul Gorge (Dark Apotheosis, ranks 1161363-1161372): "Casting this restores $1161373c mana and regenerates
-- 5% of your max health." The heal and mana live in 1161373 (effect 136 heal 5%, effect 166 base mana), which nothing
-- cast, so Soul Gorge only dealt damage (#14618). Cast it on the caster with every rank.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` BETWEEN 1161363 AND 1161372 AND `spell_effect` = 1161373;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(1161363, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana'),
(1161364, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana'),
(1161365, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana'),
(1161366, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana'),
(1161367, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana'),
(1161368, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana'),
(1161369, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana'),
(1161370, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana'),
(1161371, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana'),
(1161372, 1161373, 0, 'Warcraft Reborn Warlock - Soul Gorge heal and mana');
