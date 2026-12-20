-- Fine Dwarven Arms. Rest the handles against solid supports or lay the axes flat on the local surface.
START TRANSACTION;

-- Tavern paving.
UPDATE `gameobject`
SET `position_x` = -3894.9686072393, `position_y` = -1856.0864623194, `position_z` = 135.2453713848, `orientation` = 0.1750650541,
    `rotation0` = -0.5809239541, `rotation1` = -0.4220486823, `rotation2` = -0.5331506682, `rotation3` = 0.4473842134
WHERE `guid` = 12829000 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3894.7800292969) < 0.001 AND ABS(`position_y` + 1855.4310302734) < 0.001 AND ABS(`position_z` - 136.6580047607) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3893.6680405035, `position_y` = -1856.1800219559, `position_z` = 135.2453713848, `orientation` = 6.0208537904,
    `rotation0` = -0.5619615382, `rotation1` = 0.4469865325, `rotation2` = 0.5131286015, `rotation3` = 0.4702141083
WHERE `guid` = 12829001 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3893.8369140625) < 0.001 AND ABS(`position_y` + 1855.4499511719) < 0.001 AND ABS(`position_z` - 136.654006958) < 0.001;

-- Rail by the lamp.
UPDATE `gameobject`
SET `position_x` = -3872.9845565581, `position_y` = -1845.1864959086, `position_z` = 137.0278062526, `orientation` = 3.0950491199,
    `rotation0` = 0.2085231269, `rotation1` = 0.0292925271, `rotation2` = 0.9774558877, `rotation3` = 0.0154932542
WHERE `guid` = 12829002 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3873.8359375) < 0.001 AND ABS(`position_y` + 1844.7249755859) < 0.001 AND ABS(`position_z` - 138.5240020752) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3872.7121762944, `position_y` = -1843.9046409524, `position_z` = 137.0311332742, `orientation` = 6.2366417734,
    `rotation0` = 0.0483261774, `rotation1` = 0.2743247565, `rotation2` = -0.0343668264, `rotation3` = 0.9598069753
WHERE `guid` = 12829003 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3873.8911132812) < 0.001 AND ABS(`position_y` + 1843.7829589844) < 0.001 AND ABS(`position_z` - 138.533996582) < 0.001;

-- Crate stack.
UPDATE `gameobject`
SET `position_x` = -3873.8388014609, `position_y` = -1862.5318244367, `position_z` = 137.0357447273, `orientation` = 6.2366433713,
    `rotation0` = 0.012687885, `rotation1` = -0.1911269159, `rotation2` = -0.0195086996, `rotation3` = 0.9812894223
WHERE `guid` = 12829004 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3874.1931152344) < 0.001 AND ABS(`position_y` + 1863.7280273438) < 0.001 AND ABS(`position_z` - 138.5529937744) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3873.3450893487, `position_y` = -1864.844074662, `position_z` = 137.1375811411, `orientation` = 0.748762048,
    `rotation0` = -0.6957673999, `rotation1` = 0.1523992904, `rotation2` = 0.6791081331, `rotation3` = 0.1774664056
WHERE `guid` = 12829005 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3874.0900878906) < 0.001 AND ABS(`position_y` + 1864.666015625) < 0.001 AND ABS(`position_z` - 138.5579986572) < 0.001;

-- Artillery supplies.
UPDATE `gameobject`
SET `position_x` = -3905.4670310126, `position_y` = -1886.1817574321, `position_z` = 139.1540174833, `orientation` = 1.6429871866,
    `rotation0` = -0.6924548617, `rotation1` = 0.05627815, `rotation2` = 0.707551349, `rotation3` = 0.1292676407
WHERE `guid` = 12829006 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3906.1010742188) < 0.001 AND ABS(`position_y` + 1886.0520019531) < 0.001 AND ABS(`position_z` - 140.6069946289) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3905.2800031047, `position_y` = -1886.9045408915, `position_z` = 139.1235104737, `orientation` = 4.9898018196,
    `rotation0` = 0.1180633016, `rotation1` = -0.6951835236, `rotation2` = 0.0415755171, `rotation3` = 0.7078505504
