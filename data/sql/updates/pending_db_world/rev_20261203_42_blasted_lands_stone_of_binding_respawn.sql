-- A used Stone of Binding came back after 900 s, but its Servant of Razelikh returns after 300 s
-- (rev_20260923_62_vanilla_respawn_timers.sql) and cannot die without the stone. The stones now share the 300 s.
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `id` IN (141812, 141857, 141858, 141859) AND `spawntimesecs` = 900;
