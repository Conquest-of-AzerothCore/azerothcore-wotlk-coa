-- Remove Stormscale Protector spawn 12140125, deleted in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` = 12140125;
DELETE FROM `creature` WHERE `guid` = 12140125 AND `id` = 764566;
