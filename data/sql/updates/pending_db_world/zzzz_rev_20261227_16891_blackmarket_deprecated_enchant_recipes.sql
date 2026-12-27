-- Four Black Market enchant recipes need deprecated materials nothing supplies. No capture lists them (#16891).
DELETE FROM `npc_vendor` WHERE (`entry`, `item`, `ExtendedCost`) IN
((970009, 967755, 0), (970012, 967746, 0), (970014, 967749, 0), (970016, 967734, 0));

-- Volkmar Velor and Lionus the Sly sold nothing else, so they leave the vendor rotation. Their templates stay.
DELETE FROM `pool_creature` WHERE `guid` IN (9700009, 9700016) AND `pool_entry` = 970000;
DELETE FROM `creature` WHERE (`guid`, `id`) IN ((9700009, 970009), (9700016, 970016));
