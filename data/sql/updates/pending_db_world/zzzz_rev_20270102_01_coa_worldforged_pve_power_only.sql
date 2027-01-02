-- Worldforged items have PvE Power only: take the "PvP Power (+N)" equip spell (101700 + N) out of slot 5 where slot 4 has
-- "PvE Power (+N)" (101600 + N). Bloodforged items are separate entries and keep their PvP Power.
UPDATE `item_template` SET `spellid_5` = 0, `spelltrigger_5` = 0, `spellcharges_5` = 0, `spellppmRate_5` = 0, `spellcooldown_5` = -1, `spellcategory_5` = 0, `spellcategorycooldown_5` = -1 WHERE `description` LIKE '@Worldforged@%' AND `spellid_4` BETWEEN 101601 AND 101699 AND `spelltrigger_4` = 1 AND `spellid_5` BETWEEN 101701 AND 101799 AND `spelltrigger_5` = 1;

-- Obsidian Heartseeker (Bloodforged, Heroic Bloodforged): remove PvE Power (+48)
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellppmRate_1` = 0, `spellcooldown_1` = -1, `spellcategory_1` = 0, `spellcategorycooldown_1` = -1 WHERE `entry` IN (6018906, 6318906) AND `spellid_1` = 101648;
