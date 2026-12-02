# 0005. Demonic Grit health reads the caster's owned passive

- Status: accepted (mentor M-3-A4, 2026-12-02)
- Date: 2026-12-02

## Context

Demonic Grit `805678` (rank 1) and `807898` (rank 2), claims 375 and 409: "Grant your summons demonic grit, increasing
their total health by $s1% ...". In Spell.dbc (`/srv/coa/server-data/dbc`) both are SPELL_ATTR0_PASSIVE; Effect[0] is
effect 190 SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS, aura 133, BasePoints 14 / 29 + 1 = 15% / 30%, target caster.

The Xoroth imps take their maximum health from `Scale` (`AscensionXorothSummons.cpp`), which runs every 2 seconds and
read `player->GetAuraOfRankedSpell(805678)`. That lookup only finds an aura application on the player. Effect 190 is an
area aura effect: the learned passive is an aura owned by the player, but `UnitAura::FillTargetMap` applies it to the
summons in `m_Controlled` only, never to its owner, so the player holds no application; rank 2 is not on the rank chain
of `805678` either. Lot D read the imp at 678 before and after (expected 780 / 882); Legion's Presence `804879`, read
through the same `Scale`, raised the same imp x1.5. Nobody cast or held Grit in the combat logs (no live read).

## Options

- Change the engine so effect 190 also applies to its owner (`SpellAuras.cpp`, shared by every class).
- Keep a Xoroth-side state set when Grit is learned.
- Read the owned aura (`GetOwnedAura`) of the player in `Scale`, highest rank first.

## Decision

`Scale` multiplies the summon health by the amount of `807898` when the player owns that aura, else of `805678`. Only
the class code changes.

## Consequences

- With Grit learned, each Hellfire Imp and Greater Imp has 15% (rank 1) or 30% (rank 2) more maximum health.
- The damage-taken part (Effect[1], rewritten by the class contracts, and the Grit term of the Xoroth `Factor`) is not
  changed and keeps reading the application lookup, so it stays inactive until owner question Q-kx-3 decides between
  damage taken and the DBC's damage done.
- Regression: the `805678` and `807898` `metric_delta grit_health` behaviours of lot D, rebuilt for a passive: Call:
  Hellfire Imp `804883` cast in both phases, Grit learned between them, the imp maximum health read 3000 ms after the
  cast. Counted pair f5 on this build read 678 -> 780 (x1.1504) and 678 -> 882 (x1.3009), both runs. The entries land
  with lot D.
