# 0025. Burning Rage is usable under Gouge-type effects

- Status: accepted (owner ruling Q-kx-6 b, 2026-12-03; mentor M-12-A6)
- Date: 2026-12-03

## Context

Claim 61: Burning Rage `520295`, "Usable while incapacitated, banished, or polymorphed." The owner ruled (Q-kx-6 b)
that "incapacitated" also covers Gouge-type effects, mechanic 14 (MECHANIC_KNOCKOUT).

In Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) 520295 has AttributesEx5 ALLOW_WHILE_STUNNED and
ALLOW_WHILE_CONFUSED, SPELL_ATTR1_IMMUNITY_PURGES_EFFECT and mechanic immunities 30, 18 and 17. Gouge 1776 Effect[2]
is aura 12 SPELL_AURA_MOD_STUN with EffectMechanic 14. `Spell::CheckCasterAuras` lets an ALLOW_WHILE_STUNNED spell
through a stun only when the stun's mechanic is in its mask (stun, freeze and horror), and the immunity re-check
path, which Burning Rage reaches through its own mechanic immunities, uses the stun mechanic alone. Gouge's
mechanic 14 is in neither, so Burning Rage was refused with SPELL_FAILED_STUNNED.

## Options

- Knight-only route: `OnSpellCheckCast` runs before `CheckCasterAuras` and can only add a failure, not clear one.
- A one-spell exception in both stun masks of `Spell::CheckCasterAuras`, as Barkskin and Hand of Freedom have.

## Decision

Both masks add MECHANIC_KNOCKOUT when `sSpellMgr->GetFirstSpellInChain(m_spellInfo->Id) == 520295`, with a one-line
comment beside the Barkskin and Hand of Freedom lines (inherited file).

## Consequences

- Burning Rage is cast under Gouge and applies 520752; 520752 Effect[1] (aura 77 MECHANIC_IMMUNITY, MiscValue 14,
  SPELL_ATTR1_IMMUNITY_PURGES_EFFECT) then removes the Gouge aura.
- Regressions: `520295 behaviour_metric_delta usable_gouged` (520752 applied = 1 under Gouge), `gouge_broken` (Gouge
  1776 read 0 after the cast, 1 without it), and the control `gouged_control` (Barkskin 22812, outside the exception,
  refused under Gouge with SPELL_FAILED_STUNNED, 108).
- `Spell.cpp` is a shared engine file: the finished-class rerun runs once on the integrated tree (I-12).
