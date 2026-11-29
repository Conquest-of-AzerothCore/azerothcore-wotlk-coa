-- Romeno (991522, Stormwind) and Juliette Livingston (991521, Undercity) stay hostile to the other faction,
-- whose quests 1355 and 1401 have players kill them, but must not aggro passers-by (#14105).
-- CREATURE_FLAG_EXTRA_CIVILIAN, as Edmund Crestfall 512400 from the same Hillsbrad restore.
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (991521, 991522);
