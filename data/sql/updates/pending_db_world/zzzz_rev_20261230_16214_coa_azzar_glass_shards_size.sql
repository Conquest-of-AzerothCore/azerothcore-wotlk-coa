-- #16214: the Glass Shards (2300150) of Good Use for Glass (1650211) were five times too large.
-- Size: client cache record captured on 2026-09-04 (hertigservices/ascension-data, fd87c2e5).
UPDATE `gameobject_template` SET `size` = 0.2 WHERE `entry` = 2300150;
