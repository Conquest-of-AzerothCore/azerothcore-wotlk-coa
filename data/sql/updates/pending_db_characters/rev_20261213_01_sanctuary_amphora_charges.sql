-- Repair existing Empty Sanctuary Amphora instances after making the first spell charge expendable.
UPDATE `item_instance`
SET `charges` =
    CONCAT('-1', SUBSTRING(`charges`, 2))
WHERE `itemEntry` = 558971 AND `charges` LIKE '0 %';
