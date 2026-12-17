-- Ascended Tools changes (2026-12-16): 32 changes

-- ============================================================
-- gameobject_template: size changes (2)
-- ============================================================
-- Abandoned Totem
UPDATE `gameobject_template` SET `size` = 0.635 WHERE `entry` = 254554;
-- Bloody Wedding Ring
UPDATE `gameobject_template` SET `size` = 0.865 WHERE `entry` = 90305;

-- ============================================================
-- creature: moved (1)
-- ============================================================
-- Feegly the Exiled
UPDATE `creature` SET `position_x` = -4218.6758, `position_y` = -2338.6476, `position_z` = 91.7311, `orientation` = 3.7872 WHERE `guid` = 14138;

-- ============================================================
-- gameobject: moved (29)
-- ============================================================
-- Honor Blade
UPDATE `gameobject` SET `position_x` = -45.0000, `position_y` = -1413.6000, `position_z` = 91.8801, `orientation` = 3.9479, `rotation0` = 0.240042, `rotation1` = -0.592710, `rotation2` = -0.703286, `rotation3` = 0.310586 WHERE `guid` = 6941840;
-- Venture Co. Sabatons
UPDATE `gameobject` SET `position_x` = 21.4876, `position_y` = -1734.3941, `position_z` = 108.4791, `orientation` = 4.6405, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.732048, `rotation3` = 0.681253 WHERE `guid` = 6942384;
-- Forgotten Pool Trunks
UPDATE `gameobject` SET `position_x` = 126.6000, `position_y` = -1944.5000, `position_z` = 89.8038, `orientation` = 2.5901, `rotation0` = -0.182866, `rotation1` = -0.050991, `rotation2` = 0.949042, `rotation3` = 0.251555 WHERE `guid` = 6941745;
-- Stylish Cloak
UPDATE `gameobject` SET `position_x` = -1007.1686, `position_y` = -1617.6000, `position_z` = 93.9460, `orientation` = 4.4610, `rotation0` = -0.035730, `rotation1` = 0.024726, `rotation2` = -0.789748, `rotation3` = 0.611891 WHERE `guid` = 6942266;
-- Wailing Sapphire Gem
UPDATE `gameobject` SET `position_x` = -824.4380, `position_y` = -2044.2900, `position_z` = 101.2992, `orientation` = 6.2811, `rotation0` = 0.702394, `rotation1` = -0.136870, `rotation2` = 0.684237, `rotation3` = 0.140462 WHERE `guid` = 6942394;
-- Bristle Crossbow
UPDATE `gameobject` SET `position_x` = -1424.2932, `position_y` = -1522.3098, `position_z` = 104.5212, `orientation` = 2.6710, `rotation0` = -0.178983, `rotation1` = 0.124087, `rotation2` = 0.945144, `rotation3` = 0.243455 WHERE `guid` = 6941499;
-- Firestarter
UPDATE `gameobject` SET `position_x` = -1642.4421, `position_y` = -1757.0947, `position_z` = 91.6660, `orientation` = 1.6443, `rotation0` = -0.154932, `rotation1` = -0.033475, `rotation2` = 0.731420, `rotation3` = 0.663250 WHERE `guid` = 6941734;
-- Thornweaver Mace
UPDATE `gameobject` SET `position_x` = -1857.4670, `position_y` = -1902.2989, `position_z` = 106.5977, `orientation` = 4.6611, `rotation0` = -0.130566, `rotation1` = -0.124036, `rotation2` = -0.713150, `rotation3` = 0.677484 WHERE `guid` = 6942315;
-- Silithid Scale
UPDATE `gameobject` SET `position_x` = -3314.8613, `position_y` = -1839.8552, `position_z` = 92.6436, `orientation` = 3.7857, `rotation0` = 0.082424, `rotation1` = -0.522373, `rotation2` = -0.786486, `rotation3` = 0.319019 WHERE `guid` = 6941773;
-- Overwatch Bow
UPDATE `gameobject` SET `position_x` = -3623.3911, `position_y` = -1771.8138, `position_z` = 136.7521, `orientation` = 5.9749, `rotation0` = -0.027050, `rotation1` = -0.552996, `rotation2` = -0.089666, `rotation3` = 0.827903 WHERE `guid` = 6942014;
-- Embedded Claymore
UPDATE `gameobject` SET `position_x` = -4471.5708, `position_y` = -1753.0000, `position_z` = 93.6800, `orientation` = 3.2861, `rotation0` = -0.030596, `rotation1` = -0.620069, `rotation2` = -0.775380, `rotation3` = 0.115602 WHERE `guid` = 6941685;
-- Special Excavation Lantern
UPDATE `gameobject` SET `position_x` = -4215.7520, `position_y` = -2338.3508, `position_z` = 91.8786, `orientation` = 1.7401, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = 0.764371, `rotation3` = 0.644777 WHERE `guid` = 6942225;
-- Malgin's Barback
UPDATE `gameobject` SET `position_x` = -4084.4600, `position_y` = -2401.2321, `position_z` = 126.1664, `orientation` = 4.7747, `rotation0` = -0.516446, `rotation1` = 0.485247, `rotation2` = -0.483134, `rotation3` = 0.514198 WHERE `guid` = 6941944;
-- Singed Flintlock
UPDATE `gameobject` SET `position_x` = -3747.3936, `position_y` = -2550.6256, `position_z` = 67.9625, `orientation` = 4.9316, `rotation0` = -0.240631, `rotation1` = -0.300149, `rotation2` = -0.577368, `rotation3` = 0.720176 WHERE `guid` = 6942190;
-- Embedded Axe
UPDATE `gameobject` SET `position_x` = -3574.5601, `position_y` = -2328.5492, `position_z` = 98.1002, `orientation` = 4.2391, `rotation0` = 0.246935, `rotation1` = -0.529522, `rotation2` = -0.666734, `rotation3` = 0.462704 WHERE `guid` = 6942259;
-- Abandoned Totem
UPDATE `gameobject` SET `position_x` = -2332.3201, `position_y` = -2244.3356, `position_z` = 91.4759, `orientation` = 4.3516, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.822509, `rotation3` = 0.568752 WHERE `guid` = 6942246;
-- Thrown Dagger
UPDATE `gameobject` SET `position_x` = -2032.3198, `position_y` = -2757.0801, `position_z` = 92.2245, `orientation` = 2.6984, `rotation0` = 0.149543, `rotation1` = 0.663764, `rotation2` = 0.714920, `rotation3` = 0.161069 WHERE `guid` = 6941498;
-- Bloody Wedding Ring
UPDATE `gameobject` SET `position_x` = -1782.3999, `position_y` = -2373.1001, `position_z` = 91.7140, `orientation` = 4.8618, `rotation0` = -0.056602, `rotation1` = -0.705303, `rotation2` = -0.053596, `rotation3` = 0.704607 WHERE `guid` = 6941467;
-- Laundry Basket
UPDATE `gameobject` SET `position_x` = -605.0361, `position_y` = -2254.2540, `position_z` = 211.4367, `orientation` = 5.2317, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.501868, `rotation3` = 0.864944 WHERE `guid` = 6942135;
-- Wooden Staff
UPDATE `gameobject` SET `position_x` = 48.4392, `position_y` = -2674.3049, `position_z` = 92.4567, `orientation` = 3.1896, `rotation0` = 0.054974, `rotation1` = 0.486758, `rotation2` = -0.869873, `rotation3` = 0.058020 WHERE `guid` = 6941489;
-- Venture Co. Boots
UPDATE `gameobject` SET `position_x` = 1349.0000, `position_y` = -3648.0000, `position_z` = 111.6420, `orientation` = 0.5639, `rotation0` = 0.027716, `rotation1` = 0.037533, `rotation2` = 0.276940, `rotation3` = 0.959754 WHERE `guid` = 6942379;
-- Loded Ring
UPDATE `gameobject` SET `position_x` = 1401.3853, `position_y` = -3408.5294, `position_z` = 92.4042, `orientation` = 5.2445, `rotation0` = -0.278423, `rotation1` = -0.487034, `rotation2` = -0.410842, `rotation3` = 0.718670 WHERE `guid` = 6941471;
-- Drudger Smash
UPDATE `gameobject` SET `position_x` = 1015.1716, `position_y` = -3075.5461, `position_z` = 106.0800, `orientation` = 4.9690, `rotation0` = 0.243848, `rotation1` = -0.262782, `rotation2` = -0.552301, `rotation3` = 0.752627 WHERE `guid` = 6941654;
-- Venture Co. Warning
UPDATE `gameobject` SET `position_x` = 1213.2336, `position_y` = -2948.8608, `position_z` = 91.6662, `orientation` = 2.7751, `rotation0` = 0.151265, `rotation1` = 0.623314, `rotation2` = 0.759154, `rotation3` = 0.110831 WHERE `guid` = 6942380;
-- Peon Motivator
UPDATE `gameobject` SET `position_x` = -526.0676, `position_y` = -3167.0121, `position_z` = 98.5680, `orientation` = 0.9617, `rotation0` = -0.165375, `rotation1` = -0.203050, `rotation2` = 0.423361, `rotation3` = 0.867288 WHERE `guid` = 6942024;
-- Captain's Chain
UPDATE `gameobject` SET `position_x` = -1430.4572, `position_y` = -3655.6685, `position_z` = 92.7186, `orientation` = 5.6059, `rotation0` = 0.000000, `rotation1` = 0.000000, `rotation2` = -0.332226, `rotation3` = 0.943200 WHERE `guid` = 6942279;
-- Northwatch Hand Gun Rack
UPDATE `gameobject` SET `position_x` = -2000.1440, `position_y` = -3617.0198, `position_z` = 23.5690, `orientation` = 2.0737, `rotation0` = 0.062686, `rotation1` = -0.039589, `rotation2` = 0.858353, `rotation3` = 0.507674 WHERE `guid` = 6941996;
-- String of Ears
UPDATE `gameobject` SET `position_x` = -943.7772, `position_y` = -3700.9438, `position_z` = 8.6941, `orientation` = 0.6632, `rotation0` = -0.000441, `rotation1` = 0.153698, `rotation2` = 0.314784, `rotation3` = 0.936637 WHERE `guid` = 6975031;
-- Vial of Dread Water
UPDATE `gameobject` SET `position_x` = 309.8803, `position_y` = -2257.1766, `position_z` = 245.0249, `orientation` = 2.4713, `rotation0` = -0.228006, `rotation1` = 0.061445, `rotation2` = 0.919006, `rotation3` = 0.315698 WHERE `guid` = 6942388;