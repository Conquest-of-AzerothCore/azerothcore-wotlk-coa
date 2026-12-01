-- 'Summon Inferno' is the stock Warlock spell 1122 (Inferno, SpellFamilyName 5) (#14425). Two books teach it
-- through spell 55884 (learn) plus 1122: 9214 'Grimoire of Inferno' carries AllowableClass -1280 in the world
-- data, which admits every class from 12 up and so every CoA class, and 1000437 'Demonology Tome: Inferno'
-- carries -1 (every class). Player::CanUseItem checks only AllowableClass, so any CoA class could learn it.
-- Ruling by the PR author: Warlock only. 256 is the class mask of class 9 (Warlock).
UPDATE `item_template` SET `AllowableClass` = 256 WHERE `entry` IN (9214, 1000437);
