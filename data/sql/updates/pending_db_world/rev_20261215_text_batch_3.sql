-- Text batch 3 (sweep-fixes T2): streamed coa_client_spell_description rows, no gameplay change.
-- Layer per decisions.md ruling 2: client-text fixes ship as streamed rows, never as DBC edits.
-- The server streams these at login (SMSG_PATCH_SPELL, AscensionCompat.cpp): Description always
-- overrides DBC Description; a non-empty ToolTip overrides DBC ToolTip, NULL leaves DBC ToolTip alone.
-- DELETE+INSERT keeps the rev idempotent. Omitted from this file (blocked / read-only, see findings):
-- T2-01 (704389) + T2-03 (805527) + T2-11 (572846/804152): still no cited replacement sentence
-- (deferred since batch 1, re-examined in batch 2). BM-1 disclose (heal GAP unmeasured, probe ordered),
-- BM-2/BARB-3/BARB-4 optional discloses (owner blessed without ordering text changes): all deferred
-- per the batch-3 brief (conservative read). BM-4 (806310 $?s504088 fear line): render check only,
-- verdict renders (stock-client conditional grammar, QuestTextParser.cpp), no tree change either way.
-- Seed check #4175 (umbrella SP/AP coefficients): read; this rev authors zero $SP*/$sps*/$AP*/$RAP*
-- tokens (561397 swaps plain words only; 803453 copies DBC bytes $o1/$d verbatim).
-- BARB-1 561397 Berserker (OWNER-RULED reword, decisions.md 2026-12-15 OWNER RULINGS): the guard is
-- enforced only while 804141 is up (!HasAura, Events.cpp:217; barbarian-part-B.md:33, barbarian.json
-- observe_source cites AscensionBarbarianEvents.cpp:211) — after 804141 expires a new enraged ranged
-- crit re-grants. Owner adopted the audit recommendation "cannot be refreshed while active". Only the
-- guard clause changes ("be applied again" -> "be refreshed while active"); every other word/token and
-- the @s:804141:0@ link are identical. DBC ToolTip empty, streamed NULL.
-- 803453 Aspect of Earth helper (reviewer-flagged batch-3 candidate, audit-unflagged): DBC Description
-- is byte-identical to 807540 Volcano (raw f9eb8300) and its E0 PROC_TRIGGER 807402 "Generate 1 Heat"
-- is the mechanical mate of 807400's "Damage dealt by the volcano generates 1 Heat" sentence; the
-- volcano design is proven live by the 802780 conformance metrics (real_volcano, heat_per_tick,
-- mana_ticks). DBC ToolTip is byte-identical to 802780's pre-batch-2 stale line (raw f7198300:
-- Lava Shard/Breath crits -> Destroyer's Maw reset + Deathwing's Revenge), the design 802780's
-- batch-2 fix already abandoned for its Description. ToolTip := own Description (typo "deailng"
-- preserved byte-identical, as batch 2 preserved 707494's "|R"). No clause carries spell 803453, so
-- ruling 11 needs no pyromancer edit (verified by grep over all class ledgers).
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (561397, 803453);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(561397, 'While enraged, your ranged critical strikes now grant you |cffffffffBerserker|r. Once applied it cannot be refreshed while active.@s:804141:0@', NULL),
(803453, 'Every 3rd |cffffffffFlames of Neltharion|r now creates a volcano beneath the primary target that periodically erupts in a 6 yd radius deailng $o1 Fire Damage over $d.\r\n\r\nDamage dealt by the volcano reduces the cooldown of |cFFFFFFFFEruption|r by 3 sec.', 'Every 3rd |cffffffffFlames of Neltharion|r now creates a volcano beneath the primary target that periodically erupts in a 6 yd radius deailng $o1 Fire Damage over $d.\r\n\r\nDamage dealt by the volcano reduces the cooldown of |cFFFFFFFFEruption|r by 3 sec.');
