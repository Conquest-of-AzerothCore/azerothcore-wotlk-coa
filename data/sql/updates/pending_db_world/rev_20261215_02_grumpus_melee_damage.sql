-- Grumpus (499455) kept the placeholder damage modifier 1 of rev_20261208_70, so a boss with the captured health
-- modifier 130 hit like an ordinary level 35 creature. No source holds his live value; 7.5 is the modifier of the stock
-- holiday bosses Headless Horseman (23682), Coren Direbrew (23872) and Ahune (25740), used here as a stand-in.
UPDATE `creature_template` SET `DamageModifier` = 7.5 WHERE `entry` = 499455;
