DELETE FROM `coa_fishing_event`
WHERE (`zone_or_area`, `event_type`, `entry`) IN ((47, 1, 2505), (493, 0, 13887), (1377, 0, 13905));
INSERT INTO `coa_fishing_event`
    (`zone_or_area`, `event_type`, `entry`, `weight`, `duration_s`, `reward_tokens`, `reward_runes`, `comment`) VALUES
(47, 1, 2505, 1, 60, 4, 200, 'The Hinterlands: Saltwater Snapjaw'),
(493, 0, 13887, 2, 0, 2, 100, 'Moonglade: 52 Pound Redgill'),
(1377, 0, 13905, 2, 0, 2, 100, 'Silithus: 29 Pound Salmon');
