-- The Broken Dreams portals are closed: the not selectable copies (9997190 - 9997198) on the same spots stay.
DELETE FROM `gameobject` WHERE `map` = 909
  AND `id` IN (2310452, 2310453, 2310454, 2310455, 2310456, 2310457, 2310458, 2310459, 2310462)
  AND `guid` BETWEEN 13000025 AND 13000033;
