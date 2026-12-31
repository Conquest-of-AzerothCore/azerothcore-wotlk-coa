-- #16719, #16980: the Goblin Wonkaphile Costumes (364757 male, 364758 female) turn the wearer into creatures that had
-- no template, and the server shows a pig for an unknown creature.
-- Names and displays: client cache records captured on 2026-09-04 (hertigservices/ascension-data, fd87c2e5). The
-- creatures are never spawned, so the other values are the plain ones of the server's display-only creatures.
INSERT INTO `creature_template`
(`entry`, `name`, `minlevel`, `maxlevel`, `faction`, `unit_class`, `BaseAttackTime`, `RangeAttackTime`, `VerifiedBuild`)
VALUES
(379421, 'Male Goblin Wonkaphile Costume', 1, 1, 35, 1, 2000, 2000, 12340),
(379422, 'Female Goblin Wonkaphile Costume', 1, 1, 35, 1, 2000, 2000, 12340)
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`), `minlevel` = VALUES(`minlevel`), `maxlevel` = VALUES(`maxlevel`),
    `faction` = VALUES(`faction`), `unit_class` = VALUES(`unit_class`), `BaseAttackTime` = VALUES(`BaseAttackTime`),
    `RangeAttackTime` = VALUES(`RangeAttackTime`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (379421, 379422);
INSERT INTO `creature_template_model`
(`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(379421, 0, 142093, 1, 1, 12340),
(379422, 0, 142094, 1, 1, 12340);
