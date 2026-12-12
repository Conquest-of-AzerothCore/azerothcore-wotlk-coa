-- Edrim Skysong (416000) while Mythic+ is not released yet (MythicPlus.ReleaseStage 0)
DELETE FROM `npc_text` WHERE `ID` = 9416001;
INSERT INTO `npc_text` (`ID`, `text0_0`, `Probability0`) VALUES
(9416001, 'Greetings, $n. I am Edrim Skysong, keeper of the Mythic Keystones.$B$BThe keystones are still asleep, and the trials they open are not ready for you yet. I do not have what you seek yet: no keystones, no upgrades and no Mythic wares.$B$BReturn to me once the keystones awaken, and I will gladly trade with you.', 1);
