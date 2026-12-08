# 0007. Shocking Aegis lowers the chance to be critically struck, against its DBC sign

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-sb-8 A (2026-12-07)

## Context

Shocking Aegis 680316 says it "reduces your chance to be critically struck by $s1%". Its Effect[1] is aura 197
(SPELL_AURA_MOD_ATTACKER_SPELL_AND_WEAPON_CRIT_CHANCE) with BasePoints 4, value +5: it raised attackers' critical
chance against the holder by 5 points (measured). One sentence and one token, with opposite signs in the text and the
DBC. Live logs hold 42 casts in 14 logs and no crit-taken figure that can be attributed.

## Options

- Keep the DBC value (the standing live > DBC > text rule) and reword the text: a defensive buff that harms its holder.
- Owner choice A: follow the text, -5 points of crit taken.

## Decision

Option A, an owner exception to the DBC-before-text rule; the PR says so. `AscensionStormbringer::ApplyContracts`
inverts 680316 Effect[1] when it is aura 197 with a non-negative BasePoints: BasePoints 4 becomes -6 (value -5). The
guard leaves an already negative value alone, so a second pass or a corrected DBC changes nothing.

## Consequences

- `stormbringer-shocking-aegis-crit-taken` reads a dummy's crit chance against the holder 10 -> 5 -> 10 after removal,
  and the holder's Nature spell crit unchanged.
- The class file's 680316 `taken_crit` entry reads -5. Claim 142's data labels are on Effect[0] only, so the flip
  breaks no data label.
