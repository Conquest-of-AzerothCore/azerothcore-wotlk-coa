-- Text batch 1 (sweep-fixes T2): streamed coa_client_spell_description rows, no gameplay change.
-- Layer per decisions.md ruling 2: client-text fixes ship as streamed rows, never as DBC edits.
-- The server streams these at login (SMSG_PATCH_SPELL, AscensionCompat.cpp): Description always
-- overrides DBC Description; a non-empty ToolTip overrides DBC ToolTip, NULL leaves DBC ToolTip alone.
-- DELETE+INSERT keeps the rev idempotent. Omitted from this file (blocked, see findings):
-- 704389 (no replacement string in evidence; referenced text-align.md absent) and
-- 805527 (audit says "rewrite text" but specifies no replacement sentence).
-- T2-02 805543 Sentinel Glaive: DBC "Missing Mana" contradicts engine ENERGIZE_PCT (% of max),
-- 704784's "maximum mana" and code Mana(max/5) (starcaller-part-D.md:16,42,52). Single-word swap.
-- T2-06 520854 Procrastination: Description names Timeguard (correct, mask = 804441 word2);
-- ToolTip names "Buy Time" (520188, different spell) (chronomancer-part-A.md:37). ToolTip := Description.
-- T2-07 706071 Hyperwand: Description + masks + behaviour are all Shatter Echo; ToolTip still says
-- "Empower Wand: Expulso" (chronomancer-part-C.md:41,55-56). ToolTip := Description.
-- T2-08 704487 Gift of the Timeways: Description + proc row cover Melt Reality only; ToolTip adds
-- "Shifting Sands" as a trigger (chronomancer-part-C.md:31,57-58). ToolTip := Description.
-- T2-09 806293 Aeon of Oblivion: Description ("Reduces", E0 COST -25%) + DBC agree; ToolTip says
-- "Increases mana cost" / "reduces crit" (chronomancer-part-F.md:27,56). ToolTip := Description.
-- T2-10 706134 Chronicler: "seonds" typo in Description (chronomancer-part-D.md:25). ToolTip empty, NULL.
-- T2-10 707553 Distorted Time: E1 BP -2001 renders "$/1000;s2" as "-2" ("by -2 sec"; chronomancer-part-D.md:32,49).
-- DBC pins -2000 ms = 2 s, so the token becomes the literal 2; E0 token kept (renders 3, correct).
-- T2-16 807377 Unleashed Engravings: Fire: helper text claims "+chance to critically strike" (+ a water
-- "free of cost" line) but E0 is 108/CRIT_DAMAGE_BONUS +30; parent 804561 governs ("now has $807377s1%
-- increased critical damage"; runemaster-part-E.md:39,44). Helper keeps its own sentence, parent wording.
-- T2-16 807378 Unleashed Engravings: Water: helper text claims "free of cost" (+ a stale fire-crit line)
-- but E0 is 108/COST -51 (~50% off); parent 804561 governs (runemaster-part-E.md:39,45). Same treatment.
-- T2-16 803258 Harvested Ley Energy: text "5% ... up to 50%" stale vs 10%/stack, 10 stacks, 100% cap
-- (code clamp + contract #3194; runemaster-part-E.md:19,46). Literals updated; ToolTip untouched (not flagged).
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (805543, 520854, 706071, 704487, 806293, 706134, 707553, 807377, 807378, 803258);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(805543, 'Restores $s2% of your Maximum Mana.', NULL),
(520854, 'Reduces the cooldown of |cffffffffTimeguard|r by $/1000;s1 sec.', 'Reduces the cooldown of |cffffffffTimeguard|r by $/1000;s1 sec.'),
(706071, 'Increases the damage and critical damage of your |cffffffffShatter Echo|r by $s1%.', 'Increases the damage and critical damage of your |cffffffffShatter Echo|r by $s1%.'),
(704487, 'Casting |cFFFFFFFFMelt Reality|r now causes your |cFFFFFFFFTimerend|r and |cFFFFFFFFUnmake|r\'s periodic damage to benefit from haste for $503903d.', 'Casting |cFFFFFFFFMelt Reality|r now causes your |cFFFFFFFFTimerend|r and |cFFFFFFFFUnmake|r\'s periodic damage to benefit from haste for $503903d.'),
(806293, 'Reduces |cffffffffEpoch|r\'s mana cost by $s1% and increases its critical strike chance by $s2%, and |cffffffffEpoch|r now deals 100% of its healing done as damage to a nearby enemy.\r\n\r\n@ext:Shares a cooldown with other |cffffffffAeon|r spells.:ext@', 'Reduces |cffffffffEpoch|r\'s mana cost by $s1% and increases its critical strike chance by $s2%, and |cffffffffEpoch|r now deals 100% of its healing done as damage to a nearby enemy.\r\n\r\n@ext:Shares a cooldown with other |cffffffffAeon|r spells.:ext@'),
(706134, 'Each cast of |cFFFFFFFFFortify Timeline|r will now extend |cFFFFFFFFAccelerated Recovery|r by an additional $/1000;s1 seconds, and the maximum length that |cFFFFFFFFFortify Timeline|r can extend |cFFFFFFFFAccelerated Recovery|r by is increased by $/1000;s2 seconds.', NULL),
(707553, 'Reduces the cooldown of |cffffffffTimerend|r by 2 sec and increases the duration of |cffffffffDecomposition|r by $/1000;s1 sec.', NULL),
(807377, 'While |cffffffffRunic Tattoos: Fire|r is active, your |cffffffffGlyphic Ruin|r now has $s1% increased critical damage.', NULL),
(807378, 'While |cffffffffRunic Tattoos: Water|r is active, the cost of your |cffffffffGlyphic Ruin|r is now reduced by $s1%.', NULL),
(803258, 'Divert ley Energy into your weapons, causing them to deal 10% additional damage for each nearby enemy, up to 100%, and causing damage dealt to grant |cffffffffHarnessed Leylines|r.@s:804316:0@', NULL);
