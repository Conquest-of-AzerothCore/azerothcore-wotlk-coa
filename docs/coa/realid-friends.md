# Real ID friends: protocol

Server-side account-level friends ("Real ID"). This document is the protocol source of truth for the server
(`src/server/coa/RealId*`) and the client DLL. Types and encoders live in `src/server/coa/RealIdCore.h`.

## Config

`Social.RealIdFriends` (bool, default 0, not reloadable) enables the feature. The client learns the toggle through
`SMSG_FEATURE`.

When disabled: `CMSG_HELLO` is answered with `SMSG_FEATURE(enabled=0, ownAccountId=0)` only (no `SMSG_LIST`), and
every other `CMSG_*` below is ignored.

It requires the Real ID client support (Coa64 / Extensions.dll). Pushes (`SMSG_FRIEND_UPDATE`, `SMSG_FRIEND_REMOVED`,
`SMSG_INVITE_ADDED`, incoming `SMSG_WHISPER`) only go to sessions that sent `CMSG_HELLO`. A friend whose client never
sent `CMSG_HELLO` still appears in your list under the normal presence rules (online and visible -> online), but a
whisper to them answers `WHISPER_OFFLINE`, because they could not receive it.

## Storage

Characters DB (per realm), `data/sql/updates/pending_db_characters/rev_20261218_01_realid_friends.sql`:

- `realid_friend`: one row per friendship, `account_lo < account_hi`. `note_lo`/`char_lo` belong to `account_lo`:
  its note about the friend and its offline display name (shown to `account_hi`), and vice versa.
- `realid_invite`: one row per pending invite, unique per (sender, receiver); `sender_char` is the invite's display name.

The auth DB is only read (invite target lookup). Deleting an account deletes its rows from both tables.
`data/sql/updates/pending_db_auth/rev_20261218_01_realid_account_email_index.sql` adds an index on `account.email`
for the email lookup (see Deploy notes).

## Identity and display

- `presenceId` is `realid_friend.id`. It is stable per friendship and is the only handle the client uses.
- Clients never receive another player's account id (only their own, in `SMSG_FEATURE`).
- `displayName` is the current character name when the friend is online and visible. Otherwise it is the stored
  offline name, kept per side of the friendship: the character that sent or accepted the request. At logout it is
  replaced by the logging-out character only for friends that character was not hidden from
  (`RealId::UpdateOfflineName`): an online friend gets it if `Visible(friendViewer, presence)`; an offline friend gets
  it only if the character is not a GM, not in Mercenary mode and not in a high-risk zone. Otherwise the stored name is
  kept, so a hidden session leaves no trace (no packet, no new name, no logout time). The logout itself sends nothing;
  friends see it with the next presence poll (see Presence timing).
  The stored name is also replaced as soon as a friend is shown a visible character under another name
  (`RealId::LearnsName`, in the poll and in `SMSG_LIST`). Without that, a friend seen online as `NewAlt` who then went
  hidden would fall back to the older stored name, while a real logout would leave `NewAlt`: the name would tell the
  two apart.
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

### Presence timing

Every `SMSG_FRIEND_UPDATE` is sent by `RealIdFriends::PollPresence`, which runs every 1000 ms on the world thread.
For each online viewer that sent `CMSG_HELLO` it builds the Record of each friend (a friend that is not online is the
offline Record with the stored name) and sends it only if it differs from the last one sent to that viewer. Logins,
logouts, a friend becoming hidden or visible, a new friendship and a note change therefore all reach the client on
the same tick, so their timing cannot tell "went hidden" from "logged out". Login and logout hooks only maintain the
cache and the stored names. `SMSG_FRIEND_REMOVED`, `SMSG_INVITE_ADDED`/`SMSG_INVITE_REMOVED` and the `SMSG_LIST` reply
to `CMSG_HELLO` (sent only to the requester, current state) are immediate. `apps/coa-tests/realid_friends/run.py`
fails if `SMSG_FRIEND_UPDATE` is sent from anywhere else.

