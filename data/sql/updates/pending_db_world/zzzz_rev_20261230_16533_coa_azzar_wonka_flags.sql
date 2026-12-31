-- #16533, #16536, #16840, #16843: the Wonka flag spells 364412 to 364417 and 364746 place gameobjects that had no
-- template, so the cast ended without a flag.
-- Values: client cache records captured on 2026-09-04 (hertigservices/ascension-data, fd87c2e5). 2300360 was only
-- captured on another Ascension realm and has the same form as the other five.
-- Data0 is the 15 min buff for the mount, Data1 the charges, Data2 the party restriction.
INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `IconName`, `size`, `Data0`, `Data1`, `Data2`, `ScriptName`, `VerifiedBuild`)
VALUES
(2300357, 22, 300354, 'Red Flag Wonka', 'Interact', 1, 364418, 100, 1, '', 12340),
(2300358, 22, 300355, 'Blue Flag Wonka', 'Interact', 1, 364420, 100, 1, '', 12340),
(2300359, 22, 300356, 'Purple Flag Wonka', 'Interact', 1, 364422, 100, 1, '', 12340),
(2300360, 22, 300357, 'Orange Flag Wonka', 'Interact', 1, 364424, 100, 1, '', 12340),
(2300361, 22, 300358, 'Green Flag Wonka', 'Interact', 1, 364426, 100, 1, '', 12340),
(2300362, 22, 300359, 'Yellow Flag Wonka', 'Interact', 1, 364428, 100, 1, '', 12340),
(2300597, 22, 300467, 'Rainbow Flag Wonka', 'Interact', 1, 0, 0, 0, 'go_azzar_faire_rainbow_flag', 12340)
ON DUPLICATE KEY UPDATE `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`),
    `IconName` = VALUES(`IconName`), `size` = VALUES(`size`), `Data0` = VALUES(`Data0`), `Data1` = VALUES(`Data1`),
    `Data2` = VALUES(`Data2`), `ScriptName` = VALUES(`ScriptName`), `VerifiedBuild` = VALUES(`VerifiedBuild`);

-- The buffs are dummy auras: the script gives the rider's mount the look of the wonka.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_azzar_wonka_mount';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(364418, 'spell_azzar_wonka_mount'),
(364420, 'spell_azzar_wonka_mount'),
(364422, 'spell_azzar_wonka_mount'),
(364424, 'spell_azzar_wonka_mount'),
(364426, 'spell_azzar_wonka_mount'),
(364428, 'spell_azzar_wonka_mount');
