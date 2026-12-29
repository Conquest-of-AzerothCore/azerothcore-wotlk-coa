-- #16904: The Wrath of Arkkoroc (254430) was inside the Altar of the Sea God in the Temple of Arkkoran; it hovers in
-- front of the outer platform's wall
UPDATE `gameobject` SET `position_x` = 3875.7500, `position_y` = -7179.1499, `position_z` = 24.4446,
    `orientation` = 0.1946, `rotation0` = 0.455146, `rotation1` = -0.530544, `rotation2` = 0.435874,
    `rotation3` = 0.566903
WHERE `guid` = 6942308 AND `id` = 254430 AND `map` = 1;
