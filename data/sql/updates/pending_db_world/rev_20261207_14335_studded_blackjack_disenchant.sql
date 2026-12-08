-- Studded Blackjack (1913, #14335): restore uncommon quality and disenchanting skill 1.
-- Use bracket 21, the uncommon weapon bracket for item level 5-15 (as for Patrolman's Sword 450659, #11800).
UPDATE `item_template` SET `Quality` = 2, `RequiredDisenchantSkill` = 1 WHERE `entry` = 1913;
UPDATE `item_template` SET `DisenchantID` = 21 WHERE `entry` = 1913 AND `DisenchantID` = 0;
