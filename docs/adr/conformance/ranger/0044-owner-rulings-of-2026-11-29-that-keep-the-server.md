# 0044. Owner rulings of 2026-11-29 that keep the server as it is

- Status: accepted (owner answers of 2026-11-29 to Q-t11a-1, Q-rg-20, Q-r22-1, Q-rg-22, Q-r1-2 and Q-r43-1; mentor
  decision M-r45)
- Date: 2026-11-29

## Context

The owner answered the open Ranger cards on 2026-11-29. Six of the answers keep the server, the data or the
repository layout as they are and change no gameplay. Each one settles a point that earlier Ranger ADRs or the class
report left open. This ADR records them in one place; it supersedes none of those ADRs, which stay as written.

## Options

The other options of each card are on the owner question page; the option the owner chose is quoted in the decision
below.

## Decision

- **Q-t11a-1, accept_multiplicative** ("Accepter x1,62 : les deux bonus se multiplient"). Ambuscade 705053 (+20%) and
  its polearm helper 707887 (+35%) multiply, as every damage-percent modifier does in this engine
  (`Player::ApplySpellMod`, `Player.cpp:10630-10635`, `totalmul *=`). With a polearm the factor is 1.20 x 1.35 = 1.62.
  The expected value of claims 206 and 207 is 1.62, not 1.55.
- **Q-rg-20, keep_gate**. Skydiver charges only for Rangers who know Woodland Stalker 705034, as shipped in
  [ADR 0024](0024-skydiver-lasts-for-woodland-stalker-rangers.md). That ADR's note that this card may overturn the gate
  is closed: it does not.
- **Q-r22-1, keep_equal** (Wild Strike with Wild Man 560344 strikes three targets with equal damage, "comme en live").
  The -10% of 560344 effect 1 (mask 0x40000000, off-hand strikes only) stays as the data has it. Measured before the
  answer: 317 three-target volleys, second target 0.980 and third 0.998 of the first target's damage.
- **Q-rg-22, keep_cap**. Freedom keeps the cap of 10 holders in all, the caster counted
  (`aura_ascension_ranger_freedom_recipients`). [ADR 0031](0031-freedom-frees-ten-in-all.md) took "the caster is one of
  the 10" as the mentor's reading and recorded that the single live log shows 11, 16 and 10 holders at once. That
  reading is now the owner's decision for Freedom, taken against that log. ADR 0031 is not edited.
- **Q-r1-2, always** ("Toujours (serveur actuel)"). The server keeps adding the per-level term of
  `SpellEffectInfo::CalcValue` (`SpellInfo.cpp`, `basePoints += int32(level * basePointsPerLevel)`) for every weapon.
  Spells whose tooltip shows only the base value therefore deal more than they display (the card's example: Cutthroat
  shows 40 and deals 148). Claims 38, 309, 152, 18, 350 and 376 that differ from their text by this term alone are
  conformant by decision. No server, tool or client text change is part of the answer.
- **Q-r43-1, usb**. The two verdict archives of the class-end record (`ranger-final01-verdict-set.tar.zst` and
  `ranger-final01-reruns.tar.zst`) are kept off the repository: on the owner's USB coa-resources drive under
  `conformance-archives/ranger/` (the owner copies the folder himself; the mount path is his), with the comfort copy
  `~/coa-resources/conformance-archives/ranger/` on the workstation. A later commit removed `verdict-set/` and its
  `.gitattributes` rule; the README of this folder names the location.

## Consequences

- No gameplay, SQL or C++ change comes from this ADR.
- Claims 206 and 207 are to be proved against 1.62 (class file entries, a separate change); claims 38, 309 and 152 stand on their pair readings under the Q-r1-2
  ruling; claims 18, 350 and 376 keep their per-level part by ruling and still need a read of the part the text
  models (the Rapid attack power term, the dagger multiplier). That work is in the class file, not here.
- The Wild Man target-count behaviour (claim 109) is still to be proved; only the equal damage is ruled.
- The verdict archives are not in the diff of the PR. The blobs added by `80b5fcac2b` stay in this branch's history
  because history is not rewritten; a squash merge keeps them out of `main`, any other merge brings them in.
- A re-audit from the archives needs the server DBC set whose Spell.dbc sha256 starts `4e4ed9ba`
  (`profile.require_server_sha` refuses verdicts of another set).

## References searched

- Owner answers: Q-t11a-1, Q-rg-20, Q-r22-1, Q-rg-22, Q-r1-2 and Q-r43-1, all dated 2026-11-29. Mentor decision M-r45
  sections 1.1 to 1.5 and 5.
- `Player.cpp` and `SpellInfo.cpp` read in this tree for the two engine lines cited above.
