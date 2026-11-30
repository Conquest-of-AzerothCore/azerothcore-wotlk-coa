# 0038. Twilight Guardian gives one shield per Twilight Shieldtoss, without stacking or refreshing

- Status: accepted (provisional number, numbered at merge; owner ruling 2026-11-29)
- Date: 2026-11-29

## Context

Twilight Guardian `704889` (talent slot `CharacterAdvancement` 29654) reads, in the installed server and client
`Spell.dbc`: "Damage dealt by Twilight Shieldtoss shields you for `$s1%` of the damage dealt for `$850002d`.
Additional shields add to the remaining absorb amount and refresh its duration." The server followed it: every
Twilight Shieldtoss hit, bounces included, added its damage to the shield `850002` and refreshed its 8 s
(`AscensionCultistAbilities.cpp`, since #12848). An older client text, kept by community tools such as BisBeard and
by the stale `dbc_clientset` set, read "The first instance of damage dealt by Twilight Shieldtoss now shields you
for `$s1%` of the damage dealt for `$850002d`."

Twilight Shieldtoss has an 8 s cooldown, which Wavering Hope, Void Augmentation and Eldritch Bastion can shorten or
reset, so the accumulated shield had no ceiling. The owner reported a 2,603,757 absorb shield on 2026-11-29 and
ruled that the shield must not stack.

## Options

- Keep the installed text and its accumulation. Rejected by the owner: the shield grows without bound.
- Cap the accumulated amount. Rejected: no source gives a cap, so the value would be invented.
- One shield per cast from its first hit, no stacking and no refresh while it lasts. Chosen.

## Decision

- Only the hit on the cast's explicit target (`Spell::GetOriginalTarget`) creates a shield: the bounces add nothing.
- A shield is created only when the Cultist carries no `850002`; while one is active, a new Shieldtoss neither adds to
  it nor refreshes its duration. Once it expires or is used up, the next Shieldtoss creates a new one.
- The amount stays `$s1%` (100) of that hit's damage, still scaled by the Cultist absorb bonuses (Darkward and In And
  Out of Insanity, ADR 0009).
- The client text returns to the older official wording through `coa_client_spell_description`
  (`rev_20261129_40_cultist_twilight_guardian_text.sql`), so the tooltip no longer promises stacking. The SQL change
  is authorized by the same ruling for this row only.

## Consequences

- The scenario `cultist-twilight-guardian-single-shield` replaces `cultist-twilight-guardian-shield-stack-12632`; the
  #12632 regression (exponential growth) cannot recur since the shield no longer accumulates.
- The Cultist conformance entries of `704889` follow the new text: the ratio entries divide by the primary target's
  damage, and the stacking and refresh entries prove their absence.
- Players who relied on stacking lose that absorb; this is the intended balance change.
