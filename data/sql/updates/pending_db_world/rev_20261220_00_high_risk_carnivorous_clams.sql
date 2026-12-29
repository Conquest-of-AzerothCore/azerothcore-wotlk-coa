START TRANSACTION;

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(395798, 3, 261, 'Carnivorous Clam', '', '', '', 1, 2009, 395798, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data3` = VALUES(`Data3`), `Data10` = VALUES(`Data10`), `Data12` = VALUES(`Data12`);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 395798;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(395798, 1303712, 0, 100, 0, 1, 0, 1, 1, 'Carnivorous Clam - Storm Brine');

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12101182 AND 12101204;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101182, 395798, 1, 16, 0, 1, 1, 3469.180, -6038.557, 3.427, 0.984995, 0, 0, 0.472828, 0.881155, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101183, 395798, 1, 16, 0, 1, 1, 3466.397, -6021.219, 3.985, 2.009823, 0, 0, 0.844115, 0.536163, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101184, 395798, 1, 16, 0, 1, 1, 3479.853, -6030.584, 3.338, 5.642328, 0, 0, 0.314973, -0.949100, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101185, 395798, 1, 16, 0, 1, 1, 3473.544, -6031.508, 3.440, 3.533533, 0, 0, 0.980859, -0.194718, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101186, 395798, 1, 16, 0, 1, 1, 3468.552, -6027.234, 3.470, 1.868489, 0, 0, 0.804150, 0.594426, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101187, 395798, 1, 16, 0, 1, 1, 3462.290, -6024.260, 4.556, 3.219387, 0, 0, 0.999244, -0.038887, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101188, 395798, 1, 16, 0, 1, 1, 3470.834, -6009.692, 10.237, 1.656494, 0, 0, 0.736747, 0.676168, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101189, 395798, 1, 16, 0, 1, 1, 3498.069, -6024.615, 1.861, 1.526925, 0, 0, 0.691427, 0.722446, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101190, 395798, 1, 16, 0, 1, 1, 3388.170, -6142.817, -9.324, 1.781328, 0, 0, 0.777490, 0.628896, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101191, 395798, 1, 16, 0, 1, 1, 3644.607, -6143.304, -3.548, 0.831904, 0, 0, 0.404061, 0.914732, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101192, 395798, 1, 16, 0, 1, 1, 3701.483, -6226.739, -8.737, 0.440867, 0, 0, 0.218653, 0.975803, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101193, 395798, 1, 16, 0, 1, 1, 3775.566, -6146.173, -11.449, 1.307082, 0, 0, 0.608001, 0.793936, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101194, 395798, 1, 16, 0, 1, 1, 3819.784, -6009.118, -8.240, 1.190325, 0, 0, 0.560643, 0.828057, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101195, 395798, 1, 16, 0, 1, 1, 3834.537, -6146.424, 0.441, 0.965618, 0, 0, 0.464269, 0.885694, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101196, 395798, 1, 16, 0, 1, 1, 3861.192, -6277.021, 5.504, 3.039931, 0, 0, 0.998708, 0.050809, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101197, 395798, 1, 16, 0, 1, 1, 3699.352, -6075.888, 3.383, 0.412771, 0, 0, 0.204923, 0.978778, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101198, 395798, 1, 16, 0, 1, 1, 3296.401, -6016.974, -10.065, 2.390532, 0, 0, 0.930313, 0.366766, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101199, 395798, 1, 16, 0, 1, 1, 3429.035, -6011.511, -5.932, 2.187138, 0, 0, 0.888272, 0.459318, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101200, 395798, 1, 16, 0, 1, 1, 3523.701, -6151.373, -18.593, 1.549187, 0, 0, 0.699426, 0.714705, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101201, 395798, 1, 16, 0, 1, 1, 3395.377, -6425.963, -17.106, 0.503965, 0, 0, 0.249324, 0.968420, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101202, 395798, 1, 16, 0, 1, 1, 3278.169, -6294.231, -17.082, 2.392812, 0, 0, 0.930731, 0.365705, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101203, 395798, 1, 16, 0, 1, 1, 3927.124, -6154.110, -6.921, 6.019016, 0, 0, 0.131701, -0.991290, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)'),
(12101204, 395798, 1, 16, 0, 1, 1, 3935.127, -6266.482, 3.452, 5.956535, 0, 0, 0.162600, -0.986692, 300, 100, 1, '', 0, 'Carnivorous Clam (High-Risk refinery)');

COMMIT;
