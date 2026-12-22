-- Nerfs from the dungeon logs of 2026-12-19 to 2026-12-22, Heroic kept at Mythic / 1.3:
-- Taragaman Massive Fire Nova x2 -> x1.4 (Heroic x1.538 -> x1.077), Herod Whirlwind x0.7.
DELETE FROM `coa_dungeon_creature_damage` WHERE (`entry`, `spell_id`) IN ((11520, 2102517), (11520, 2102518), (3975, 15578));
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(11520, 2102517, 15, 1.077, 'Taragaman the Hungerer: Massive Fire Nova (Heroic) x1.077'),
(11520, 2102518, 15, 1.4, 'Taragaman the Hungerer: Massive Fire Nova (Mythic) x1.4'),
(3975, 15578, 6, 0.7, 'Herod: Whirlwind x0.7');

-- Boss spells that cannot be interrupted or avoided take a health share on Mythic.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_coa_mythic_boss_health_share' AND `spell_id` IN
(2100080, 2090114, 2102544, 2102617, 49048, 17393, 2100050, 2100059);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(2100080, 'spell_coa_mythic_boss_health_share'),
(2090114, 'spell_coa_mythic_boss_health_share'),
(2102544, 'spell_coa_mythic_boss_health_share'),
(2102617, 'spell_coa_mythic_boss_health_share'),
(49048, 'spell_coa_mythic_boss_health_share'),
(17393, 'spell_coa_mythic_boss_health_share'),
(2100050, 'spell_coa_mythic_boss_health_share'),
(2100059, 'spell_coa_mythic_boss_health_share');
