-- #13249: Shipwrecked Attire 499669 handed out the deprecated Hidden Wrists/Shoulders/Waist 599680/599681/599683,
-- which have no enabled appearance; give the current Hidden items 499680/499681/499683 instead.
UPDATE `ethereal_bazaar_set_cache`
SET `member_item` = CASE `member_item` WHEN 599680 THEN 499680 WHEN 599681 THEN 499681 WHEN 599683 THEN 499683 END
WHERE `cache_item` = 499669 AND `member_item` IN (599680, 599681, 599683);
