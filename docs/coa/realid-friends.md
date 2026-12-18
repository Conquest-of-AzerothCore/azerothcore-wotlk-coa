# Real ID friends: protocol

Server-side account-level friends ("Real ID"). This document is the protocol source of truth for the server
(`src/server/coa/RealId*`) and the client DLL. Types and encoders live in `src/server/coa/RealIdCore.h`.

## Config

Feature toggle and tuning are read by the server glue (later task); the client learns the toggle through
`SMSG_FEATURE`. When disabled, all `CMSG_*` below are ignored and `SMSG_FEATURE` reports `enabled = 0`.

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
same bytes, as an offline friend: `online = 0`, `displayName` is the last-logout name stored for the friend, and no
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
| CMSG_INVITE | 0x5EB | C->S | `str target`, `str note` (note max 127 chars). `target` is an email (contains `@`) or an all-digit account id |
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
| 0 | INVITE_SENT | invite accepted for delivery |
| 1 | INVALID_TARGET | no such target, self, or already a friend |
| 2 | THROTTLED | more than 10 invites in the last hour |
| 3 | FRIEND_LIMIT | friend list (or target's pending invites) full |
| 4 | WHISPER_OFFLINE | target offline or hidden (indistinguishable) |
| 5 | WHISPER_SENDER_HIDDEN | sender is hidden from the target and may not whisper |
| 6 | MUTED | sender is muted |
