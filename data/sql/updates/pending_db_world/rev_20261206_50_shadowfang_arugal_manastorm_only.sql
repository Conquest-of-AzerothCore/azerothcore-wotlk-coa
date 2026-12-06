-- Archmage Arugal (4275): the #12621 fixes for Manastorm reports apply only in Manastorm. Normal, Heroic and Mythic
-- keep his earlier behaviour: no reset when his target leaves the lair, and combat movement until his 50% teleport.
-- In Manastorm, mod-manastorm-endless disables his combat movement on aggro instead of SmartAI row 9015.
UPDATE `coa_boss_leash` SET `target_modes` = 8 WHERE `entry` = 4275;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 4275 AND `source_type` = 0 AND `id` = 9015;
