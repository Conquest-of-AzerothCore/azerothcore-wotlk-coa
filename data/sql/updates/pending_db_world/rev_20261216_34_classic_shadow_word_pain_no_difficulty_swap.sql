-- Heroic and Mythic swapped the classic dungeons' Shadow Word: Pain (15654) for a Halls of Stone rank (59864) that
-- ticks for 1800 every 2 seconds (#15838). The Halls of Stone casters use 59864 directly.
DELETE FROM `spelldifficulty_dbc` WHERE `ID` = 15654;
