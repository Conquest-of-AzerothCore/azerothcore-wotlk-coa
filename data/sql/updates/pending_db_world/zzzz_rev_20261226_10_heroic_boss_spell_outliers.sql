-- Heroic dungeon bosses: single spells that hit far harder than the rest of their kit (#15761, #15710, #15754).
-- Reference player: 6,000 health. A hit gets the Mythic health share / 1.3 where Mythic has one (35% -> 1,615,
-- 40% -> 1,846, 45% -> 2,077). Every other hit above 2,400 is limited to 2,077, the highest of these shares.
-- Flesh Hook ticks for 375 a second, 3,000 over its 8 seconds. Telegraphed casts of 6 seconds and more keep their damage.
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.0723, `comment` = 'Lord Cobrahn: Lightning Bolt x3.07'
    WHERE `entry` = 3669 AND `spell_id` = 2102603 AND `modes` = 2; -- about 3,245 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.0716, `comment` = 'Lady Anacondra: Lightning Bolt x3.07'
    WHERE `entry` = 3671 AND `spell_id` = 2102603 AND `modes` = 2; -- about 2,448 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.5776, `comment` = 'Bloodmage Thalnos: Fire Nova x3.58'
    WHERE `entry` = 4543 AND `spell_id` = 154539 AND `modes` = 2; -- about 3,721 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.4617, `comment` = 'Lady Sarevess: Forked Lightning x3.46'
    WHERE `entry` = 4831 AND `spell_id` = 150504 AND `modes` = 2; -- about 2,880 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 1.9947, `comment` = 'Twilight Lord Kelris: Mind Blast x1.99'
    WHERE `entry` = 4832 AND `spell_id` = 2102721 AND `modes` = 2; -- about 2,499 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.2617, `comment` = 'Viscous Fallout: Poison Bolt Storm x3.26'
    WHERE `entry` = 7079 AND `spell_id` = 2102616 AND `modes` = 2; -- about 2,381 -> 1,615
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.2453, `comment` = 'Witch Doctor Zum''rah: Shadow Bolt x3.25'
    WHERE `entry` = 7271 AND `spell_id` = 2102543 AND `modes` = 2; -- about 3,072 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 2.5239, `comment` = 'Hydromancer Velratha: Shadow Bolt x2.52'
    WHERE `entry` = 7795 AND `spell_id` = 2102543 AND `modes` = 2; -- about 3,795 -> 1,615
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 5.1278, `comment` = 'War Master Voone: Pummel x5.13'
    WHERE `entry` = 9237 AND `spell_id` = 157684 AND `modes` = 2; -- about 3,499 -> 1,615
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.9167, `comment` = 'Phalanx: Fireball Volley x3.92'
    WHERE `entry` = 9502 AND `spell_id` = 17203 AND `modes` = 2; -- about 2,684 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 2.362, `comment` = 'Hurley Blackbreath: Flame Breath x2.36'
    WHERE `entry` = 9537 AND `spell_id` = 9573 AND `modes` = 2; -- about 8,117 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.5915, `comment` = 'Hurley Blackbreath: Hamstring x3.59'
    WHERE `entry` = 9537 AND `spell_id` = 26211 AND `modes` = 2; -- about 3,203 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.8908, `comment` = 'Xot''hot the Burning: Blast Wave x3.89'
    WHERE `entry` = 10263 AND `spell_id` = 16046 AND `modes` = 2; -- about 3,013 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 0.9374, `comment` = 'Ramstein the Gorger: Flesh Hook x0.94'
    WHERE `entry` = 10439 AND `spell_id` = 92578 AND `modes` = 2; -- about 1,477 -> 375
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 1.6829, `comment` = 'Baron Rivendare: Shadow Bolt x1.68'
    WHERE `entry` = 10440 AND `spell_id` = 17393 AND `modes` = 2; -- about 2,538 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 1.6963, `comment` = 'Ras Frostwhisper: Frostbolt Volley x1.7'
    WHERE `entry` = 10508 AND `spell_id` = 2100367 AND `modes` = 2; -- about 2,755 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 2.4532, `comment` = 'Hearthsinger Forresten: Shoot x2.45'
    WHERE `entry` = 10558 AND `spell_id` = 158169 AND `modes` = 2; -- about 2,980 -> 1,523
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 2.077, `comment` = 'Prince Tortheldrin: Arcane Blast x2.08'
    WHERE `entry` = 11486 AND `spell_id` = 22920 AND `modes` = 2; -- about 2,707 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 2.993, `comment` = 'Prince Tortheldrin: Arcane Shock x2.99'
    WHERE `entry` = 11486 AND `spell_id` = 2100049 AND `modes` = 2; -- about 2,545 -> 2,077
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 0.8677, `comment` = 'Magister Kalendris: Mind Blast x0.87'
    WHERE `entry` = 11487 AND `spell_id` = 2100199 AND `modes` = 2; -- about 3,236 -> 2,077 with his Shadowform (+15%)
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 2.6604, `comment` = 'Zevrim Thornhoof: Shadow Shock x2.66'
    WHERE `entry` = 11490 AND `spell_id` = 2100058 AND `modes` = 2; -- about 2,498 -> 1,846
UPDATE `coa_dungeon_creature_damage` SET `multiplier` = 3.609, `comment` = 'Lorgus Jett: Lightning Bolt x3.61'
    WHERE `entry` = 12902 AND `spell_id` = 2102709 AND `modes` = 2; -- about 3,680 -> 2,077
