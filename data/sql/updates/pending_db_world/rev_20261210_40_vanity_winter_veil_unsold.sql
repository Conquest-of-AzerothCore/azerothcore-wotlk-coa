UPDATE `coa_client_vanity_collection`
SET `DonationPointCost` = 0, `SeasonalPointCost` = 0, `BazaarTokenCost` = 0
WHERE `ItemID` IN (141493, 141494, 173178, 190197, 333993, 333994, 333995, 333997, 425948, 499180, 499187, 499188,
    499189, 499190, 499191, 499192, 499193, 499194, 499195, 499196, 499197, 499198, 499199, 499200, 499201, 499679,
    559457, 6300518)
  AND EXISTS (SELECT 1 FROM (SELECT 1 FROM `coa_client_vanity_collection` WHERE `BazaarTokenCost` > 0) AS `g`);

DELETE FROM `ethereal_bazaar_cache_pool`
WHERE ((`cache_item` = 8950001 AND `reward_item` IN (333993, 333994, 333995, 333997, 425948))
    OR (`cache_item` = 8950002 AND `reward_item` IN (141493, 141494))
    OR (`cache_item` = 8950003 AND `reward_item` IN (173178, 190197, 559457))
    OR (`cache_item` = 8950009 AND `reward_item` = 499180))
  AND EXISTS (SELECT 1 FROM `coa_client_vanity_collection` WHERE `BazaarTokenCost` > 0);

UPDATE `item_template`
SET `description` = REPLACE(`description`, 'One of 122 possible items', 'One of 117 possible items')
WHERE `entry` = 8950001
  AND NOT EXISTS (SELECT 1 FROM `ethereal_bazaar_cache_pool` WHERE `cache_item` = 8950001 AND `reward_item` IN (333993, 333994, 333995, 333997, 425948))
  AND EXISTS (SELECT 1 FROM `coa_client_vanity_collection` WHERE `BazaarTokenCost` > 0);

UPDATE `item_template`
SET `description` = REPLACE(`description`, 'One of 260 possible items', 'One of 258 possible items')
WHERE `entry` = 8950002
  AND NOT EXISTS (SELECT 1 FROM `ethereal_bazaar_cache_pool` WHERE `cache_item` = 8950002 AND `reward_item` IN (141493, 141494))
  AND EXISTS (SELECT 1 FROM `coa_client_vanity_collection` WHERE `BazaarTokenCost` > 0);

UPDATE `item_template`
SET `description` = REPLACE(`description`, 'One of 147 possible items', 'One of 139 possible items')
WHERE `entry` = 8950003
  AND NOT EXISTS (SELECT 1 FROM `ethereal_bazaar_cache_pool` WHERE `cache_item` = 8950003 AND `reward_item` IN (173178, 190197, 559457))
  AND EXISTS (SELECT 1 FROM `coa_client_vanity_collection` WHERE `BazaarTokenCost` > 0);

UPDATE `item_template`
SET `description` = REPLACE(`description`, 'One of 20 possible items', 'One of 17 possible items')
WHERE `entry` = 8950009
  AND NOT EXISTS (SELECT 1 FROM `ethereal_bazaar_cache_pool` WHERE `cache_item` = 8950009 AND `reward_item` IN (499180))
  AND EXISTS (SELECT 1 FROM `coa_client_vanity_collection` WHERE `BazaarTokenCost` > 0);
