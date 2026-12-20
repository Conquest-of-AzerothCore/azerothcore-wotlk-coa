-- Sepulcher crypt: "Cuddles" (361226) greets a player who talks to him (contributor's line).
DELETE FROM `npc_text` WHERE `ID` = 361226;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(361226, 'Fresh meat?', 'Fresh meat?', 0, 0, 1);

DELETE FROM `gossip_menu` WHERE `MenuID` = 361226;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(361226, 361226);

UPDATE `creature_template` SET `gossip_menu_id` = 361226, `npcflag` = `npcflag` | 1 WHERE `entry` = 361226;
