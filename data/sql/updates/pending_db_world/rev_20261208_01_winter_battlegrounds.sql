SET @has_despawn := (SELECT COUNT(*) FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE()
    AND TABLE_NAME = 'coa_ctf_battleground_object' AND COLUMN_NAME = 'DespawnAfterSeconds');
SET @add_despawn := IF(@has_despawn = 0,
    'ALTER TABLE `coa_ctf_battleground_object` ADD COLUMN `DespawnAfterSeconds` SMALLINT UNSIGNED NOT NULL DEFAULT 15',
    'DO 0');
PREPARE add_despawn FROM @add_despawn;
EXECUTE add_despawn;
DEALLOCATE PREPARE add_despawn;
