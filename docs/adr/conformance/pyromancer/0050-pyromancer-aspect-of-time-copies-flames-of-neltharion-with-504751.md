# 0050. Pyromancer Aspect of Time copies Flames of Neltharion with 504751

- Status: accepted
- Date: 2026-12-14
- Issue: #15198

## Context

Aspect of Time 504750 reads "Damage dealt by Echo of Nozdormu and Flames of Neltharion now has a `$h%` chance to cast an
additional time for `$s1%` of the damage dealt. Damage dealt in this way can trigger this effect up to 3 additional
times." Spell.dbc has two copy spells with the same attributes, school mask and effect: Echo of Nozdormu (Aspect of
Time) 503864 (SpellVisual 2345, Speed 35) and Flames of Neltharion (Aspect of Time) 504751 (no visual, Speed 0).
`AspectChain` cast 503864 for every copy, so the copies of Flames of Neltharion showed the Echo missile.
Their SpellFamilyFlags[0] differ (503864 0x10000000, 504751 0x04000000): Ember Skin 504396 (effects 0 and 2) and
Overheat (Cleansing Flames) 520027 (effect 1) reach 504751 but not 503864, with critical chance and cost modifiers that
do nothing on a copy (CANT_CRIT, triggered without cost); Lifebringer's Blessing 707479 (0x14000000) covers both.

Archived live logs (`coa-history spell 504751`): 1,135 `SPELL_DAMAGE` events of 504751 in 11 logs, none critical;
live used 504751 for the copies of Flames of Neltharion and 503864 for those of Echo of Nozdormu.

## Options

- Keep 503864 for every copy: contradicts the live logs and shows the Echo missile after Flames of Neltharion.
- Cast 504751 for a copy of Flames of Neltharion (and for the chained copies of a 504751 hit), and treat 504751 wherever
  503864 is treated: the copy contract (no crit, no caster or taken modifiers, effect 0 as school damage), `Derived`,
  the depth hand-off before the effects and the copy hit (chain, Lifebringer's Blessing 707479, Aspect of Eternity
  520770).

## Decision

The second option. `Aspect` and `AspectChain` take the copy spell: 504751 when the source is Flames of Neltharion,
503864 when it is Echo of Nozdormu, and a chained copy keeps its parent's spell. 504751 has Speed 0, so its hit lands
during the cast and the chain runs synchronously; `AspectChain` already saves and restores the depth and the event
flag around each copy. Amounts, chance, depth and the copy-hit talents are unchanged.

Regression: `scenarios/pyromancer-aspect-of-time-flames-copy-15198.json`: with the roll forced, one Flames of
Neltharion hit gives 4 hits of 504751 totalling 0.45 + 0.45^2 + 0.45^3 + 0.45^4 of it and no 503864; the Echo of
Nozdormu control still gives 4 hits of 503864 and no 504751.

## Consequences

- Class entries triggered by Flames of Neltharion 572622 now count 504751 instead of 503864, with the same expected
  values: 504750 `copy_share`, `chain_cap`, `copy_never_crits` (and its landed-hits arm), `rate_neltharion` (trial and
  event spell); 707479 `heal_share` (ratio spell), `no_aspect_no_heal` (landed-hits arm); 802168 `copy_neltharion`,
  `copy_share`, `next_only` (landed-hits arm), `chain_cap`; 520770 `aspect_of_time_grants` (landed-hits arm). Entries
  triggered by Echo of Nozdormu (504750 `echo_triggers`, 802168 `copy_echo`) and 520770 `rate` (503864 cast by id)
  keep 503864. The snapshot digests of `pyromancer/all` are rewritten (27 files: the manifest and the generated
  scenarios of these entries).
- The client shows no missile for 504751 (no SpellVisual); whether live showed another Flames effect is unknown.
- No engine file, no SQL and no other class.
