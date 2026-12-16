# 0011. Only the transformed button casts Runic Obliteration; a Primordial Blast request casts the top rank

- Status: accepted (owner rulings of 2026-12-15 and 2026-12-16, option B2; supersedes, for the Runic Obliteration
  buff `805742` only, the cast redirect of the #6381 fix and its server-only lower ranks of #15393)
- Date: 2026-12-16
- Decided by: the owner

## Context

Runic Obliteration (`705560`) gives a 20% chance on Elemental Burst to apply the buff `805742` ("Your next Primordial
Blast is transformed into Obliteration!"). The #6381 fix (`b03b7cfec2`, PR #6503) added the row
`{ 32, 0, 805742, 800732, {{ { 805794, 0 } }}, true }` to `AscensionTalentReplacementData.h`: while the buff is up,
`SynchronizeTalentReplacements` (`src/server/coa/AscensionCompat.cpp`) replaces every active Primordial Blast rank
with Runic Obliteration `805794`, rewrites the Primordial Blast buttons to `805794` and publishes the replacement with
`Redirect = true`, so `WorldSession::HandleCastSpellOpcode` casts `805794` for a request of any Primordial Blast rank
(`Player::GetCastReplacement`). The scenario `runemaster-runic-obliteration-native-replacement-6381` asserted that
contract ("a normal cast through the original button"). `805794` consumes the buff after its cast. No ADR recorded the
redirect.

#15393 (`5c0c303998`) made the lower ranks of a single aura proc server-only: only the highest active rank and the
ranks on a button are superseded in the client spellbook; the other ranks stay listed and were still redirected.

#15697 reports that a Primordial Blast macro line eats the buff. The lab client check of 2026-12-15 (level 57, ranks 1
to 6, rank 6 on the first button) measured the requests: the transformed button and `/cast Runic Obliteration` send
`805794`; a typed or macro `/cast Primordial Blast` during the buff sends rank 5 `502826`, the highest rank still
listed, which the redirect cast as `805794` and which removed the buff. Without the buff the same command sends rank 6
`502827`. The server can therefore tell the button from a by-name request.

Owner ruling, 2026-12-15: only the transformed button casts Runic Obliteration; a Primordial Blast request by name
stays Primordial Blast and does not consume the buff.

Owner ruling, 2026-12-16 (option B2): during the buff, a by-name Primordial Blast request is cast as the player's
highest Primordial Blast rank, and the buff stays. Accepted side effect: an explicit `/cast Primordial Blast(Rank 5)`
during the buff also becomes the highest rank, since the server cannot tell it from a by-name request. The owner
accepted that this touches a shared engine file.

## Options

- A: keep the redirect of every rank (the #6381 and #15393 behaviour): rejected by the owner.
- B1: stop the redirect for this row only; a by-name request casts the rank the client sends (rank 5 at level 57,
  base 305 against 511 for rank 6): rejected by the owner on 2026-12-16.
- B2: stop the redirect for this row and cast a lower-rank request as the highest active rank while the replacement
  stands: chosen.

## Decision

- `TalentReplacement` gains `RedirectsOriginalCast` (default `true`); only the `805742` row sets it to `false`. The
  four Elemental Mastery rows (`713003`, `717070`, `718040`, `721085`), the Surging Slash row `572358` and every other
  class keep the redirect.
- For a row with the flag off, `SynchronizeTalentReplacements` publishes each replaced rank with `Redirect = false`,
  and every server-only rank (not superseded in the client spellbook) with `CastAs` the highest active rank. The
  display, the client swap, the button rewrite, the learning and removal of `805794` and the restore path are
  unchanged.
- `Player::TemporarySpellReplacementChange` gains `CastAs` (default `0`), kept per original in
  `m_temporarySpellReplacementCastAs` by `Player::SetTemporarySpellReplacements` and cleared with the replacement.
  `Player::GetCastReplacement` returns it while the original is still replaced and the target is active; otherwise
  the `Redirect = false` rule leaves the request alone.
- Result during the buff: the button (`805794`) casts Runic Obliteration and consumes the buff; a request for the top
  rank is a plain top-rank Primordial Blast; a request for a lower rank is cast as the top rank. Both keep the buff
  and the transformed button. Without the buff nothing changes.

## Consequences

- The reporter's macro no longer loses the buff to its Primordial Blast line; the next button press still casts Runic
  Obliteration.
- `CoARotationAssist` (`GetCastReplacement`) now sees Primordial Blast as itself during the buff, and the top rank for
  a lower rank.
- While an Elemental Mastery alteration buff and the Runic Obliteration buff stand together, a Primordial Blast
  request by name casts the plain highest-rank blast, not the altered blast it casts once `805742` is gone; the
  owner kept this on 2026-12-16 (card Q3-rm-5, option A). Whether the two buffs can coexist on one Runemaster was
  not verified.
- `Player::SetTemporarySpellReplacement` (the single-change call) never sets `CastAs` and erases the original's
  entry in both of its branches, so only a batch can publish a cast target. No single call sets a Primordial Blast
  replacement today.
- Regressions: `runemaster-runic-obliteration-native-replacement-6381` (the button is `805794`; a request for
  `800732` during the buff is a plain blast that keeps the buff) and
  `runemaster-runic-obliteration-named-blast-15697` (ranks 1 to 6: a rank 5 request during the buff deals rank 6
  damage, no missile, buff kept; a rank 6 request is a plain blast; `805794` fires three missiles and consumes the
  buff; rank 5 without the buff before and after) and the unit test
  `TemporarySpellReplacementTest.CastAsSendsLowerRankRequestsToTheTopRankWhileTheReplacementStands`.
- Conformance: Runemaster behaviours `805794 missiles`, `missiles_sp`, `glyph_flame`, `glyph_arcane` and `scales`
  cast `805794` (the button) instead of `800732`; the first four skip the cast in the before arm
  (`cast_in_before: false`), where `805794` would be refused without the buff. Their labels and expected values are
  unchanged.