WHERE `guid` = 12829007 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3905.9790039062) < 0.001 AND ABS(`position_y` + 1886.9880371094) < 0.001 AND ABS(`position_z` - 140.5570068359) < 0.001;

-- Beside the steps.
UPDATE `gameobject`
SET `position_x` = -3897.7520005265, `position_y` = -1913.2159752963, `position_z` = 139.5683307669, `orientation` = 0.9920759762,
    `rotation0` = 0.4241028539, `rotation1` = -0.5264232111, `rotation2` = 0.4449526773, `rotation3` = 0.5873946604
WHERE `guid` = 12829008 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3897.7890625) < 0.001 AND ABS(`position_y` + 1914.2189941406) < 0.001 AND ABS(`position_z` - 141.06300354) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3897.1049721973, `position_y` = -1913.3345138434, `position_z` = 139.4961637174, `orientation` = 3.3569426317,
    `rotation0` = 0.2603931485, `rotation1` = 0.6957751109, `rotation2` = -0.3789743223, `rotation3` = 0.5517887877
WHERE `guid` = 12829009 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3896.8549804688) < 0.001 AND ABS(`position_y` + 1914.0789794922) < 0.001 AND ABS(`position_z` - 140.8990020752) < 0.001;

-- Broken casks.
UPDATE `gameobject`
SET `position_x` = -3872.577469934, `position_y` = -1898.5763612531, `position_z` = 135.7861010309, `orientation` = 4.5529382068,
    `rotation0` = -0.2438733169, `rotation1` = 0.6887725339, `rotation2` = 0.182479968, `rotation3` = 0.6578900084
WHERE `guid` = 12829010 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3871.794921875) < 0.001 AND ABS(`position_y` + 1898.1989746094) < 0.001 AND ABS(`position_z` - 137.1629943848) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3871.1614075075, `position_y` = -1899.4399891242, `position_z` = 135.771683959, `orientation` = 0.7700929304,
    `rotation0` = -0.6198110084, `rotation1` = -0.3787500276, `rotation2` = -0.5791992619, `rotation3` = 0.3700147908
WHERE `guid` = 12829011 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3870.8679199219) < 0.001 AND ABS(`position_y` + 1898.6590576172) < 0.001 AND ABS(`position_z` - 137.1479949951) < 0.001;

-- Fence by the road.
UPDATE `gameobject`
SET `position_x` = -3859.3971942435, `position_y` = -1887.4846702502, `position_z` = 136.5165644222, `orientation` = 3.2463113434,
    `rotation0` = 0.281167339, `rotation1` = 0.0566157297, `rotation2` = -0.9559460378, `rotation3` = 0.0625040748
WHERE `guid` = 12829012 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3858.7419433594) < 0.001 AND ABS(`position_y` + 1887.9320068359) < 0.001 AND ABS(`position_z` - 138.0330047607) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3859.1625504776, `position_y` = -1888.7746135593, `position_z` = 136.4537899152, `orientation` = 0.1047186899,
    `rotation0` = -0.0418647608, `rotation1` = -0.1844295372, `rotation2` = 0.04186414, `rotation3` = 0.9810608959
WHERE `guid` = 12829013 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3858.5180664062) < 0.001 AND ABS(`position_y` + 1888.8480224609) < 0.001 AND ABS(`position_z` - 138.0039978027) < 0.001;

-- Catapult wheels.
UPDATE `gameobject`
SET `position_x` = -3846.3544280724, `position_y` = -1900.1218295999, `position_z` = 138.6609244937, `orientation` = 2.8029773905,
    `rotation0` = -0.1197813731, `rotation1` = -0.7756517056, `rotation2` = -0.0886143394, `rotation3` = 0.6133223892
