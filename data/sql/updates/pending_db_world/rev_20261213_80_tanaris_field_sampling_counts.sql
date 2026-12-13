-- Tanaris Field Sampling (quest 654, #14977): the quest log text asks for 8 of each sample, as the live CoA
-- questcache does (AscensionDB, mode conquest-of-azeroth, captured 2026-09-07); the stock row asked for 1.
UPDATE `quest_template` SET `RequiredItemCount1` = 8, `RequiredItemCount2` = 8, `RequiredItemCount3` = 8
WHERE `ID` = 654
  AND `RequiredItemId1` = 9437 AND `RequiredItemCount1` = 1
  AND `RequiredItemId2` = 9439 AND `RequiredItemCount2` = 1
  AND `RequiredItemId3` = 9442 AND `RequiredItemCount3` = 1;
