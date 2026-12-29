-- #16904: The Wrath of Arkkoroc (254430) was inside the Altar of the Sea God in the Temple of Arkkoran; stand it
-- against the outside of the well instead
UPDATE `gameobject` SET `position_x` = 3857.6449, `position_y` = -7175.7556, `position_z` = 23.7317,
    `orientation` = 0.1946, `rotation0` = -0.021828, `rotation1` = -0.701764, `rotation2` = -0.019542,
    `rotation3` = 0.711807
WHERE `guid` = 6942308 AND `id` = 254430 AND `map` = 1;
