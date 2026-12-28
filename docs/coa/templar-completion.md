# Templar reconstruction policy — 2026-09-09

This local compatibility implementation addresses 25 findings using 905 client
spell records and 647 archived changelog entries. It does not claim official
Ascension backend parity. See the [release history](local-release-state.md) for
later integration.

## Evidence and boundaries

The current client description and acquisition identity take precedence over obsolete helper text.
The recovered June 11, 2026 changelog (68908) makes Fervent Castigation prepare Retribution for the
next chain. The August 6 entry (70187) makes Argent Blade trigger Scourgebane without extending the
chain. Current identity 92111 is accepted alongside legacy 520007, with duplicate identity suppression.
Existing seven-rank Reckoning Energy and the five-root exclusive Libram group 1128 are retained.

The nine main Librams and Silverhand are MAGIC in the recovered DBC. Sanctify/Eonar need positive
magic FINISH events, not only melee events. The earlier SQL41 proposal was outside the updater and
its script lacked a loader call. Pending SQL04 now supplies complete entries and exact bindings.
Sanctify grants 20-second haste; Eonar grants its 15-second damage/healing buff. Silverhand requires
the Scourgebane identity for Eonar. These temporary bonuses do not join the main-Libram exclusion group.

## Oaths and selected casts

Completed player casts of Lunge, Cleave, Condemn and Vindication/Divine Fury grant the corresponding
Oath. The chain (`704576`) caps at ten stacks and keeps its fixed duration window (15-second base, +5 s
from Deep Meditation `300522`, +20% from Oath Flow `705283`, and +3 s per Titanstrike `806521`/`806834`/`806835`
cast below 35% health); for Zealot and Crusader (without `Keeping the Oath`), subsequent Follow Up grants
preserve `Oath Chain`'s remaining duration and keep held Oaths aligned via `SyncOaths` ([ADR 1537](../adr/1537-templar-oath-chain-fixed-duration-without-grant-refresh.md), superseding the refresh-on-grant clause of [ADR 1536](../adr/1536-templar-oath-breaker-additive-modifiers-and-independent-oath-stacking.md)).
For Oathkeeper (under `Keeping the Oath` `92109`/`803149`), grants 1 through 10 refresh `Oath Chain` to
at least its max duration and sync held Oaths; once `Oath Chain` reaches 10 combined stacks, `GrantOath`
stops granting further Oaths and stops refreshing `Oath Chain` until it expires
([ADR 1714](../adr/1714-templar-oathkeeper-oath-chain-refresh-and-ten-stack-cap.md), owner ruling of
2026-12-19).
Without `Keeping the Oath`, every Oath kind stacks independently up to its own `Spell.dbc` `StackAmount` (10 for Lunge, Cleave,
Condemn and Retribution; 11 for Vindication) even when total combined Oaths exceed ten (#4152). The earlier
one-kind limit, raised to two by legacy passive 707755, is gone: no player can acquire 707755, so everyone
was capped at one kind and Condemn removed Lunge's Oath. The current texts treat Oaths as a set — Breakers
consume "your Oaths" and Flaming Blade gains the Oaths of each Follow Up in the chain — and only Graceful
Fighter's stale aura tooltip still reads "up to 2 Oaths".

Damage-bearing Oath effects (`804903`'s hidden companion `805136`, `804904` e0+e2, `804922`/`804924`/`805332` e2) and Righteous Upheaval's Zealotry
stacks (`807764`) sum additively inside Templar's aggregated Oath Breaker `SPELLMOD_DAMAGE` modifiers
([ADR 1536](../adr/1536-templar-oath-breaker-additive-modifiers-and-independent-oath-stacking.md),
[ADR 1712](../adr/1712-templar-oathkeeper-live-parity.md)), instead of
multiplying across distinct Oaths and `807764` in stock `Player::ApplySpellMod`.

Breakers consume the chain unless Keeping the Oath is active. Chain expiry clears the Oaths and the
Zealotry contribution to Upheaval. Aggramar refreshes owned Blade of Faith at ten chain stacks.
Tempest snapshots all five damage-bearing Oath types before consumption (`804903` via `805136`,
`804904`, `804922`, `804924`, and `805332`), including 30% per stack (+36% per stack for `805136`
under Combat Training `706320`); Cleave's utility Oath also retains its additional-target effect.
Blade of Faith's ticks gain each held Lunge and
Retribution Oath's own 30% per stack, additive; Condemn and Vindication reach them through aura 271 and Holy
Cleave's Oath through its flat periodic modifier
([ADR 1010](../adr/1010-blade-of-faith-ticks-gain-the-oaths-own-thirty-percent-per-stack.md)). Fervent Castigation
and Scarlet Secrets produce Retribution according to their separate next-chain/every-second-Argent rules.

The existing three-icon client artwork is retained as distinct Oath icons. Each icon displays its
current stack count, with a separate chain count out of ten. Replaced/removed Oaths are cleared on
each aura update, and the full-chain glow uses ten stacks. This is a tested Lua controller, not a
rendered in-game acceptance result. Its candidate also includes the pending Necromancer Life Force UI.

Tome resets Barrier/Circle cooldowns, supplies a maximum-health shield and grants one finite bonus for
each next cast. Circle receives an immediate first tick while retaining its normal lifetime and interval.
Selected buffs carry generations so completing an older cast cannot consume a newer refresh.
Warrior of Dawn retains its recovered 50% Energy reduction. Scarlet Training and Divine Fury supply
finite temporary replacements that revert on use or expiry. High General is granted at five Scarlet
Champion stacks; its selected Chastise consumes only the stacks captured for that cast.

## Damage, healing and protection

Keeping the Oath absorbs 40% of remaining direct damage into an eight-second debt pool. Periodic damage,
self damage and a duplicate legacy identity are excluded. Adding debt preserves the next scheduled tick.
Ticks use rounded-up remaining debt divided by remaining ticks, conserve the full amount, retain native
`SPELL_AURA_PERIODIC_DAMAGE` to emit `SendPeriodicAuraLog`, pass through `CalcAbsorbResist` so player and
healer absorb shields absorb stagger ticks (including breaking Staffguard for Armor of Faith), and do not
apply a second armor/resistance/Tenacity pass ([ADR 1712](../adr/1712-templar-oathkeeper-live-parity.md)).
Holy Books removes 70%; Sacred Oath removes one tick's share;
the selected Tome Barrier removes the full debt. The debt amount is stored in the aura for persistence.

Actual damage/healing events drive Deliverance, Retribution, Uther, Sacred Defense, Zealotry, Scourgebane,
Chakras, Libram helpers, Scarlet Champion, Parry Dance and the other explicitly routed talents. Misses,
zero effective healing (except Disciplined Blows `680397` and Binding Scripture `801457`, which also trigger
on pure overheals per [ADR 1712](../adr/1712-templar-oathkeeper-live-parity.md), while Untainted `705298`
keeps its effective-self-heal requirement) and foreign ownership are filtered as appropriate. Helper recursion is bounded.
Libram of Consecration adds its Holy damage to every damaging, non-periodic ability hit and to every Zealotry hit,
including Zealotry cast from another Templar event, with no internal cooldown; auto attacks never trigger it
([ADR 1011](../adr/1011-zealotry-hits-proc-libram-of-consecration.md)).
Downfall/Redemption explicitly leech actual helper damage as well as primary damage, preserving any outer
proc guard; self damage cannot leech. Redemption begins only when Downfall expires naturally.

One With the Light triggers Zealotry and reduces the named Libram/Force/Testament cooldowns on a Breaker.
Eternal Blessing's damage reduces Libram cooldowns once per cast when its talent is selected. Condemn
spread preserves the owner's rank, stack count, remaining duration, amount and next periodic tick.
Crusader's Brand reacts to direct damage by the marked unit, keeps native tracking, prevents fleeing,
caps running speed at normal and rejects mounting. Its retaliation uses the Templar as damage owner.
"Fleeing" is a creature's low-health flee for assistance (`SPELL_AURA_PREVENTS_FLEEING`); fear still applies.

Tenacity reduces physical damage by 30% in PvE and 15% against players or their controlled units.
Battlepriest reduces magic damage by 20% only above 80% or below 20% health. Hope counts live owned
copies within the recovered 15-yard radius: 10% damage reduction per copy, plus 5% with Spiritual Abdicator.
Light Ward uses 10% dodge rating. Fortified Body uses the described 6% health. Untainted keeps its base
flat reduction and adds the described Stamina term.

Explicit local choices where the recovered description omits a coefficient:

- Staffguard: 125 + 30% Stamina + 25% combined raw dodge/parry rating.
- Mending Ward: consumes all held stacks into a single `806352` heal scaled by stack count using `806353` `EFFECT_0`'s base (`395`) + 25% Stamina + 25% raw parry rating per consumed stack ([ADR 1712](../adr/1712-templar-oathkeeper-live-parity.md)).
- Improved Benediction: Agility + Stamina armor for 15 seconds, gated to the talent at LAUNCH_TARGET.
- Interdict's additional target: one valid nearby enemy within eight yards and line of sight.
- Hope copies: owner level, half maximum health and half weapon damage, owner armor and attack speed.

Choices behind the 2026-09-17 audit fixes, where the shutdown tooltip names more than the client data delivers:

- Templar's Might adds Blade of Faith to Condemn's damage-from-caster mask; One-Punch Man adds Righteous Tempest's
  damage helpers and a matching 20% periodic modifier for Blade of Faith. Oath: Retribution stays outside Combat
  Training, as its client mask excludes it.
- Norgannon's Wrath's blast takes Chastise's family bit ("scales with modifiers to Chastise"), debuffs every enemy
  it hits and ignores absorbs and resistances (tooltip, and the client SpellCustomAttr bit shared with Dragon's
  Wrath). A missed primary hit roll still cancels the blast.
- Devotion of Khaz'goroth refunds 0.5 sec on Libram of Consecration (`560097` `EFFECT_0`) and 2.0 sec on Libram of
  Fervor, Grace, Zeal and Tenacity (`560097` `EFFECT_1`) per owner ruling of 2026-12-18 (live logs override the
  tooltip; [ADR 1711](../adr/1711-templar-zealot-live-parity-procs-divine-fury-heavens-finest-devotion.md),
  superseding the 2026-09-17 0.5 sec uniform choice). Aggramar's Rage's crit is a Holy-school crit chance aura (tooltip "Holy critical
  strike chance", owner ruling of 2026-11-10), so every Holy ability gains it, melee or magic, and Physical abilities
  such as Blade of Faith do not; the 2026-01-07 changelog's extra Chastise damage has no shutdown data and is not
  implemented.
- Fury of Aggramar also doubles Libram of Consecration's extra jump targets through the client data; no tooltip or
  changelog confirms that, and it is left unchanged.

Owner rulings of 2026-11-10 ([ADR 0104](../adr/0104-templar-owner-rulings-of-2026-11-10.md)). Where two places in
the game disagree, the ruling governs the server data, scripts, conformance class file, scenarios and these docs:

- A coefficient follows the text of the spell the player learns or casts, never a triggered spell's own description
  or a buff tooltip. Righteous Tempest's ticks add 30% of spell power (spellbook, not the tick spells' 15%).
  Scourgebane adds 25% of attack power and 25% of Holy spell power (its passive and Argent Blade, not the strike's
  15% of attack power "over $d"). Chakra of Light heals for the talent rank's base plus 35% of healing power (talent,
  not the heal's 1 + 14% spell power + 8% attack power). Force of Golganneth deals Holy damage with 25% of attack
  power and 25% of Holy spell power (spellbook, not the buff tooltip's Physical damage with 40% of attack power).
- High General's Chastise deals the tooltip's `$s1`% (100%) increased direct damage and always crits.
- Patience lengthens Interdict's silence by 2 sec and its cooldown by 5 sec, as its tooltip says ("Increases"),
  against the sign of `Spell.dbc` effect 1 (-5001): the load contract rewrites that effect's points to +5000 ms.
- Righteous Tempest's tick spells (805410, 570200 to 570205) have no rows in `AscensionSpellProgressionData.h`;
  conformance reads their rank chain from the cast ranks' `EffectTriggerSpell`
  ([ADR 0094](../adr/0094-conformance-triggered-rank-chains-come-from-the-dbc.md)).
- Readings kept as the server applies them: Devotion of Khaz'goroth's "Does not stack with similar effects" is the
  strongest of the same-type party haste auras of spell group 2000182; Crusader's Presence's is the engine's
  strongest mounted-speed bonus; Faith Guard's "High Threat" doubles Faith's damage threat and keeps its flat +100;
  Sacred Swing opens after a dodge or parry only, not after a hit, miss or block; Improved Benediction's armor stays
  Agility + Stamina.
- Heaven's Finest hits do not refresh The Finest of Heaven ("Additional applications do not refresh the
  duration.").
- Owner rulings and live-log parity of 2026-12-18
  ([ADR 1711](../adr/1711-templar-zealot-live-parity-procs-divine-fury-heavens-finest-devotion.md)): Oath: Vindication
  (`805332`) also rolls Zealotry on periodic ticks of Condemn and Blade of Faith within melee range; Divine Fury's
  `563270` continues stacking while `563269` is active and casting `500689` removes only `563269`; Deliverance
  (`704116`) copies `500689` crits; Heaven's Finest (`805390`) refreshes its 12 s duration while `806517` stays
  non-refreshing; landed zero-direct-damage casts of Condemn and Blade of Faith trigger `806516` and (for Condemn)
  `804932`, while Libram procs remain direct-damage-only; Blessing of Aggramar (`300502`) refreshes and re-snapshots
  owned Blade of Faith auras in-place (timers, amounts, periodic crit and tick rate) before Oaths clear; Unbroken
  Creed (`807648`) continues to consume stacks on Oath Breaker and Divine Fury casts.
- Oathkeeper live-log parity of 2026-12-19
  ([ADR 1712](../adr/1712-templar-oathkeeper-live-parity.md)): Oath: Holy Cleave (`804903`) contributes its hidden
  companion `805136` (+30%/stack, +36%/stack with Combat Training `706320`) additively to Oath Breakers and
  Righteous Tempest snapshots (`#16041`, while Blade of Faith stays on ADR 1010's +25 flat modifier); Oathkeeper
  (`803237`) stagger ticks stay `SPELL_AURA_PERIODIC_DAMAGE`, pass through `CalcAbsorbResist` (so Staffguard,
  Tome of Light, and healer shields absorb them and Staffguard breaks trigger Armor of Faith), and emit
  `SendPeriodicAuraLog`; Disciplined Blows (`680397`) and Binding Scripture (`801457`) trigger on landed healing
  including pure overheals (`#15584`), while Untainted (`705298`) stays effective-heal-only; Mending Ward
  (`806353` -> `806352`) consumes all stacks into one combined heal using `806353` `EFFECT_0`'s base (`395`).
- Owner ruling of 2026-12-19
  ([ADR 1714](../adr/1714-templar-oathkeeper-oath-chain-refresh-and-ten-stack-cap.md)): intentional divergence
  from Ascension live parity for Oathkeeper only (under `Keeping the Oath` `92109`/`803149`). `Oath Chain`
  (`704576`) refreshes to `std::max(remaining, chain->GetMaxDuration())` on Oath grants 1 through 10 combined
  and locks at 10 stacks without granting further Oaths or refreshing its timer until expiry. Zealot and
  Crusader retain ADR 1536 and ADR 1537 unchanged.
- Owner ruling of 2026-11-11 ([ADR 0130](../adr/0130-a-scourgebane-strike-never-triggers-scourgebane.md)), replacing
  the eight-strike chain cap of 2026-11-10: a Scourgebane strike never triggers Scourgebane again; the chance is 20%
  per direct-damage event, weapon hits and direct-damage abilities alike, and a strike never chains
  ([ADR 0301](../adr/0301-scourgebane-rolls-on-every-direct-damage-event.md)). Regression
  `templar-scourgebane-strike-never-retriggers`.
- Texts only the client shows that state a losing option are restated through `coa_client_spell_description`
  ([ADR 0105](../adr/0105-templar-client-texts-restated-from-the-server.md),
  `rev_20261110_02_templar_client_texts.sql`, regression `templar-ruling-client-texts`): the tick spells' and
  Scourgebane strike's descriptions, Chakra of Light's heal (the held talent rank's base through `$?s803844`), and the
  Force of Golganneth and Righteous Tempest buff tooltips. That the client renders them is still to be checked in the
  lab client.

The 113 coefficient slots preserve normal weapon contributions while adding separately authored terms
once. The recovered parent values override stale Scourgebane/Tempest/Chakra helpers. Copied-result helpers
do not gain a second caster coefficient, crit, target modifier or armor pass. Exact SQL bonus suppression
rows accompany these source paths. Additional-target bases are corrected, and Consecration ranks gain
one through four jumps beyond the primary target. Changed target selectors rebuild their explicit masks.

Argent Blade's flat value and its attack/spell power terms are added after its 215% weapon damage, as its
tooltip says ("plus"), instead of being multiplied by it
([ADR 0010](../adr/0010-argent-blade-flat-bonus-after-weapon-percent.md)).

Sacred Resistance applies its native 15% armor buff once per completed, non-triggered Reckoning cast,
including every rank. Armor of Faith triggers only when the caster's Staffguard shield is exhausted
by damage; expiry, cancellation and dispelling a shield with capacity remaining do not trigger it.
Its native area damage and threat retain the authored 20% AP and 50% Holy spell-power coefficients
through pending `rev_20260913_02_templar_passives.sql`. The regression at
`apps/coa-tests/templar_passives/run.py` reuses the workspace completion fixture in a temporary directory.

## Summons, movement and installation

Testament of Hope retains the native two-creature summon effect and 20-second lifetime. GUID-owned AI
uses the native clone-caster appearance/equipment aura, follows the owner and fights valid targets.
Display 775 is the verified classic fallback before the clone aura. Divine Charge uses existing display
14584, a finite aura-owned mount, and scoped cast permission while that exact mount is active. Allies
provide the trample center; the Templar remains its damage owner. The trample reaches enemies within Divine
Trample's own DBC radius (3 yd, combat reaches added), per the owner's 2026-11-10 ruling. Aura removal cleans
up the mount even if its original caster is gone. The copied appearance and movement still need gameplay acceptance.

Install only after an explicit build request. Use matching source, pending world SQL04 and the combined
client candidate, preserving the pending Necromancer SQL03 and its source. SQL04 has 86 exact bindings,
30 combat proc entries, two FINISH proc entries and one guarded Hope creature/model definition. Existing
SQL and installed DBCs are immutable. Reject a conflicting entry 50250/model row before installation;
guarded inserts deliberately do not overwrite it. No Templar DBC addition is required.

The shared core changes are limited to Brand's run-speed/mount restriction and Divine Charge's cast
permission. The source includes all earlier installed class packages. No server configuration, link,
SQL application, live archive replacement, restart, cache reset, player-data change or Git publication
was performed for this package. Linked build, runtime registration and gameplay remain separate checks.
