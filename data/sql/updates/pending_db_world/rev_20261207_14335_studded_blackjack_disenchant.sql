-- Studded Blackjack (1913, #14335): uncommon item level 13 with RequiredDisenchantSkill 1 but DisenchantID 0, so
-- Disenchant failed with 'cannot be disenchanted'. Use bracket 21, the uncommon weapon bracket for item level 5-15
-- (as for Patrolman's Sword 450659, #11800).
UPDATE `item_template` SET `DisenchantID` = 21 WHERE `entry` = 1913 AND `DisenchantID` = 0;
