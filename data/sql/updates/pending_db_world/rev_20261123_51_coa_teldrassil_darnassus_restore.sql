-- CoA Teldrassil and Darnassus: live Eyrie and Dolanaar dialogue, Elara Swiftfeather, the Carrion Disciple and
-- preset looks for the Eyrie and Dolanaar NPCs.
-- Sources per row: zones/teldrassil-darnassus/DOSSIER_v2.md and build/NOTES.md. Creature guids 9007700-9007709.

-- Communion Banquet progress text (AscensionES pEN).
UPDATE `quest_request_items` SET `CompletionText` = 'The communion is about to begin. You have yet to sanctify the flesh of tribute?' WHERE `ID` = 1660016;

-- Stay a While: offered with A Dark Warning still in the log (footage), so it no longer waits for its turn-in.
UPDATE `quest_template_addon` SET `PrevQuestID` = 1660085 WHERE `ID` = 1660075;

-- Live spoken lines (CoA live video fGNEWbBTCIk, beta video y-vVgqrsw4M, screenshots 072326-235110..235358).
DELETE FROM `creature_text` WHERE `CreatureID` IN (161726, 161728, 161782, 161784, 162881) OR (`CreatureID` = 161727 AND `GroupID` = 2) OR (`CreatureID` = 3567 AND `GroupID` = 0);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(161726, 0, 0, 'More carrion?', 12, 0, 100, 0, 0, 0, 0, 0, 'Aryandel - Carrion Path traversed'),
(161727, 2, 0, 'When the flesh is sanctified, bring it before Gilgaen. He shall judge whether all is prepared for Elydna’s communion... or if more must yet be done.', 12, 0, 100, 0, 0, 0, 0, 0, 'Lady Aegya - Finding the Good Meat rewarded'),
(161728, 0, 0, 'Lay the sanctified flesh as an offering upon the Great Vulture’s nest. Then shall Elydna receive you, to seal her communion with you.', 12, 0, 100, 0, 0, 0, 0, 0, 'Gilgaen - Transsubstantiating the Flesh rewarded'),
(161782, 0, 0, 'Your flesh will serve as a worthy replacement for mine!', 12, 0, 100, 0, 0, 0, 0, 0, 'Fallen Aspirant - Just summoned'),
(161782, 0, 1, 'I have given enough of myself already! Get away from my remains, defiler!', 12, 0, 100, 0, 0, 0, 0, 0, 'Fallen Aspirant - Just summoned'),
(161784, 0, 0, 'At last, we meet. I am Elydna Wingstroke. A “shame,” really... that you won’t be returning to my brother to tell him I’m well.', 12, 0, 100, 0, 0, 0, 0, 0, 'Elydna Wingstroke - The duel begins'),
(161784, 1, 0, 'You see, the Communion is a celebration of death and rebirth; a ritual combat where the initiated wager their lives.', 12, 0, 100, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Duel line 2'),
(161784, 2, 0, 'Did you think the offerings you sanctified were for my sake?', 12, 0, 100, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Duel line 3'),
(161784, 3, 0, 'Lady Aegya tricked you into the cult’s rites, so that today... you could face me here.', 12, 0, 100, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Duel line 4'),
(161784, 4, 0, 'Playtime is over! Facing you as an elf was mercy.', 12, 0, 100, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Tornado'),
(161784, 5, 0, 'It seems I was wrong... I am nothing... but carrion...', 12, 0, 100, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Death'),
(3567, 0, 0, 'Adrilia is among our most esteemed generals. When you approach her, observe proper protocol, and do not underestimate her Sentinels.', 12, 0, 100, 0, 0, 0, 0, 0, 'Tallonkai Swiftroot - A Dark Warning rewarded'),
(162881, 0, 0, 'My name is Alenna Whisperbough. I am the Lorekeeper of the Dolanaar library. Your curiosity will find welcome in me. Ask until you are sated.', 12, 0, 100, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Stay a While 1'),
(162881, 1, 0, 'Older than Teldrassil itself. When Fandral Staghelm and his druids nurtured the seed, the World Tree that sprouted lifted the very earth where it was planted.', 12, 0, 100, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Stay a While 2'),
(162881, 2, 0, 'Forests, rivers, lakes, and mountains rose with the tree, crowning it. Darnassus, Dolanaar, and the other ruins that dot Teldrassil rose with all the rest.', 12, 0, 100, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Stay a While 3'),
(162881, 3, 0, 'They channeled the Emerald Dream; the vigor of all living things and the potential of all yet to be born. The feat is... immeasurable. Of all the world’s trees, Teldrassil may be the most imposing.', 12, 0, 100, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Stay a While 4'),
(162881, 4, 0, 'And yet Staghelm failed. We night elves did not regain our immortality, for the Dragon Aspects refused to bless Teldrassil as they once blessed Nordrassil.', 12, 0, 100, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Stay a While 5'),
(162881, 5, 0, 'The “prospect” of a mortal life, so alien to the kaldorei as the draenei are, is a heavy thing.', 12, 0, 100, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Stay a While 6'),
(162881, 6, 0, 'Most of us have tried to live what time remains with dignity. But others... others have turned their eyes back to cults and sects we thought stamped out millennia ago.', 12, 0, 100, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Stay a While 7'),
(162881, 7, 0, 'Yes. Like the Vulture Cult.', 12, 0, 100, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Stay a While 8');

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (161728, 3567);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 6138 AND `source_type` = 2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(6138, 2, 0, 0, 46, 0, 100, 0, 6138, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 161726, 30, 0, 0, 0, 0, 0, 0, 'Areatrigger 6138 - On Trigger - Aryandel says More carrion? (first traverse)'),
(6138, 2, 1, 0, 46, 0, 100, 0, 6138, 0, 0, 0, 0, 0, 33, 161729, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Areatrigger 6138 - On Trigger - Quest Credit Carrion Path traversed');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 6138 AND `SourceId` = 2;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 6138, 2, 0, 48, 0, 1660012, 1, 0, 0, 0, 0, '', 'Aryandel speaks only while Carrion Path traversed is still 0');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 161727 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(161727, 0, 0, 0, 62, 0, 100, 0, 932003, 0, 0, 0, 0, 0, 33, 161797, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lady Aegya - On Gossip Option 0 Selected - Quest Credit Speak with Lady Aegya'),
(161727, 0, 1, 0, 38, 0, 100, 0, 1, 1, 30000, 30000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lady Aegya - On Data Set 1 1 from Elydna - Yell: the communion begins'),
(161727, 0, 2, 0, 38, 0, 100, 0, 2, 1, 30000, 30000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lady Aegya - On Data Set 2 1 from the dying Elydna - Yell: the Great Vulture is pleased'),
(161727, 0, 3, 0, 20, 0, 100, 0, 1660014, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lady Aegya - On Finding the Good Meat Rewarded - Say: bring it before Gilgaen');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 161728 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(161728, 0, 0, 0, 20, 0, 100, 0, 1660015, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gilgaen - On Transsubstantiating the Flesh Rewarded - Say: lay the flesh upon the nest');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 3567 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3567, 0, 0, 0, 20, 0, 100, 0, 1660071, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Tallonkai Swiftroot - On A Dark Warning Rewarded - Say: observe proper protocol');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 161782 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(161782, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fallen Aspirant - On Just Summoned - Attack the player who opened its corpse'),
(161782, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fallen Aspirant - Linked - Say line 0');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 161784 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(161784, 0, 0, 1, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Reset - Wait for an offering'),
(161784, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Stand'),
(161784, 0, 2, 3, 38, 1, 100, 0, 1, 1, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Data Set 1 1 from the Offering Bowl while waiting - Begin the communion (a bowl use during it is ignored)'),
(161784, 0, 3, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 64, 2, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Keep the offering player (the bowl overwrites list 1 on every use)'),
(161784, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 161727, 100, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Tell Lady Aegya the communion begins'),
(161784, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Walk'),
(161784, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 10834, 443, 1386.288, 4.369, 'Elydna Wingstroke - Linked - Walk to the Offering Bowl (terrain between the meat piles, 2.5 yd from the Offering Bowl and 17.4 yd from her post on ST8672, on the Shadowglen-start navmesh; faces 4.37 onto the bowl)'),
(161784, 0, 8, 10, 34, 2, 100, 0, 8, 1, 0, 0, 0, 0, 17, 68, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On reaching the Offering Bowl - Kneel'),
(161784, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 67, 1, 5000, 5000, 0, 0, 100, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Rise in 5 seconds'),
(161784, 0, 11, 12, 59, 2, 100, 0, 1, 0, 0, 0, 0, 0, 17, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Timed Event 1 - Stand'),
(161784, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - The duel begins'),
(161784, 0, 13, 14, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Turn hostile'),
(161784, 0, 14, 15, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 2, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Attack the offering player'),
(161784, 0, 15, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 12, 2, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Say line 0 to the offering player'),
(161784, 0, 16, 0, 1, 4, 100, 0, 10000, 10000, 10000, 10000, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Out of Combat 10 s after turning hostile (the offering player is gone) - Evade home'),
(161784, 0, 17, 0, 0, 0, 100, 0, 3000, 5000, 9000, 12000, 0, 0, 11, 256721, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat - Cast Moonfire on the victim'),
(161784, 0, 18, 0, 0, 0, 100, 1, 9000, 9000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat 9 s, once - Say line 1'),
(161784, 0, 19, 0, 0, 0, 100, 0, 8000, 8000, 14000, 18000, 0, 0, 12, 161905, 3, 5000, 0, 0, 0, 5, 40, 1, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat - Summon a MoonFire Zone under a random player'),
(161784, 0, 20, 21, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 11, 256757, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - At 50% Health - Cast Tornado (4 s)'),
(161784, 0, 21, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Say line 4'),
(161784, 0, 22, 0, 8, 0, 100, 0, 256757, 0, 0, 0, 0, 0, 12, 161907, 3, 20000, 0, 0, 0, 202, 8, 2, 1, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Tornado completed - Summon two tornadoes within 8 yd'),
(161784, 0, 23, 24, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Evade - Restore her friendly faction'),
(161784, 0, 24, 25, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 161905, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Despawn her MoonFire Zones'),
(161784, 0, 25, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 161907, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Despawn her tornadoes'),
(161784, 0, 26, 27, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - On Death - Say line 5'),
(161784, 0, 27, 28, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 161905, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Despawn her MoonFire Zones'),
(161784, 0, 28, 29, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 204, 161907, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Despawn her tornadoes'),
(161784, 0, 29, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 2, 1, 0, 0, 0, 0, 19, 161727, 100, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - Linked - Tell Lady Aegya the communion is over'),
(161784, 0, 30, 0, 0, 0, 100, 1, 18000, 18000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat 18 s, once - Say line 2'),
(161784, 0, 31, 0, 0, 0, 100, 1, 27000, 27000, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elydna Wingstroke - In Combat 27 s, once - Say line 3');

-- Stay a While: the known lines in order; the credit follows the last one.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 162881 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(162881, 0, 0, 1, 62, 0, 100, 0, 85162, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Alenna Whisperbough - On Gossip Option 0 Selected - Close Gossip'),
(162881, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Linked - Hide her gossip while she speaks'),
(162881, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 16288100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Alenna Whisperbough - Linked - Start Stay a While');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 16288100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(16288100, 9, 0, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Say 0'),
(16288100, 9, 1, 0, 0, 0, 100, 0, 12000, 12000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Say 1'),
(16288100, 9, 2, 0, 0, 0, 100, 0, 12000, 12000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Say 2'),
(16288100, 9, 3, 0, 0, 0, 100, 0, 12000, 12000, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Say 3'),
(16288100, 9, 4, 0, 0, 0, 100, 0, 12000, 12000, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Say 4'),
(16288100, 9, 5, 0, 0, 0, 100, 0, 12000, 12000, 0, 0, 0, 0, 1, 5, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Say 5'),
(16288100, 9, 6, 0, 0, 0, 100, 0, 12000, 12000, 0, 0, 0, 0, 1, 6, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Say 6'),
(16288100, 9, 7, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 0, 0, 1, 7, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Say 7'),
(16288100, 9, 8, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 33, 162921, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Credit listening to her'),
(16288100, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Stay a While - Show her gossip again');

-- New NPCs: Carrion Disciple (CoA live, ID tooltip), Elara Swiftfeather and her Frayfeather Hippogryph (AscenSS).
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `AIName`, `MovementType`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `RegenHealth`, `flags_extra`, `KillCredit1`, `ScriptName`)
VALUES
(161785, 'Carrion Disciple', 'Vulture Cult', 0, 4, 4, 0, 80, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 0.93, 1, 1, 1, 1, 0, 0, ''),
(764700, 'Elara Swiftfeather', NULL, 115602, 15, 15, 0, 80, 1, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 7, 0, 0, '', 0, 5, 1, 1, 1, 1, 0, 0, ''),
(764581, 'Frayfeather Hippogryph', NULL, 0, 35, 35, 0, 35, 0, 1, 1.14286, 20, 0, 2000, 2000, 1, 0, 2048, 0, 1, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, 0, '')
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `exp` = VALUES(`exp`), `faction` = VALUES(`faction`), `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`), `detection_range` = VALUES(`detection_range`), `rank` = VALUES(`rank`), `BaseAttackTime` = VALUES(`BaseAttackTime`), `RangeAttackTime` = VALUES(`RangeAttackTime`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`), `unit_flags2` = VALUES(`unit_flags2`), `family` = VALUES(`family`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`), `lootid` = VALUES(`lootid`), `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`), `HealthModifier` = VALUES(`HealthModifier`), `ManaModifier` = VALUES(`ManaModifier`), `ArmorModifier` = VALUES(`ArmorModifier`), `DamageModifier` = VALUES(`DamageModifier`), `RegenHealth` = VALUES(`RegenHealth`), `flags_extra` = VALUES(`flags_extra`), `KillCredit1` = VALUES(`KillCredit1`), `ScriptName` = VALUES(`ScriptName`);

DELETE FROM `creature_template_addon` WHERE `entry` = 764581;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(764581, 0, 0, 1, 1, 0, 0, '');

DELETE FROM `npc_text` WHERE `ID` = 115602;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `em0_1`, `VerifiedBuild`) VALUES
(115602, 'I''m Elara Swiftfeather, hippogriff handler. Been raising these magnificent creatures since I was a child.$B$BThese aren''t just mounts—they''re partners. Each has their own personality, and they demand respect. Always bow first if you want to keep your limbs intact.$B$BWe train them from hatchlings, building trust and teaching commands. Takes about three years before they''re ready for riders, another two before they''re skilled for transport.$B$BHippogriffs are essential for crossing difficult terrain and reaching remote settlements. They can cover in a day what takes a week on tigerback.', 'I''m Elara Swiftfeather, hippogriff handler. Been raising these magnificent creatures since I was a child.$B$BThese aren''t just mounts—they''re partners. Each has their own personality, and they demand respect. Always bow first if you want to keep your limbs intact.$B$BWe train them from hatchlings, building trust and teaching commands. Takes about three years before they''re ready for riders, another two before they''re skilled for transport.$B$BHippogriffs are essential for crossing difficult terrain and reaching remote settlements. They can cover in a day what takes a week on tigerback.', 0, 0, 1, 0, 0, 0);

DELETE FROM `gossip_menu` WHERE `MenuID` = 115602;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(115602, 115602);

DELETE FROM `creature` WHERE `guid` BETWEEN 9007700 AND 9007702;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(9007700, 764700, 1, 0, 0, 1, 1, 0, 9435, 850, 1251.06, 3.5, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Elara Swiftfeather: minimap fit of AscenSS 072326-234109 and 070226-004623, Lake Al''Ameth'),
(9007701, 764581, 1, 0, 0, 1, 1, 0, 9437.5, 848.5, 1250.59, 3.5, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', NULL, 0, 'CoA Frayfeather Hippogryph: lying behind Elara, AscenSS 072326-234107'),
(9007702, 161785, 1, 0, 0, 1, 1, 1, 10712.821, 442.243, 1410.704, 0.2686, 300, 0, 0, 1, 0, 2, 0, 0, 0, '', NULL, 0, 'CoA Carrion Disciple: starts beside Sheelem at the Moonlit Ossuary (fGNEWbBTCIk 00:15:30) and walks path 90077020');

-- Looks: preset rebuilds from CoA live, beta and Reborn frames (build/looks.json); realm displays are not in the client.
DELETE FROM `creature_display_preset` WHERE `entry` IN (161725, 161726, 161728, 161784, 161785, 161916, 162879, 162880, 162881, 162931);
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(161725, 55, 4, 0, 1, 1, 1, 0, 5, 1, 0, 0, 0, 7083, 9411, 2163, 5297, 2162, 0, 577, 0, 0),
(161726, 55, 4, 0, 1, 38, 1, 4, 6, 5, 0, 145528, 31918, 148295, 24316, 37247, 26635, 155798, 18866, 156968, 0, 0),
(161728, 55, 4, 0, 1, 39, 5, 4, 12, 0, 0, 145528, 42830, 0, 64695, 0, 0, 76570, 0, 144268, 0, 0),
(161784, 56, 4, 1, 1, 35, 1, 1, 16, 0, 0, 145528, 38634, 0, 38629, 41250, 7926, 155984, 5533, 38631, 0, 0),
(161785, 55, 4, 0, 1, 38, 1, 3, 21, 0, 0, 145528, 31918, 148295, 24316, 37247, 26635, 155798, 18866, 156968, 0, 0),
(161916, 55, 4, 0, 1, 38, 1, 4, 6, 1, 0, 145528, 31918, 148295, 24316, 37247, 26635, 155798, 18866, 156968, 0, 0),
(162879, 56, 4, 1, 1, 1, 1, 3, 3, 0, 0, 0, 3210, 0, 3511, 0, 3512, 3513, 3514, 3515, 0, 0),
(162880, 56, 4, 1, 1, 1, 1, 1, 4, 0, 0, 0, 146313, 0, 3511, 0, 3512, 3513, 3514, 157545, 0, 0),
(162881, 56, 4, 1, 1, 1, 1, 10, 21, 0, 0, 0, 0, 0, 12903, 0, 0, 2162, 0, 0, 0, 0),
(162931, 56, 4, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 9660, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (161725, 161726, 161728, 161784, 161785, 161916, 162879, 162880, 162881, 162931, 764700, 764581);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(161725, 0, 55, 1, 1),
(161726, 0, 55, 1, 1),
(161728, 0, 55, 1, 1),
(161784, 0, 56, 1, 1),
(161785, 0, 55, 1, 1),
(161916, 0, 55, 1, 1),
(162879, 0, 56, 1, 1),
(162880, 0, 56, 1, 1),
(162881, 0, 56, 1, 1),
(162931, 0, 56, 1, 1),
(764700, 0, 1702, 1, 1),
(764581, 0, 3210, 1, 1);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 161784;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(161784, 1, 25226, 0, 0);

DELETE FROM `creature_display_preset` WHERE `entry` = 161848;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(161848, 56, 4, 1, 1, 36, 1, 6, 3, 0, 0, 145528, 8314, 0, 36065, 11271, 32562, 17833, 0, 36060, 0, 0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 161848;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(161848, 0, 56, 1, 1);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 161726;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(161726, 1, 2912, 2912, 0);
DELETE FROM `creature_template_addon` WHERE `entry` = 161726;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(161726, 0, 0, 0, 1, 333, 0, '');

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 161785;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(161785, 1, 2912, 2912, 0);
