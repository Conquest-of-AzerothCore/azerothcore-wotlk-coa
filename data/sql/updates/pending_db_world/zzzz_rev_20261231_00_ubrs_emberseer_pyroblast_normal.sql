-- Upper Blackrock Spire: on Normal, Pyroguard Emberseer's Pyroblast deals about 1,500 instead of about 6,270 and
-- gets the 40% single-target cap. Heroic and Mythic cast their own ranks and keep their damage.
DELETE FROM `coa_dungeon_normal_spell_damage` WHERE `spell_id` = 2102834;
INSERT INTO `coa_dungeon_normal_spell_damage` (`spell_id`, `normal_spell_id`, `high`, `comment`) VALUES
(2102834, 0, 0.36, 'Pyroblast (Pyroguard Emberseer): softer on Normal, no one-shot');
