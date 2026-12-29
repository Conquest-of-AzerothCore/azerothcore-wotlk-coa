-- Insignia of the Alliance 1118864 / Insignia of the Horde 1118852: the use put Every Man for Himself and the rest of
-- category 1182 on 120 s (a Warcraft Reborn capture). The CoA realm item caches (Rexxar, Vol'jin) send 30000.
-- The client applies this shared cooldown from its own item cache: clients must delete Cache\WDB (itemcache.wdb)
-- to see 30 s, otherwise they keep the old 120 s.
UPDATE `item_template` SET `spellcategorycooldown_1` = 30000 WHERE `entry` IN (1118852, 1118864);
