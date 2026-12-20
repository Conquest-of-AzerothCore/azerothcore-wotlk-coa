-- Kala Fireboot at Thorium Point. dLbbU20iAGo, 42:30 to 42:40.
-- Skin 10 has the Dark Iron face and eyes in the skin texture itself.
-- 43 female dwarf records in CreatureDisplayInfoExtra use skin 10 with face 0.
-- Side-parted red bob, halter, striped kilt and bare feet. Keep the inn and shop unchanged.
UPDATE `creature_display_preset`
SET `skin` = 10, `hair` = 10, `item_chest` = 12947, `item_legs` = 19562, `item_feet` = 0
WHERE `entry` = 255181 AND `display_id` = 54 AND `race` = 3 AND `gender` = 1
  AND `face` = 0 AND `haircolor` = 16 AND `skin` = 28 AND `hair` = 0
  AND `item_chest` = 7153 AND `item_legs` = 0 AND `item_feet` = 21733;
