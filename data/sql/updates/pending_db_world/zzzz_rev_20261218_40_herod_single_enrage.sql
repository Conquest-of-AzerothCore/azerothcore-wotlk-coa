-- Herod got both Frenzy (8269 below 50%) and the Ascension kit's Enrage (8599 below 30%), two stacking
-- +30% attack speed and damage buffs. He keeps Frenzy with its "becomes enraged" emote.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3975 AND `source_type` = 0 AND `id` = 9003;
