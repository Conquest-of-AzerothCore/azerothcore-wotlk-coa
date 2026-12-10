-- Harrison Jones <Adventurer Mode Vendor> (179541): Adventure Mode mails Adventurer's Coin
-- (1297309), and he is where it is spent. The world database had no row for him.
--
-- Sources:
--   template      : client captures of creature 179541 (name, subname, display 22354, elite, humanoid,
--                   HealthModifier 3.25); level 60 from an in-game screenshot of his vendor window
--   gossip text   : npc_text 179541, client npccache capture of 2026-09-04
--   Stormwind     : community addon sighting of npc 179541 (map 0, -8867.550 / 608.760 / 93.371)
--   Orgrimmar     : the Ascension database listed him in Orgrimmar too, with no position left; placed beside
--                   Chromie (178081) on the same street, the height taken from the spawns around it
--   stock         : the in-game screenshots of his three vendor pages (30 items and their coin prices, seen by an
--                   Alliance character), plus Pendant of Adventure and Stone of Retreat: Razor Hill from a community
--                   DB export of 2026-09-13, priced as Pendant of Discovery and Stone of Retreat: Goldshire. His 11
--                   spell tomes (50 coins each) are left out until their items carry the spell they teach.
--   prices        : ItemExtendedCost 23001-23500 of the client's own ItemExtendedCost.dbc cost 5 to 2500
--                   Adventurer's Coin in steps of 5 (ID 23000 + price / 5)
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`,
    `npcflag`, `speed_walk`, `speed_run`, `rank`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `type_flags`,
    `AIName`, `MovementType`, `HealthModifier`, `RegenHealth`, `flags_extra`, `ScriptName`) VALUES
(179541, 'Harrison Jones', 'Adventurer Mode Vendor', 179541, 60, 60, 35, 129, 1, 1.14286, 1, 1, 768, 2048, 7,
    134217728, '', 0, 3.25, 1, 2, '')
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`), `subname` = VALUES(`subname`), `gossip_menu_id` = VALUES(`gossip_menu_id`),
    `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`), `faction` = VALUES(`faction`),
    `npcflag` = VALUES(`npcflag`), `speed_walk` = VALUES(`speed_walk`), `speed_run` = VALUES(`speed_run`),
    `rank` = VALUES(`rank`), `unit_class` = VALUES(`unit_class`), `unit_flags` = VALUES(`unit_flags`),
    `unit_flags2` = VALUES(`unit_flags2`), `type` = VALUES(`type`), `type_flags` = VALUES(`type_flags`),
    `AIName` = VALUES(`AIName`), `MovementType` = VALUES(`MovementType`),
    `HealthModifier` = VALUES(`HealthModifier`), `RegenHealth` = VALUES(`RegenHealth`),
    `flags_extra` = VALUES(`flags_extra`), `ScriptName` = VALUES(`ScriptName`);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 179541;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(179541, 0, 22354, 1, 1);

-- The template carries CREATURE_TYPE_FLAG_FORCE_GOSSIP, so his greeting shows before the browse option; this core
-- builds menu options only from `gossip_menu_option`, so the menu carries the default browse option verbatim.
DELETE FROM `npc_text` WHERE `ID` = 179541;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(179541, 'Well, well! Look who''s here, ready for a shopping spree! A true hero always deserves a bit of style and convenience, don''t you think? Step right up, my friend, and feast your eyes on these magnificent treasures from across Azeroth and beyond.    Remember, my friend, life''s an adventure, and every hero deserves to look and feel legendary. So, what''ll it be? Step into the world of Harrison Jones-approved luxury and style, and let the treasures of Azeroth become a testament to your greatness!', 'Well, well! Look who''s here, ready for a shopping spree! A true hero always deserves a bit of style and convenience, don''t you think? Step right up, my friend, and feast your eyes on these magnificent treasures from across Azeroth and beyond.    Remember, my friend, life''s an adventure, and every hero deserves to look and feel legendary. So, what''ll it be? Step into the world of Harrison Jones-approved luxury and style, and let the treasures of Azeroth become a testament to your greatness!', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` = 179541;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES (179541, 179541);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 179541;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`,
    `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`,
    `BoxBroadcastTextID`) VALUES
