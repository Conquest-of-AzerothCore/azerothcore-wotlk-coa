-- Fishing for the Heart. Kara, Kazrik, his fishing chair and the fillets already exist.
-- Client quest 1340 omits the item fields. Its objective says six. Loch Frenzy 1193 names 765413 in questItem1.
-- One fillet per kill while needed is inferred. All normal fish and cooking drops remain unchanged.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry` = 41701 AND `name` = 'Kara Deepdelve';

-- Raise only the seven original stationary fish below the CoA lakebed.
-- Preserve any independently changed positions and all roaming fish.
UPDATE `creature` SET `position_z` = 290.045
WHERE `guid` = 8285 AND `id` = 1193 AND `map` = 0 AND `MovementType` = 0 AND `wander_distance` = 0
  AND ABS(`position_x` - (-4983.18)) < 0.01 AND ABS(`position_y` - (-3251.37)) < 0.01 AND ABS(`position_z` - 284.121) < 0.01;
UPDATE `creature` SET `position_z` = 286.044
WHERE `guid` = 8328 AND `id` = 1193 AND `map` = 0 AND `MovementType` = 0 AND `wander_distance` = 0
  AND ABS(`position_x` - (-4884.76)) < 0.01 AND ABS(`position_y` - (-3215.82)) < 0.01 AND ABS(`position_z` - 277.521) < 0.01;
UPDATE `creature` SET `position_z` = 290.339
WHERE `guid` = 8211 AND `id` = 1193 AND `map` = 0 AND `MovementType` = 0 AND `wander_distance` = 0
  AND ABS(`position_x` - (-4749.81)) < 0.01 AND ABS(`position_y` - (-3416.72)) < 0.01 AND ABS(`position_z` - 284.223) < 0.01;
UPDATE `creature` SET `position_z` = 292.734
WHERE `guid` = 8284 AND `id` = 1193 AND `map` = 0 AND `MovementType` = 0 AND `wander_distance` = 0
  AND ABS(`position_x` - (-4750.65)) < 0.01 AND ABS(`position_y` - (-3449.61)) < 0.01 AND ABS(`position_z` - 280.813) < 0.01;
UPDATE `creature` SET `position_z` = 295.307
WHERE `guid` = 8329 AND `id` = 1193 AND `map` = 0 AND `MovementType` = 0 AND `wander_distance` = 0
  AND ABS(`position_x` - (-4780.41)) < 0.01 AND ABS(`position_y` - (-3485.11)) < 0.01 AND ABS(`position_z` - 289.505) < 0.01;
UPDATE `creature` SET `position_z` = 295.568
WHERE `guid` = 8208 AND `id` = 1193 AND `map` = 0 AND `MovementType` = 0 AND `wander_distance` = 0
  AND ABS(`position_x` - (-4748.58)) < 0.01 AND ABS(`position_y` - (-3484.42)) < 0.01 AND ABS(`position_z` - 283.419) < 0.01;
UPDATE `creature` SET `position_z` = 292.010
WHERE `guid` = 8702 AND `id` = 1193 AND `map` = 0 AND `MovementType` = 0 AND `wander_distance` = 0
  AND ABS(`position_x` - (-4816.79)) < 0.01 AND ABS(`position_y` - (-3183.81)) < 0.01 AND ABS(`position_z` - 285.566) < 0.01;

DELETE FROM `creature_queststarter` WHERE `quest` IN (1340);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(41701, 1340);

DELETE FROM `creature_questender` WHERE `quest` IN (1340);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(41701, 1340);

DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 1193 AND `ItemId` = 765413;
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`) VALUES
(1193, 0, 765413);

DELETE FROM `creature_loot_template` WHERE `Entry` = 1193 AND `Item` = 765413;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1193, 765413, 0, 100, 1, 1, 0, 1, 1, 'Loch Frenzy - Frenzy Fillet');
