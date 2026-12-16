START TRANSACTION;

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(394922, 3, 1065339, 'Intangible Rose', '', '', '', 0.25, 2008, 395812, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(395812, 3, 1065339, 'Intangible Rose', '', '', '', 0.25, 2008, 395812, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 0) ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`), `Data3` = VALUES(`Data3`), `Data10` = VALUES(`Data10`), `Data12` = VALUES(`Data12`);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 395812;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(395812, 1303715, 0, 100, 0, 1, 0, 1, 1, 'Intangible Rose - Spectral Rose');

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12101120 AND 12101140;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(12101120, 395812, 1, 618, 0, 1, 1, 7725.510, -3791.260, 727.504, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101121, 395812, 1, 618, 0, 1, 1, 7466.680, -5115.230, 741.113, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101122, 395812, 1, 618, 0, 1, 1, 7133.850, -4551.480, 603.014, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101123, 395812, 1, 618, 0, 1, 1, 6646.730, -2548.670, 529.596, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101124, 395812, 1, 618, 0, 1, 1, 6409.760, -4816.450, 723.506, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101125, 395812, 1, 618, 0, 1, 1, 6401.800, -3298.980, 595.103, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101126, 395812, 1, 618, 0, 1, 1, 6305.920, -3904.110, 687.494, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101127, 395812, 1, 618, 0, 1, 1, 6163.570, -5089.100, 789.055, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101128, 395812, 1, 618, 0, 1, 1, 5766.040, -4542.110, 763.269, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101129, 395812, 1, 618, 0, 1, 1, 5115.230, -4969.870, 879.160, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101130, 394922, 1, 1377, 0, 1, 1, -6266.160, 385.280, 16.801, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101131, 394922, 1, 1377, 0, 1, 1, -6275.930, 904.990, 10.495, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101132, 394922, 1, 1377, 0, 1, 1, -6464.740, 1523.680, 6.370, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101133, 394922, 1, 1377, 0, 1, 1, -6822.280, 1857.080, 4.982, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101134, 394922, 1, 1377, 0, 1, 1, -6916.550, 25.510, 8.651, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101135, 394922, 1, 1377, 0, 1, 1, -7170.600, 914.950, 10.797, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101136, 394922, 1, 1377, 0, 1, 1, -7226.020, 302.460, 42.334, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101137, 394922, 1, 1377, 0, 1, 1, -7567.300, 1714.660, 5.658, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101138, 394922, 1, 1377, 0, 1, 1, -8059.360, 699.100, 5.664, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101139, 394922, 1, 1377, 0, 1, 1, -8066.030, 1750.070, -0.104, 0, 0, 0, 0, 1, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)'),
(12101140, 395812, 1, 618, 0, 1, 1, 5686.040, -4422.996, 784.438, 5.250943, 0, 0, 0.493510, -0.869740, 300, 100, 1, '', 0, 'Intangible Rose (High-Risk refinery)');

COMMIT;
