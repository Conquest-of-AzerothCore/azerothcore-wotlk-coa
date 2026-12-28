-- Heroic Ragglesnout used the Normal loot table 7354 and dropped its blues; Mythic Ragglesnout dropped only the
-- quality-3 item level 42 X'caliboar 212536 (#16055, #16148). Ascension has no Heroic or Mythic items of his own, so
-- like Aggem Thorncurse in Razorfen Kraul he drops one epic from the Razorfen Downs Heroic or Mythic boss lists.
UPDATE `creature_template` SET `lootid` = 107354 WHERE `entry` = 107354;

DELETE FROM `creature_loot_template` WHERE `Entry` = 107354;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(107354, 1510760, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Swine Fists'),
(107354, 1510766, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Plaguerot Sprig'),
(107354, 1560769, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Glowing Eye of Mordresh'),
(107354, 1560770, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Mordresh''s Lifeless Skull'),
(107354, 1560771, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Deathmage Sash'),
(107354, 1560761, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Coldrage Dagger'),
(107354, 1560762, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Robes of the Lich'),
(107354, 1560763, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Icemetal Barbute'),
(107354, 1560764, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Deathchill Armor'),
(107354, 1560765, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Bonefingers'),
(107354, 1560772, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Glutton''s Cleaver'),
(107354, 1560774, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Heroic) - Shared Razorfen Downs Loot - Fleshhide Shoulders');

DELETE FROM `creature_loot_template` WHERE `Entry` = 207354;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(207354, 1610760, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Swine Fists'),
(207354, 1610766, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Plaguerot Sprig'),
(207354, 1660769, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Glowing Eye of Mordresh'),
(207354, 1660770, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Mordresh''s Lifeless Skull'),
(207354, 1660771, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Deathmage Sash'),
(207354, 1660761, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Coldrage Dagger'),
(207354, 1660762, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Robes of the Lich'),
(207354, 1660763, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Icemetal Barbute'),
(207354, 1660764, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Deathchill Armor'),
(207354, 1660765, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Bonefingers'),
(207354, 1660772, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Glutton''s Cleaver'),
(207354, 1660774, 0, 0, 0, 1, 1, 1, 1, 'Ragglesnout (Mythic) - Shared Razorfen Downs Loot - Fleshhide Shoulders');