WHERE `guid` = 12829014 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3846.6789550781) < 0.001 AND ABS(`position_y` + 1899.8160400391) < 0.001 AND ABS(`position_z` - 139.9810028076) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3846.0399414511, `position_y` = -1898.6905701338, `position_z` = 138.6649301132, `orientation` = 0.3691534572,
    `rotation0` = 0.7636373688, `rotation1` = 0.0916620502, `rotation2` = -0.6365203108, `rotation3` = 0.0574276185
WHERE `guid` = 12829015 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3846.6579589844) < 0.001 AND ABS(`position_y` + 1898.8719482422) < 0.001 AND ABS(`position_z` - 139.9859924316) < 0.001;

-- Smithy weapon rack.
UPDATE `gameobject`
SET `position_x` = -3810.6213927607, `position_y` = -1826.3264623194, `position_z` = 146.3513713848, `orientation` = 0.6637572447,
    `rotation0` = -0.4615652126, `rotation1` = -0.5500502569, `rotation2` = -0.4090817778, `rotation3` = 0.5630758106
WHERE `guid` = 12829016 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3810.7690429688) < 0.001 AND ABS(`position_y` + 1825.6429443359) < 0.001 AND ABS(`position_z` - 147.7599945068) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3811.877948393, `position_y` = -1826.5666536856, `position_z` = 146.3513713848, `orientation` = 0.3321446868,
    `rotation0` = -0.5460196014, `rotation1` = -0.4663264152, `rotation2` = -0.4964057817, `rotation3` = 0.4878355965
WHERE `guid` = 12829017 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3811.8010253906) < 0.001 AND ABS(`position_y` + 1825.7020263672) < 0.001 AND ABS(`position_z` - 147.7539978027) < 0.001;

-- Practice targets.
UPDATE `gameobject`
SET `position_x` = -3807.7493909557, `position_y` = -1847.6021616764, `position_z` = 146.3513713848, `orientation` = 3.0887006471,
    `rotation0` = 0.3857969175, `rotation1` = 0.6056058694, `rotation2` = -0.414001682, `rotation3` = 0.5594683875
WHERE `guid` = 12829018 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3807.2780761719) < 0.001 AND ABS(`position_y` + 1848.3120117188) < 0.001 AND ABS(`position_z` - 147.7640075684) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3806.3719594965, `position_y` = -1847.4599780441, `position_z` = 146.3513713848, `orientation` = 2.8792611368,
    `rotation0` = 0.4469865325, `rotation1` = 0.5619615382, `rotation2` = -0.4702141083, `rotation3` = 0.5131286015
WHERE `guid` = 12829019 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3806.3391113281) < 0.001 AND ABS(`position_y` + 1848.208984375) < 0.001 AND ABS(`position_z` - 147.7599945068) < 0.001;

-- Southern fence.
UPDATE `gameobject`
SET `position_x` = -3872.9468357007, `position_y` = -1944.7177831729, `position_z` = 135.5767960448, `orientation` = 3.0950491199,
    `rotation0` = -0.2511482123, `rotation1` = -0.0448369382, `rotation2` = 0.9668639593, `rotation3` = 0.0093972694
WHERE `guid` = 12829020 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3871.8049316406) < 0.001 AND ABS(`position_y` + 1945.7659912109) < 0.001 AND ABS(`position_z` - 137.044998169) < 0.001;
UPDATE `gameobject`
SET `position_x` = -3872.9874276182, `position_y` = -1946.1328744126, `position_z` = 135.6644832005, `orientation` = 6.2366417734,
    `rotation0` = -0.0487306421, `rotation1` = -0.3159542595, `rotation2` = -0.035883059, `rotation3` = 0.946842456
WHERE `guid` = 12829021 AND `id` = 255033 AND `map` = 0
  AND ABS(`position_x` + 3871.6350097656) < 0.001 AND ABS(`position_y` + 1946.6939697266) < 0.001 AND ABS(`position_z` - 137.06300354) < 0.001;

COMMIT;
