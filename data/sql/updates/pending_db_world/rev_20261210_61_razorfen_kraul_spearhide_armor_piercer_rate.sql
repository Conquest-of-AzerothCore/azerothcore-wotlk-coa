-- Razorfen Spearhide (4438): both Spearhides beside Overlord Ramtusk roll Armor Piercer on their own, at 79.56% on
-- Normal and Heroic and as a guaranteed group item on Mythic, so one pull usually gave two of them. Each Spearhide now
-- has a 15% chance on every difficulty (estimate: no Ascension drop rate is on record).
UPDATE `creature_loot_template` SET `Chance` = 15 WHERE `Entry` = 4438 AND `Item` = 6679;
UPDATE `creature_loot_template` SET `Chance` = 15, `GroupId` = 0 WHERE `Entry` = 204438 AND `Item` = 194171;
