-- Amphora of Sacred Water (1660067): filling the Empty Sanctuary Amphora left the empty one in the bags beside the
-- full one. It is now used up when it is filled, as the Razor Hill pitcher 558973 is.
UPDATE `item_template` SET `spellcharges_1` = -1 WHERE `entry` = 558971;
