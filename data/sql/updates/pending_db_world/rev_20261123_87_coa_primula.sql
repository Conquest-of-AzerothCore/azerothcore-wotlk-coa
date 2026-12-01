-- Prim'ula (503420), Shadowglen trainer: look and facing set in game with World Edit, empty-handed (her earlier look
-- was a stand-in)
UPDATE `creature` SET `orientation` = 4.799 WHERE `guid` = 9004117 AND `id` = 503420;

DELETE FROM `creature_display_preset` WHERE `entry` = 503420 AND `display_id` = 56;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(503420, 56, 4, 1, 1, 2, 6, 2, 2, 8, 0, 43336, 64664, 0, 36612, 150419, 36615, 154587, 156248, 36613, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 503420;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(503420, 1, 0, 0, 0);
