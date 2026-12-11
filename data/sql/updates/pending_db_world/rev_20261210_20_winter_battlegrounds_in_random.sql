SET @has_in_random := (SELECT COUNT(*) FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE()
    AND TABLE_NAME = 'coa_battleground_season' AND COLUMN_NAME = 'InRandom');
SET @add_in_random := IF(@has_in_random = 0,
    'ALTER TABLE `coa_battleground_season` ADD COLUMN `InRandom` TINYINT UNSIGNED NOT NULL DEFAULT 0',
    'DO 0');
PREPARE add_in_random FROM @add_in_random;
EXECUTE add_in_random;
DEALLOCATE PREPARE add_in_random;
