-- Barkeep Nazrim 371975 had only the inn option, so his window went straight to the bind prompt on A Tipsy Destiny 1650220.
-- Ascension's creature cache gives him quest item 558517 and SuperTrack.dbc puts the objective on him; price as at Zanket 371910.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 128 WHERE `entry` = 371975;

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 9997160 AND `OptionID` = 1;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(9997160, 1, 1, 'Let me browse your goods.', 8097, 3, 128, 0, 0, 0, 0, NULL, 0, NULL);

DELETE FROM `npc_vendor` WHERE `entry` = 371975 AND `item` = 558517;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(371975, 0, 558517, 0, 0, 54013, NULL);
