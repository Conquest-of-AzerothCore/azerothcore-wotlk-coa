# Real ID friends: protocol

Server-side account-level friends ("Real ID"). This document is the protocol source of truth for the server
(`src/server/coa/RealId*`) and the client DLL. Types and encoders live in `src/server/coa/RealIdCore.h`.

## Config

`Social.RealIdFriends` (bool, default 0, not reloadable) enables the feature. The client learns the toggle through
`SMSG_FEATURE`.

When disabled: `CMSG_HELLO` is answered with `SMSG_FEATURE(enabled=0, ownAccountId=0)` only (no `SMSG_LIST`), and
every other `CMSG_*` below is ignored.

It requires the Real ID client support (Coa64 / Extensions.dll). Pushes (`SMSG_FRIEND_UPDATE`, `SMSG_FRIEND_REMOVED`,
`SMSG_INVITE_ADDED`, incoming `SMSG_WHISPER`) only go to sessions that sent `CMSG_HELLO`; a whisper to a friend whose
client has not sent it answers `WHISPER_OFFLINE`.

## Storage

Characters DB (per realm), `data/sql/updates/pending_db_characters/rev_20261218_realid_friends.sql`:

- `realid_friend`: one row per friendship, `account_lo < account_hi`. `note_lo`/`char_lo` belong to `account_lo`:
  its note about the friend and its offline display name (shown to `account_hi`), and vice versa.
- `realid_invite`: one row per pending invite, unique per (sender, receiver); `sender_char` is the invite's display name.

The auth DB is only read (invite target lookup). Deleting an account deletes its rows from both tables.

## Identity and display

- `presenceId` is `realid_friend.id`. It is stable per friendship and is the only handle the client uses.
- Clients never receive another player's account id (only their own, in `SMSG_FEATURE`).
- `displayName` is the current character name when the friend is online and visible. Otherwise it is the stored
  offline name, kept per side of the friendship: the character that sent or accepted the request. At logout it is
  replaced by the logging-out character only for friends that character was not hidden from
  (`RealId::UpdateOfflineName`): an online friend gets it if `Visible(friendViewer, presence)`; an offline friend gets
  it only if the character is not a GM, not in Mercenary mode and not in a high-risk zone. Otherwise the stored name is
  kept, so a hidden session leaves no trace (no packet, no new name, no logout time).
- Invite rows (`displayName` in an Invite) show the character that sent the invite.

## Privacy rule

One rule, in one place: `PresencePrivacy::RealIdHidden(sameTeam, highRisk, mercenary)` in
`AscensionPresencePrivacyPolicy.h` returns `mercenary || (highRisk && !sameTeam)`. It is separate from
`PresencePrivacy::Hidden` so the normal friend list is untouched.

`RealId::Visible(viewer, target)`:

1. target is a GM: never visible (not even to a GM viewer).
2. viewer is a GM: visible.
3. otherwise visible unless `RealIdHidden(viewer.team == target.team, target.highRisk, target.mercenary)`.

### Hidden is indistinguishable from offline

A friend whose presence is not visible to the viewer produces exactly the same `FriendRecord`, and therefore the
same bytes, as an offline friend: `online = 0`, `displayName` is the offline name stored for the friend, and no
character data is sent. The record does not depend on the hidden target's current character, zone, level or
name. Whispers to a hidden friend answer `WHISPER_OFFLINE`, the same as for an offline friend.

## Limits

| Name | Value |
|---|---|
| FriendLimit | 100 |
| InvitesPerHour | 10 |
| PendingIncomingLimit | 50 |
| InviteExpirySeconds | 30 days (2592000) |
| NoteMaxChars | 127 |
| WhisperMaxChars | 255 |

## Primitives

Little endian. `str` = `u32 length` followed by that many raw bytes (no terminator).

## Opcodes

| Opcode | Value | Dir | Payload |
|---|---|---|---|
| CMSG_HELLO | 0x5EA | C->S | client announces support; server replies `SMSG_FEATURE` then `SMSG_LIST`. When the feature is disabled the reply is only `SMSG_FEATURE` with `enabled=0, ownAccountId=0` (no `SMSG_LIST`) |
| CMSG_INVITE | 0x5EB | C->S | `str target`, `str note` (note max 127 chars). `target` containing `@` is an email; otherwise it must be 1-10 ASCII digits with value 1..4294967295 (an account id) |
| CMSG_INVITE_RESPOND | 0x5EC | C->S | `u32 inviteId`, `u8 accept` |
| CMSG_REMOVE | 0x5ED | C->S | `u32 presenceId` |
| CMSG_SET_NOTE | 0x5EE | C->S | `u32 presenceId`, `str note` (max 127 chars) |
| CMSG_WHISPER | 0x5EF | C->S | `u32 presenceId`, `str text` (max 255 chars) |
| SMSG_FEATURE | 0x5F0 | S->C | `u8 enabled`, `u32 ownAccountId` |
| SMSG_LIST | 0x5F1 | S->C | `u32 n`, n x Record, `u32 m`, m x Invite |
| SMSG_FRIEND_UPDATE | 0x5D6 | S->C | Record |
| SMSG_FRIEND_REMOVED | 0x5D7 | S->C | `u32 presenceId` |
| SMSG_INVITE_ADDED | 0x5D8 | S->C | Invite |
| SMSG_INVITE_REMOVED | 0x5D9 | S->C | `u32 inviteId` |
| SMSG_WHISPER | 0x5CF | S->C | `u32 presenceId`, `u8 direction` (0 incoming, 1 outgoing inform), `str text` |
| SMSG_RESULT | 0x5D0 | S->C | `u8 result` |

