-- Shadewell Murloc (161716) and Shadewell Murloc Oracle (161717) live in Northshire Valley but carried the
-- Westfall murloc drop of Captain Sanders' Treasure Map (1357), which starts the Westfall quest 136 (#16331).
DELETE FROM `creature_loot_template` WHERE `Entry` IN (161716, 161717) AND `Item` = 1357 AND `Reference` = 0;
