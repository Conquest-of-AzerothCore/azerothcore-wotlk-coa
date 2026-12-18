-- Worldforged batch 9 (#15822, #14569, #13913): restore Elune's Glow 2 ppm rate from ItemSpells.dbc
-- and replace two LootCollector alignment placeholder templates with their real Worldforged templates.

-- #15822: Elune's Glow (515633) carries Volley of Arrows (spellid_1 = 202066, spelltrigger_1 = 2) with
-- spellppmRate_1 = 0 while ItemSpells.dbc (row 36546) and its six RPG tiers (1379480..1393480 in
-- rev_20261103_90_item_chance_on_hit_ppm_from_tooltip.sql) specify 2 ppm. With spellppmRate_1 = 0 and
-- ProcChance 101, Player::CastItemCombatSpell falls back to Unit::GetWeaponProcChance(), which returns 0
-- during ranged Auto Shot because Spell::cast resets BASE_ATTACK's timer.
UPDATE `item_template`
SET `spellppmRate_1` = 2
WHERE `entry` = 515633
  AND `spellid_1` = 202066
  AND `spelltrigger_1` = 2
  AND `spellppmRate_1` = 0;

-- #14569: Scarlet Shield in Hearthglen (guid 6970048, Western Plaguelands) spawned placeholder 9900042
-- (Sturdy Coffin Lid, displayId 515386, orientation 0) instead of realm template 340113 (Scarlet Shield,
-- displayId 515479, loot 410023, zero active spawns). Switch to realm template 340113 with its live
-- 5-record orientation (6903908 in 2026_09_22_00_worldforged_pickup_spawns.sql) at its grounded clear
-- Hearthglen spot (2878.920, -1476.630, 146.236).
UPDATE `gameobject`
SET `id` = 340113,
    `orientation` = 1.353335,
    `rotation0` = 0,
    `rotation1` = 0,
    `rotation2` = 0.626198,
    `rotation3` = 0.779664
WHERE `guid` = 6970048
  AND `id` = 9900042
  AND `map` = 0;

-- #13913: Emberheart Talisman in Wyrmbog (guid 6970016, Dustwallow Marsh) spawned placeholder 9900018
-- (Icon of Khan Maraudos, displayId 1034276) instead of realm template 515942 (Emberheart Talisman,
-- displayId 1031225, GeoBoxMinZ -0.042, loot 515224, zero active spawns). Lift z by +0.045 yd from
-- 42.704 to 42.749 so the gem mesh bottom clears the floor while staying grounded.
UPDATE `gameobject`
SET `id` = 515942,
    `position_z` = 42.749
WHERE `guid` = 6970016
  AND `id` = 9900018
  AND `map` = 1;
