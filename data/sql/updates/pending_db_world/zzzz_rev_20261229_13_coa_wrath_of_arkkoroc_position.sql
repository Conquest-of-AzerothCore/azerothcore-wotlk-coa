-- #16904: The Wrath of Arkkoroc (254430) was inside the Altar of the Sea God in the Temple of Arkkoran; it hovers in
-- front of the outer platform's wall
UPDATE `gameobject` SET `position_x` = 3875.7506, `position_y` = -7179.1525, `position_z` = 23.7481,
    `orientation` = 0.1946, `rotation0` = 0.455148, `rotation1` = -0.530544, `rotation2` = 0.435879,
    `rotation3` = 0.566897
WHERE `guid` = 6942308 AND `id` = 254430 AND `map` = 1;
