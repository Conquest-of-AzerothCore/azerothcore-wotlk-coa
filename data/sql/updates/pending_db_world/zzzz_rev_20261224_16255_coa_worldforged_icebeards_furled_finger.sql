-- #16255: Ice Beard's Furled Finger (95515) gives a ring but used the upright necklace display. Use the ring display,
-- size and flat rotation of Scarlet Band (340066) and Zul'Kunda Blood Ring (95736).
UPDATE `gameobject_template` SET `displayId` = 1070109, `size` = 0.25 WHERE `entry` = 95515;
UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0.707107, `rotation2` = 0, `rotation3` = 0.707107
WHERE `guid` = 6940517 AND `id` = 95515 AND `map` = 0;
