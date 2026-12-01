# 0035. Reaper client texts state the server values

- Status: accepted (owner ruling of 2026-12-01)
- Date: 2026-12-01
- Decided by: the owner, at the end of the Reaper (class 30) conformance pass

## Context

Under the trust order of [ADR 0029](0029-trust-order-live-logs-then-dbc-then-tooltip.md) (live logs, then DBC values,
then tooltip text), the server keeps the DBC value wherever a Reaper tooltip disagrees with it, and the client text is
the part to align. The conformance pass left thirteen such texts (status 2 parts 4, 45.1, 61, 63, 100, 110, 140, 209,
240, 242, 297, 311, 362 and 370; report section 2.3). ADR 0029 and
[ADR 0020](0020-deathstalker-applies-anxiety-to-every-creature-type.md) had sent them to a later client-text PR with a
lab render first (D-217). On 2026-12-01 the owner asked for the texts to be aligned in the Reaper PR itself, verified
on the server side only, and waived the lab render for this PR.

## Options

- A. Add `coa_client_spell_description` rows whose `Description` is the Spell.dbc string with only the wrong value or
  token changed, `ToolTip` NULL so the client keeps its own. Chosen: the shape of Ranger ADR 0045 and of the earlier
  classes' text corrections.
- B. Change the server values to the texts. Rejected by ADR 0029: the DBC (and live, where it exists) wins.
- C. Leave the texts for a later PR. Rejected by the owner's ruling of 2026-12-01.

## Decision

Option A. `rev_20261201_30_reaper_client_texts.sql` deletes and re-inserts the IDs of its thirteen rows. Each text is
copied from Spell.dbc `4e4ed9ba` (server set, read with `coa-dbc-viewer`) with the change named below and nothing else:

| Part | Spell whose text changes | Change to the Spell.dbc string | Server value it states |
|---|---|---|---|
| 4 | `300553` Soul Protector | `${$ppl2}` to `${$m2+$ppl2}` | resistance 22 at level 60 (Effect[1] 0 + DieSides 1 + 0.35 per level) |
| 45.1 | `500484` Spectral Scythe | "attack that enemy and 5 nearby enemies." to "attack that enemy, its sweep striking up to 2 enemies." | Scythe Sweep `500489` MaxAffectedTargets 2 (live 385 sweeps, 422 hits) |
| 61 | `504537` Crow's Harvest | "up to a maximum of 3." to "up to a maximum of 2." | 1 fragment for one target, 2 for 2-4 (owner Q-r5-2 `follow_live`; live never 3) |
| 63, 209 | `573050` Soul Harvest (shown by `504012` and `705436` through `@s:573050:0@`) | `$m1+0` to `$m1+$ppl1` | 1 + 49 per-level points + 0.05 x AP (owner Q-c1-3 v2 `server_wins`) |
| 100 | `560434` Spirit Chaser | "by $s1%." to "by $s1% and $s2%." | critical chance 10 (Effect[0]), critical damage 15 (Effect[1]) (owner Q-r2-1 `dbc_wins`) |
| 110 | `560919` Essence Binder | "the target's health and Strength" to "the target's Strength" | `800436` Effect[1] steals 0 health; Strength 84 -> 96 |
| 140 | `570338` Spirit Render | `${-($m1+0)}` to `${-($m1+$ppl1)}` | spell penetration 40 at level 60 (BasePoints -21, -0.5 per level from 20) |
| 240 | `803039` Blood Frenzy (shown by `707899` through `@s:803039:0@`) | `$m1+0+$AP*.36` (Description) and `$m1+$ppl1+$AP*.36` (ToolTip) to `$530295m1+$530295ppl1+$AP*.36`; "every 0.75 sec" to "every 1 sec" in both | tick `530295` 165 + 4 per level from 59 = 169 + 0.36 x AP every 999 ms (Effect[0] amplitude) |
| 242 | `707908` Essence Harvest | "by $s1%." to "by $s1 percentage points." | a flat +10 points on Ghostly Weapon's Frost share (25 -> 35) |
| 297 | `503531` Dreadwake | "causing $s2% Weapon Damage plus $s1 Frost damage." to "causing $s2% of (Weapon Damage plus $s1) Frost damage." | the engine scales the flat `$s1` by `$s2%` too (+73.53%; read +73.13% / +71.76%) |
| 311 | `804054` Deathstalker | "Stalking a Humanoid will apply" to "Stalking an enemy will apply" | Anxiety on every creature type (owner Q-r7-2 `revert_gate`, ADR 0020) |
| 362 | `805719` Soul Splinters | tick count `($805720d*1000/$805720T1)` to `($805720d*1000/$805720T1+1)` | 4 ticks: `805720` SPELL_ATTR5_EXTRA_INITIAL_PERIOD adds one at apply |
| 370 | `807415` Crimson Thirst | `$805709d` to `$807416d` | `807416` lasts 15 s |

