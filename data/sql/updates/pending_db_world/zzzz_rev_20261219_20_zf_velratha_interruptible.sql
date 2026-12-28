-- Hydromancer Velratha keeps her crowd control immunities but can be interrupted
UPDATE `creature_template` SET `CreatureImmunitiesId` = -254 WHERE `entry` IN (7795, 107795, 207795);
