-- Sylindra Starweave <Traveling Riding Trainer> (449169): night elf look set in game with World Edit
UPDATE `creature_template_model` SET `CreatureDisplayID` = 56 WHERE `CreatureID` = 449169 AND `Idx` = 0;

DELETE FROM `creature_display_preset` WHERE `entry` = 449169 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(449169, 56, 4, 1, 1, 4, 2, 1, 1, 9, 0, 13120, 0, 4510, 20645, 151014, 14931, 74394, 4501, 157502, 0, 0);