Only `803039` carries a `ToolTip`: its aura text states the same tick as its Description. Every other row keeps the
client's ToolTip (NULL).

The conformance ledger follows the streamed texts as Ranger ADR 0045 did: every entry of a streamed spell
(`300553`, `500484`, `504537`, `560434`, `560919`, `570338`, `707908`, `503531`, `804054`, `805719`, `807415`) carries a
`text_source` with basis `owner_ruling`, and the entries whose words changed read the streamed text and keep the
Spell.dbc words in `dbc_clause`. The sentences that `504012`, `705436` and `707899` pull from `573050` and `803039` read
the streamed words too.

## Consequences

- No gameplay change. Players read the server values once the streamed rows reach the client;
  `AscensionCompat::BuildSpellPatchRows` streams the rows at login.
- `scenarios/reaper-ruling-client-texts.json` reads each streamed row from SMSG_PATCH_SPELL (opcode 2346): the aligned
  words are present and the replaced ones absent, with Runeshroud `500639` as the stream control.
- The class generation follows the new tokens: four generated scenarios change (`passive-560434` and `value-560434`
  gain Effect[1], `value-707899` reads `530295e0` in place of `803039e0`, `value-807415` reads the `807416` duration),
  and `snapshots/reaper.json` is rewritten. The quotes of `classes/reaper.json` that cite the changed words follow
  them. A focused pair of those four scenarios on the build of `ae135d929b` (worldserver `5dc108ca`, runs
  20261201-132336 and -132452) reads `560434 effect_value e1 #1` 15, `707899 effect_value 530295e0 #0` 169 and
  `807415 spell_duration 807416 #0` 15000, ok in both runs; the ledger names these labels. Its one alert,
  `560434 e0 spell_done_crit_chance 573053`, is the alert of c0 (`compare-A`), unchanged by the text.
- The status of the record's parts (report section 2.3) is not recounted here.
- The client render of the new expressions (`${$m2+$ppl2}`, `${-($m1+$ppl1)}`, the `530295` tokens, the rounding of
  49.3 per-level points) was not checked in a lab client: the owner waived D-217 for this PR. Whether the installed
  `patch-ZG` MPQ must be rebuilt for the text to show is a release step outside this change and was not verified.
- Part 40 (engine rounding) and claim 142 (server fix, ADR 0027) are not text items and are unchanged. The notes of
  `text-align.md` with no text change (296, 331, 308) stay as they are.

## References searched

- Spell.dbc `4e4ed9ba` records of 300553, 500484, 500489, 504537, 504012, 705436, 573050, 560434, 560919, 570338,
  707899, 803039, 530295, 707908, 503531, 804054, 805719, 805720, 807415, 807416 and 805709 (`coa-dbc-viewer record`).
- Report section 2.3 and the evidence each row cites; owner answers Q-r5-2, Q-c1-3 v2, Q-r2-1 and Q-r7-2.
- Ranger ADR 0045 and `rev_20261129_04_ranger_client_texts.sql` as the precedent.
