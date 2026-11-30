-- The CoA-placed Ras Frostwhisper (rev_20261004_80) kept a 300 s respawn, so he came back during the same run with
-- his loot and tokens. Give him the 86400 s of the stock spawn he replaced and of the other Scholomance bosses.
UPDATE `creature` SET `spawntimesecs` = 86400 WHERE `spawntimesecs` = 300 AND `map` = 289 AND `id` = 10508
  AND `guid` = 9780163;
