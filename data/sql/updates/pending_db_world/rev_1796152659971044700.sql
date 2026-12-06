-- Smuggled Arcane Crystal as a Worldforged family.
-- Every finished Worldforged family (Chillhammer, Corrupted Dragon Eye) uses Flags 136
-- (0x08 heroic tooltip line, which the client shows as "Worldforged" with the @Worldforged@ description,
-- and 0x80 no equip cooldown). The crystal versions have Flags 0.
UPDATE `item_template` SET `Flags` = `Flags` | 136
WHERE `entry` IN (650040, 1389943, 1379943, 1381943, 1393943, 1383943, 1385943, 1387943);

-- The upgrade chain already exists in worldforged_upgrade (650040 -> 1389943 -> 1379943 -> 1381943 -> 1393943 ->
-- 1383943 -> 1385943 -> 1387943, unlocks 0 / 14834 / 11502 / 10184 / 11583 / 15727 / 15990), so nothing else changes.
