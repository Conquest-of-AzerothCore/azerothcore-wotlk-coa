-- Chief Ukorz Sandscalp (7267) and Ruuzlu (7797): the Ascension kit rows cast Cleave (384916, on Normal 15496) at a
-- random attacker, so they hit players behind them. In live combat logs from 2026-08-11 and 2026-08-14 all 23 casts were
-- at the creature's current target. The rows now use the current target (2), like the other bosses with this Cleave.
UPDATE `smart_scripts` SET `target_type` = 2, `target_param2` = 0
WHERE `entryorguid` IN (7267, 7797) AND `source_type` = 0 AND `id` = 9000 AND `action_type` = 11
    AND `action_param1` = 384916;
