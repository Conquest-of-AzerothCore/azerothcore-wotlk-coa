-- Accounts that already own or opened a set cache get the appearances of the armor pieces added to it later: the
-- Banshee's Collections and Rites of the Hexflame Coven (world rev_20261210_40) and the witch Attires (#9802).
-- An account owns a cache when account_vanity_collection lists it or coa_economy_log holds a cache_open (event 8) of
-- it. Any logged open proves ownership; the log only reaches back CoA.EconomyLog.KeepDays (90 by default), so the
-- collection rows cover older buyers. Appearance ids are ItemAppearances.dbc's. INSERT IGNORE keeps a reapply harmless.
INSERT IGNORE INTO `account_appearance_collection` (`account_id`, `appearance_id`, `source_item`)
SELECT DISTINCT `o`.`account_id`, `p`.`appearance_id`, `p`.`item`
FROM (VALUES
  ROW(720624, 720634, 5072), ROW(720624, 720636, 5074), ROW(720624, 720687, 5119), ROW(720624, 720635, 5073),
  ROW(720624, 720680, 5112), ROW(720624, 720676, 5237), ROW(720624, 720688, 5229), ROW(720624, 720692, 5233),
  ROW(720637, 720647, 5084), ROW(720637, 720649, 5086), ROW(720637, 720686, 5118), ROW(720637, 720648, 5085),
  ROW(720637, 720681, 5113), ROW(720637, 720677, 5238), ROW(720637, 720689, 5230), ROW(720637, 720693, 5234),
  ROW(720650, 720660, 5097), ROW(720650, 720662, 5099), ROW(720650, 720685, 5117), ROW(720650, 720661, 5098),
  ROW(720650, 720682, 5114), ROW(720650, 720678, 5239), ROW(720650, 720690, 5231), ROW(720650, 720694, 5235),
  ROW(298081, 298111, 1101), ROW(298081, 298123, 1123),
  ROW(298082, 298112, 1102), ROW(298082, 298124, 1124),
  ROW(298083, 298113, 1103), ROW(298083, 298125, 1125),
  ROW(298084, 298114, 1114), ROW(298084, 298126, 1126),
  ROW(298085, 298115, 1115), ROW(298085, 298127, 1127),
  ROW(420044, 420604, 11135), ROW(420044, 420606, 11138), ROW(420044, 420615, 11165), ROW(420044, 420605, 11137),
  ROW(420044, 420609, 11147), ROW(420044, 420612, 11163), ROW(420044, 420618, 11168),
  ROW(420043, 420593, 11124), ROW(420043, 420595, 11126), ROW(420043, 420614, 11164), ROW(420043, 420594, 11125),
  ROW(420043, 420608, 11146), ROW(420043, 420611, 11161), ROW(420043, 420617, 11167),
  ROW(420042, 420582, 11113), ROW(420042, 420584, 11115), ROW(420042, 420613, 9720), ROW(420042, 420583, 11114),
  ROW(420042, 420607, 11145), ROW(420042, 420610, 11160), ROW(420042, 420616, 11166)
) `p` (`cache_item`, `item`, `appearance_id`)
JOIN (
  SELECT `account_id`, `item_id` AS `cache_item` FROM `account_vanity_collection`
  WHERE `item_id` IN (720624, 720637, 720650, 298081, 298082, 298083, 298084, 298085, 420042, 420043, 420044)
  UNION
  SELECT `account`, `source` FROM `coa_economy_log`
  WHERE `event` = 8
    AND `source` IN (720624, 720637, 720650, 298081, 298082, 298083, 298084, 298085, 420042, 420043, 420044)
) `o` ON `o`.`cache_item` = `p`.`cache_item`;
