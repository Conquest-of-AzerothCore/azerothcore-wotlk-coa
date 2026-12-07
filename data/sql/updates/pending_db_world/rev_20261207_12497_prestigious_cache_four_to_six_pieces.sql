-- #12497: a Prestigious Cache pays 4 to 6 equipment pieces, as the Prestigious Cache 97304 tooltip promises.
UPDATE `item_template`
SET `description` = REPLACE(`description`, 'Random gear for your stat type.',
    '4 to 6 random equipment pieces for your stat type.')
WHERE `entry` IN (
    1287304, 1287306, 1287307, 1287308, 1287309, 1287310, 1287311, 1297310, 1297311, 1297312, 1297313, 1297314,
    1297315, 1297316, 1297317, 1297318
);
