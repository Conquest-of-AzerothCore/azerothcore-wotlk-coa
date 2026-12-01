-- Soulflayers are immune to crowd control (ZG feedback round 12)
UPDATE `creature_template` SET `CreatureImmunitiesId` = -273 WHERE `entry` = 11359;
