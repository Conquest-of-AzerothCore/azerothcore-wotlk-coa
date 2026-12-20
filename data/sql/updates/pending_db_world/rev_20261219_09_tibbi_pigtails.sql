-- Tibbi Fizzcrank. Same Helm_Goggles_B_01Green artwork, no helmet hair mask.
-- Keep the pigtails (hair 2, color 3), outfit, character display and quest intact.
UPDATE `creature_display_preset` SET `item_head` = 9417
WHERE `entry` = 749263 AND `display_id` = 1564 AND `race` = 7 AND `gender` = 1
    AND `hair` = 2 AND `haircolor` = 3 AND `item_head` = 39559
    AND EXISTS (SELECT 1 FROM `creature_template` WHERE `entry` = 749263 AND `name` = 'Tibbi Fizzcrank')
    AND EXISTS (SELECT 1 FROM `creature_template_model` WHERE `CreatureID` = 749263 AND `CreatureDisplayID` = 1564)
    AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 20009417 AND `displayid` = 9417 AND `InventoryType` = 1);
