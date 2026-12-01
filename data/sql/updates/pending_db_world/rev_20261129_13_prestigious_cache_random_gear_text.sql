-- #13627: Prestigious Caches pick their gear at random from the opener's stat type; nothing is selectable.
UPDATE `item_template`
SET `description` = REPLACE(`description`, 'Gear selectable from your stat type.', 'Random gear for your stat type.')
WHERE `entry` IN (
    1287304, 1287306, 1287307, 1287308, 1287309, 1287310, 1287311, 1297304, 1297305, 1297310, 1297311, 1297312,
    1297313, 1297314, 1297315, 1297316, 1297317, 1297318
);
