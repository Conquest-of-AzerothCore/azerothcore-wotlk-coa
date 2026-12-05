UPDATE `coa_client_vanity_collection`
SET `DonationPointCost` = 0, `SeasonalPointCost` = 0, `BazaarTokenCost` = 0
WHERE `ItemID` = 106562
  AND EXISTS (SELECT 1 FROM (SELECT 1 FROM `coa_client_vanity_collection` WHERE `BazaarTokenCost` > 0) AS `g`);

DELETE FROM `ethereal_bazaar_cache_pool`
WHERE `cache_item` = 8950001 AND `reward_item` = 106562
  AND EXISTS (SELECT 1 FROM `coa_client_vanity_collection` WHERE `BazaarTokenCost` > 0);

UPDATE `item_template`
SET `description` = REPLACE(`description`, 'One of 123 possible items', 'One of 122 possible items')
WHERE `entry` = 8950001
  AND NOT EXISTS (SELECT 1 FROM `ethereal_bazaar_cache_pool` WHERE `cache_item` = 8950001 AND `reward_item` = 106562);
