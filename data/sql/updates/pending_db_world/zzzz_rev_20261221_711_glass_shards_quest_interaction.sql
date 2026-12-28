-- Glass Shards 2300150 had no GO_FLAG_INTERACT_COND (4), so players needing no more could still open and use them up
-- (#16220). Source: stock data, where nearly every quest-only chest carries it (Shimmerweed Basket 276).
DELETE FROM `gameobject_template_addon` WHERE `entry` = 2300150;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(2300150, 0, 4, 0, 0, 0, 0, 0, 0);