### Known exceptions

Accepting an invite is a voluntary action. If the accepter is hidden from the inviter at that moment (enemy team in
a high-risk zone, or Mercenary mode), the inviter still learns that the accepter was online when the friendship
appeared and the accepter's current character name (it becomes the stored name for that side). Location, level,
class and zone are never revealed: after the friendship exists the normal rule applies and the accepter shows as
offline to the inviter while hidden.

The other voluntary actions whose timing reaches the other side at once, whatever the presence rules:

- removing a friend: `SMSG_FRIEND_REMOVED` goes to the other side immediately;
- accepting an invite while an invite in the other direction is pending: that reverse invite is removed and its
  receiver gets `SMSG_INVITE_REMOVED` immediately;
- sending an invite: `SMSG_INVITE_ADDED` carries the inviter's current character name, even when the inviter is
  hidden from the receiver.

Real ID whisper text is limited to 255 code points (up to 1020 bytes of UTF-8), not to the 255 bytes of a stock
whisper.

## Limits

| Name | Value |
|---|---|
| FriendLimit | 100 |
| InvitesPerHour | 10 |
| PendingIncomingLimit | 50 |
| InviteExpirySeconds | 30 days (2592000) |
| NoteMaxChars | 127 |
| WhisperMaxChars | 255 |
| Requests per account (all `CMSG_*` except `CMSG_HELLO`) | burst 16, refill 4 per second |
| Whispers per account | 5 per rolling 10 s |
| `CMSG_HELLO` per account | 1 per 5 s |

"Chars" are Unicode code points. Notes and whisper text are cut with `RealId::TruncateUtf8`, which never splits a
UTF-8 sequence and drops invalid UTF-8 (stray continuation bytes, overlong forms, surrogates, values above
U+10FFFF, a sequence cut off at the end) instead of rejecting the message. The invite target is not truncated: it
is only parsed and compared.

## Primitives

Little endian. `str` = `u32 length` followed by that many raw bytes (no terminator), UTF-8.

Bytes after a complete, valid `CMSG_*` payload are ignored.

## Opcodes

| Opcode | Value | Dir | Payload |
|---|---|---|---|
| CMSG_HELLO | 0x5EA | C->S | client announces support; server replies `SMSG_FEATURE` then `SMSG_LIST`. When the feature is disabled the reply is only `SMSG_FEATURE` with `enabled=0, ownAccountId=0` (no `SMSG_LIST`). The server may drop a `CMSG_HELLO` silently (5 s per-account cooldown, global queue cap); a client that gets no `SMSG_FEATURE` within about 6 s must send `CMSG_HELLO` again, once |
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

- `guid` is the raw 64-bit player GUID of the character (`ObjectGuid::GetRawValue`).
- `class` and `race` are `ChrClasses.dbc` / `ChrRaces.dbc` ids; `zone` is an `AreaTable.dbc` id (the zone, not the
  sub-area).
- `team` is the `TeamId`: 0 Alliance, 1 Horde, 2 neutral.

Invite: `u32 inviteId, str displayName, str note, u32 sentTime` (unix seconds).

List: `u32 n, Record x n, u32 m, Invite x m`.

Offline/hidden Record: `u32 presenceId, str displayName, str note, u8 0` and nothing more.

## Result codes (SMSG_RESULT)

| Code | Name | Meaning |
|---|---|---|
| 0 | INVITE_SENT | returned for every well-formed target, whether or not it exists, is self, or is already a friend |
| 1 | INVALID_TARGET | target is empty, has no '@' and contains non-digits, or is all digits but not 1-10 digits with value 1..4294967295 |
| 2 | THROTTLED | an invite over 10 well-formed invites in the rolling hour (every well-formed invite counts, whatever its outcome, except a THROTTLED rejection itself), or a whisper over 5 per rolling 10 s |
| 3 | FRIEND_LIMIT | the sender's own friend list is already at 100 (invite), or the accepter's own list is at 100 (accept) |
| 4 | WHISPER_OFFLINE | target offline or hidden (indistinguishable) |
| 5 | WHISPER_SENDER_HIDDEN | sender is hidden from the target and may not whisper |
| 6 | MUTED | sender is muted |
| 7 | FILTERED | the whisper was blocked by `ChatFilter.Whisper`; it is not delivered and the sender gets no outgoing copy |

