-- Lorgus Jett (12902): the discharges of his Lightning Shield hit 30% too hard on every difficulty. Their multipliers
-- were raised above 1 on Normal, Heroic and Mythic, so all three come down by 30%.
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 1.286, `comment` = 'Lorgus Jett: Lightning Shield x1.29' WHERE `entry` = 12902 AND `spell_id` = 2102704 AND `modes` = 1;
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.991, `comment` = 'Lorgus Jett: Lightning Shield x3.99' WHERE `entry` = 12902 AND `spell_id` = 2102705 AND `modes` = 2;
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.991, `comment` = 'Lorgus Jett: Lightning Shield x3.99' WHERE `entry` = 12902 AND `spell_id` = 2102706 AND `modes` = 4;
