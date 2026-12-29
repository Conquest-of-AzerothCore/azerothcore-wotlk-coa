-- #16900: Worldforged Owlbeast Talon (1345104, holds Owlbeast Talon) floated beside the Winterspring rock at
-- (7650.225, -4919.598, 697.092). It now hangs from the rock.
UPDATE `gameobject` SET `position_x` = 7650.5051, `position_y` = -4920.2626, `position_z` = 696.7899,
    `orientation` = 5.5013, `rotation0` = -0.090063, `rotation1` = -0.16226, `rotation2` = -0.378139,
    `rotation3` = 0.906957
WHERE `guid` = 6942017 AND `id` = 1345104 AND `map` = 1;