## Payload layouts

Record:

```
u32 presenceId
str displayName
str note
u8  online
-- only if online == 1 --
u64 guid
str charName
u8  class
u8  race
u8  level
u32 zone
u8  flags      (1 = AFK, 2 = DND)
u8  team
```

Invite: `u32 inviteId, str displayName, str note, u32 sentTime` (unix seconds).

List: `u32 n, Record x n, u32 m, Invite x m`.

Offline/hidden Record: `u32 presenceId, str displayName, str note, u8 0` and nothing more.

## Result codes (SMSG_RESULT)

| Code | Name | Meaning |
|---|---|---|
| 0 | INVITE_SENT | returned for every well-formed target, whether or not it exists, is self, or is already a friend |
| 1 | INVALID_TARGET | target is empty, has no '@' and contains non-digits, or is all digits but not 1-10 digits with value 1..4294967295 |
| 2 | THROTTLED | more than 10 well-formed invites in the rolling hour (every well-formed invite counts, whatever its outcome, except a THROTTLED rejection itself) |
| 3 | FRIEND_LIMIT | the sender's own friend list is already at 100 |
| 4 | WHISPER_OFFLINE | target offline or hidden (indistinguishable) |
| 5 | WHISPER_SENDER_HIDDEN | sender is hidden from the target and may not whisper |
| 6 | MUTED | sender is muted |

## Invite rules

- Target parsing: contains `@` -> email; otherwise 1-10 ASCII digits AND value 1..4294967295 -> account id;
  anything else (empty, other non-digits, 11+ chars, 0, or overflow) -> `INVALID_TARGET`.
- Email targets are normalised with `Utf8ToUpperOnlyLatin` and matched against `account.email`; every matching
  account gets an invite.
- The sender always gets `INVITE_SENT` for a well-formed target. Nothing about the target (existence, self, already
  friends, pending-invite cap) is revealed; such invites are silently dropped. Excess pending incoming invites
  (over 50 for the target) are likewise silently dropped.
- `FRIEND_LIMIT` applies only to the sender's own list being at 100.
- Throttling: 10 invites per rolling hour per sender. EVERY well-formed invite counts toward the throttle,
  whatever its outcome (dropped, unknown target, self, existing friend). The throttle is checked before any
  lookup, so `THROTTLED` cannot be used as a side channel to probe targets. A request rejected with `THROTTLED` does not itself count.
- Pending invites expire after 30 days. Expired rows are purged once at worldserver startup (when the feature is
  enabled) and skipped by every read.

## Server wiring

`src/server/coa/RealIdFriendsScripts.cpp` claims the six `CMSG_*` opcodes through `AscensionCompatOpcodes`. Those
handlers run on the network thread: they only parse the payload and queue `{accountId, opcode, values}`. A malformed
payload (short read, a `str` longer than the remaining bytes or than 1024 bytes) is dropped silently. While the
feature is disabled only `CMSG_HELLO` is queued; the others are consumed and ignored. The flag is cached when the
world starts (`WorldScript::OnStartup`); until then only `CMSG_HELLO` is queued.

These packets bypass the session AntiDOS, so the queue limits them itself (excess is dropped silently):

- at most 16 queued requests per account per world tick, and 4096 in total;
- at most one pending `CMSG_HELLO` per account (a repeat while one is queued or waiting is ignored);
- at most 5 Real ID whispers per account per rolling 10 s, checked on the world thread before `HandleWhisper`.

The world thread drains the queue in `WorldScript::OnUpdate`, re-resolving the player from the account id; a request
whose player is not in world is dropped, except `CMSG_HELLO`, which waits up to 30 s for the player to enter the world.
A player is only in world after `OnPlayerLogin` has run (both happen in the same world-thread call), so a `CMSG_HELLO`
is never answered before the login hook resets the account cache. `PollPresence` runs every 1000 ms on the world
thread and also completes pending invite lookups.

## Verification

From the repository root, inside the MSVC environment (`vcvars64.bat`), run the Real ID harness directly and the
source and build stages:

```
python -B apps/coa-tests/realid_friends/run.py
python -B tools/verify_all.py --stages source,build --base main --settings conf/verify-realid.json
```

The full `harness` stage is left out: on the development machine it has about 329 failures that come from the
environment (missing modules and compilers such as `g++`), not from this feature. The `realid_friends` harness is
therefore run on its own, as above.

Live end-to-end check deferred to the Coa64 client plan (two accounts; mixed-case email invite; accept; presence;
high-risk aura with enemy-team viewer -> offline, same-team viewer -> online).
