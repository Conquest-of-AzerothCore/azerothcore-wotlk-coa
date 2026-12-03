# 0013. Hellfire Embers reads the caster's owned passive

- Status: accepted (mentor M-10-A1, 2026-12-03)
- Date: 2026-12-03

## Context

Hellfire Embers `807669`, claim 404: "Increases the Fire damage dealt by your Hellfire Imp by $s1% against enemies
above 80% maximum health." In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) its only effect is effect 190
SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS, BasePoints 29 + 1 = 30%. The class contract turns the aura into a dummy;
the Xoroth `Factor` (`AscensionXorothContracts.cpp`) multiplies the Hellfire Imp's Fire hits on a target above 80%
health by `1 + Amount(807669) / 100`.

`Factor` gated that bonus on `player->HasAura(807669)`, which reads aura applications. Effect 190 is an area aura
effect: `UnitAura::FillTargetMap` applies it to the summons in `m_Controlled` only, never to its owner, so the learned
passive is an aura owned by the player with no application on it. Lot E6b read the aura at 0 after the learn and after
a set aura, and measured the imp's Firebolt `800444` at 109 with and without it (ratio 1.00). Demonic Grit had the same
cause (ADR 0005). No live log of 807669.

## Options

- Change the engine so effect 190 also applies to its owner (`SpellAuras.cpp`, shared by every class).
- Read the owned aura (`GetOwnedAura`) of the player in `Factor`, as ADR 0005 does for Grit.

## Decision

`Factor` applies the Hellfire Embers bonus when the player owns the `807669` aura. Only the class code changes.

## Consequences

- With Hellfire Embers learned, the Hellfire Imp's Fire damage on a target above 80% health is x1.30; at or below 80%
  it is unchanged.
- Regression: the class-file behaviour `807669 hit_ratio imp_fire_high`: both arms learn 807669 and Hellfire
  Reprimand `706565`, the imp's Firebolt hits the dummy held at 90% health (treatment) or 50% (control). Counted pair
  f7-01 on this build: 141 against 109 per hit, ratio 1.2936 (+29.36%, the 1.30 rounded down by the integer damage),
  ok on both runs.
