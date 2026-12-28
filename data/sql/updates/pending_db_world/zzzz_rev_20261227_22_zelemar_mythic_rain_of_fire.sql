-- Zelemar the Wrathful's Mythic Rain of Fire (2102550) deals 3419 a tick at level 63, ten times its Heroic rank (300).
-- Mythic boss spells grow with the target's maximum health from a base of 6000, so that was 57% of a player's health
-- every second (#16877). 1500 of 6000 is 25% a tick.
DELETE FROM `coa_dungeon_creature_damage` WHERE `entry` = 17830 AND `spell_id` = 2102550 AND `modes` = 4;
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(17830, 2102550, 4, 0.43872, 'Zelemar the Wrathful: Rain of Fire Mythic, 25% of maximum health a tick');
