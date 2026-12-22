-- Nerfs from the dungeon logs of 2026-12-19 to 2026-12-22, Heroic kept at Mythic / 1.3:
-- Taragaman Massive Fire Nova x2 -> x1.4 (Heroic x1.538 -> x1.077), Herod Whirlwind x0.7.
DELETE FROM `coa_dungeon_creature_damage` WHERE (`entry`, `spell_id`) IN ((11520, 2102517), (11520, 2102518), (3975, 15578));
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(11520, 2102517, 15, 1.077, 'Taragaman the Hungerer: Massive Fire Nova (Heroic) x1.077'),
(11520, 2102518, 15, 1.4, 'Taragaman the Hungerer: Massive Fire Nova (Mythic) x1.4'),
(3975, 15578, 6, 0.7, 'Herod: Whirlwind x0.7');

-- Antu'sul cannot be interrupted, so his Mythic Chain Lightning takes a health share.
DELETE FROM `spell_script_names` WHERE `spell_id` = 2100080 AND `ScriptName` = 'spell_coa_zf_antusul_chain_lightning';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(2100080, 'spell_coa_zf_antusul_chain_lightning');
