-- Goldshire Farmer 162821 (#14880): rev_20261009_50 gave it display 16497, the translucent Phantom Valet model
-- (CreatureDisplayInfo scale 1.35, alpha 160), so it was drawn as an oversized ghost. Display 4994 (scale 1, alpha 255)
-- carries the same portrait; hair and hair colour follow its CreatureDisplayInfoExtra 3229 so model and portrait match.
UPDATE `creature_template_model` SET `CreatureDisplayID` = 4994
WHERE `CreatureID` = 162821 AND `Idx` = 0 AND `CreatureDisplayID` = 16497;
UPDATE `creature_display_preset` SET `display_id` = 4994, `hair` = 7, `haircolor` = 6
WHERE `entry` = 162821 AND `display_id` = 16497;
