-- Assign missing disenchant brackets to custom and stock items whose RequiredDisenchantSkill is already set (>= 0)
-- but kept DisenchantID = 0 (skipped by rev_20261010_99_coa_disenchant_id_backfill.sql or rev_20261213_11369).
-- #14170: Kodo Mallet (57230, entry < 60000, uncommon weapon ilvl 10) -> uncommon weapon bracket 21.
UPDATE `item_template` SET `DisenchantID` = 21
WHERE `entry` = 57230 AND `DisenchantID` = 0;

-- #14223: Inn Town Ring (2302045, uncommon finger ilvl 8, below stock ring donors) -> uncommon armor bracket 1.
UPDATE `item_template` SET `DisenchantID` = 1
WHERE `entry` = 2302045 AND `DisenchantID` = 0;

-- #14459: Upgraded Brown Linen Pants (1155871, rare legs ilvl 12, below stock rare legs donors) -> rare bracket 41.
UPDATE `item_template` SET `DisenchantID` = 41
WHERE `entry` = 1155871 AND `DisenchantID` = 0;

-- #14604: Stockade normal boss rare drops (entry < 60000, ilvl 26, skill 50) -> rare bracket 42.
UPDATE `item_template` SET `DisenchantID` = 42
WHERE `entry` IN (1897, 1903, 1985, 2827, 3432, 5305) AND `DisenchantID` = 0;

-- #14814: Throwing Stars of Westfall (2078488, uncommon thrown ilvl 16, below stock thrown donors) -> weapon bracket 22.
UPDATE `item_template` SET `DisenchantID` = 22
WHERE `entry` = 2078488 AND `DisenchantID` = 0;

-- #15763: Defiant Mask of the Underminer (2060035, uncommon head ilvl 17, below stock head donors) -> armor bracket 2.
UPDATE `item_template` SET `DisenchantID` = 2
WHERE `entry` = 2060035 AND `DisenchantID` = 0;

-- #15776 & #15777: Gracious Cape (249747) & Subterranean Cape (1564149) (epic cloak ilvl 61) -> epic bracket 65.
UPDATE `item_template` SET `DisenchantID` = 65
WHERE `entry` IN (249747, 1564149) AND `DisenchantID` = 0;
