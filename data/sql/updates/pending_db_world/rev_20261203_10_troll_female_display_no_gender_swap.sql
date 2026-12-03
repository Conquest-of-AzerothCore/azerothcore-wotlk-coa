-- #13813 Anjali (161734) lists only the female troll display 15841, but the stock creature_model_info rows link
-- 15840 and 15841 as each other's other gender, so she spawned as a male troll half the time.
UPDATE `creature_model_info` SET `DisplayID_Other_Gender` = 0 WHERE `DisplayID` IN (15840, 15841);
