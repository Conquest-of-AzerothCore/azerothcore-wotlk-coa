-- Tirisfal Caravan Carts (50473), set by the contributor: no rope reins from the skeletal horses to the driver. The cart
-- script has every draft beast cast Rope Beam (43785) at the driver; this condition stops the cast when the caster is
-- one of this cart's horses (314865, 314866), so the other caravans keep their reins
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 43785;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 43785, 0, 0, 31, 0, 3, 314865, 0, 1, 0, 0, '', 'Rope Beam - not cast by the Tirisfal cart''s Purple Skeletal Warhorse'),
(17, 0, 43785, 0, 0, 31, 0, 3, 314866, 0, 1, 0, 0, '', 'Rope Beam - not cast by the Tirisfal cart''s Green Skeletal Warhorse');

-- Silverpine caravan line A (path 900630000): the stop in front of the Ruins of Lordaeron moved from point 208, on a
-- 13 degree rise where the rigid cart's rear wheels floated, to point 202 on the flat north-east branch of the road
-- triangle (grade under 4%), facing its direction of travel. The round trip and the meeting times are unchanged.
UPDATE `waypoint_data` SET `delay` = 0, `orientation` = NULL WHERE `id` = 900630000 AND `point` = 208;
UPDATE `waypoint_data` SET `delay` = 45000, `orientation` = 5.3 WHERE `id` = 900630000 AND `point` = 202;

-- Morghast (213500), Sepulcher weapon merchant: his first vendor page, as in the contributor's live screenshot (page 1
-- of 2; every price is the item's buy price at the 20% exalted discount). Page 2 is the four items already listed,
-- kept in their order after page 1.
DELETE FROM `npc_vendor` WHERE `entry` = 213500;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(213500, 0, 851, 0, 0, 0, 0),
(213500, 1, 852, 0, 0, 0, 0),
(213500, 2, 853, 0, 0, 0, 0),
(213500, 3, 854, 0, 0, 0, 0),
(213500, 4, 1196, 0, 0, 0, 0),
(213500, 5, 1197, 0, 0, 0, 0),
(213500, 6, 1198, 0, 0, 0, 0),
(213500, 7, 2207, 0, 0, 0, 0),
(213500, 8, 4765, 0, 0, 0, 0),
(213500, 9, 4766, 0, 0, 0, 0),
(213500, 10, 467, 0, 0, 0, 0),
(213500, 11, 1061928, 0, 0, 0, 0),
(213500, 12, 2005010, 0, 0, 0, 0),
(213500, 13, 3595666, 0, 0, 0, 0);

-- Marcel Holloway (449255), Olsen's Farthing on the Silverpine road, as in y68IE5e6hPk 9:02-9:06 (his tooltip, an
-- empty shop window with repairs): his covered wagon (stock Gypsy Wagon 178666, door forward, awning on the road side)
-- beside the road with the Brown Skeletal Horse (12342, from its tooltip) in the shafts; Marcel at the contributor's spot
UPDATE `creature` SET `position_x` = 166.735, `position_y` = 1238.217, `position_z` = 69.771, `orientation` = 3.1796 WHERE `guid` = 12105141 AND `id` = 449255;
UPDATE `creature` SET `position_x` = 166.2, `position_y` = 1240.6, `position_z` = 70.105, `orientation` = 0.08 WHERE `guid` = 12105142 AND `id` = 12342;

DELETE FROM `gameobject` WHERE `guid` = 12143950;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12143950, 178666, 0, 130, 130, 1, 1, 162.5, 1240.5, 70.236, 0.08, 0, 0, 0.039989, 0.9992, 300, 100, 1, '', 0, 'Marcel Holloway''s wagon, Olsen''s Farthing road');

