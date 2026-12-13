-- Aldia Crayon 162802: 11591 links to night elf 11592 as its other gender, so half his spawns became a night elf.
-- Plain human male 49 with a preset rebuilt from the live realm (YouTube 9SCXkTQ4uYA, 0:39-0:42, 2:55-3:01):
-- grey hair, moustache, long dark green Gilneas noble coat over a white cravat.
UPDATE `creature_template_model` SET `CreatureDisplayID` = 49
WHERE `CreatureID` = 162802 AND `Idx` = 0 AND `CreatureDisplayID` = 11591;

DELETE FROM `creature_display_preset` WHERE `entry` = 162802;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(162802, 49, 1, 0, 1, 16, 0, 7, 9, 1, 0, 0, 0, 54744, 55514, 55515, 59490, 55516, 0, 0, 0, 0);
