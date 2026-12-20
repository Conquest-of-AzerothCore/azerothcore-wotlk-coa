-- Kala Fireboot. The customizable female dwarf needs a matching face texture.
-- Skin 27 supports face 0 and ember eyes on display 54, as on Shadowburn Warlock.
UPDATE `creature_display_preset`
SET `skin` = 27
WHERE `entry` = 255181 AND `display_id` = 54 AND `race` = 3 AND `gender` = 1
  AND `skin` = 10 AND `face` = 0 AND `hair` = 10 AND `haircolor` = 16
  AND `item_chest` = 12947 AND `item_legs` = 19562 AND `item_feet` = 0;
