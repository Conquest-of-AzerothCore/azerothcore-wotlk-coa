-- #12418: spell 809367 (Fishing Stool Kit 808966) summons gameobject 1190362, which was missing, so nothing appeared.
-- Values from the AscensionDB client capture of 2026-09-04 (conquest-of-azeroth), approved by the maintainer on 2026-12-07.
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data10`) VALUES (
    1190362, 10, 138, 'Fishing Stool', '', '', '', 1, 1, 809368)
ON DUPLICATE KEY UPDATE
    `type` = VALUES(`type`), `displayId` = VALUES(`displayId`), `name` = VALUES(`name`), `size` = VALUES(`size`),
    `Data0` = VALUES(`Data0`), `Data10` = VALUES(`Data10`);