(179541, 1, 1, 'I want to browse your goods.', 3370, 3, 128, 0, 0, 0, 0, '', 0);

DELETE FROM `creature` WHERE `guid` IN (9001250, 9001251) OR `id` = 179541;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
    `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`,
    `MovementType`, `Comment`) VALUES
(9001250, 179541, 0, 1, 1, 0, -8867.55, 608.76, 93.371, 3.78, 300, 0, 0, 0, 0, 0,
    'Harrison Jones, Stormwind (addon sighting)'),
(9001251, 179541, 1, 1, 1, 0, 1582.4, -4423.2, 7.9, 3.38, 300, 0, 0, 0, 0, 0,
    'Harrison Jones, Orgrimmar (placed beside Chromie)');

DELETE FROM `npc_vendor` WHERE `entry` = 179541;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(179541, 0, 1780051, 0, 0, 23020),  -- Stone of Retreat: Goldshire, 100
(179541, 1, 155800, 0, 0, 23050),   -- Aspirant's Sturdy Blade, 250
(179541, 2, 159525, 0, 0, 23050),   -- Coldscale Dagger, 250
(179541, 3, 200009, 0, 0, 23050),   -- Stonewatcher's Sturdy Buckler, 250
(179541, 4, 212990, 0, 0, 23050),   -- Great Adventurer Stick, 250
(179541, 5, 212994, 0, 0, 23050),   -- Barbaric Ravager's Blade, 250
(179541, 6, 1001704, 0, 0, 23050),  -- Reverse Grip Expeditionary Dagger, 250
(179541, 7, 46353, 0, 0, 23060),    -- Sky-Touched Dread Raven Hatchling, 300
(179541, 8, 1431655, 0, 0, 23080),  -- Ponzo's Dapper Topper, 400
(179541, 9, 339075, 0, 0, 23125),   -- Stick on a Carrot, 625
(179541, 10, 339100, 0, 0, 23150),  -- Pendant of Discovery, 750
(179541, 11, 8199994, 0, 0, 23500), -- Reins of the Orange Magmammoth, 2500
(179541, 12, 73567, 0, 0, 23022),   -- Adventurer's Scaled Shoulders, 110
(179541, 13, 135062, 0, 0, 23022),  -- Adventurer's Scaled Claps, 110
(179541, 14, 135063, 0, 0, 23022),  -- Adventurer's Scaled Helm, 110
(179541, 15, 135064, 0, 0, 23022),  -- Adventurer's Scaled Gloves, 110
(179541, 16, 135065, 0, 0, 23022),  -- Adventurer's Scaled Legplates, 110
(179541, 17, 135066, 0, 0, 23022),  -- Adventurer's Scaled Greaves, 110
(179541, 18, 135067, 0, 0, 23022),  -- Adventurer's Scaled Chestguard, 110
(179541, 19, 339076, 0, 0, 23150),  -- Pendant of Adventure, 750
(179541, 20, 1780054, 0, 0, 23020); -- Stone of Retreat: Razor Hill, 100

-- The stones' teleports are faction-restricted (Goldshire Alliance, Razor Hill Horde), so each faction sees only its own.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 23 AND `SourceGroup` = 179541;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(23, 179541, 1780051, 0, 0, 6, 0, 469, 0, 0, 0, 0, 0, '', 'Harrison Jones: Stone of Retreat: Goldshire for Alliance'),
(23, 179541, 1780054, 0, 0, 6, 0, 67, 0, 0, 0, 0, 0, '', 'Harrison Jones: Stone of Retreat: Razor Hill for Horde');
