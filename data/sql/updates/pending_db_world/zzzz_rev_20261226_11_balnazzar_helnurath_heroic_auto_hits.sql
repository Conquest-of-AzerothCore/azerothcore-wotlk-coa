-- Balnazzar (#15586) and Lord Hel'nurath: the first Mythic tuning round gave Heroic the Mythic auto-hit modifier.
-- Heroic is Mythic / 1.3 again.
UPDATE `creature_template` SET `DamageModifier` = 45.559 WHERE `entry` = 110813; -- Balnazzar, was 59.227
UPDATE `creature_template` SET `DamageModifier` = 24.871 WHERE `entry` = 114506; -- Lord Hel'nurath, was 32.332