`SMSG_RESULT` carries no request id. A client correlates results with its own actions by order: a `CMSG_INVITE`
gets one result, a `CMSG_WHISPER` gets one only when it is refused, and an accept gets one only when the accepter's
list is full. Requests dropped by the flood limits (the per-account token bucket, the global queue cap, the
`CMSG_HELLO` cooldown) get no result, and neither do whispers dropped for empty text, invalid text or links, or a
script veto (`OnPlayerCanUseChat`). A dropped `CMSG_HELLO` gets no `SMSG_FEATURE`: a client that gets no
`SMSG_FEATURE` within about 6 s must send `CMSG_HELLO` again, once.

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
- Accept (`CMSG_INVITE_RESPOND` with `accept = 1`): if the accepter's own list is at 100 the server answers
  `FRIEND_LIMIT` and the invite stays pending. If only the inviter's list is full, nothing is said; the invite is
  removed (`SMSG_INVITE_REMOVED`) and no friendship is made. When a friendship is made, a pending invite in the other
  direction is removed too (`SMSG_INVITE_REMOVED` to its receiver if online). The new friendship and the removal of
  both invites are one characters-DB transaction. If it fails and no friendship row exists, the invite stays pending
  and nothing is sent; if the friendship row already exists (or the commit removed the invite without a row), the
  invite is consumed (`SMSG_INVITE_REMOVED`). The new
  friend appears with the next presence poll. Decline removes the invite silently for the inviter.
- The note reaches someone who is not yet a friend, so it is dropped (the invite and its `SMSG_RESULT` are
  unchanged) when the sender is muted (same checks as a Real ID whisper, see Whispers step 3), is a trial account
  while `Trial.Restriction.Chat` is on, or is below `ChatLevelReq.Whisper` - the gates a stock whisper to a stranger
  uses (`RealId::InviteNoteAllowed`). It is also dropped when it contains a control character or `|` (so no
  newlines, colour codes, textures or links: `RealId::NoteTextAllowed`), or when `ChatFilter.Whisper` is on and the
  chat filter matches it.
- Removing a friend and deleting an invite (decline, expired, inviter full) are synchronous characters-DB writes, done
  before the caches change, so a later login or reinvite never reads a row that is about to be deleted.
- Pending invites expire after 30 days. Expired rows are purged once at worldserver startup (when the feature is
  enabled) and skipped by every read.

## Whispers

A Real ID whisper goes through the same moderation as a normal whisper, in this order:

1. the text is cut to 255 chars (`TruncateUtf8`); empty text or text containing `|0` is dropped;
2. `WorldSession::ValidateChatMessage` (shared with `HandleMessagechatOpcode`): cut at the first newline, drop on a
   control character, collapse spaces (`ChatFakeMessagePreventing`), hyperlink validation (may kick);
3. `RealId::WhisperBlock`: muted (`CanSpeak`, GM silence aura 1852, or under the `Chat.MuteFirstLogin` played time
   without the skip permission) -> `MUTED`; receiver offline, hidden or without
   `CMSG_HELLO` -> `WHISPER_OFFLINE`; sender hidden from the receiver -> `WHISPER_SENDER_HIDDEN`;
4. `OnPlayerCanUseChat(sender, CHAT_MSG_WHISPER, LANG_UNIVERSAL, text, receiver)`: false drops the whisper silently;
   scripts may rewrite the text, and the rewritten text is what is sent;
