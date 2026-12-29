-- Winterfall Runner (10916): drop the civilian flag so it aggros nearby players (upstream azerothcore#27658).
UPDATE `creature_template` SET `flags_extra` = `flags_extra` & ~0x2 WHERE `entry` = 10916;
