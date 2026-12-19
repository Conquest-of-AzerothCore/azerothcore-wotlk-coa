-- Galgosh's Other Bone: the Northshire pickup 6940522 is a misplaced duplicate of the Loch Modan one (6940521): hidden (spawnMask 0), kept in the table
UPDATE `gameobject` SET `spawnMask` = 0 WHERE `guid` = 6940522 AND `id` = 95525;
