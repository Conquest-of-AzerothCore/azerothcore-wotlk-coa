-- Mimic Ward 300659 uses the world doodad 8du_zuldazarraid_voodoototem01.m2 (display 411428), which the client draws
-- at world size: its M2 bounding box is 10.02 yards tall, so the summon blocks the Witch Doctor's view (#14505).
-- Healing Ward 50104 renders HealingTotem.m2 (3.80 yards) at display scale 1.5, about 5.7 yards; 5.7 / 10.02 gives
-- the Mimic Ward the same height at 0.57.
UPDATE `creature_template_model` SET `DisplayScale` = 0.57 WHERE `CreatureID` = 300659 AND `CreatureDisplayID` = 411428;