-- Ravenclaw Bone Necklace (6940933), from World Edit: raised 0.72 yd and shrunk to 0.45 (this spawn only)
UPDATE `gameobject` SET `position_z` = 116.012, `orientation` = 1.4637, `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.668247, `rotation3` = 0.743939 WHERE `guid` = 6940933 AND `id` = 90330;
DELETE FROM `gameobject_scale` WHERE `guid` = 6940933;
INSERT INTO `gameobject_scale` (`guid`, `scale`) VALUES
(6940933, 0.45);

-- Father Killian (360017), from World Edit: moved to the obelisk by the Sepulcher's east crypt entrance with a new look;
-- his Memorial Plaque (12105109) laid over that obelisk's own plaque (TombstoneMonument01 at 570.59, 1636.96, face at
-- 0.77 yd, leaning back 4.75 degrees), as on Father Dayton's
UPDATE `creature` SET `position_x` = 567.929, `position_y` = 1636.263, `position_z` = 136.895, `orientation` = 0.2225 WHERE `guid` = 12105117 AND `id` = 360017;
UPDATE `gameobject` SET `position_x` = 569.842, `position_y` = 1636.78, `position_z` = 137.795, `orientation` = 3.3842,
    `rotation0` = 0.04116, `rotation1` = 0.00502, `rotation2` = 0.9918, `rotation3` = -0.1209 WHERE `guid` = 12105109;

DELETE FROM `creature_display_preset` WHERE `entry` = 360017 AND `display_id` = 57;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360017, 57, 5, 0, 1, 3, 4, 7, 18, 0, 0, 0, 0, 0, 166826, 0, 21234, 52019, 0, 0, 0, 0);

-- Sepulcher, from World Edit: two Silverpine Deathguards with sheathed weapons by Father Killian's obelisk at the
-- east crypt entrance
DELETE FROM `creature` WHERE `guid` IN (12143940, 12143941);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(12143940, 7489, 0, 0, 0, 1, 1, 1, 560.118, 1641.673, 137.243, 4.0395, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, east crypt entrance (World Edit)'),
(12143941, 7489, 0, 0, 0, 1, 1, 1, 552.037, 1647.676, 137.444, 4.0568, 300, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 0, 'Silverpine Deathguard, east crypt entrance (World Edit)');

DELETE FROM `creature_addon` WHERE `guid` IN (12143940, 12143941);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(12143940, 0, 0, 0, 0, 0, 0, ''),
(12143941, 0, 0, 0, 0, 0, 0, '');

-- Apothecary Renferrel (1937), the Sepulcher: on the live realm he opens a talk window with his greeting and his quests
-- listed under it (contributor's recording). Stock he is a quest giver only, so the greeting (quest_greeting 1937) only
-- showed above a quest list. A gossip menu with the same text, and the gossip flag, gives the live window.
DELETE FROM `npc_text` WHERE `ID` = 361937;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(361937, 'The Dark Lady has put the challenge forth.  Now it is up to the Royal Apothecary Society to develop a new plague.  We shall bring Arthas and his wretched army to their knees.', 'The Dark Lady has put the challenge forth.  Now it is up to the Royal Apothecary Society to develop a new plague.  We shall bring Arthas and his wretched army to their knees.', 0, 0, 1);

DELETE FROM `gossip_menu` WHERE `MenuID` = 361937;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(361937, 361937);

UPDATE `creature_template` SET `gossip_menu_id` = 361937, `npcflag` = `npcflag` | 1 WHERE `entry` = 1937;

-- Frederick Lind (360016), Sepulcher graveyard: look set by the contributor with World Edit
DELETE FROM `creature_display_preset` WHERE `entry` = 360016 AND `display_id` = 57;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360016, 57, 5, 0, 1, 2, 4, 5, 9, 0, 0, 0, 0, 148457, 6994, 0, 11166, 13198, 0, 0, 0, 0);

-- Vivian Florentine (360008), from World Edit: moved to the Sepulcher's south road (out of her tent, as her own text
-- says) with a new look
UPDATE `creature` SET `position_x` = 566.896, `position_y` = 1480.013, `position_z` = 110.514, `orientation` = 3.3829 WHERE `guid` = 12105108 AND `id` = 360008;

DELETE FROM `creature_display_preset` WHERE `entry` = 360008 AND `display_id` = 58;
INSERT INTO `creature_display_preset` (`entry`, `display_id`, `race`, `gender`, `class`, `skin`, `face`, `hair`, `haircolor`, `facialhair`, `guild_id`, `item_head`, `item_shoulders`, `item_body`, `item_chest`, `item_waist`, `item_legs`, `item_feet`, `item_wrists`, `item_hands`, `item_back`, `item_tabard`) VALUES
(360008, 58, 5, 1, 1, 0, 1, 4, 21, 0, 0, 0, 0, 0, 1118, 0, 142386, 142383, 0, 9476, 0, 0);

-- Brother Greyson (12105118), from World Edit: standing still at the tomb, no work animation
UPDATE `creature_addon` SET `emote` = 0, `bytes1` = 0 WHERE `guid` = 12105118;

-- Patrice Dwyer (3551) <Poison Supplies>, from World Edit: moved down into the Sepulcher crypts
UPDATE `creature` SET `position_x` = 589.654, `position_y` = 1653.407, `position_z` = 94.448, `orientation` = 1.5898 WHERE `guid` = 17621 AND `id` = 3551;

-- Dalton Grimframe (500335) <Enchanting Trainer & Supplies>: the nine stock enchanting supplies every enchanting-supply
-- vendor carries, ahead of his two vellums. The Exiles export lists only the realm-added vellums for him, as it listed
-- only Morghast's realm-added items while his live window also had a page of stock goods.
DELETE FROM `npc_vendor` WHERE `entry` = 500335;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(500335, 0, 4470, 0, 0, 0, 0),
(500335, 1, 6217, 0, 0, 0, 0),
(500335, 2, 10938, 0, 0, 0, 0),
(500335, 3, 10940, 0, 0, 0, 0),
(500335, 4, 11291, 0, 0, 0, 0),
(500335, 5, 20752, 0, 0, 0, 0),
(500335, 6, 20753, 0, 0, 0, 0),
(500335, 7, 20758, 0, 0, 0, 0),
(500335, 8, 22307, 0, 0, 0, 0),
(500335, 9, 52510, 0, 0, 0, 0),
(500335, 10, 52511, 0, 0, 0, 0);

-- Fodder (361229): no talk window (the gossip flag opened an empty one; there is no gossip for them), and one of the
-- three by "Cuddles" nudged with World Edit
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~1 WHERE `entry` = 361229;
UPDATE `creature` SET `position_x` = 539.944, `position_y` = 1680.743, `position_z` = 103.313, `orientation` = 1.5034 WHERE `guid` = 12105125 AND `id` = 361229;

-- Gwyn Farrow (5886) <Mushroom Merchant> removed from the Sepulcher by the contributor (World Edit): a stock vendor with
-- no quests and no sign of her on the live realm
DELETE FROM `creature_addon` WHERE `guid` = 17619;
DELETE FROM `creature` WHERE `guid` = 17619 AND `id` = 5886;

-- Andrea Boynton (3554) <Clothier>, from World Edit: moved off the road beside the hearse crates
UPDATE `creature` SET `position_x` = 576.466, `position_y` = 1559.625, `position_z` = 133.624, `orientation` = 2.8621 WHERE `guid` = 17644 AND `id` = 3554;

-- Marcel Holloway and his horse, from World Edit: Marcel moved to the wagon's side, the horse forward into the shafts
UPDATE `creature` SET `position_x` = 161.989, `position_y` = 1242.977, `position_z` = 70.344, `orientation` = 1.6981 WHERE `guid` = 12105141 AND `id` = 449255;
UPDATE `creature` SET `position_x` = 169.154, `position_y` = 1240.777, `position_z` = 70.037, `orientation` = 0.0802 WHERE `guid` = 12105142 AND `id` = 12342;
