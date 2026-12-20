-- The archived request and reward both thank the player. Keep the reward verbatim.
UPDATE `quest_request_items` AS `q`
JOIN `quest_offer_reward` AS `r` ON `r`.`ID` = `q`.`ID`
SET `q`.`CompletionText` = 'Did you find the Sunfire Petals, $N? Five will do. Leave the rest to bloom.'
WHERE `q`.`ID` = 765100 AND `q`.`CompletionText` = `r`.`RewardText`
    AND `q`.`CompletionText` LIKE 'Ah… I feel it already.%';
