-- One Rotworm (161735) at the Eyrie removed in game with World Edit
DELETE FROM `creature_addon` WHERE `guid` = 9007055;
DELETE FROM `creature` WHERE `guid` = 9007055 AND `id` = 161735;
