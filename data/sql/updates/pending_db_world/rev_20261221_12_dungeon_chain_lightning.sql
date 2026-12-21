-- Keep base Mythic first hits inside 2200-3000 before mitigation and chain falloff.
-- Apply each boss's Mythic reduction to its Heroic and Normal ranks as well.
-- Spell 2102504 retains its separate x0.373 dungeon multiplier.
DELETE FROM `coa_dungeon_creature_damage` WHERE (`entry`, `spell_id`, `modes`) IN (
    (4421, 2102502, 1), (4421, 2102503, 2), (4421, 2102504, 4),
    (8127, 2100078, 1), (8127, 2100079, 2), (8127, 2100080, 4),
    (11517, 2102502, 1), (11517, 2102503, 2), (11517, 2102504, 4));
INSERT INTO `coa_dungeon_creature_damage` (`entry`, `spell_id`, `modes`, `multiplier`, `comment`) VALUES
(4421, 2102502, 1, 0.8638, 'Charlga Razorflank: Chain Lightning Normal'),
(4421, 2102503, 2, 2.1000, 'Charlga Razorflank: Chain Lightning Heroic'),
(4421, 2102504, 4, 2.1000, 'Charlga Razorflank: Chain Lightning Mythic'),
(8127, 2100078, 1, 0.6885, 'Antu''sul: Chain Lightning Normal'),
(8127, 2100079, 2, 1.9400, 'Antu''sul: Chain Lightning Heroic'),
(8127, 2100080, 4, 1.9400, 'Antu''sul: Chain Lightning Mythic'),
(11517, 2102502, 1, 0.8750, 'Oggleflint: Chain Lightning Normal'),
(11517, 2102503, 2, 2.1000, 'Oggleflint: Chain Lightning Heroic'),
(11517, 2102504, 4, 2.1000, 'Oggleflint: Chain Lightning Mythic');
