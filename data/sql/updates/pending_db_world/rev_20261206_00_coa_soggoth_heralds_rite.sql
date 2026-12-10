-- Psychophages show ?? like the boss: his level and the boss rank.
UPDATE `creature_template` SET `minlevel` = 63, `maxlevel` = 63, `rank` = 3 WHERE `entry` = 454004;

-- Heralds cannot be crowd-controlled or silenced (no interrupt bit, so kicks still work): the mechanics of -294
-- without its arcane school immunity.
UPDATE `creature_template` SET `CreatureImmunitiesId` = -292 WHERE `entry` IN (64606, 64607, 64608);

-- Void rifts: the big one opens where he stands, the small ones let the Psychophages out.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`) VALUES
(978100, 5, 138016, 'Void Rift', 3),
(978101, 5, 138016, 'Small Void Rift', 1)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
  `size` = VALUES(`size`);
