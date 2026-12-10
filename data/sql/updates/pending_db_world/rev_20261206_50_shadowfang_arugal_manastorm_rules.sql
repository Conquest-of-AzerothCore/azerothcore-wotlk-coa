-- Archmage Arugal (4275): on Normal, Heroic and Mythic his curses take any player, a lone one included. In Manastorm
-- they take no player (`rules` 4 spares every player, `modes` 8 is Manastorm only).
UPDATE `coa_dungeon_boss_control` SET `rules` = 4, `modes` = 8,
    `comment` = 'Archmage Arugal, Manastorm: his curses never charm a player' WHERE `entry` = 4275;

-- He no longer resets when his target leaves the lair, on any mode. In Manastorm he stays at his desk:
-- mod-manastorm-endless disables his combat movement on aggro there instead of SmartAI row 9015, so Normal, Heroic
-- and Mythic keep his earlier combat movement until his 50% teleport.
UPDATE `coa_boss_leash` SET `target_modes` = 0 WHERE `entry` = 4275;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 4275 AND `source_type` = 0 AND `id` = 9015;
