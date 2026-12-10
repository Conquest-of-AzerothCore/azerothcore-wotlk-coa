-- Tallow (2770, guid 15534) stood inside the wardrobe of the rebuilt Tarren Mill inn's upper floor: the wardrobe M2
-- has no collision, so the ray test that placed him missed it. He moves to the reporter's spot in the same room.
UPDATE `creature` SET `position_x` = 17.5, `position_y` = -948.5, `position_z` = 63.3 WHERE `guid` = 15534 AND `id` = 2770;
