UPDATE `coa_fishing_event` SET `reward_tokens` = 2, `reward_runes` = 25
WHERE `zone_or_area` IN (12, 14, 17, 38, 40, 44, 130, 148) AND `event_type` IN (0, 2);
UPDATE `coa_fishing_event` SET `reward_tokens` = 4, `reward_runes` = 50
WHERE `zone_or_area` IN (12, 14, 17, 38, 40, 44, 130, 148) AND `event_type` = 1;

UPDATE `coa_fishing_event` SET `reward_tokens` = 2, `reward_runes` = 40
WHERE `zone_or_area` IN (8, 11, 15, 33, 267, 331, 405) AND `event_type` IN (0, 2);
UPDATE `coa_fishing_event` SET `reward_tokens` = 4, `reward_runes` = 80
WHERE `zone_or_area` IN (8, 11, 15, 33, 267, 331, 405) AND `event_type` = 1;
