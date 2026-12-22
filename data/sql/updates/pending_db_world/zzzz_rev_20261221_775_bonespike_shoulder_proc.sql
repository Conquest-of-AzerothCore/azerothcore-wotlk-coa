-- #16463: Bonespike 16550 (Bonespike Shoulder, every tier) kept the stock 'critical strikes only' hit mask, but its
-- tooltip names every melee attack taken, a block, a dodge and a parry, once every 6 seconds.
-- 1139 = normal, critical, dodge, parry, block, absorb.
DELETE FROM `spell_proc` WHERE `SpellId` = 16550;
INSERT INTO `spell_proc` (`SpellId`, `HitMask`, `Cooldown`) VALUES
(16550, 1139, 6000);
