# 0019. Chronological's buff is spent by the first Discordance

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-1g-7 (confirmed defect, lane F17, no owner card)

## Context

Chronological (`592008`) reads "Every $t1 sec, your next Discordance within $542728d is instant cast." Its trigger
spell `542728` (server `Spell.dbc`, DurationIndex 1 = 10000 ms) is an aura 108 `SPELL_AURA_ADD_PCT_MODIFIER`
(misc 10 cast time, BasePoints -101) and an aura 107 (misc 7 critical chance, amount 0), both on the Discordance class
mask (word 0 `0x2000000`), with ProcCharges 0. No `spell_proc` row and no file under `src/` or `pending_db_world`
names it, so every Discordance inside the 10 s was instant: lot N1's entry `592008 chron_consumed` read the buff still
present 2500 ms after a real Discordance cast, while `chron_instant` (1500 -> 0 ms) and `chron_kept` (an Unmake cast
keeps it) were ok.

Live (mentor's own parse, logs of 2026-08-02 and later): of 531 buffs, 143 end early at a Discordance cast, 376 run
their 10 s with no cast at the end and none shows a Discordance cast inside its window and then lives on. Last day
(log 264): 45 of 45 early removals are at the cast.

## Options

- A cast hook removing `542728` after a Discordance. Not needed: the charge route removes it for the same cast.
- One charge on `542728` in the class metadata hook, as Fabric of Time's buff `706774` (ADR 0009). Chosen. With a
  charge, the cast-time modifier registers the aura in the Discordance's `Spell::m_appliedMods` and
  `Player::RemoveSpellMods` in `Spell::finish` drops one charge per aura; `Aura::DropCharge` removes the buff at 0.
  The buff has no `spell_proc` row, so the proc path never spends the charge. An Unmake or other cast does not match
  the modifier's mask, so it registers nothing.

## Decision

`chronomancer_secondary_metadata::OnLoadSpellCustomAttr` sets `ProcCharges = 1` on `542728`, guarded by the id, spell
family 28 and Effect[0] being aura 108. Class file only; no SQL and no engine change.

## Consequences

- Regression (class file, `592008`): `chron_consumed` turns ok (buff 1 before, 0 after a real Discordance), new
  `chron_second_full` (the calculated cast time of Discordance `582760` is 0 ms with the buff and 1500 ms after a real
  Discordance spent it); `chron_instant`, `chron_kept`, `chron_buff` and `chron_period` are unchanged.
- Excruciating Discord (`582356`) reads the crit effect of the same aura; it is spent with it, as for the cast time
  (one charge per aura per cast).
- Claim 137.
