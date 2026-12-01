-- Loch Modan ferrymen get option text to click (it was empty), and a Stolen Ale (25427) moved in game with World Edit
UPDATE `gossip_menu_option` SET `OptionText` = 'I''d like passage across the loch.' WHERE `MenuID` = 48393600 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionText` = 'Take me back to Thelsamar.' WHERE `MenuID` = 48393700 AND `OptionID` = 0;

UPDATE `gameobject` SET `position_x` = -4952.39, `position_y` = -4068.84, `position_z` = 299.029, `orientation` = 0, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0, `rotation3` = 1 WHERE `guid` = 12142000 AND `id` = 25427;
