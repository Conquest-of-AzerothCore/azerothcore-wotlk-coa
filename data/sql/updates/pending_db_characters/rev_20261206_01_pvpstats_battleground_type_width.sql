-- Battleground type ids now reach BattlemasterList 836 (Akhen City Ruins).
ALTER TABLE `pvpstats_battlegrounds` MODIFY COLUMN `type` SMALLINT UNSIGNED NOT NULL;
