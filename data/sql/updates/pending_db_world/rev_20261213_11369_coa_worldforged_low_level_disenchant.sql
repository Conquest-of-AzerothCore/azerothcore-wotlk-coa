-- Low-level uncommon and rare Worldforged pickups (#11369) show "Disenchanting requires Enchanting" (the live item
-- cache sends RequiredDisenchantSkill 1, rare 25) but kept DisenchantID 0, so Disenchant failed with "Item cannot be
-- disenchanted": rev_20261023_86 found no stock donor of their quality and item level. They follow
-- rev_20261208_15007 and the Worldforged Patrolman's Sword (#11800): uncommon weapons take the uncommon weapon
-- bracket 21, uncommon armor the uncommon armor bracket 1, rare items of item level 25 or less the rare bracket 41.
UPDATE `item_template` SET `DisenchantID` = 21
WHERE `entry` IN (354059, 354099, 354473, 450500, 450504, 450506, 450612, 450670, 450671, 450674, 450676, 450684,
    450751, 824378, 824380, 824386, 824388, 824390, 824391, 824392, 824394, 824395, 824399, 824400, 824401, 824402)
    AND `DisenchantID` = 0;
UPDATE `item_template` SET `DisenchantID` = 1
WHERE `entry` IN (354063, 354064, 354098, 354100, 354101, 354158, 354474, 354475, 450238, 450239, 450246, 450502,
    450503, 450505, 450511, 450610, 450650, 450673, 450677, 450678, 450789, 450806, 515429, 521081, 824379, 824387,
    824389, 824393, 824396, 824397, 824398)
    AND `DisenchantID` = 0;
UPDATE `item_template` SET `DisenchantID` = 41
WHERE `entry` IN (450259, 450525, 450682, 450691, 450707, 450709, 451102, 515016, 521026, 450240, 450545, 450620,
    450621, 450740, 451098, 500663, 515012, 515015, 515020, 521040, 521092)
    AND `DisenchantID` = 0;
