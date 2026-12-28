-- Thorne and Korgash sell for honor, Vik "Angry" Smalls for arena points. Tier 1 gear (Sergeant's / Captain's) moves to Vik, who
-- no longer lists the CoA PvP Gear they sell for the same honor. Categories in front of the lists of rev_20261228_70.
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (9948054, 9948066, 9949054, 9949066);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`) VALUES
(9948054, 0, 1, '|TInterface/ICONS/inv_bannerpvp_02:40:40:-22:0|tPvP Rewards', 3, 128, 9480550),
(9948054, 1, 1, '|TInterface/ICONS/achievement_legionpvp7tier1:40:40:-22:0|tPre-Tier - Corporal''s PvP Gear', 3, 128, 9480541),
(9948054, 2, 1, '|TInterface/ICONS/inv_jewelry_ring_149:40:40:-22:0|tTier 1 - PvP Accessories', 3, 128, 9480542),
(9948054, 3, 1, '|TInterface/ICONS/achievement_pvp_a_02:40:40:-22:0|tTier 2 - PvP Gear', 3, 128, 9480545),
(9948054, 4, 1, '|TInterface/ICONS/inv_misc_necklace_6_0_021:40:40:-22:0|tTier 2 - PvP Accessories', 3, 128, 9480549),
(9948054, 5, 1, '|TInterface/ICONS/inv_helmet_05:40:40:-22:0|tLegacy PvP Armor', 3, 128, 9480546),
(9948054, 6, 1, '|TInterface/ICONS/inv_sword_11:40:40:-22:0|tLegacy PvP Weapons', 3, 128, 9480547),
(9948054, 7, 1, '|TInterface/ICONS/inv_jewelry_trinketpvp_01:40:40:-22:0|tLegacy PvP Accessories', 3, 128, 9480548),
(9948066, 0, 1, '|TInterface/ICONS/achievement_arena_2v2_7:40:40:-22:0|tPvP Rewards', 3, 128, 9480664),
(9948066, 1, 1, '|TInterface/ICONS/achievement_pvp_a_01:40:40:-22:0|tTier 1 - Sergeant''s PvP Gear', 3, 128, 9480543),
(9948066, 2, 1, '|TInterface/ICONS/inv_helmet_05:40:40:-22:0|tTier 2 - Captain''s PvP Armor', 3, 128, 9480662),
(9948066, 3, 1, '|TInterface/ICONS/inv_sword_11:40:40:-22:0|tTier 2 - Captain''s PvP Weapons', 3, 128, 9480663),
(9949054, 0, 1, '|TInterface/ICONS/inv_bannerpvp_01:40:40:-22:0|tPvP Rewards', 3, 128, 9490550),
(9949054, 1, 1, '|TInterface/ICONS/Achievement_LegionPvP6Tier1:40:40:-22:0|tPre-Tier - Grunt''s PvP Gear', 3, 128, 9490541),
(9949054, 2, 1, '|TInterface/ICONS/inv_jewelry_ring_149:40:40:-22:0|tTier 1 - PvP Accessories', 3, 128, 9490542),
(9949054, 3, 1, '|TInterface/ICONS/achievement_pvp_h_02:40:40:-22:0|tTier 2 - PvP Gear', 3, 128, 9490545),
(9949054, 4, 1, '|TInterface/ICONS/inv_misc_necklace_6_0_021:40:40:-22:0|tTier 2 - PvP Accessories', 3, 128, 9490549),
(9949054, 5, 1, '|TInterface/ICONS/inv_helmet_05:40:40:-22:0|tLegacy PvP Armor', 3, 128, 9490546),
(9949054, 6, 1, '|TInterface/ICONS/inv_sword_11:40:40:-22:0|tLegacy PvP Weapons', 3, 128, 9490547),
(9949054, 7, 1, '|TInterface/ICONS/inv_jewelry_trinketpvp_02:40:40:-22:0|tLegacy PvP Accessories', 3, 128, 9490548),
(9949066, 0, 1, '|TInterface/ICONS/achievement_arena_2v2_7:40:40:-22:0|tPvP Rewards', 3, 128, 9490664),
(9949066, 1, 1, '|TInterface/ICONS/achievement_pvp_h_01:40:40:-22:0|tTier 1 - Captain''s PvP Gear', 3, 128, 9490544),
(9949066, 2, 1, '|TInterface/ICONS/inv_helmet_05:40:40:-22:0|tTier 2 - Centurion''s PvP Armor', 3, 128, 9490662),
(9949066, 3, 1, '|TInterface/ICONS/inv_sword_11:40:40:-22:0|tTier 2 - Centurion''s PvP Weapons', 3, 128, 9490663);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (9948054, 9948066, 9949054, 9949066);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
(15, 9948054, 2, 12, 197, 'Vendor category from PvP phase 1'),
(15, 9948054, 3, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9948054, 4, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9948054, 5, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9948054, 6, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9948054, 7, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9948066, 2, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9948066, 3, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9949054, 2, 12, 197, 'Vendor category from PvP phase 1'),
(15, 9949054, 3, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9949054, 4, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9949054, 5, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9949054, 6, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9949054, 7, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9949066, 2, 12, 198, 'Vendor category from PvP phase 2'),
(15, 9949066, 3, 12, 198, 'Vendor category from PvP phase 2');
-- Vik stands in the halls from phase 1, on realms that had lost his spawns too.
DELETE FROM `creature` WHERE `guid` IN (9948066, 9949066);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `curhealth`) VALUES
(9948066, 48066, 0, 1, 1, -8767.94, 418.518, 103.921, 3.85431, 180, 4212),
(9949066, 49066, 1, 1, 1, 1674.48, -4211.93, 56.4831, 3.03786, 180, 4212);
DELETE FROM `game_event_creature` WHERE `guid` IN (9948066, 9949066);
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(197, 9948066),
(197, 9949066);
-- Pre-Tier also sells the faction's bracers, cape or cloak, and rank insignia.
DELETE FROM `npc_vendor` WHERE `entry` IN (9480541, 9490541) AND `item` IN (15200, 16335, 16341, 16342, 16486, 16497, 16532, 18427, 18428, 18429, 18430, 18432, 18434, 18435, 18436, 18437, 18440, 18441, 18442, 18443, 18444, 18445, 18447, 18448, 18449, 18452, 18453, 18454, 18455, 18456, 18457, 18461);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(9480541, 132, 18457, 0, 0, 901),
(9480541, 133, 18456, 0, 0, 533),
(9480541, 134, 18455, 0, 0, 901),
(9480541, 135, 18454, 0, 0, 533),
(9480541, 136, 18453, 0, 0, 901),
(9480541, 137, 18452, 0, 0, 533),
(9480541, 138, 18449, 0, 0, 901),
(9480541, 139, 18448, 0, 0, 533),
(9480541, 140, 18447, 0, 0, 901),
(9480541, 141, 18445, 0, 0, 533),
(9480541, 142, 18440, 0, 0, 838),
(9480541, 143, 18441, 0, 0, 901),
(9480541, 144, 16342, 0, 0, 533),
(9480541, 145, 18442, 0, 0, 838),
(9480541, 146, 18444, 0, 0, 901),
(9480541, 147, 18443, 0, 0, 533),
(9490541, 132, 18437, 0, 0, 901),
(9490541, 133, 16486, 0, 0, 533),
(9490541, 134, 18436, 0, 0, 901),
(9490541, 135, 18434, 0, 0, 533),
(9490541, 136, 18435, 0, 0, 901),
(9490541, 137, 16497, 0, 0, 533),
(9490541, 138, 18432, 0, 0, 901),
(9490541, 139, 16532, 0, 0, 533),
(9490541, 140, 18430, 0, 0, 901),
(9490541, 141, 18429, 0, 0, 533),
(9490541, 142, 18427, 0, 0, 838),
(9490541, 143, 16341, 0, 0, 901),
(9490541, 144, 18461, 0, 0, 533),
(9490541, 145, 15200, 0, 0, 838),
(9490541, 146, 18428, 0, 0, 901),
(9490541, 147, 16335, 0, 0, 533);
-- The epic Battlemaster's trinkets cost arena points and stay with Vik; Bloody Mark of War costs honor and leaves him.
DELETE FROM `npc_vendor` WHERE `entry` IN (9480542, 9490542) AND `item` BETWEEN 12130 AND 12134;
DELETE FROM `npc_vendor` WHERE `entry` IN (9480664, 9490664) AND `item` = 1235070;
-- The Horde's Vik sold 20 of the Alliance's Captain's weapons: the Centurion's weapon of the same type and stats instead.
DELETE FROM `npc_vendor` WHERE `entry` = 9490663;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(9490663, 1, 862405, 0, 0, 3402),
(9490663, 2, 862503, 0, 0, 3402),
(9490663, 3, 862501, 0, 0, 3402),
(9490663, 4, 862459, 0, 0, 3402),
(9490663, 5, 862533, 0, 0, 3402),
(9490663, 6, 862455, 0, 0, 3402),
(9490663, 7, 862409, 0, 0, 3401),
(9490663, 8, 862519, 0, 0, 3401),
(9490663, 9, 862445, 0, 0, 3401),
(9490663, 10, 862531, 0, 0, 3401),
(9490663, 11, 862419, 0, 0, 3401),
(9490663, 12, 862413, 0, 0, 3401),
(9490663, 13, 862411, 0, 0, 3401),
(9490663, 14, 862507, 0, 0, 3401),
(9490663, 15, 862509, 0, 0, 3401),
(9490663, 16, 862465, 0, 0, 3401),
(9490663, 17, 862515, 0, 0, 3401),
(9490663, 18, 862403, 0, 0, 3399),
(9490663, 19, 862521, 0, 0, 3399),
(9490663, 20, 862543, 0, 0, 3399),
(9490663, 21, 862545, 0, 0, 3399),
(9490663, 22, 862511, 0, 0, 3400),
(9490663, 23, 862537, 0, 0, 3400),
(9490663, 24, 862447, 0, 0, 3400),
(9490663, 25, 862551, 0, 0, 3400);
