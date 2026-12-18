-- #14916: The Demon Scarred Cloak (quest 770) sets StartItem = 4854 without RequiredItemId1 = 4854,
-- and item 4854 had maxcount = 0 instead of WotLK's maxcount = 1. Together those caused accepting
-- quest 770 to spawn a duplicate cloak or destroy/retain the wrong copy, and Player::RewardQuest
-- never consumed item 4854 on turn-in.
UPDATE `item_template`
SET `maxcount` = 1
WHERE `entry` = 4854;

UPDATE `quest_template`
SET `RequiredItemId1` = 4854, `RequiredItemCount1` = 1
WHERE `ID` = 770;
