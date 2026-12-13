-- Raided Cadaver / Ring of Accurate Endeavors (#14377): 2026_09_23_05 moved spawn 6940963 4.4 yd to the realm-map
-- marker, onto a steeper slope where the flat skeleton clips at one end and floats at the other (#10155 then only
-- lifted its origin). Restore the first-pass realm-dump spot (6900128), the AscensionDB catalogue position seen 4 times.
UPDATE `gameobject` SET `position_x` = -14217.5, `position_y` = 127.783, `position_z` = 8.61
WHERE `guid` = 6940963 AND `id` = 254343 AND `map` = 0
  AND `position_x` BETWEEN -14220.75 AND -14220.65
  AND `position_y` BETWEEN 124.75 AND 124.85
  AND `position_z` BETWEEN 10.45 AND 10.46;
