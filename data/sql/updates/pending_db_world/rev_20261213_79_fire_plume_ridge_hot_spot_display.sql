-- Fire Plume Ridge Hot Spot (quest 974 Finding the Source, #15176) draws untextured with the stock LavaRock01
-- display 3711. Live CoA uses the CoA display 700000 (LavaRock01_new), as the live gameobjectcache (AscensionDB,
-- captured 2026-09-04) and the Exiles dump (2026-10-04) record.
UPDATE `gameobject_template` SET `displayId` = 700000 WHERE `entry` = 148503 AND `displayId` = 3711;
