-- The client names a lockout by this label: 25PLAYER reads "Heroic (10-25 Players)", 10PLAYER "Normal (10-25 Players)".
UPDATE `mapdifficulty_dbc` SET `Difficultystring` = 'RAID_DIFFICULTY_10PLAYER'
WHERE `MapID` BETWEEN 880 AND 890 AND `Difficulty` = 0;
