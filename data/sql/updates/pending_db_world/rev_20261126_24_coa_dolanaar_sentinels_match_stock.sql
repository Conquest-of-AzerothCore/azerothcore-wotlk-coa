-- The Teldrassil Sentinel copies 162938/162939 at Dolanaar were level 20 with no gossip; they now match the stock
-- Teldrassil Sentinel 3571 beside them: its level, faction, guard flag, stats and directions gossip menu 3580.
UPDATE `creature_template` SET `minlevel` = 63, `maxlevel` = 63, `exp` = 1, `npcflag` = 1, `gossip_menu_id` = 3580, `faction` = 79, `unit_flags` = 4096, `HealthModifier` = 2.088, `DamageModifier` = 3, `ArmorModifier` = 1, `flags_extra` = 32768, `IconName` = 'Directions' WHERE `entry` IN (162938, 162939);
