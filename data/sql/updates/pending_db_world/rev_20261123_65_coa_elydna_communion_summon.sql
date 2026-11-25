-- Elydna Wingstroke's communion as on CoA live (fGNEWbBTCIk 00:23:00-00:24:16, notes.md): she is absent until the
-- flesh is offered, then the Offering Bowl summons her at the top of the west ramp into the Great Nest; she walks
-- down to her post, turns hostile and casts Wind: a 60 degree, 20 yd cone that keeps the facing its 2 s cast
-- began with, so it can be dodged. Tornado rows and summons are unchanged.
DELETE FROM `creature` WHERE `guid` = 9007084 AND `id` = 161784;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 2300513 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2300513, 1, 0, 1, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 161798, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Offering Bowl - On Use - Quest Credit Sanctified flesh offered'),
(2300513, 1, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Offering Bowl - Linked - Store the offering player'),
(2300513, 1, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 105, 16, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Offering Bowl - Linked - Not selectable while Elydna is out'),
(2300513, 1, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 161784, 6, 300000, 0, 0, 0, 8, 0, 0, 0, 0, 10807.977, 468.281, 1392.027, 5.6108, 'Offering Bowl - Linked - Summon Elydna Wingstroke on the west ramp (placed in game) (corpse stays 300 s, Corpse.Decay.ELITE)'),
(2300513, 1, 4, 0, 17, 0, 100, 0, 161784, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Offering Bowl - On Elydna Summoned - Send her the offering player'),
(2300513, 1, 5, 0, 82, 0, 100, 0, 161784, 0, 0, 0, 0, 0, 106, 16, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Offering Bowl - On Elydna Died - Selectable again'),
(2300513, 1, 6, 0, 35, 0, 100, 0, 161784, 0, 0, 0, 0, 0, 106, 16, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Offering Bowl - On Elydna Despawned - Selectable again');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 161784 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(161784, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Just Summoned by the Offering Bowl - Walking in'),
(161784, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Say line 0 to the offering player'),
(161784, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 161727, 100, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Tell Lady Aegya the communion begins'),
(161784, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Walk'),
(161784, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 10815, 462.5, 1388.021, 0, 'Elydna Wingstroke - Linked - Walk down the ramp to its foot'),
(161784, 0, 5, 0, 34, 1, 100, 0, 8, 1, 0, 0, 0, 0, 69, 2, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 10821.4, 454.97, 1387.108, 5.4, 'Elydna Wingstroke - On Reached the Ramp Foot - Walk to her post (ST8672)'),
(161784, 0, 6, 7, 34, 1, 100, 0, 8, 2, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Reached Her Post - Waiting'),
(161784, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Face the offering player'),
(161784, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 1, 4500, 4500, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Turn on the player in 4.5 seconds'),
(161784, 0, 9, 10, 59, 2, 100, 0, 1, 0, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Timed Event 1 - The duel begins'),
(161784, 0, 10, 11, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Turn hostile'),
(161784, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Say line 1'),
(161784, 0, 12, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Attack the offering player'),
(161784, 0, 13, 0, 1, 4, 100, 0, 10000, 10000, 10000, 10000, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Out of Combat 10 s after turning hostile (the offering player is gone) - Evade'),
(161784, 0, 14, 0, 0, 0, 100, 0, 2000, 3000, 10000, 14000, 0, 0, 11, 256721, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat - Cast Moonfire on the victim'),
(161784, 0, 15, 0, 9, 0, 100, 0, 6000, 8000, 12000, 16000, 0, 20, 11, 256476, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat with the victim within 20 yd - Cast Wind (2 s cone from her facing, no target)'),
(161784, 0, 16, 0, 0, 0, 100, 0, 12000, 14000, 18000, 24000, 0, 0, 12, 161905, 3, 5000, 0, 0, 0, 5, 40, 1, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat - Summon a MoonFire Zone under a random player'),
(161784, 0, 17, 0, 0, 0, 100, 1, 10000, 10000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat 10 s, once - Say line 2'),
(161784, 0, 18, 0, 0, 0, 100, 1, 20000, 20000, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat 20 s, once - Say line 3'),
(161784, 0, 19, 0, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 11, 256757, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - At 50% Health - Cast Tornado (4 s)'),
(161784, 0, 20, 0, 8, 0, 100, 0, 256757, 0, 0, 0, 0, 0, 12, 161907, 8, 0, 0, 0, 0, 202, 8, 2, 1, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Tornado completed - Summon two tornadoes within 8 yd that last until she dies or resets'),
(161784, 0, 21, 29, 2, 0, 100, 1, 0, 20, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - At 20% Health - Say line 4'),
(161784, 0, 22, 23, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 161905, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Evade - Despawn her MoonFire Zones'),
(161784, 0, 23, 24, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 161907, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Despawn her tornadoes'),
(161784, 0, 24, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Despawn (the next offering summons her again)'),
(161784, 0, 25, 26, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Death - Say line 5'),
(161784, 0, 26, 27, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 161905, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Despawn her MoonFire Zones'),
(161784, 0, 27, 28, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 161907, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Despawn her tornadoes'),
(161784, 0, 28, 31, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 2, 1, 0, 0, 0, 0, 19, 161727, 100, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Tell Lady Aegya the communion is over'),
(161784, 0, 29, 30, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 137311, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Turn into a vulture (fGNEWbBTCIk 00:24:05)'),
(161784, 0, 30, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 227, 150, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Vulture at 150% size'),
(161784, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Fall back into her night elf form on death'),
(161784, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 227, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Back to normal size');

DELETE FROM `spell_script_names` WHERE `spell_id` = 256476 AND `ScriptName` = 'spell_coa_elydna_wind';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(256476, 'spell_coa_elydna_wind');

DELETE FROM `spell_cone` WHERE `ID` = 256476;
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(256476, 60);
