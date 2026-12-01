-- Out of Mind, Out of Sight (255103) takes the Mindshield Ring (355178) back on turn-in, equipped or not: the
-- provided item is also the quest's source item, as in the stock quests that hand one out
UPDATE `quest_template` SET `ItemDrop1` = 355178, `ItemDropQuantity1` = 1 WHERE `ID` = 255103;
