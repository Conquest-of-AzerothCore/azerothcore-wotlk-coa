-- #13383: Timbermaw Hold quest reputation follows Ascension (maintainer decision 2026-12-13): the stock WotLK x4
-- faction rate from the base data, and the QuestFactionReward index in place of the vanilla overrides from
-- rev_20260923_63. Ascension client quest captures (2026-08-13 to 2026-09-07) show override 0 for all 16 quests.
UPDATE `reputation_reward_rate` SET `quest_rate` = 4, `quest_daily_rate` = 4, `quest_repeatable_rate` = 4
WHERE `faction` = 576 AND `quest_rate` = 1 AND `quest_daily_rate` = 1 AND `quest_repeatable_rate` = 1;
UPDATE `quest_template` SET `RewardFactionOverride1` = 0
WHERE `RewardFactionID1` = 576 AND `ID` IN (6031, 6032, 6131, 6241, 8460, 8461, 8464, 8470, 8471, 8481);
