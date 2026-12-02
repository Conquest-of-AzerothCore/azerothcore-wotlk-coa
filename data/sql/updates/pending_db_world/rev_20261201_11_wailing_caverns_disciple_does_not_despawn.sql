-- Disciple of Naralex (3678) started his escort for the player who talked to him, so he despawned once no group member
-- was within 120 yards and Mutanus the Devourer could not be summoned any more (#14519). He now walks the path alone.
UPDATE `smart_scripts` SET `target_type` = 1 WHERE `entryorguid` = 3678 AND `source_type` = 0 AND `id` IN (3, 39) AND `action_type` = 53;
