# 1714. Templar Oathkeeper Oath Chain refresh and 10-stack cap

- Status: accepted (owner ruling of 2026-12-19; carves out Oathkeeper under `Keeping the Oath` `92109`/`803149` from ADR 1536 and ADR 1537)
- Date: 2026-12-19

## Context

Archived live Ascension combat logs (`~/Projects/coa-log-history`, 262 post-2026-08-07 Oathkeeper windows without `Titanstrike`) confirm that `Oath Chain` (`704576`) ran on a fixed non-refreshing timer on Ascension live (`p10 = 19.99 s`, median `20.12 s`, `max = 20.49 s`), with median 4–5 stacks reached and 10 stacks reached in only 4 of 262 windows (1.5%). On this basis, PR `#14921` (ADR 1536) removed the global 10-grant cap and PR `#14973` (ADR 1537) removed per-grant refresh for all Templar specs.

Repeated Oathkeeper player feedback (`#15076`, `#15815`, `#16027`, and a 2026-12-19 report) noted that weaving `Sacred Swing` (`705293`) into a tank rotation under a fixed 20 s timer makes building high Oath combos feel clunky. On 2026-12-19, the owner ruled to adopt the 10-combined-stack refresh-then-lock model specifically for Oathkeeper (`Keeping the Oath` `92109` or legacy twin `803149`), aligning Oathkeeper with `Oath Chain` (`704576`)'s tooltip wording (*"Once 10 stacks are reached you are unable to build more Oaths"*) while keeping Zealot and Crusader on Ascension live parity (ADR 1536 and ADR 1537).

## Decision

- In `AscensionTemplar::GrantOath` (`src/server/coa/AscensionTemplar.cpp`), check `bool const keepingOath = player->HasAura(92109) || player->HasAura(803149);`.
- When `keepingOath` is true:
  - If `Oath Chain` (`704576`) is already active with `GetStackAmount() >= 10`, return immediately without granting the new Oath or refreshing `Oath Chain`.
  - Otherwise (stacks 1 through 10 combined), grant the Oath and `704576`, then set `704576`'s duration to `std::max(remaining, chain->GetMaxDuration())` (preserving any extra time already added beyond max duration, such as `Titanstrike` extensions) and call `SyncOaths(player)`.
- When `keepingOath` is false (Zealot and Crusader), retain the exact ADR 1536 / ADR 1537 behavior unchanged: independent per-Oath stacking up to each Oath's DBC `StackAmount`, preserving `704576`'s remaining duration across Follow Up grants.

## Consequences

- Oathkeeper tanks smoothly build up to 10 combined Oaths with `Oath Chain` refreshing to its max duration (15 s base, 20 s with `Deep Meditation` `300522`) on each stack 1 through 10; once 10 stacks are reached, the timer locks and no further Oaths can be generated until it expires.
- This is an intentional owner-ruled divergence from Ascension live parity for Oathkeeper only; Zealot and Crusader remain unchanged.
- Modified `src/server/coa/AscensionTemplar.cpp`, updated `docs/coa/templar-completion.md`, and added `apps/coa-gameplay-test/scenarios/templar-oathkeeper-oath-chain-refresh-and-cap.json`.
- Zero SQL or shared core engine changes; Rule 14.5 conformance scope is advisory Templar-only.
