-- Satchel of the Guardian's Archive (9417328) drops its level 30 requirement so the bank keeps it after Prestige (#14230).
UPDATE `item_template` SET `RequiredLevel` = 0 WHERE `entry` = 9417328 AND `RequiredLevel` <> 0;
