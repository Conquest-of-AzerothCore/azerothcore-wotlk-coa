-- Sally Vernal (776782): kneeling outside by the crates with the Displaced Farmer body her live gossip portrait shows (AscenSS 072326-112808)
UPDATE `creature` SET `position_x` = -10574.347, `position_y` = 1214.1346, `position_z` = 31.571, `orientation` = 3.449 WHERE `guid` = 9950153 AND `id` = 776782;
UPDATE `creature_addon` SET `bytes1` = 8 WHERE `guid` = 9950153;
UPDATE `creature_template_model` SET `CreatureDisplayID` = 18619 WHERE `CreatureID` = 776782 AND `Idx` = 0;
