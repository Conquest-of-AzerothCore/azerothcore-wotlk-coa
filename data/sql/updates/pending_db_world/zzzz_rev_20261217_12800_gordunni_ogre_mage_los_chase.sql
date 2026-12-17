-- #12800: Gordunni Ogre Mage (5237) disables its combat movement on reset and casts Lightning Bolt (9532). When a wall
-- blocks its line of sight to a victim 15-35 yd away the bolt fails and nothing re-enables movement, so it stands
-- still. SMARTCAST_ENABLE_COMBAT_MOVE_ON_LOS (512) lets it close in when the cast fails on line of sight.
UPDATE `smart_scripts` SET `action_param2` = 512
WHERE `entryorguid` = 5237 AND `source_type` = 0 AND `id` IN (1, 3)
    AND `action_type` = 11 AND `action_param1` = 9532 AND `action_param2` = 0;