5. `ChatFilter.Whisper`: a filtered message is not delivered to the receiver (and not logged by
   `OnPlayerAfterChat`); the sender gets `FILTERED` instead of its outgoing copy, as a normal filtered whisper gets
   `CHAT_MSG_FILTERED` instead of the inform.

Steps 1-2 depend only on the text, so they reveal nothing about the receiver. A delivered whisper is logged through
`OnPlayerAfterChat`.

## Server wiring

`src/server/coa/RealIdFriendsScripts.cpp` claims the six `CMSG_*` opcodes through `AscensionCompatOpcodes`. Those
handlers run on the network thread: they only parse the payload and queue `{accountId, opcode, values}`. A malformed
payload (short read, a `str` longer than the remaining bytes or than 1024 bytes) is dropped silently. While the
feature is disabled only `CMSG_HELLO` is queued; the others are consumed and ignored. The flag is cached when the
world starts (`WorldScript::OnStartup`); until then only `CMSG_HELLO` is queued.

These packets bypass the session AntiDOS, so the queue limits them itself (excess is dropped silently):

- every request except `CMSG_HELLO` takes a token from a per-account bucket (burst 16, refilled at 4 per second,
  `RealId::RequestLimiter`); a request without a token is dropped silently;
- 4096 queued requests in total;
- at most one pending `CMSG_HELLO` per session (a repeat while one is queued or waiting is ignored);
- at most one `CMSG_HELLO` per account per 5 s (`RealId::HelloCooldown`); a `CMSG_HELLO` inside the cooldown is
  dropped silently;
- at most 5 Real ID whispers per account per rolling 10 s, checked on the world thread before `HandleWhisper`; a
  whisper over the cap is answered with `THROTTLED`.

The world thread drains the queue in `WorldScript::OnUpdate`. Each request is bound to the session that sent it: it is
applied only while that session is still the account's session and its player is in world; otherwise it is dropped,
except `CMSG_HELLO`, which waits up to 30 s for that session's player to enter the world (a replacement session must
send its own `CMSG_HELLO`).
A player is only in world after `OnPlayerLogin` has run (both happen in the same world-thread call), so a `CMSG_HELLO`
is never answered before the login hook resets the account cache. `PollPresence` runs every 1000 ms on the world
thread and also completes pending invite lookups.

## Logging

Audit lines go to the `server.realid` log channel at INFO (it falls back to `Logger.server` in `worldserver.conf`):
one at startup saying whether the feature is enabled, and one per invite resolved (number of matching and invited
accounts), accepted, declined and removed. They contain account ids and friendship ids only, never emails, notes or
whisper text.

## Deploy notes

- Apply the characters SQL (`rev_20261218_01_realid_friends.sql`) BEFORE deploying the new worldserver binary. Its
  prepared statements are created at startup whether `Social.RealIdFriends` is on or off, so a binary started
  without the tables fails to prepare them. The auto-updater does this when `Updates.EnableDatabases` includes the
  characters database.
- `rev_20261218_01_realid_account_email_index.sql` (auth DB) adds an index on `account.email` so invites by email do
  not scan the account table. It is a separate file so its deployment can be decided on its own; the feature works
  without it.

## Verification

From the repository root, inside the MSVC environment (`vcvars64.bat`), run the Real ID harness directly and the
source and build stages:

```
python -B apps/coa-tests/realid_friends/run.py
python -B tools/verify_all.py --stages source,build --base main
```

`verify_all.py` reads `conf/verify-all.json` when present (local, not in git). To build into a separate directory,
pass your own local settings file with `--settings <file>` (for example one that sets `build_directory`).

The full `harness` stage is left out: on the development machine it has about 329 failures that come from the
environment (missing modules and compilers such as `g++`), not from this feature. The `realid_friends` harness is
therefore run on its own, as above.

Live end-to-end check deferred to the Coa64 client plan (two accounts; mixed-case email invite; accept; presence;
high-risk aura with enemy-team viewer -> offline, same-team viewer -> online).
