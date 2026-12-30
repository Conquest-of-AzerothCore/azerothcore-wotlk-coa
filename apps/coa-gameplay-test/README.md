# CoA gameplay tests

Execute repeatable scenarios inside a real worldserver, using its loaded DBCs, SQL, scripts, maps and updates.
The runtime component is `src/server/coa/CoAGameplayTest.cpp`; it is disabled by default. Scenarios are verified
through the gameplay stage of [`tools/verify_all.py`](../../docs/coa/verification.md), which runs them with
`batch.py` in queue mode, by default up to 15 at once in one worldserver on a
[simulated clock](../../docs/coa/verification.md#accelerated-single-server-mode); this directory's runners are its
implementation. `--gameplay-jobs N` (`batch.py --jobs N`, default 1) runs N simulated-clock worldservers, each with
its own world-cache slot, port and auth/characters schemas, and runs each exclusive case alone on one of them. Each
server needed about 7,700 MySQL prepared statements and up to 5.1 GB RSS on one workstation (measured 2026-10-25
with the default 16 character database workers; not a guarantee), and a world copy on first use. A stock MySQL
(`max_prepared_stmt_count` 16382) with no other client therefore fits two, fewer when a running worldserver or
authserver uses it too; raise `max_prepared_stmt_count` or lower `--gameplay-db-workers` for more
([several simulated servers](../../docs/coa/verification.md#several-simulated-servers)).

## Find and verify a mechanic

The searchable catalog derives spell IDs, classes, assertions, metrics and contracts from the scenarios.
`checks.json` binds the existing numerical result checkers to their exact scenario definitions and mode arguments.
Use the [agent DBC viewer](../coa-dbc/README.md#agent-retrieval-coa-dbc-viewer) to inspect source data first.
The [mechanic map](../coa-mechanics/README.md) connects spells and quests to ranks/acquisition, expected behavior
and reviewed execution paths. `catalog.py --quest ID` and `workflow.py --quest ID` select quest investigations.

```sh
python apps/coa-gameplay-test/catalog.py --spell 1257670
python apps/coa-gameplay-test/catalog.py --query 'replenishment'
python apps/coa-gameplay-test/workflow.py --spell 1257670
python apps/coa-gameplay-test/catalog.py --check
```

`workflow.py` returns candidate scenarios and an investigation sequence in JSON. It does not infer that a
report is a defect or create a PR. Establish expectations independently, select a metric that observes the
behavior, reproduce it, then classify the result as a defect, already working, an incorrect test or unresolved.
Use the existing issue-to-PR workflow when that scope is requested.

The gameplay stage combines native execution with every registered numerical check for each exact catalog
scenario it runs. Checks requiring companion scenarios (currently the two Rockslide selection cases) add both
cases to the selection automatically. Its `gameplay/verification.json` covers every selected catalog case,
includes executable/scenario/checker identities, and decides the stage's outcome together with each case's
native result. Native failures also produce a failed combined outcome, with required checks marked `blocked`
when their native evidence is unavailable.

For example, the existing Primalist conversion script has two registered modes:

| Scenario | Required checker | Mode argument |
| --- | --- | --- |
| `primalist-everlasting-rage` | `check_primalist_native_conversions.py` | `everlasting` |
| `primalist-king-mountain` | `check_primalist_native_conversions.py` | `king` |

Select the scenario once; there is no separate checker command to remember:

```sh
python -B tools/verify_all.py --stages build,gameplay --scenario primalist-everlasting-rage
```

A scenario file that differs from its catalog definition is exploratory: pass its path to `--scenario`. It runs
natively only, is reported separately and never produces a combined pass, but it must pass for the stage to pass.
A selection of exploratory files only ends `INCOMPLETE` (an `unavailable` gameplay stage) even when they pass.
Native success alone cannot pass a failed, missing or timed-out required numerical check.

`run.py run` is the single-scenario runner behind the stage's isolated reruns and the Docker service. It runs a
catalog scenario and its companions in their own worldservers and writes `verification.json` in the first
case's result directory; `NATIVE STAGE COMPLETE` is intermediate progress and only `VERIFICATION PASSED` means
the combined checks passed. Its `--native-only` option is the exploratory equivalent.

For new spell or quest regressions, save the reusable definition under `scenarios/`. Express direct assertions
in that definition and add any extra numerical checker to `checks.json`, listing scenario IDs in its expected
argument order, followed by mode arguments in `args`. Shared checks can list multiple scenarios; the runner
selects their companions transitively. Registry validation runs before native execution and in CI, and rejects
missing files, duplicate bindings and any `check_*.py` script left unregistered. Scenarios with no extra checker
still receive combined verification of native completion, assertions and cleanup.

Recheck recorded result bundles without starting a server:

```sh
python apps/coa-gameplay-test/verification.py .cache/verify-all/STAMP/gameplay/cases/frostbolt
python apps/coa-gameplay-test/verification.py path/to/rockslide-first path/to/rockslide-highest
```

Rechecks require the exact current scenario definition, its recorded hash, matching native step/run identity,
passing native assertions and cleanup, all companion results, and matching companion executable hashes.
They do not establish that old results cover current source, database, config or client changes. The registry
ensures checkers run; it does not prove every expected mechanic has an adequate scenario or independent contract.

## Prevent recurring mistakes

Run the fast source checks for the working diff, including staged and untracked files, through the `source`
stage:

```sh
python -B tools/verify_all.py --stages source --base HEAD
python -B tools/verify_all.py --stages source --base origin/main
```

`source.log` holds the outcome of `tools/check_source.py`: the selected checks, failures and timings;
`report.json` lists the selected suites and failed commands. `--plan` shows only the command, not the selection.
Without `--base` the stage runs every fast suite but compares with `HEAD`, so committed changes are not
boundary-checked; pass the PR base before a PR (see the
[source comparison base](../../docs/coa/verification.md#source-comparison-base)). SQL boundaries and new
C++/Python comments in CoA-owned code are always checked; changed CoA sources select loader registration
checks; gameplay tooling/scenario changes select scenario validation, combined-verification tests, and
runner/cache ownership and cleanup tests. Reviewed execution-path changes also check mechanic-map references.
Documentation-only changes skip these test suites.
CI uses the same selection for pull requests and retains the repository publication checks. Main-branch and
manual runs perform a full audit; SQL-boundary exceptions are reviewed on the pull request. The existing compiled
client-compatibility harness runs in CI only for relevant changes or a full audit; locally the `harness` stage
runs it. The source stage never builds or starts a server.

CoA-owned code uses names, structure and tests to express intent. The comment check covers
`src/server/coa/`, `apps/coa-tests/`, `apps/coa-bugreport/`, `apps/coa-dbc/`, `apps/coa-gameplay-test/`,
`apps/coa-mechanics/`, `tools/` and `.github/scripts/`. It rejects explanatory comments and docstrings on added lines, while preserving legal
headers, recognized tool directives and native test-generator markers. Strings and runtime CLI help remain data.
Without `--base`, the source stage also checks unchanged C++ and Python files in those directories.
Upstream source, dependencies, SQL and configuration documentation remain outside this check.

The loader check requires each CoA `AddSC_*`, `AddAscension*Scripts` and `AddCoA*Scripts` definition to have
exactly one call from the flat CoA script loader, and each call to have exactly one definition. It ignores comments
and string literals. It does not prove SQL bindings, hook reachability, or gameplay behavior; those require data
inspection and behavioral tests. The checker intentionally reports an unsupported conditional loader for review.

For behavior, choose the existing scenario that observes the changed mechanic and select it with
`verify_all.py --scenario <id>`:

- **Duplicated calculations:** `bloodmage-dominion-of-blood-vampiric-fang` compares healing with the same cast's
  damage; doubled healing fails the ratio. `ascension-replenishment` checks exact amounts for different recipient
  pools. For a new coefficient change, vary AP/RAP/SP independently and check the final affected hit or tick.
- **Wrong ownership:** `primalist-sharpened-claws` includes a wrong-caster pet control;
  `wisdomball-dungeon-quests` checks the interacting player's quest state without changing the summoner's state.
- **Rank replacement:** `pyromancer-fix-4104-ascension-rank-supersede` and `runemaster-tattoo-rank-supersede`
  verify that a superseded rank cannot apply its aura, the current rank can, and the lower aura stays absent
  while the higher aura is active. A stat-stacking change also
  needs its effective stat/damage assertion; checking only the learned spell list is insufficient.
- **Cleanup:** `primalist-protectors-hand` verifies armor returns after removing all sources;
  `primalist-sharpened-claws` covers expiry and unlearning. Runner/cache tests separately cover database ownership,
  collisions, leases, failed audits and unstopped processes; infrastructure cleanup is part of combined verification.
- **Damage-based healing:** `reaper-siphon-anima` confirms a Reaper hit on a separate target and checks the
  resulting health gain against the five-percent Siphon Anima aura.
- **Chance-limited procs:** `reaper-beyond-death-reliquary` counts the ordinary Soul Bolts and the additional
  helper casts and damage hits across 90 trials. Its 8% chance still leaves about a 0.055% chance of no proc.

Keep expectations independent of implementation. Use distinguishable players/stats, positive and negative
controls, and bounded final values; a broad “damage increased” assertion can miss double scaling. The fast tests
inject doubled amounts, wrong-recipient values and retained auras into synthetic recorded results to prove those
errors cannot pass verification. These checks validate the verifier, not current worldserver behavior. Source
patterns cannot reliably establish these gameplay rules, and passing source checks is never a gameplay pass.

## Run

Python 3.11+, MySQL 8 client tools, a local MySQL server and a worldserver built with the runtime component
are required. `tools/verify_all.py` finds them through `conf/verify-all.json` or auto-detection and builds the
worldserver in its `build` stage; see its [setup](../../docs/coa/verification.md#setup). Docker installations
on Linux can use the [Compose test service](#linux-docker), which provides all of them.
Adding the new source requires CMake
reconfiguration before building; running an older binary will fail the readiness check.
The CoA server component requires Boost.PropertyTree headers. Component-based vcpkg installations need
`boost-property-tree` for the same triplet as the existing Boost libraries. CMake checks this dependency.

Validate a definition while writing it, then verify it:

```sh
python apps/coa-gameplay-test/run.py validate apps/coa-gameplay-test/scenarios/frostbolt.json
python -B tools/verify_all.py --stages build,gameplay --scenario frostbolt
```

`run.py validate` checks the definition without starting a server; it is not an execution result.

Every worldserver gets fresh `coa_test_<id>_auth` and `coa_test_<id>_characters` schemas: one pair per
queue-mode server, shared by its cases, and one per single-scenario run. Each case creates and deletes its
own accounts and characters. A world-cache slot creates a reusable `coa_test_<cache-id>_world` copy on its
first run, then reuses that world database.
The copies include world data, auth/character schemas, RBAC, realm definitions, active arena season and
migration metadata.
Existing accounts and characters are not copied. The MySQL user needs read access to the sources and permission
to create/import/drop the test schemas. Sources must be local. No authserver or game client is needed.
The copies omit MySQL triggers, routines and scheduled events.

The copy runs inside MySQL: each source table is recreated from its `SHOW CREATE TABLE` definition, so keys,
foreign keys, checks, table options and the `AUTO_INCREMENT` counter match the source, and its rows are copied with
`INSERT ... SELECT` at READ-COMMITTED, which reads the source without locking its rows. Tables are copied largest
first over `--copy-workers` MySQL connections (1-32, default `min(8, CPU count)`; `gameplay_copy_workers` in
`conf/verify-all.json`); 1 copies one table at a time. The same setting, capped at 8, sets how many
connections checksum the world schema. The limit is per server: a batch whose servers prepare at once
(`--jobs` above 1) opens up to `--copy-workers` times the number of those servers. Each table is read in its own
statement, so unlike a single-transaction dump the copy is not one snapshot of the source; the world cache checks
the source again after copying, and other source changes during a copy are not detected. When a source schema has
views, triggers, routines or events, or the server uses statement-based binary logging, that schema is copied with
`mysqldump | mysql` instead and the run log says why. A failed copy stops the remaining tables and drops the
partial schema; a partial world cache is never marked ready.

If the normal server account cannot create schemas, set `database_client_config` in `conf/verify-all.json`
(the runners' `--database-client-config`). The existing MySQL `[client]` file must provide `host`, `port`,
`user` and `password`, with the same host/port as all source connections. Its credentials are used for
cloning, the isolated server and cleanup. For the local Repack, this file is
`C:/Ascension/CoA-Repack/mysql/admin-client.ini`. Credentials stay in temporary config files, never command
arguments or reports; no grants or existing accounts are changed.

The generated config binds the test worldserver to loopback on an unused port, uses a private log directory,
disables map worker threads and points all three database connections to isolated schemas. It keeps one
asynchronous login and character database worker at the MySQL server's default transaction isolation, except
on the simulated-clock worldserver, whose character database uses `batch.py --character-db-workers` workers
(default 16) at READ-COMMITTED; see [Character database](../../docs/coa/verification.md#character-database). These
database settings are harness controls too. Its `TempDir` is
the runner's private temporary directory, so the SQL updater's password file is neither shared between
concurrent test servers nor left in the system temporary directory. Source SQL updates
run normally against the copies. Source configuration and the installed server are not changed. Relative
`DataDir` is resolved against the binary's directory; use an absolute path when that differs from your setup.
Module `.conf` files beside the source config (in `modules/`) are copied into the directory the worldserver
reads module configs from, then removed at the end; the gameplay stage copies them once for all its servers.
Use `modules_config_dir` (`--modules-config-dir`) for a different source location.
On Windows that directory is `configs/modules/` relative to the working directory (the test directory), the
default. Elsewhere the worldserver reads `CONF_DIR/modules/`, fixed at build time, so `server_modules_dir`
(`--server-modules-dir`) is required; `verify_all.py` defaults it to `<CONF_DIR>/modules`. Use a directory
without module `.conf` files of its own, as in an isolated test installation. Existing files there are never
replaced, and additional `.conf` files are rejected so they cannot change the test settings. Copied file hashes
appear in the summary. Module configs cannot override database isolation or harness controls.

Source settings follow the server's precedence: an `AC_*` environment variable (for example `AC_DATA_DIR`)
replaces the value in the source config. The test worldserver inherits the runner's environment except
variables that would replace generated harness values, such as `AC_UPDATES_ENABLE_DATABASES` or
`AC_LOGIN_DATABASE_INFO`, so the generated config always controls isolation, logging and updates. A single-mode
run of a scenario with an `hour` sets `TZ` to a fixed offset that puts local time at the start of that hour, and
its `summary.json` records it as `timezone`.

In single mode the runtime logs out its test players and shuts down when the scenario ends. In queue mode it
tears each case down, deletes the case's accounts and waits for the next case until the runner sends a stop case
([queue-mode semantics](../../docs/coa/verification.md#gameplay-queue-mode)). The runner waits for process
exit before dropping the auth/character schemas, auditing the cached world and removing generated credentials.
Credentials are written only to mode-600 option files and a generated `worldserver.conf` in a private temporary
directory of the runner, never under the result directory; the directory is removed when the run ends.
Startup, scenario, shutdown and copy operations have timeouts. An interrupted run (Ctrl+C, or SIGTERM as sent by `docker stop`/`compose stop`)
performs the same cleanup. A hard termination or cleanup failure can leave schemas and a cache lease behind.
Inspect `summary.json` and the lease before removing any leftovers.

## Reusing the world database

Reuse is the default. Each case still gets fresh accounts/characters, so inventory, talents, quests and other
character state cannot carry over. The cache saves the full world import on later runs.
Single-scenario metadata lives under `.cache/coa-gameplay-tests/world-cache/`; `--world-cache-dir` selects a
different directory. The gameplay stage gives each worker its own slot under
`.cache/coa-gameplay-tests/world-cache/slots/` (`batch.py --world-cache-root`), used by that worker's servers
and isolated reruns.
Each directory contains ownership metadata and an exclusive lease, not credentials or SQL dumps.

`verify_all.py` passes either option to its gameplay stage (and the runners `run.py run` and `batch.py` accept
them directly):

- `--refresh-world`: replace the owned world copy before running, then retain it if the scenario leaves it clean.
- `--fresh-databases`: bypass the cache, copy all three schemas and drop them after the run, for a completely
  fresh database baseline. It also works with older harness binaries.

The runner checks source table contents and definitions, repository SQL files under `data/sql/updates`,
`data/sql/custom` and `modules`, the source/main module configs and inherited `AC_*` settings. Changes refresh
the cache automatically. Environment values enter only the fingerprint, never the cache metadata as plain text.
Source SQL stored elsewhere needs an explicit `--refresh-world`. C++ edits and a new binary alone do not force
a full copy. Cache ownership also includes the MySQL server identity, host, port and source world schema.

Startup migrations run before the native startup barrier. The runner records the world state at that barrier,
then releases character loading and scenario actions. After shutdown it compares the world again. Persistent
world writes, including console edits, discard that copy. A failed gameplay assertion can still leave a clean,
reusable world. Auth/character databases are always discarded after the owned server stops.

Content checks use MySQL `CHECKSUM TABLE ... EXTENDED` and table definitions. They still scan the data and can
briefly block writes to a table while it is read; reuse skips copying/importing rather than all database work.
Checksums can collide, so reuse is a regression-testing optimization, not a proof of byte-for-byte equality.
See the [MySQL checksum documentation](https://dev.mysql.com/doc/refman/8.4/en/checksum-table.html).
World views, stored triggers/routines/events or unavailable checksums require `--fresh-databases`.
Avoid changing source data during a run.

Only one run can lease a given cache. A second run fails before using it; `--fresh-databases` allows an independent
concurrent run. A hard interruption or an unkillable server keeps the lease blocked. Check the lease's runner PID
and result directory and verify that its worldserver has exited before recovering it; never delete a lease to
override a running test. Refresh does not bypass a lease or an ownership mismatch.

`summary.json` records `world_cache.mode` (`created`, `reused`, `refreshed` or `fresh`), the retained world schema,
invalidation reason, and preparation/server/total seconds. A retained world with `retained: true` is intentional.
Generated credential and module configuration files are removed on every normal cleanup.

The gameplay stage writes each catalog case's queue-mode or accelerated attempt under `gameplay/cases/<id>/` of
its output. Explicit `--gameplay-real-pace-rerun` diagnostics are under `gameplay/real-pace/<id>/`; an isolated
rerun is under `gameplay/isolated/<id>/`; `cases.<id>.directory` in `gameplay/gameplay.json` names the bundle
that decided the verdict. Each exploratory scenario file gets a bundle under `gameplay/exploratory/<key>/`
and each server's logs
are under `gameplay/servers/`. Normal verification runs accelerated only; repair fast failures before accepting
a batch. A single-scenario run writes its bundle to `.cache/coa-gameplay-tests/<run-id>/`
by default. The [verification guide](../../docs/coa/verification.md#results-and-exit-codes) lists the batch
files.

- `scenario.json`: exact scenario used.
- `worldserver.log`: process output, including startup and script errors (in the server directory for a batch).
- `result.json`: server version, actual values and step outcomes.
  Failed cases include `failure_actors` with native positions, combat targets and controlled-unit movement.
  Fixture teardown removes descendants of cloned creatures before their private phase is reused.
- `summary.json`: native-stage result, binary/scenario SHA-256 and any cleanup failure
  (`cleanup_failed`: a list of `{"schema", "error"}` entries; dropping a schema may take up to 600 s).
- `verification.json`: combined native and registered numerical verification for catalog scenarios (one file
  for the whole selection in a batch).

A passing outcome requires every expected assertion and step to complete, matching run identity, a clean server
exit, successful cleanup/cache audit and every registered numerical check. A submitted cast alone is never a pass.
Numeric fields in the server's property-tree JSON are strings; the Python runner converts and rechecks assertion values.

### Linux (Docker)

This service runs the single-scenario runner inside the worldserver image, for Docker installations without
the local build and MySQL client tools that `verify_all.py` uses. It is the one execution route outside
`verify_all.py`: agents use it only when the user asks for it. Its results are not part of a `verify_all.py`
report; report them as single-scenario evidence.

`docker/compose.yml` adds the `ac-gameplay-test` service to the root Compose stack. It uses the locally built
worldserver image plus Python and shares the `ac-database` network namespace, so MySQL is reachable on
`127.0.0.1` and the isolation checks are unchanged. The repository is mounted read-only (runner, scenarios and
SQL updates), the live `DOCKER_VOL_ETC` configs are read-only sources, and `DOCKER_AC_ENV_FILE` applies the same
`AC_*` settings as the live worldserver. The service selects the same `acore_auth`, `acore_characters` and
`acore_world` source schemas as the root Compose stack, using `127.0.0.1:3306` inside the shared network namespace.
Its database environment variables override any stale connections in `worldserver.conf` or the environment file.
If another Compose override changes the live schema names, mirror those names in this service's
`AC_*_DATABASE_INFO` variables while retaining the loopback endpoint. Build the worldserver image from the same
checkout first, with CoA and the cache startup barrier; rebuild the test image after it. A mounted
source checkout does not update the compiled server. Prefer rebuilding only the required test targets.

```bash
mkdir -p .cache/coa-gameplay-tests
docker compose -f docker-compose.yml -f apps/coa-gameplay-test/docker/compose.yml --profile tests \
  build ac-gameplay-test
docker compose -f docker-compose.yml -f apps/coa-gameplay-test/docker/compose.yml --profile tests \
  run --rm --no-deps ac-gameplay-test run apps/coa-gameplay-test/scenarios/frostbolt.json
```

Run these commands from the checkout that owns the running stack (matching project name and `.env`), or pass
`--project-name`/`--env-file` explicitly. The example assumes the database is already healthy and configs and game
data have been initialized. `--no-deps` prevents starting or changing dependencies. For `validate <scenario>`,
also use `--no-deps` so Compose does not start MySQL; validation itself does not connect to it. The entrypoint fixes
`--worldserver`, `--config`, `--modules-config-dir`, `--server-modules-dir`, `--mysql`, `--mysqldump`,
`--database-client-config`, `--world-cache-dir` and `--output`; passing any of them after the scenario has no effect.
The results mount also stores persistent cache metadata at `/results/world-cache`, corresponding to
`.cache/coa-gameplay-tests/world-cache/` on the host. The default reuse, `--refresh-world` and `--fresh-databases`
options have the same behavior as direct invocation. A clean retained world schema is intentional; only fresh
mode drops all three schemas after each run. Cache lease PIDs and result paths refer to the container; verify the
owning container has stopped before recovering a lease.

The service connects as MySQL `root` with `DOCKER_DB_ROOT_PASSWORD` (it must not contain `"`, `;`, or a carriage
return/line feed; the runner rejects such characters before connecting). Credentials are written only to
mode-600 files in a private temporary directory inside the disposable container, never to the result
directory. The runner removes its generated files during cleanup; the entrypoint's admin file disappears when
the disposable container is removed (`--rm`). SIGTERM from `docker stop`/`compose stop` triggers cleanup,
including the world audit; allow enough time for database checks (individual checksums can take five minutes).
The service allows 15 minutes; for a manual stop use `docker stop -t 900 <container>`. A hard termination or
cleanup failure may leave schemas or a lease behind; inspect `summary.json` and the lease. Results appear in
`.cache/coa-gameplay-tests/<UTC timestamp with nanoseconds>/`. The service does not stop the running worldserver.

With matching server sources, game data, source databases and effective config, Docker invokes the same Python
runner and native runtime, including scenario validation, actions, assertions, SQL updates and cleanup. The
skill's experiment design applies, but there is no `report.json` or `gameplay/` tree. Inspect the run directory
instead: `summary.json` for the native result, binary identity, cleanup and `world_cache`; `result.json` for the
step outcomes and actual values; `verification.json` (catalog scenarios only) for combined verification; and
`worldserver.log` for startup and script errors. Only a final `VERIFICATION PASSED` line with a passed
`verification.json` is a pass; a `--native-only` run proves native execution only. This does not validate
client rendering or network login, and a static review alone cannot establish runtime parity between Windows
and Linux binaries.

## Scenario format

A creature fixture accepts `distance` (0–100 yd along `+x` from its owner, default 3) or explicit 2D offsets `dx` and
`dy` (-100–100 yd each, planar distance at most 100 yd, mutually exclusive with `distance`).
A creature fixture accepts `spell_hit_bonus` (0–100 percentage points) for its native spell hit modifier, read by
magic hit rolls (`MagicSpellHitResult`), and `melee_hit_bonus` (0–100) for its native melee hit modifier
(`m_modMeleeHitChance`), which `MeleeSpellMissChance` subtracts for its melee attacks and melee-class spells.
An omitted bonus uses the creature's normal stats. Require the observed hit as well as the configured modifier.
Optional `stationary: true` disables native movement for that fixture using `UNIT_FLAG_DISABLE_MOVE` and stops
its current motion. Other creatures retain their original movement. Use it for a fixed damage target when
wandering or fleeing would invalidate ordinary cast range or facing; it does not change spell hit or proc chance.
Optional `min_level_armor: true` sets that fixture's base armor, after its `level` is applied, to the armor of its
template's lowest level (`creature_classlevelstats` at `minlevel` times the template's armor modifier), read at run
time. A template with a level range otherwise rolls its level at spawn, and its armor with it. Melee damage, mana
and the other level-derived stats still follow the rolled level; health comes from the `health` field. The
conformance generator sets it on every creature fixture ([ADR 0658](../../docs/adr/0658-pin-generated-fixture-armor-to-the-template-minimum.md)).
Optional `face_caster: true` orients the spawned fixture creature toward its `owner` player (`SetOrientation`,
`SetFacingToObject` and home orientation) so front-arc mechanics such as parry are reachable; omitted or `false`
leaves the default spawn orientation unchanged.

Start from [scenarios/frostbolt.json](scenarios/frostbolt.json). Schema version 1 accepts up to eight players,
sixteen creatures and 10,000 sequential steps (sixteen since ADR 1337, twelve since ADR 0221, eight before). Schema
version 2 raises the limits for raid encounters to 25 players and a 20-minute `timeout_ms` maximum, with the same
sixteen creatures and 10,000 steps. Optional `timeout_ms` bounds
setup plus execution (default 90s, maximum 10 minutes under schema 1); execution counts in game time, which the
simulated clock advances past waits. An accelerated run admits up to two hours under either schema for a scenario
file outside the catalog ([ADR 0139](../../docs/adr/0139-accelerated-scenarios-may-run-an-hour-of-game-time.md),
[ADR 1552](../../docs/adr/1552-accelerated-scenarios-may-run-two-hours-of-game-time.md)). Optional
`contract` records the independently established expected behavior. Optional `hour` (0-23) starts the case in that
realm-local hour, for mechanics that read the time of day: the simulated clock, which otherwise starts at 10:00,
jumps ahead to it, and the real clock runs the case in single mode with a fixed `TZ` offset
([realm-local time](../../docs/coa/verification.md#realm-local-time)). Every result records its start as
`realm_local_start`. Optional `creature_scaling: true` enables CoA creature scaling with its built-in multipliers
for that case, whatever the module config says, and restores the configured state when the case ends; the batch
runs such a case exclusively because the setting is process-global. Optional
`dungeon_difficulty: {"heroic": {"health": 150, "physical_damage": 200, "magic_damage": 50, "boss_health": 200, "boss_physical_damage": 150, "boss_magic_damage": 125, "trash_spell_cap": 460}, "mythic": {"health": 150, "apply_to_mythic_plus": true, "boss_spell_health_scaling": true}}` replaces the
`CoA.DungeonDifficulty.{Heroic,Mythic}.*` percentages (`Health`, `PhysicalDamage`, `MagicDamage`, `BossHealth`, `BossPhysicalDamage`, `BossMagicDamage`) and `TrashSpellCap` (`0` = off), and `CoA.DungeonDifficulty.Mythic.BossSpellHealthScaling`, for that case (omitted
percentage fields default to `100`, each `5-1100`, `apply_to_mythic_plus` defaults to `true`) and is likewise run
exclusively. `"maps": {"34": {"health": 150, "physical_damage": 200, "magic_damage": 50, "boss_health": 125, "boss_physical_damage": 300, "boss_magic_damage": 25}}` inside `heroic` or `mythic`
replaces the corresponding `CoA.DungeonDifficulty.{Heroic,Mythic}.Map*` and `MapBoss*` overrides, one object per map id with each
field optional (an omitted one falls back to that tier's global value; boss multipliers multiply on top of the effective base value for dungeon bosses only). A creature summoned by a player is never scaled,
so summon a measured creature with `unowned`, or bind an existing database spawn with `bind_nearby`.
Optional
`vanity_ownership: {"unlock_all": false, "starter_items": [98457]}` replaces `CoA.UnlockAllVanity` and
`CoA.StarterVanityItems` for that case in the same way, and is likewise run exclusively. Optional
`two_side: {"trade": true, "mail": false}` sets `AllowTwoSide.Trade` and `AllowTwoSide.Interaction.Mail` for that
case (an omitted field is disabled) and is likewise run exclusively. Its optional `group` sets
`AllowTwoSide.Interaction.Group` and `auction` sets `AllowTwoSide.Interaction.Auction`; each keeps the configured
value when omitted. A summoned auctioneer has no spawn row, so an auction listing at one needs `auction: true`. Optional `class_model: "hero"` (`coa`, `wcr` or `hero`) stands in for `CoA.ClassModel` in the world boss relic
rule for that case and is likewise run exclusively. Optional `creature_loot_rows: [{"entry": 64600, "item": 1550}]` adds each row to `creature_loot_template` at 100 %
in the case's isolated world database, reloads the table, and removes the rows when the case ends; it is likewise run
exclusively. Optional `chat_log: true`
turns `CoA.ChatLog.Enable` on for that case and back to the configured state when it ends, and is likewise run
exclusively; with it, `chat_log_max_pending` (1-1000000) sets `CoA.ChatLog.MaxPendingRows` for the case. Optional `battleground_kill_xp: true` turns `Battleground.GiveXPForKills` on for that case in the same
way, and is likewise run exclusively. Optional `high_risk_materials_guaranteed: true` guarantees the
proc rolls of the High-Risk gathering and Bloodforged disenchanting materials hook for that case,
restores the normal rates when it ends, and is likewise run exclusively. Optional `ping_enabled` (boolean) replaces `CoA.Ping.Enable` for that case
the way a config reload does (every session that sent the ping HELLO gets a new STATE), restores the configured value
when the case ends, and is likewise run exclusively; the `ping_enabled` step changes it again during the case. While
it is set, every other `CoA.Ping.*` setting is pinned to its documented `coa.conf.dist` default (burst 2, window
3000 ms, cooldown 3000 ms, duration 5000 ms, action duration 4000 ms, max point distance 300 yd), so a ping scenario
does not depend on the values a copied config holds. Optional `toggle_xp_disabled: true` turns `ToggleXP.Enabled`
off for that case and back to the configured state when it ends, and is likewise run exclusively. Optional
`fishing_events: {"enable": true, "chance": 0, "contest_chance": 100, "cooldown_seconds": 0, "pity_catches": 3}`
replaces every `CoA.FishingEvents.*` setting for that case (an omitted field is `false` or `0`), restores the
configured values when it ends, and is likewise run exclusively.
Optional `battleground_rank_catch_up: {"raise_below_top": true, "lower_above_top": false}` sets
`CoA.Battleground.WideBrackets.SpellParity.RaiseSpellsBelowTop` and
`CoA.Battleground.WideBrackets.SpellParity.LowerSpellsAboveTop` for that case (an omitted field is disabled, so `{}`
turns both off), restores both when the case ends, and is likewise run exclusively. Optional
`battleground_class_tuning_follow_lift: true` (or `false`) sets
`CoA.Battleground.WideBrackets.ClassTuning.FollowLiftLevel` for that case, restores it when the case ends, and is
likewise run exclusively. Optional `class_tuning_overrides: {"ClassTuning.<Class>.<Spec>.<Slot>": "<val>"}` applies
inline process-global class tuning overrides (using `coa_class_tuning.conf` key/value syntax) for that case (until
`.reload config` or case end), restores the configured state when it ends, and is likewise run exclusively. Optional
`battleground_stat_term_parity: true` (or `false`) sets
`CoA.Battleground.WideBrackets.SpellParity.MatchStatTermsToTop` for that case, restores it when the case ends, and is
likewise run exclusively. Optional `max_player_level` (1-255) sets `MaxPlayerLevel` for that case and restores
it when the case ends, and is likewise run exclusively. Optional `lfg_mail_item_on_full_inventory` (0-2) sets
`LFG.MailItemOnFullInventory` for that case, restores it when the case ends, and is likewise run exclusively. Optional `economy_log: true` turns on `CoA.EconomyLog.Enable`
for that case and is likewise run exclusively. Optional
`ptr_character_copy: true` makes this realm both the source and the target of `.ptr copy` for that case, with no
cooldown, and is likewise run exclusively. Queued copies load and report within a 5-second poll, so wait after
the command before asserting. With it, `ptr_character_copy_interruption: "before_load"` or `"after_load"` stops
the first claimed copy at that point, as a realm stopping mid-load would; the next poll recovers the request.
The [talent and item scenario](scenarios/talent-and-items.json) exercises talent learning, passive removal,
equipping a shirt and consuming a healing potion. It does not measure the talent's damage coefficient.
The [Shadowblast scenario](scenarios/shadowblast-shadow-rage.json) reproduces a Shadow Rage pet-targeting crash
and checks the buff's recipient, with ordinary Frostbolt casts as a control.
The [Shadow Effigy scenario](scenarios/shadow-effigy.json) checks combat casts, one active effigy per owner,
nearby-enemy debuffs, replacement by another effigy and timed despawn.
The [Dusk Blade scenario](scenarios/dusk-blade.json) checks dual-wield damage, Rage spending and healing
the wounded caster across repeated melee casts.
The [Who scenarios](scenarios/who-lists-bots.json) check both sides of `Who.ShowBots`: bot sessions are listed
like players with the shipped `Who.ShowBots=1`, and the [hidden case](scenarios/who-hides-bots.json) requires
`Who.ShowBots=0` in the source config, where the same roster leaves only the two real players in the response
and a name search for a bot returns nothing.
The [guardian travel scenarios](scenarios/guardians-follow-teleport-to-another-map.json) check that summoned
guardians come along on far travel with the shipped `CoA.Guardians.FollowTravel=1`; the
[disabled case](scenarios/guardians-lost-on-teleport-when-follow-travel-off.json) requires
`CoA.Guardians.FollowTravel=0` in the source config, where the same teleport leaves no guardian and frees
their Life Force.
The [resource talents scenario](scenarios/resource-talents.json) checks the live-tree 1% resource bonuses.
Arm of Thorim rolls 133–144 base damage at the fixture level, so two independent rolls need ratio ranges
of 1.10–1.31 with its 20% bonus and 0.91–1.09 without it (including integer rounding). Charged Conduit
preserves Static and must leave the talent without a depletion bonus.

Players require `id`, numeric `race` and `class`; `level` defaults to 80. Optional `gender` (0 male, 1 female,
default 0) is sent in the character creation packet. Optional `bot` logs the actor in on a
session flagged as a bot, the way playerbots flags the sessions it creates, so a scenario can check what the
server does differently for them. Optional `security` (0..3, default 0/`SEC_PLAYER`) raises that one fixture
session's account security, so a `command` step can reach a GM-gated chat command (for example an authoring
command that forces an exact, deterministic encounter for the test) without granting it to every other fixture
player. Leave it unset for ordinary player security, which remains the default for the whole catalog; set it
only when the scenario specifically exercises GM/admin-gated behavior through that actor's own command. Optional
`spell_hit_rating`,
`spell_crit_rating`, `melee_crit_rating`, `ranged_crit_rating`, `ranged_hit_rating`, `melee_hit_rating` and
`expertise_rating` add fixture ratings through normal calculations, useful for preventing misses, dodges and
parries, or forcing critical hits, in deterministic tests.
Optional `attack_power`, `ranged_attack_power` and `spell_power` add flat fixture bonuses through the native stat
modifiers, so a test character can carry raid-level stats without gear.
Optional `allow_regeneration: false` suppresses only that fixture player's ordinary health/power regeneration
through the native regeneration hook. Spell costs, healing, energize effects and combat remain enabled.
It defaults to true and has no effect on other players or on a disabled harness.
Optional `role`, `rotation`, `heal_spell`, `taunt_spell` and `rotation_assist` make the player a
[raid bot](#raid-bot-roles) during an encounter. A living tank bot holds a threat floor on the boss as a test
fixture, not threat realism: each tick it raises its threat through the native threat manager to 110 percent of
the highest threat of any non-tank unit plus 100, so boss mechanics see the tank as the victim deterministically.
The floor stops when no tank bot is alive, so a tank death still shows as the boss switching targets.
Optional `expansion` (0..2, default 2) is the fixture session's expansion, as a realm with a lower `Expansion`
setting caps a real client's; it gates maps and profession ranks.
Optional `ascension_client: true` marks the socketless session as having negotiated Ascension compatibility,
including its spell modifier packet layout. It defaults to false. This tests server packet construction;
it does not perform socket authentication or verify delivery to a rendered client.
Optional `address` sets the IPv4 or IPv6 address the socketless session reports as its remote address, for
rules keyed by player IP such as Recruit-A-Friend links. Without it the session reports an empty address
(`bot` for a bot), which is not a valid IP address.
Characters are created and loaded through the existing character creation, enumeration and login
handlers with ordinary player security. A player may set `account_of` to an earlier player id to share that
fixture's disposable account; otherwise each player gets its own account. This supports account-wide state
checks through separate socketless character sessions and does not test simultaneous client authentication.
`client_packet` fields may use `item_guid` with a carried item entry, `item_bag` or `item_slot` with a carried
item entry (its u8 bag and slot), or `gameobject_guid` with an entry of
exactly one owned fixture gameobject. Both write the native raw GUID and require the referenced object to exist.
`mail_id` and `mail_item_guid` take an item entry and write the u32 id of the first held mail carrying it and that
item's low GUID, as `CMSG_MAIL_TAKE_ITEM` sends them. `money_mail_id` takes an amount of copper and writes the u32 id
of the first held mail without items carrying exactly that money, as `CMSG_MAIL_TAKE_MONEY` sends it. `auction_id`
takes an item entry and writes the u32 id of the newest auction in any auction house carrying it, as
`CMSG_AUCTION_PLACE_BID` and `CMSG_AUCTION_REMOVE_ITEM` send it.
Optional `location` supplies `map`, `x`, `y`, `z`, `o` for a fixture
teleport. `location.ignore_access` optionally bypasses entry requirements for a fixture (for example a solo
raid test), without enabling GM mode during combat. Actors share their lane's phase (`1 << 30` with one lane) to
isolate ordinary spawns.

`wait` and `within_ms` use game time on both clocks. On the real clock it follows the wall clock at world-tick
resolution; on the [simulated clock](../../docs/coa/verification.md#accelerated-single-server-mode) it advances
in world steps of up to 25 ms, so keep timing assertions robust to one step.
Without `name`, players are `Harness<a..h>` with one lane and generated 10-letter names with several;
`Harness<a..h>` in `console` and `command` text is rewritten to match, so refer to players by actor id elsewhere.
A scenario that depends on process-global state, such as the Who list, belongs in `clock_policy.json`
([exclusive cases](../../docs/coa/verification.md#exclusive-cases)). Players start in their lane's isolation phase (bit 30 for lane 0, bits 16 and up for the others), not in
phase mask 1: a fixture spawned with `phaseMask` 1 stays invisible to them until a `set_phase` step moves them
into it. A `set_phase` mask that includes the normal
world phase (mask 1) automatically runs exclusively, including in an exploratory scenario. Phases do not
separate creature text with
area, zone or map range, which `system_messages` counts.

The native fixture-cleanup and lane leftover-summon companion cases also reserve the same phase to observe a
deterministic case boundary. They use the accelerated clock and normal queue without slower or isolated retries.

Creatures require `id`, player `owner` and template `entry`. Optional `distance` offsets X from their owner
(default 3 yards); `faction`, `level`, `health` default to 14, 80, 100000. They retain template data and AI,
with health regeneration disabled and `reaction` defaulting to passive (0); defensive (1) and aggressive (2)
fixtures exercise native target selection and movement. `victim` with a `target` measures whether that unit is
the actor's current attack victim. `can_attack` with a `target` (and an optional `spell`, checked as that spell's
target) returns one when the native `IsValidAttackTarget` check lets the actor attack that unit, including faction
reaction, PvP flags and sanctuaries. The native player-damage share a kill needs for loot and reward is taken from
the declared health, so a player's kill leaves a lootable or skinnable corpse. Pick a
template whose scripts suit the experiment.
Setup clears combat initiated by spawn-time AI before starting the scenario: a fixture whose AI engaged a player
while spawning evades at once. No step runs while any fixture is evading, so a spell or attack is never aimed at
a fixture that is resetting; the step's time keeps running meanwhile. Combat otherwise follows normal rules.
Creature AI can change initial fixture levels and maximum health. Let them settle before taking baselines;
assert stable maximums and final levels when testing damage coefficients.

| Action | Fields and behavior |
| --- | --- |
| `console` | `command`: execute one console command on the test server; capture its output. Optional `restore`: one console command that undoes it, run when the case ends, whether it passed or failed (the latest step's first); use it for process-global state such as `raidphase set`. |
| `ping_enabled` | `enabled`: sets `CoA.Ping.Enable` the way a config reload does; needs the scenario-level `ping_enabled`. |
| `boss_spell_health_scaling` | `enabled`: sets `CoA.DungeonDifficulty.Mythic.BossSpellHealthScaling` during the case; needs the scenario-level `dungeon_difficulty.mythic.boss_spell_health_scaling`. |
| `game_event` | `event`, `active`: start or stop a game event whatever the realm date, so a holiday case passes on any day; `event start`/`event stop` refuse an event already in that state. The case restores each event's original state when it ends and runs exclusively, because events are process-global. |
| `command` | `actor`, `command` beginning with `.`: execute with the player's normal permissions. Optional `rejected: true` instead requires the command to be refused (unknown, malformed or answered with an error). |
| `whisper` | Player `actor`, `to`, `text`, optional `language` (Common by default) and `repeat` (1-100, 1 by default): the client's whisper packet, sent as typed, `repeat` times in the same update. |
| `chat_log_cleanup` | `actor`, `days_ahead` (0-3650): writes the chat log's pending rows, then runs its daily cleanup as if the realm clock were `days_ahead` days later, waiting for it: every `coa_chat_log` row older than `CoA.ChatLog.KeepDays` days at that time is deleted. With `background: true` it only starts the cleanup the worldserver runs in the background, in batches between other character database work; assert its result with `within_ms`. |
| `learn`, `unlearn` | `actor`, `spell`: configure learned spells/passives through player APIs. `unlearn` accepts `all_specs: true` to remove the fixture grant from every specialization before testing a lower weapon rank. |
| `money` | `actor`, `copper`: fixture purse, so a priced trainer row can be bought on a character that starts with none. |
| `set_honor` | `actor`, `value`: fixture honor points (`Player::SetHonorPoints`), so an honor vendor row can be bought. |
| `set_player_setting` | `actor`, `source`, `index`, `value`: fixture a stored character setting, such as a value saved by an earlier build, before a `relog` reads it. |
| `set_aura` | `actor`, `spell`, `stacks`: fixture aura state, within its stack limit; zero removes it. Optional `pet: true` selects the actor's current pet, `owned_entry` a creature the actor owns and `target` any scenario actor. Optional `amount` replaces the present aura's `effect` (default 0) amount, so a spell modifier aura can force a value no rank reaches. Optional `refusable: true` records `applied: false` when the recipient refuses the aura (an immunity) instead of failing the step. |
| `spell_mod_mutant` | Player `actor`, `spell`, `op` (a native `SpellModOp`, 0-46), `percent` (a non-zero whole number from -100 to 10000; a forced roll above +1000% reaches 100% on a low chance, ADR 0752): adds a player-scoped native `SPELLMOD_PCT` modifier of that operation with `targetSpellId` set to `spell`, so it reaches that spell only. Its owner aura is Dummy Aura - Target: Any - Permanent 100523 (a hidden permanent dummy aura without charges, procs or scripts), applied to the player, so `Player::ApplyModToSpell` can register the modifier inside a spell; removing that aura releases every mutant it owns, and the case end removes it. The step fails when the modifier does not reach the spell (`Player::IsAffectedBySpellmod`) or, for `SPELLMOD_EFFECT1..3` and `SPELLMOD_ALL_EFFECTS`, when the player already has an aura of the spell (an aura amount is computed when the aura is applied). The record holds `mutant_spell`, `mutant_op`, `mutant_percent`, `mutant_owner_aura` and `mutants_active`; the player metric `spell_mod_mutants` reads how many are active. The class conformance server mutants (`conformance/docs/generate-and-compare.md`, Server mutants and K3 consumption) are built on it; [scenarios/spell-mod-mutant-owner-aura.json](scenarios/spell-mod-mutant-owner-aura.json) keeps the owner aura as a regression. |
| `set_combat_avoidance` | Player `actor` (or its `target`, also a player), optional `dodge`/`parry` (default 0): fixture `Player::m_realDodge`/`m_realParry` directly (`SetRealDodgeParryForTest`), bypassing the normal rating/skill recompute, so a melee-class vehicle cast lands deterministically regardless of the target's own avoidance stats. Optional `block` (percent 0..100) applies a `CR_BLOCK` rating fixture through `Player::ApplyRatingMod`, so the engine's own block percentage holds it through stat updates; a repeat replaces the previous fixture, the case removes it when it dismisses its actors, and a chance left below the key (no unbroken shield, a clamped limit) fails the step, or passes with `rejected: true` (ADR 1195). |
| `cancel_aura` | Player `actor`, `spell`: native `CMSG_CANCEL_AURA` handler; assert the resulting aura state. |
| `cancel_mount` | Player `actor`: native `CMSG_CANCEL_MOUNT_AURA` handler, the dismount a client sends with a mounted cast. |
| `talent` | `actor`, `talent`, zero-based `rank`: learn with normal point/prerequisite checks; optional `command` skips the point and tier checks like the GM command. |
| `reset_talents` | `actor`: reset active talents through normal removal, without a trainer fee. |
| `specialization` | Player `actor`, `ChrSpecs.dbc` `id`: the client's specialization switch. Uploads the class tree plus the specialization's identity and signature entries as native `0x0727`, as `SwitchActiveChrSpec` and `ApplyPendingBuild` do, then waits up to 2 s for the server to activate it. Optional `entries` lists further CharacterAdvancement entries the client sends at rank 1 in the same upload, such as automatic entries chained on the new identity entry. With `refused: true` it instead waits for the upload's `0x072C` result and requires the specialization to stay inactive. |
| `advancement_rank` | Player `actor`, CharacterAdvancement `entry`, `rank` (0 removes): uploads the known entries with that rank as native `0x0727`, then waits up to 2 s for the server to apply it. With `refused: true` it instead waits for the upload's `0x072C` result and requires the rank to stay unapplied. |
| `client_packet` | Player `actor`, `opcode`, optional `fields` (a list of one-key objects: `u8`, `u32`, `u64`, `f32`, `string` as a C string, `actor_point` `{"actor": id, "dx": yards}` as the unit's `u32` map and `f32` x (plus `dx`), y and z, `buyback_guid` slot, `actor_guid` player or creature id as a raw GUID, `nearest_creature_guid` creature entry as the raw GUID of its nearest creature within 100 yards in the actor's phase, `packed_actor_guid` player or creature id as a packed GUID, `pet_guid` player id as the current pet raw GUID, `duel_arbiter` player id as the pending duel flag raw GUID, `invited_battleground_type` player id as the `u32` type of the battleground or arena it is invited to, as the client echoes it in `CMSG_BATTLEFIELD_PORT`, `stabled_pet` stable slot 0-3 as its pet number), `consumed` (default true) and `early` (default true): sends the request through the early packet hook as the client would, and a request that hook passes on reaches its logged-in core opcode handler, as the session would deliver it; `early: false` sends it through the packet hook the session update runs instead, as for `CMSG_SET_ACTIVE_MOVER` after the client enters the world. `process_queued: true` then runs one session update, so a request the hook consumed and re-queued as a core opcode reaches its handler. |
| `apply_appearances` | Player `actor`, `selection` mapping category ids to appearance ids: sends the complete array as native `CMSG_APPLY_APPEARANCES` (`0x0697`); unlisted categories are 0. The next step sees the result. |
| `cast` | `actor`, `spell`, optional `target` (self by default), `target_item` (an owned item entry) or `target_gameobject` (the nearest gameobject of that entry within 20 yards): normal session cast handler. Optional `ignore_gcd: true` on a player cast cancels only the global cooldown right before the cast; cost, own cooldown, cast time and proc flags are unchanged (ADR 1195). |
| `cast_no_target` | `actor`, `spell`: same handler with no explicit unit, item or gameobject target in the cast packet, so `Spell::InitExplicitTargets` (`src/server/game/Spells/Spell.cpp`) runs its own target correction instead of the harness supplying one — self when the spell's explicit mask needs an ally/party/raid target, the caster's own `GetVictim()` when the caster is a creature, otherwise none. For a player caster whose spell needs an ally-type target this still resolves to self (`InitExplicitTargets`' own "didn't find anything - let's use self as target" branch runs before any server script hook sees the target), so it does not reach a player's own `Unit::GetVictim()` fallback in a spell handler for such a spell; it reaches one for a spell with no ally/party/raid target in its explicit mask. |
| `attack` | `actor`, `target`: native melee attack request; optional `pet: true` sends the pet's attack command. Verify combat or damage with assertions. |
| `attack_nearby` | `actor`, `entry`, optional `radius` (default 40): native `CMSG_ATTACKSWING` on the nearest living creature of that entry. `kill: true` instead kills it through `Unit::DealDamage`, and with `all: true` every living one in range, as a raid clears trash before a boss; `damage_pct` (1..99) deals that share of its health. |
| `stop_attack` | Player `actor`: native melee stop request. |
| `pvp` | Player `actor`, boolean `enabled`: native PvP toggle request. Disabling retains the ordinary flag-removal timer. |
| `set_moving` | Player `actor`, boolean `enabled`: fixture the native forward movement flag for cast restriction tests. Optional `flag`: `forward` (default), `backward`, `strafe_left`, `strafe_right` or `falling` (airborne, as during a jump). |
| `relocate` | Player `actor`, optional `dx`, `dy`, `dz` (yards, -20 to 20): move the actor through the native position update a client movement packet applies, so movement and turning interrupts run; no packet is sent. With `around_owner` (a player) and `around_entry` the actor is placed instead at that player's present owned creature of the entry, `radius` + both combat reaches + `edge_offset` (default 0, -5 to 5) yd away along `bearing` (radians on the world axes, default 0), at the creature's height; the record holds the `distance`. |
| `relocate_to_creature` | Player `actor`, `entry`, optional `radius` (yards, 1-60, default 20): move the actor in the same way to the horizontal position of the nearest living creature of that entry, keeping the actor's height. |
| `move_point` | Fixture creature `actor` (not `stationary`), `dx`, optional `dy` (yards, -100 to 100): a running point move from its position; speed auras apply to the move as it runs. |
| `fall` | Player `actor`, `height` (yards, 1 to 60): a harness-simulated landing. The fall start is set `height` yards above the actor through `Player::UpdateFallInformationIfNeed` (as a client's first falling packet does), then `Player::HandleFall` is called with a landing `MovementInfo` at the actor's position, as `MSG_MOVE_FALL_LAND` reaches it in `WorldSession::ProcessMovementInfo`. Refused for a dead, GM, god-mode, hovering, feather-falling, flying, in-flight, swimming or physically immune player. The record carries `height`, `fall_time_ms`, `safe_fall` (SPELL_AURA_SAFE_FALL total), `fall_damage_rate` (Rate.Damage.Fall) and `health_lost`. |
| `group` | `actor`, `target`, optional `loot_method` (0-4) and `master_looter` (a player id, read with `loot_method`) and `raid` (boolean): fixture party; creates the actor's group if needed, adds an ungrouped player and sets the loot method and master looter; `raid: true` then makes the group a raid. |
| `guild` | Player `actor` (the leader, without a guild), `members` (other player ids), optional `name` (1-24 letters, default `Chatlogguild`): fixture guild with the actor as guild master and the members at the lowest rank; deleted when the case ends. |
| `loot_roll` | Player `actor`, `item`, `vote` (0 pass, 1 need, 2 greed, 3 disenchant): native `CMSG_LOOT_ROLL` on the group's pending roll for that item (or a level-scaled copy) in which the actor takes part. |
| `start_group_loot` | Player `actor`, dead fixture creature `target`, `item`, optional `money` (copper, default 0): seeds the corpse loot with `item` and `money`, marks the corpse lootable and starts a `Group::GroupLoot` roll for the actor's party. |
| `master_loot_give` | Player `actor` as master looter, `item`, `target` (a player id): native `CMSG_LOOT_MASTER_GIVE` of that item from the actor's open loot to the target. |
| `send_mail` | Player `actor`, `target` (another player id): the actor mails the target a plain player letter, committed to the database at once. |
| `add_at_login_flag` | Player `actor`, `AtLoginFlags` value `id`: adds that flag to the player and to the stored character at once, as a pending customize or reset would. |
| `lfg_dungeon` | `actor`, LFGDungeons.dbc `dungeon`: fixture Dungeon Finder group; converts the actor's ordinary group to an LFG group assigned to that dungeon, as a completed proposal does, and re-sends each member's scaled creature views. Conversion sets Need Before Greed; optional `loot_method` (0-4) sets another afterwards. |
| `lfg_teleport` | Player `actor`, optional boolean `out` (default false): native `CMSG_LFG_TELEPORT` request into or out of the group's dungeon. |
| `lfg_join` | Player `actor`, LFGDungeons.dbc `dungeons` list, `roles` mask (1 leader, 2 tank, 4 healer, 8 damage): native `CMSG_LFG_JOIN` queue request, as the Dungeon Finder button sends it. A group leader starts the role check. |
| `lfg_set_roles` | Player `actor` in a group, `roles` mask: native `CMSG_LFG_SET_ROLES` answer to the group role check. |
| `lfg_accept` | Player `actor`: native `CMSG_LFG_PROPOSAL_RESULT` acceptance of the last Dungeon Finder proposal the actor received. |
| `lfg_final_credit` | Player `actor` in a Dungeon Finder dungeon: credits the final encounter of the group's assigned dungeon, as `encounter_credit` does for that boss, when the proposal chose the dungeon. |
| `end_battleground` | Player `actor` in a battleground in progress, `winner` (`alliance`, `horde` or `draw`): ends the match through native `EndBattleground` for that side, as a score or timer end would; `draw` ends it with no winner. |
| `encounter_credit` | Player `actor` in a dungeon, creature `entry`: credits that dungeon boss kill to the actor's map through the native encounter update, as a boss death does, including the Dungeon Finder completion it triggers. |
| `encounter_start` | Player `actor`, `boss_entry`, optional `radius` (yards, default 100, maximum 200): finds the nearest living creature of that entry in the actor's phase and starts recording its [encounter timeline](#encounter-timelines). It fails at once with `encounter_start found no creature <entry> within <radius> yards` when none is in range. A scenario has at most one; the case runs exclusively because the recorder is process-global. |
| `leave_group` | Player `actor`: native `CMSG_GROUP_DISBAND` leave request; fails if the player stays grouped. |
| `ignore` | Player `actor`, player `target`: adds `target` to the actor's ignore list through `PlayerSocial`. |
| `befriend` | Player `actor`, player `target`: adds `target` to the actor's friend list through `PlayerSocial`. |
| `add_friend` | Player `actor`, player `target`: sends `CMSG_ADD_FRIEND` with the target's name through the native handler and requires the target on the friend list afterwards. |
| `remove_friend` | Player `actor`, player `target`: sends `CMSG_DEL_FRIEND` for the target through the native handler. |
| `die` | Player `actor`: fixture death through self damage equal to current health; the body stays unreleased. `pet: true` kills the actor's current pet the same way. |
| `release_spirit` | Player `actor`: native `CMSG_REPOP_REQUEST` for an unreleased body; fails if the player is neither a ghost nor alive afterwards. |
| `cast_charm` | Same fields: native pet-cast handler, with the charmed unit as the default target. `pet: true` casts from the player's pet instead. Optional `trajectory` (`elevation`, `speed`) sends the client's projectile data (cast flag 0x02) as a vehicle aims a `TARGET_DEST_TRAJ` shot. |
| `gossip_hello` | `actor`, optional `target` or `entry`: native gossip handler; defaults to the actor's summoned companion. `entry` picks the nearest living creature of that entry within 40 yards, such as one the server spawned, and walks the actor up to it first. |
| `banker_activate` | `actor`, optional `target`, or optional `owner` + `entry`: native banker click (`CMSG_BANKER_ACTIVATE`); defaults to the actor's summoned companion, and `owner` aims it at a companion another actor summoned, walking up to it first. |
| `personal_bank_open` | `actor`, bank object `entry`: native Personal Bank open (`CMSG_GUILD_BANKER_ACTIVATE`) on the nearest vault of that entry within 20 yards. |
| `personal_bank_swap` | `actor`, vault `entry`, `direction` `deposit` or `withdraw`, optional bank `slot` (default 0) and split `count` (0 moves the stack); `deposit` needs `item`, the first carried item of that entry. Withdrawals optionally take backpack `inventory_slot` (23-38), otherwise use automatic storage. Sends native `CMSG_GUILD_BANK_SWAP_ITEMS` into or out of the open Personal Bank. |
| `binder_activate` | `actor`, innkeeper `target` (or `owner` + `entry` for a creature that actor has out): native "make this inn your home" confirmation (`CMSG_BINDER_ACTIVATE`), walking up to the innkeeper first. |
| `destroy_item` | `actor`, `item`: native `CMSG_DESTROYITEM` of the first carried item of that entry, as the player deleting it. |
| `forget_vanity` | Player `actor`, `item`: fixture removes that item from the account's Vanity collection (memory and `account_vanity_collection`) while every copy stays where it is, as on accounts whose copies were bound before anything collected them. While the item is collected it first waits until its `account_vanity_collection` row has reached the database, so an insert still running from an earlier store cannot bring the row back, and then deletes it synchronously. |
| `economy_log_cleanup` | `actor`, `days_ahead` (0-3650): runs the economy log's daily cleanup as if the realm clock were `days_ahead` days later, waiting for it: every `coa_economy_log` row older than `CoA.EconomyLog.KeepDays` days at that time is deleted. With `background: true` it only starts the cleanup the worldserver runs in the background, in batches between other character database work; assert its result with `within_ms`. |
| `economy_log_keep_days` | `actor`, `days` (0-3650): sets `CoA.EconomyLog.KeepDays` the way a config reload does: a background cleanup in progress is dropped and started again with the new value (`0` starts none). The case's end restores the configured value. Only in an `economy_log: true` case, because it changes the whole worldserver. |
| `system_mail` | `actor`, `item`, `kind` `postmaster` (a mail from the Postmaster creature, as `Player::SendItemRetrievalMail` sends), `reward` (a Recruit-A-Friend reward mail: no sender, GM stationery and the reward subject), `recovery` or `refund` (the same sender-less GM-stationery mail with the Item Recovery or Worldforged refund subject, `ITEM_RECOVERY_MAIL_SUBJECT` or `WORLDFORGED_REFUND_MAIL_SUBJECT`), `server` (the same mail with another subject, as boss loot and challenge reward mail) or `self` (a mail with the actor as its own sender, as the Welcome Warchest and the Call Board cache send): post one such mail carrying one `item` to the actor. |
| `area_trigger` | `actor`, `id`: native area-trigger packet, as the client sends on walking into one; inn triggers are what set the rested flag. |
| `gossip_select` | `actor`, zero-based `option`: select from the current menu through the session handler. |
| `who` | `actor`, optional name-filter `target`, `class_mask`, `race_mask`: submit a native Who query. |
| `add_item` | `actor`, `item`, optional `count` (default 1): grant fixture inventory. |
| `add_bank_item` | `actor`, `item`, optional `count` (default 1): store fixture items in the actor's bank (first free bank slot or bank bag). |
| `fill_bags` | `actor`, optional `slots` (default 0): fill the bags with distinct non-stacking armor until that many free slots remain, so a scenario can prove what a full inventory does. Fails if the bags cannot be filled. |
| `equip` | `actor`, `item`, `slot` (0..18 equipment, 19..22 bag slots): equip an owned item through the session handler. |
| `auto_equip` | `actor`, `item`: right-click an owned, unequipped item (`CMSG_AUTOEQUIP_ITEM`), so the server picks the slot. A refusal does not fail the step: read `equipped_item` to see where the item went. |
| `use_item` | `actor`, `item`, `spell`, optional `target`, `target_item` (an owned item entry, sent as the item target instead of a unit) and `destination`: normal item-use handler. |
| `use_nearby_gameobject` | `actor`, `entry` or `entries` (a list, for an object whose entry is rolled), optional `owner` (a player id): native use request for the single gameobject of that entry (or of any listed entry) within 20 yards in the actor's phase; `owner` narrows the choice to the object that player owns, so one of several nearby objects can be clicked; `nearest: true` uses the matching object nearest to the actor instead of requiring a single one. |
| `spell_click_nearby` | `actor`, `entry`: native `CMSG_SPELLCLICK` on the nearest living creature of that entry within 20 yards, as the client sends on right-clicking a spell-click creature. |
| `select` | `actor`, `target` (any actor id): native `CMSG_SET_SELECTION` on that unit, as the client sends on clicking it; meeting stones summon the selected party member. |
| `minion_kill` | Player `actor`, `minion` (creature entry), `target` (creature fixture or `summon` id): the actor's living owned creature of that entry deals the target's whole health in direct damage through `Unit::DealDamage`, so the kill credits the minion as the killer. |
| `select_nearby` | `actor`, `entry`, optional `radius` (default 40): native `CMSG_SET_SELECTION` on the nearest living creature of that entry, as the client sends on clicking it. GM commands that read `ChatHandler::getSelectedCreature()` (`.cast target`, `.cast back`, …) need this first; `attack_nearby` only sends `CMSG_ATTACKSWING` and never selects. |
| `use_gameobject` | `actor`, `entry`, optional `owner` (a player id), optional `nearest`: native use request for the single nearby gameobject the actor (or `owner`) owns; `nearest: true` uses the owned object of that entry nearest to the actor when there are several, such as the three Battle Drums 9000117. |
| `hook_fish` | Player `actor`, optional `distance` (yards in front, default 3): summon a Fishing Bobber (35591) the actor owns, with a 30 s lifetime, already in its ready state; the next `use_gameobject` entry 35591 runs the native catch in `GameObject::Use`. It skips the Fishing cast and the water check, so a scenario using it does not test either. |
| `voidportal` | Player `actor`, `op` `force` with `group` and `spawn`, or `op` `roll` with `success`: put the one realm-wide Void Portal on that configured point as a point rotation does, or replace the next proximity roll; the manager is process-global, so the case runs exclusively. |
| `summon` | Player `actor`, `as`, `entry`, optional `distance` (yards along +x, default 5) and `ai_action` (an integer passed to the creature AI's `DoAction`, for a scripted step such as finishing a boss intro) and `unowned` (`true` summons through the map without a summoner, so the creature is not player-created and is treated like a world spawn): summon a creature into the actor's map and phase under the id `as`. |
| `bind_nearby` | Player `actor`, `as`, `entry`, optional `radius` (yards, default 60): bind the nearest living creature of that entry in the actor's map and phase under the id `as` without despawning it on teardown. |
| `summon_gameobject` | Player `actor`, `entry`, optional `distance` (yards in front, default 2) and `duration_s` (default 300; 0 keeps it until the actor logs out, and only an untimed summon counts as spawned for scripts that check it): summon a gameobject the actor owns; fails if the actor already owns one of that entry. |
| `loot_gameobject` | Player `actor`, `entry`: open the loot of the actor's single owned chest as a successful open-lock cast does, so chest loot is generated for that player. Lock, key and skill checks are not exercised. |
| `mapless_loot_hook` | Player `actor`, `store` (`mail`/`gameobject`): test registered loot hooks without a map. |
| `set_skill` | `actor`, `skill`, `value`, `maximum`: fixture a native profession skill. |
| `gather_skill` | `actor`, gathering `skill`, `required`: native gathering XP and skill-up attempt. |
| `give_xp` | `actor`, `amount` (1..2^31-1): grant experience through native `Player::GiveXP` without a victim, so XP hooks and level gates apply. |
| `set_xp_enabled` | `actor`, boolean `enabled`: fixture the native XP-lock flag. |
| `set_level` | `actor`, `value` (1..80): fixture level change through native `GiveLevel`, including level-change hooks. |
| `complete_achievement` | Player `actor`, `achievement` (an Achievement.dbc id): complete it through native `Player::CompletedAchievement`, rewards and hooks included. `stored: true` only writes the stored row, as a character who earned it on an earlier build has, for a following `relog` to read. |
| `store_criteria_progress` | Player `actor`, `criteria` (an Achievement_Criteria.dbc id without progress), `count`: only write the stored progress row, as a character who made that progress on an earlier build has, for a following `relog` to read. |
| `set_reputation` | `actor`, `id`, `value` (-42000..42999): fixture absolute standing with faction `id` through native `ReputationMgr::SetOneFactionReputation`, without spillover; rank hooks and achievement criteria still run. |
| `set_health`, `set_power` | `actor`, `value` within native maximums; `set_power` accepts `power` (default 0). Optional `pet: true` selects the player's current pet. |
| `set_health_pct` | Player `actor`, `pct` (1..99) and exactly one of `entry` (nearest living creature within 100 yards) or `target` (creature fixture id): deals the missing health as direct damage from the actor through `Unit::DealDamage`, so damage-driven phase hooks fire. Refuses to raise health. Use `attack_nearby` with `kill: true` for an early exit through the normal death path. |
| `reset_cooldown` | Player `actor`, `spell`: reset that native spell cooldown between independent cases. |
| `clear_diminishing` | Player `actor`, optional `target` (a creature or player id): clear the diminishing returns of `target`, or of the actor without one (`Unit::ClearDiminishings`), so the next control effect of any diminishing group lands at full duration instead of a diminished one or immunity; a precondition fixture between independent strikes of a resist-rate trial loop. |
| `restore_charges` | Player `actor`, `spell`: restore the native charge pool between independent cases. Separate from ordinary cooldowns. |
| `cast_until_aura` | Player `actor`, `spell`, `aura`, `every_ms`, `max_casts`; optional `target`, `stop_target` (scenario unit checked for `aura`, default `actor`; ADR 1297), `cast_power` (with optional `power`, default 0) and `reset_cooldown`: every `every_ms` of game time while `stop_target` lacks `aura`, run the fixtures and submit the same cast as `cast`; stop at the first poll that reads the aura or once the last of `max_casts` casts had its `every_ms`. The step never sets the aura; its record carries `attempts` and `stopped` (`aura` or `cap`), and a judged read of the aura must follow it (ADR 1195). |
| `cast_until_owned_creature` | Player `actor`, `spell`, `entry`, `every_ms`, `max_casts`; optional `target`, `cast_power` (with optional `power`, default 0) and `reset_cooldown`: every `every_ms` of game time while no living owned creature of `entry` is present, run the fixtures and submit the same cast as `cast`; stop at the first poll that reads a living owned creature of `entry` or once the last of `max_casts` casts had its `every_ms`. The step never spawns the creature; its record carries `attempts` and `stopped` (`creature` or `cap`), and a judged read of `owned_creature_count` must follow it (ADR 1296). |
| `attack_until_swings` | Player `actor`, `target`, `swings` (1..50), `timeout_ms`; optional `hand` (0 main hand, 1 off hand, default 0): starts melee auto-attack (`SubmitAttackSwing`), polls `meleeAttacksByHand[hand]` on every world update, and sends `CMSG_ATTACKSTOP` on the first tick that reaches `swings` (or at `timeout_ms`). Records `swings` and `stopped` (`swings` or `timeout`) (ADR 1309). |
| `wait` | `ms`: let the world continue updating for that much game time. |
| `snapshot` | `actor`, `metric`, `save_as`: remember a numeric observation. |
| `assert` | `actor`, `metric`, `equals` and/or `min`/`max`: check an observation. |

`set_health` also accepts an explicit `maximum` for a player or their pet, using native `SetMaxHealth`.
This fixture supports exact health-percentage boundaries without granting GM permissions.

`gather_skill` calls `UpdateGatherSkill`; it does not harvest a node or prove loot delivery.

`xp` and `next_level_xp` read the player's XP fields; `skill_value` and `skill_maximum` require `skill` and read
the pure skill value and maximum. `skill_bonus` requires `skill` and reads the line's permanent plus temporary bonus
(`GetSkillPermBonusValue` + `GetSkillTempBonusValue`, what `SPELL_AURA_MOD_SKILL_TALENT` and `SPELL_AURA_MOD_SKILL`
add); the step fails when the player lacks the line. `spell_active` requires `spell` and reports whether a known rank is the active one.
`client_knows_spell` requires `spell` and is 1 when the spell packets sent to the player (initial list, learned,
superseded, removed and unlearned) leave it in the client's spellbook. `client_spellbook_copies` requires `spell`
and counts how many rows the client's spellbook holds for it: the client appends a row per announcement and only
its highest-rank view hides a spell that has ranks, so an unranked spell announced twice (a learned-spell packet
beside the superseded one that delivers it) is listed twice on screen.
`client_cooldown_ready` requires `spell` and is 1 unless the client still shows it cooling down. The client
starts its own cooldown when SMSG_SPELL_GO reports its own cast of any spell, triggered spells outside its
spellbook included (the longer of the DBC recovery and category recovery times, shared with the spell's category),
and drops it only on an SMSG_CLEAR_COOLDOWN for that spell that arrives later, so a clear sent before the cast's
SMSG_SPELL_GO is lost.
`client_cooldown_clears` requires `spell` and counts the SMSG_CLEAR_COOLDOWN packets for it that ended a
cooldown the client was still showing. That includes a clear that a later SMSG_SPELL_GO of the same cast
restarts at once, so it does not prove the player saw a reset.
`client_cooldown_blocked_casts` requires `spell` and counts the actor's own SMSG_SPELL_GO packets for it whose
`cast` or `cast_no_target` step found the client still showing it cooling down: casts the server allowed but
the button refused. Readiness is read when the step submits the cast, before any packet of that cast, and an
SMSG_SPELL_GO without such a step is judged at its arrival.
XP-delta assertions must also keep the level stable, or crossing a level would wrap the XP bar.

Every step accepts a descriptive `label`. Assertions optionally accept `within_ms`: poll until the expected
state appears, failing at the deadline. This means "eventually", not "remains true throughout the window".
Equipment changes obey combat restrictions. Prepare gear before starting combat, including combat caused
by other nearby fixture actors. Rejected equipment actions include native inventory error codes in the result.

`spell_charges` requires a player's `spell` and reads its currently available native charges. Charge tests
must assert consumption and recovery after normal casts; restoring fixture charges does not prove recovery.
For absence checks, wait through the relevant cast/proc window first, then assert. `relative_to` subtracts
a previously named snapshot of the same metric; it is available on snapshots and assertions.
`ratio_to` then divides by a nonzero snapshot, including a different numeric metric such as healing/damage.
`cast` accepts an optional `destination` with `x`, `y`, `z` to send an explicit ground target, or
`destination_unit` (a player or creature id) to send that unit's current position as the ground target; `use_item`
and `cast_charm` accept both as well.
`target_pet: true` in place of `target` sends a player's cast at their current pet.
`target_owned_entry` in place of `target` sends it at the player's living creature of that entry; with `target_owner`
(a player id) it sends it at that player's creature instead. A creature actor's cast always names the owning player as
`target_owner` (test-only, ADR 0530 and 1656).

Metrics: `health`, `max_health`, `creature_type`, `power`, `max_power`, `alive`,
`lootable` (the creature's `UNIT_DYNFLAG_LOOTABLE`), `map_id`, `combat`, `casting`,
`level`, `quest_objective_count` (needs `quest`, optional `index`), `knows_spell`, `spell_rank` (the spell's rank in its chain, 1 when unranked), `first_rank_spell` (the first rank of its chain, itself when unranked), `has_talent`, `talent_points`, `active_talent_spec`,
`cooldown_ms`, `spell_cooldown_packet_ms`, `item_loot_releases`, `item_count`, `carried_item_count`, `bank_bag_slots`, `guild_bank_tabs`, `aura`, `aura_stacks`, `aura_charges`,
`aura_seen_icons`, `aura_seen_count`, `aura_seen_group_icons`,
`aura_duration_ms`, `aura_amount`, `pet_entry`, `pet_aura_stacks`, `owned_creature_count`, `owned_creature_spacing`,
`owned_creature_remaining_ms`, `charm_entry`, `charm_distance`, `charm_aura_stacks`, `owned_creature_sent_faction`,
`controls_self`, `charmed`, `private_instance`, `dynamic_object`, `dynamic_object_count`,
`dynamic_object_duration_ms`, `dynamic_object_height`, `dynamic_object_radius`, `dynamic_object_size`, `distance`,
`target_facing_offset`,
`spell_proc_count`, `spell_proc_chance`, `spell_proc_cooldown_ms`,
`aura_proc_rate`, `aura_proc_pair_rate`, `spell_cast_count`, `temporary_spell_replacement`,
`carried_aura_count` (how many of the `spells` list the unit carries, optionally only from `caster`; for an
effect that picks one of several auras at random),
`applied_aura_count` (how many aura applications the unit holds, any caster),
`bank_shows`, `bank_item_count`, `system_messages`, `cast_failure`, `pet_is_banker`, `pet_display`, `pet_scale`,
`pet_knows_spell`, `pet_distance`. `pet_health` and `pet_max_health` read native health and maximum health.
`equipped_item` takes `slot` (0..18) and reads that equipment slot's item entry, or zero when empty.
`visible_item` takes the same `slot` and reads the item entry other clients are told to draw there
(`PLAYER_VISIBLE_ITEM`), which differs from `equipped_item` when a transmog or form hides or replaces it.
`equip_result` takes `item` (a carried item) and `slot` and reads `Player::CanEquipItem` for that slot: 0
(`EQUIP_ERR_OK`) when it could be equipped, the `InventoryResult` refusal code otherwise, for example 8
(`EQUIP_ERR_NO_REQUIRED_PROFICIENCY`).
`free_inventory_slots` is how many bag slots the player could still fill, so `fill_bags` plus
`free_inventory_slots` `equals: 0` is how a scenario states "the bags are full". `mail_count` is the
number of mails the player holds and `mail_item_count` the items inside them, which is how a reward
that the bags could not take proves it was posted rather than lost; `mail_has_item` takes `item` and
returns whether any mail carries it. `vanity_owned` takes `item` and returns whether the account's Vanity collection
lists it for this character, as a Vanity tab delivery checks. `mail_pool_item_count` takes `cache` (optional `table`) and
counts only the mail items that are in that cache's own pool. `economy_log_rows` takes `economy_event` (an event
name such as `vendor_buy`, `mail_send` or `ah_sold`) and counts the actor's `coa_economy_log` rows of that event,
narrowed by the optional `item` and `economy_count`, `economy_gold`, `economy_tokens`, `economy_cost_item`,
`economy_cost_count` and `economy_source` (for `reward` and `store_buy` rows the granting system: 1 Crow's Cache,
2 arena, 3 Mythic+, 4 Manastorm, 5 dungeon boss, 6 Void Portal, 7 Call Board, 8 Wildcard, 9 tool dispenser, 10 Wildcard
store, 11 Class Bundle store), `economy_min_tokens` (rows holding at least that many tokens), and by `economy_other` /
`economy_other_account` (a player actor whose GUID
or account is the row's other party) and `economy_item_of` (an item entry the actor carries; its GUID is the row's item
GUID); it saves the actor first so queued rows are written, and `economy_save: false` counts without that save.
`economy_log_queued` reports how many of the actor's economy log rows are still waiting in memory for a save.
`account_character_count` counts the stored
characters on the player's account, and `account_other_item_count` takes `item` and counts that item on the
account's other characters, which is how a character copy proves it carried the inventory.
`account_other_bank_item_count` (needs `item`) counts that item in those characters' own Personal Banks,
`account_other_mail_count` counts the mails they hold and `account_other_foreign_mail_count` only the player mails
whose sender is not the receiver. `account_other_at_login_flag` takes an `AtLoginFlags` value as `id` and counts
those characters that carry it in the database. `notifications` counts the
centre-screen notices a session has been sent and `notification_contains` takes `text` and returns
whether one carried it, which is how a test proves a player was told something in the middle of the
screen and not only in chat. `area_message_contains` takes `text` the same way for the yellow centre-screen
area messages (`SMSG_AREA_TRIGGER_MESSAGE`) a session has been sent. The cache metrics are `carried_pool_item_count` (needs `cache`,
optional `table`: `prestigious`, `callboard`, `loot` for the cache's item loot and its references, or `fire_lord`
with `cache` 2400040 for Cache of the Fire Lord's pool across every raid difficulty, and
optional `min_required_level`/`max_required_level` that keep only carried items in that range; optional
`dominant_stat` keeps items whose strongest of Agility 3, Strength 4, Intellect 5 and Spirit 6 is that stat,
and `off_stat` keeps items that carry one of those four but whose strongest is not that stat; optional `quality`
keeps items of that exact quality; optional `below_armor_class` (2 leather, 3 mail, 4 plate) keeps only cloth,
leather or mail body armor of a lower armor class, cloaks excluded; optional `unwearable: true` keeps only armor
and weapons whose skill the player lacks; optional `tank_stats: true` keeps only items with positive defense,
dodge, parry, block rating or block value), `pool_variant_count`, `pool_retired_item_count`, `pool_row_count`,
`pool_item_present` (needs `item`; `table` `fire_lord` with `cache` 2400040 reads Cache of the Fire Lord's
pool across every raid difficulty), `pool_wieldable_item_count` (needs `cache`; counts the pool rows the
player could be paid, by the same usable-item check the Prestigious Cache applies, optionally only those of one
`inventory_type`, such as 22 for off-hand weapons), and `cache_token_count`, `cache_token_stage`, `cache_token_present`
(need `cache`, the last also `item`), which read the token table the realm loads and answer how many
tier tokens a cache may pay, the highest tier among them, and whether one named token is among them.
Boolean metrics use 0/1. Spell/aura metrics require `spell`; `item_count` requires `item`, or `items` to sum the
counts of several entries.
`spell_family_flags` reads one word of the effective server spell's family flags; `index` is 0..2 (default 0).
`stunned` reads the unit's native stun state, including changes caused by aura removal.
`carried_item_count` sums the stack counts of equipped items (bags included), the backpack and the bags' contents.
`bank_item_count` counts `item` in the character bank and its bank bags.
`aura_positive` reads the applied aura's beneficial flag; check `aura` separately to distinguish absence from a debuff.
`gossip_options` counts the player's current server-side gossip options; it does not verify client rendering.
`gossip_option_text` needs `index` (zero-based) and `text` and returns whether that option carries exactly that
text, which is how a scenario holds the server to a client window that finds its buttons by their wording.
`trainer_list_packets` counts the trainer windows the session has been sent, `trainer_window_rows` is the row
count of the last one, and `trainer_window_state` requires `spell` and returns the state byte that window gave
the spell's row (`0` available, `1` unavailable, `2` known), or `-1` when the window does not hold that row.
They read what a client draws and gates **Train** on, so a window that stopped selling a spell is distinct
from one that still offers it.
`vendor_list_packets` counts the vendor lists the session has been sent, `vendor_items` is the row
count of the last one, `vendor_price` requires `item` and returns the price that list offered it at
(`-1` when the shelves do not hold that item), and `vendor_price_sum` is what the whole list costs -
a fingerprint of a vendor's stock, so one vendor can be held to another's items and prices.
`vendor_extended_cost` requires `item` and returns the ItemExtendedCost id that list sold it for (`0` for a
plain money price, `-1` when the shelves do not hold that item): the honor, arena point, token and rating
price a client reads from its own ItemExtendedCost.dbc.
`who_count` counts players in the actor's last native Who response; `who_class` requires a player `target`
and returns that player's class ID, or zero if absent. These inspect packets from socketless test sessions,
not client packet delivery. `friend_status` and `friend_area` require another player `target` and return the
status and zone `SocialMgr::GetFriendInfo` reports to the actor for that friend (`0` when it shows offline).
`friend_notices` requires `target` and `notice` (`online` or `offline`) and counts the `SMSG_FRIEND_STATUS`
notices of that kind the actor received about the target.
Masks use native Who bits (`1 << classID`, `1 << raceID`), with class 32 in bit zero;
omitted masks mean all. The custom-class scenario expects ordinary player RBAC, including faction separation.
`player_class` reads the player's current class byte and `cached_class` the class the character cache holds,
which is what name queries tell other clients. `at_login_flag` requires an `AtLoginFlags` value as `id` and
reports whether the player carries it (for example `8` customize, `64` faction change, `128` race change).
`health_pct` observes current health as a percentage of maximum health.
`creature_type` reads the native type used by creature-type targeting and effects.
`mount_display_id` reads the unit's actual mount display; zero means the unit is dismounted.
`vehicle_base_entry` reads the entry of the unit the actor rides as a vehicle passenger; zero means it rides none.
`vehicle_passengers` counts the occupied seats of the actor's own vehicle, zero without one, and works for a player
whose mount is a vehicle. With `target` it is 1 when that unit sits in one of them, otherwise 0.
`can_fly` is 1 while the unit may fly, and `flight_speed_rate` reads its current flight speed rate.
`cast_speed_multiplier` observes the native cast-time multiplier; smaller values mean faster casts.
`spell_crit_chance` observes the player's Shadow spell critical chance, in percentage points.
`spell_damage_done` and `melee_damage_done` require `target` and query native outgoing damage calculations
with a fixed base of 1000. The spell metric also requires `spell` and accepts `effect` (default 0); the melee metric uses a main-hand white hit.
`spell_damage_taken` and `melee_damage_taken` query the corresponding incoming bonus calculations for any
unit; `target` identifies the attacker, and `melee_damage_taken` optionally accepts a weapon-strike `spell`.
`spell_damage_taken` also accepts `base` (default 1000, per stack), `periodic` for a DoT tick and `stacks`
(default 1), which multiplies the base and is passed as the aura's stack count. These queries do not execute
attacks or include hit rolls, critical hits, armor/resistance mitigation, or proc effects.
`spell_power_cost` requires `spell` and queries its current native resource cost; it does not submit a cast.
`skill_line_for_spell` requires `spell` and returns the server's loaded `SkillLineAbility` entry's `SkillLine`
for it (the client spellbook tab the spell's own row places it under), or `-1` when no row carries a nonzero
skill line for that spell.
`spell_crit_chance` optionally accepts `school` (0..6, default Shadow). `melee_crit_chance`, `dodge_chance` and
`parry_chance` read the player's percentage fields. `melee_crit_chance_refreshed` first calls
`Player::UpdateCritPercentage(BASE_ATTACK)`, the computation a stat update runs, and then reads the field: the query
therefore writes `PLAYER_CRIT_PERCENTAGE`, which later melee crit rolls read. `melee_crit_taken_chance` and
`daze_taken_chance` require `target`, the attacker, and return its main-hand critical chance against the player and
its chance to daze the player with a landed hit from behind (`Unit::GetMeleeDazeChance`). `expertise` reads main-hand
expertise; `combat_rating` requires `rating` (0..24, native `CombatRating`) and reads the rating value;
`combat_rating_bonus` takes the same `rating` and reads `Player::GetRatingBonusValue`, the rating converted to
percentage points at the player's level and class. `stat` requires
`stat` (0..4), `resistance` requires `school` (1..6); `item_armor_by_subclass` requires `subclass`
(`ITEM_SUBCLASS_ARMOR_*`, 0..10) and reads a player's `Player::GetItemArmorBySubclass`, the raw item-sourced
Armor of that subclass, independent of any armor-percent aura; `armor`, `attack_power`, `ranged_attack_power`, the hasted
`attack_time_ms` (optional `hand`, 0..2) and `run_speed_rate` read the unit's current totals; `swim_speed_rate` reads
`Unit::GetSpeedRate(MOVE_SWIM)` beside it. `healing_power` requires `school` (1..6) and reads the player's
`Unit::SpellBaseHealingBonusDone` for that school, the healing bonus beside `spell_power`.
`pet_attack_time_ms` uses the same hand selection for a player's current pet and requires that
pet to exist. `attack_timer_ms` (optional `hand`, 0..2) reads the time left until that hand's
next swing (0 when ready). `aura_amplitude_ms` reads an aura effect's periodic interval.
`block_chance` reads the player's percentage field; `block_value` reads native shield block value;
`critical_block_chance` reads the total modifier used by the native critical block roll.
`moving` reads the unit's native movement state. `water_walk` reports whether the unit has a water-walking aura.
`in_water` reads the unit's water state; `terrain_in_water` checks the map's liquid data at its current position.
`ground_height` reads the map's top terrain/collision height at the current X/Y.
`owned_creature_display` requires `entry` and reads the display of a living owned creature, or zero if absent.
`spline_remaining_ms` reads the active native movement spline's remaining flight time in milliseconds, and
`spline_speed` reads its movement velocity in yards per second. Both return zero for a finalized spline.
`distance_2d` requires `target` and measures horizontal center distance.
`point_distance_2d` requires `x` and `y` and measures the horizontal distance from the unit to that point on its map.
`point_line_of_sight` requires `x`, `y` and `z` and is 1 when the unit has line of sight to that point, otherwise 0. It needs
`vmap.enableLOS = 1` and fails "VMap line of sight is disabled" otherwise.
`forced_forward` reads the server's force-movement flag; it does not simulate client movement or navigation.
`cast_remaining_ms` requires `spell` and returns its active cast/channel timer, or zero when inactive.
`cast_pushback_ms` reads the player's cumulative native cast-delay notifications, excluding elapsed cast time.
`weapon_damage_min` and `weapon_damage_max` read the calculated minimum and maximum damage, including
weapon-dependent passive bonuses; optional `hand` selects main hand (0, default), off hand (1), or ranged (2).
`spell_critical_damage` requires `spell` and `target` and calculates a critical hit from a fixed base of 1000,
including native critical damage modifiers, without executing an attack or applying mitigation.
`armor_reduced_damage` requires `spell` and `target` and applies native armor mitigation to a fixed base of
1000, including the attacker's armor penetration; optional `pet: true` selects the player's current pet, and
optional `from` names another attacking player or creature, so `target` can be the actor itself.
It does not execute an attack.
`spell_uses_armor` separately checks whether the native damage path applies armor to `spell` and `effect`
(default 0), including spell school, armor bypass and bleed mechanics.
`aoe_damage_taken` applies native area damage avoidance to 1000 damage for `school` (0..6).
`reputation_gain` calculates a native spell reputation reward of 1000 for faction `id`, without granting it.
`reputation` reads the actor's absolute standing with faction `id` (base standing for its race and class included).
`spell_immune` and `spell_effect_immune` query native immunity against `spell` from `target`; the latter
accepts `effect` (default 0). These queries submit no attack.
`melee_attack_count` counts the actor's native melee combat packets, including extra attacks and misses.
`melee_damage_count` counts only those dealing positive damage. Both accept `hand` (0 main hand, 1 off hand).
`melee_damage_total` sums the positive melee damage in those packets and accepts the same hand filter.
`melee_misses_dealt`, `melee_dodges_dealt` and `melee_parries_dealt` count the actor's outgoing melee swings that
missed (excluding `VICTIMSTATE_EVADES`), were dodged, or were parried, accepting optional `hand` (0 or 1).
Both damage metrics also accept the booleans `critical`, `glancing` and `blocked`, which keep only the hits whose
packet carries (true) or lacks (false) the critical, glancing or block flag; `critical: false, glancing: false,
blocked: false` selects plain hits.
`melee_attacks_taken` counts the melee combat packets whose victim is the player actor, optionally only those from
the `target` attacker. `victim_state` (0 to 8, the packet's `VictimState`: 0 missed, 1 hit, 2 dodged, 3 parried,
5 blocked, 6 evaded, 7 immune, 8 deflected) keeps only the packets with that outcome.
`melee_attack_taken_last_ms` reads the game time in milliseconds at which the player actor last received such a
packet, optionally only one with the given `victim_state`; it is missing before the first one (ADR 1273).
`melee_missed_taken` counts the same packets that carry `HITINFO_MISS` (a miss reaches the client with victim state
0), optionally only those from the `target` attacker.
`pet_melee_swings`, `pet_melee_crits`, `pet_melee_glancing`, `pet_melee_plain_count`, `pet_melee_plain_damage`
and `pet_melee_damage` read the melee combat packets the player actor received from its current pet, or with
`entry` from every creature of that entry: all swings, critical hits, glancing blows, the count and summed damage
of the remaining hits that dealt damage, and the summed damage of every swing. `pet_melee_hits` counts the swings
that hit (critical, glancing and plain), the swings the damage of `pet_melee_damage` came from.
`pet_melee_crit_damage` sums the damage of the critical hits alone.
`pet_melee_blocked` counts the damaging swings the victim blocked (`HITINFO_BLOCK`), which `pet_melee_plain_count`
also counts. Snapshot them around
a fight;
`ratio_to` a plain-count snapshot gives an average plain hit.
These observations do not test delivery to a network client.
`owned_creature_damage_total`, `owned_creature_damage_count` and `owned_creature_attack_count` require `entry` and
combine, for creatures of that entry, the same melee combat packets `pet_melee_*` reads with the actor's already
recorded `spell_damage_count`/`spell_damage_total` events (both direct and periodic, including its own critical
filter semantics, but without a `target`, `caster`, `pet` or `critical` filter): `owned_creature_damage_total` sums
melee and spell damage together, `owned_creature_damage_count` sums the melee hit count (crits, glancing blows and
plain hits; misses are excluded) with the spell damage event count, and `owned_creature_attack_count` sums every
melee swing (hits and misses) with the spell damage event count, so a single swing or cast from a creature that
never repeats it is observable even once. Unlike `spell_damage_count`/`spell_damage_total` with `entry`, these three
metrics never resolve a live creature: they only filter the actor's already-recorded events by the attacking or
casting GUID's entry, so a summon, guardian or totem a player does not strictly own by `GetOwnerGUID` (a temporary
summon whose `SummonerGUID` or `CreatorGUID` the player holds instead) is observable, and remains observable after
it despawns or dies. As with `pet_melee_*`, this trades a precise ownership check for the actor's own observation:
scope each scenario to one creature of that entry near the observing actor. Snapshot them around a fight; use
`relative_to` for the delta and `ratio_to` a `pet_melee_swings`/`pet_melee_damage` delta of the same fight to cross-check
melee-only aggregation, as [the regression scenario](scenarios/coa-owned-creature-damage-metric-honored-ancestor.json)
does for the Honored Ancestor guardian pet.
`owned_creature_heal_count`, `owned_creature_heal_total` and `owned_creature_effective_heal_total` require `entry`
and apply the same entry resolution to the actor's recorded `spell_heal_*` events: they count the healing events cast
by creatures of that entry, or sum their healing including or excluding overhealing, whoever the healed unit is.
`spell_damage_count` and `spell_damage_total` require `spell` and count positive direct or periodic spell
damage events, or sum their post-mitigation damage, from the actor's native combat packets. Optional `target`
filters the victim, `pet: true` selects the actor's current pet as caster, `caster` selects another actor such
as a creature fixture, and `critical` filters critical or noncritical hits. `blocked` keeps only the direct hits
whose log reports (true) or lacks (false) a blocked amount; periodic damage is never blocked. `resisted` does the same
with a direct log's resisted amount; this filter reads every periodic tick as unresisted, although the server sends a
tick's resisted amount (`spell_resist_total` with `periodic: true` reads it). `periodic` keeps only the periodic aura
ticks (true) or only the direct hits (false) of the spell. Values accumulate
throughout the scenario; use snapshots and `relative_to` around a cast.
`spell_damage_min` and `spell_damage_max` read the smallest and largest hit in the same filtered sample.
The four spell damage and healing extrema take no `relative_to` or `ratio_to`.
A named `target` filters by its recorded GUID, so the hit can still be counted after the target despawns.
`caster_entry` (in place of `entry`, `pet` and `caster`) counts every caster of that creature entry from the recorded
events, as the `owned_creature_*` metrics resolve it, without a live creature (a creature another unit summoned, alive
or not): it reads 0 when none has cast, so a control arm without the summon is observable. The `spell_heal_*` metrics
take it too.
`target_entry` (in place of `target`, spell damage only) counts the hits whose target is a creature of that entry,
from the recorded target guid, without a live creature: it reads 0 when no such creature was struck, so a phase
without the creature is observable (a hit a spell magnet redirected to a summon).
They exclude zero damage, melee swing packets, and healing, and do not test network delivery.
`spell_log_count`, `spell_absorb_total` and `spell_resist_total` read the same native direct spell damage logs,
including a hit that an absorb took whole: they count the logs of `spell`, or sum the absorbed or the resisted amount
each log reports. They take the `caster`, `target` and `critical` filters. `periodic: true` reads the periodic damage
logs (`SMSG_PERIODICAURALOG` of a periodic damage aura, with their absorbed and resisted amounts) in place of the direct
ones; without it, or with `false`, only direct logs are read.
`spell_damage_with_resist_total` reads the same logs with the same filters and sums each log's landed damage plus its
resisted amount, so a partial resist does not lower it; absorbed damage stays excluded.
`spell_resist_chance` reads back, in percentage points, the average resist the player's spells of `school` (1..6) meet
on `target`: `Unit::GetEffectiveResistChance` with the player as owner, after its target resistance and spell
penetration modifiers. It applies no damage.
`spell_heal_count`, `spell_heal_total` and `spell_effective_heal_total` similarly observe native direct and
periodic healing logs, counting positive heals, summing healing including overhealing, or summing effective
healing. They accept the same caster/critical filters; `target_pet: true` selects the current pet of a player
`target`. Absorbed healing is excluded. These metrics avoid confusing normal regeneration with spell healing.
`spell_heal_min` and `spell_heal_max` read the smallest and largest heal including overhealing with the same
filters. The damage and heal extrema return zero when no events match; assert the count separately when the
sample must be nonempty.
`spell_heal_absorb_total` sums the absorbed amount that native direct and periodic healing logs of `spell` report
(the third field of `SMSG_SPELLHEALLOG` and of a periodic heal `SMSG_PERIODICAURALOG`), including a heal that a
heal absorb (aura 301) took whole and that the other healing metrics therefore do not see. Unlike
`spell_absorb_total` it reads periodic logs too. It takes the `caster` (a unit id, the player by default), `target`
and `critical` filters, and refuses `pet`, `caster_entry` and `target_pet` (ADR 1286).
The result's optional `cast_failures` array records native `SMSG_CAST_FAILED` spell IDs, cast counters and
numeric `SpellCastResult` reasons. These diagnose a rejected submission; effect assertions still establish success.
`distance` requires `target` and measures the native two-dimensional distance, in yards, between the actor and
that target. It reads position and nothing else, so displacement from a knockback, pull or teleport shows up as
the difference between two observations; take a `snapshot` first and assert `relative_to` it. Height is excluded.
`target_facing_offset` requires `target` and reads the angle, in degrees from 0 to 180, between the actor's
facing and the direction to that target: 0 when the actor faces it, 90 at its side, 180 behind it.
`position_x`, `position_y` and `position_z` read the unit's native coordinates on its current map, so a
teleport's landing can be held to its destination with `min`/`max` bounds; pair them with `map_id`.
`area_id` reads a player's current AreaTable area, the one area scripts and `OnPlayerUpdateArea` see, e.g. to
prove that a taxi flight crossed a given town.
`object_scale` reads the unit's object scale (UNIT_FIELD_SCALE), e.g. a boss keeping its model size after a
display change.
`in_flight` is 1 while a player rides a taxi and `taxi_destination` is the last node of the route still
ahead (0 when none). `discover_taxi_node` (player `actor`, TaxiNodes `entry`) marks a node discovered, as
talking to its flight master does, so a scenario can request a route through it.
`stabled_pet_count` counts a player's stabled pets, `pet_rows` counts their saved pets in `character_pet`
(only those saved in `character_pet.slot` `slot` when given)
and `stable_result` is the code of the last `SMSG_STABLE_RESULT` they received (0 before any).
`permanent_instance_bind` is 1 while the player has a permanent bind (a lockout) to map `id` on `difficulty` (default 0).
`instance_binds_listed` decodes the player's last `SMSG_QUERY_INSTANCE_BINDS_RESULT` (0x06FE): the number of
binds it lists, only those on map `id` when given, or -1 when it carries another result than `_OK`.
`loot_count` and `loot_entry` accept `quality` to select only unlooted items of that exact quality in the open
loot window. `loot_count` also accepts `below_armor_class` (2 leather, 3 mail, 4 plate) to count only cloth,
leather or mail body armor of a lower armor class, cloaks excluded, and `reference` to count only items of that
`reference_loot_template` pool. `loot_required_level` and `loot_item_level` read those fields from the first
matching item.
These values inspect generated loot through the native item template, without changing it.

`server_packets`, `server_packet_u8`, `server_packet_u32` and `server_packet_contains` accept `row` to capture
packets whose first 32-bit field is that value. Selected rows are retained independently of the ordinary
256-payload history limit,
including core opcodes. `server_packets` counts responses for that row; `server_packet_contains` returns 0 or 1
for text in its latest response. `server_packet_u32` also accepts a byte `offset` and `skip_strings`: skip that many
null-terminated strings at the offset, then read the 32-bit field at `index` relative to the resulting position.
For an item query response, `offset: 16, skip_strings: 4` skips the four item names; indexes 9 and 10 are
item level and required level. These observations cover server packet construction in socketless sessions.

`spell_proc_count` requires `spell` and counts the procs of that spell's aura on the actor since the scenario
started. What is counted is each spell the proc cast while the aura was named as its trigger, which is the one
place the server records both the proc and its owner; an aura whose proc does not cast anything counts zero.
Use it for a proc whose chance is below 100%, where a single roll proves nothing: cast the trigger often enough
that the false-failure probability is acceptable, and assert a `min` on the count.
`spell_cast_count` requires `spell` and counts the casts of that exact spell the actor completed since the scenario
started, triggered casts included. Use it where a script casts the effect directly, so no aura is named as the trigger
and `spell_proc_count` reads zero.
Both counts belong to the unit in its own map instance. Creature GUIDs are generated per map, so creatures in
separate instances can share one; their counts stay separate. `guid_counter` reads the actor's GUID counter:
snapshot it on one unit and assert another `relative_to` it to show that two units share a counter.
These two count metrics accept each other's snapshots with `relative_to`. Subtract an engraving aura's proc count
from its payload's total cast count to isolate a talent that casts the same payload without aura attribution.
`spell_proc_chance` requires `spell` and reads the loaded `spell_proc` Chance, after a zero is replaced by the DBC
ProcChance. `spell_proc_cooldown_ms` requires `spell` and reads the loaded `spell_proc` Cooldown, the internal
cooldown each aura carries between procs.
`aura_proc_rate` requires `spell` (an aura on the actor), `target` and `type_mask` (proc flags), and runs
the aura's full proc decision, database filters, conditions, script CheckProc and the native chance roll, `trials`
times (default 40000) on one synthetic event. It reports the percentage that would proc, without running the proc.
The event deals 1000 damage, or 1000 effective healing with `heal`, from the actor to `target`, or from `target` to
the actor with `incoming`. `trigger_spell` names the event's spell; `hit_mask` (default 1, normal),
`spell_type_mask` (default damage, or heal) and `phase_mask` (default 2, hit) set the remaining event masks.
`attack_type` (0 main hand, the default, 1 off hand, 2 ranged) sets the damage event's weapon attack type, as a
swing of that hand or a spell of that attack type reports it. `item` (an item entry the actor holds) selects the
aura instance whose cast item it is, for a spell that two weapons each apply. Assert
a window around the expected chance; 40000 trials put six standard deviations inside 1.5 points.
Each trial starts a new damage event for the Runemaster weapon engravings, which draw one engraving per event from
no hand. `aura_proc_pair_rate` takes the same fields plus `other_spell` (a second aura on the actor) and
`other_item`, runs both auras' proc decisions on each trial's event, and reports the percentage of trials whose
`outcome` is `first` (only `spell` procs), `second` (only `other_spell`), `both` or `none`.
Spell queries require `spell` and submit nothing: `spell_modifier` applies the player's native spell modifiers for
`op` (`SpellModOp`) to the number `base`; `spell_effect_value` (optional `effect`) returns the effect's value as the
player would cast it, including module base-value hooks, but before aura script `DoEffectCalcAmount` hooks;
`spell_calc_amount_hooks` (optional `effect`) counts the `DoEffectCalcAmount` handlers of the aura scripts bound to
the spell (`spell_script_names`) that apply to that effect, so a nonzero count means the applied aura amount is set
after the `spell_effect_value` read; `spell_cast_time_ms`, `spell_max_range` and
`spell_max_stacks` return the modified native values; `spell_duration_ms` returns `Unit::CalcSpellDuration` after
the player's `SPELLMOD_DURATION` modifiers, a permanent -1 unmodified: the base duration before script hooks.
`ScriptMgr::OnCalcMaxDuration` hooks and the target-side `Unit::ModSpellDuration` are not applied, so it can
differ from the aura a cast creates; `spell_healing_done` requires `target` and optional
`effect`, with a fixed base of 1000. `spell_healing_done` and `spell_damage_done` accept `periodic: true`
to query the native periodic coefficient path instead of direct healing/damage.
`spell_effect_value` and `spell_damage_done` accept `pet: true` to calculate using the player's current pet.
For a player query, `spell_effect_value` accepts `flat_coefficient_modifier`: a temporary native
`SPELLMOD_BONUS_MULTIPLIER` in percentage points, restricted to that spell and removed after the query.
`melee_hit_chance` reads the player's melee hit modifier; `spell_hit_chance` reads a player or creature's native
spell hit modifier. `spell_power` (`school` 1..6) reads the player's base spell damage bonus.
`spell_done_crit_chance` and `melee_spell_damage_done` require `spell` and `target`: the native
crit chance for that spell, and the weapon-spell damage bonus from a fixed base of 1000. `spell_done_crit_chance`
only reflects native `ApplySpellMod(SPELLMOD_CRITICAL_CHANCE)` modifiers (a bare `Unit::SpellDoneCritChance` query);
it does not invoke `AllSpellScript::OnSpellCritChance`, which only runs mid-cast (`Spell::DoAllEffectOnTarget`).
`spell_done_crit_chance_scripted` requires the same `spell`/`target` and additionally runs that hook via a
throwaway, never-cast `Spell` instance, so a script-hook-only crit bonus is observable without a real cast.
`melee_spell_damage_done_scripted` requires the same `spell`/`target`, takes `melee_spell_damage_done`'s result and
additionally runs `UnitScript::ModifySpellDamageTaken` with the player as attacker and `target` as the victim, so a
module's damage-taken hook is observable on the done side without a real cast or its crit-roll sampling.
`spell_taken_crit_chance` applies the target's native `SpellTakenCritChance` to the caster's done chance,
including target health and school conditions. It requires the same `spell` and `target`.
`aura_crit_chance` reads a
periodic aura effect's snapshotted crit chance; `aura_script_value` requires `key`. `script_melee_damage_taken`,
`script_spell_damage_taken` and `script_periodic_damage_taken` require `target` as the attacker (and `spell` for
the latter two) and return 1000 after the registered module damage-taken hooks. With `entry` they take the actor's
owned creature of that entry as the victim instead of the actor. `script_heal_received` requires
`spell` and `target` as the healer and returns 1000 after the registered heal-received hooks, with the actor as recipient.
`script_melee_hit_taken` requires `target` as the attacker and returns the mean of 2000 of its main-hand blows
on the actor before armor: the weapon roll with the melee range hooks, the done and taken bonuses and the melee
damage hooks, as `Unit::CalculateMeleeDamage` applies them.
`script_melee_damage_dealt` requires `target` as the victim and returns 1000 after the registered melee damage hooks
with the actor as the attacker, or `pet: true` to run the hooks with the actor's current pet as the attacker instead.
`script_spell_damage_dealt` and `script_periodic_damage_dealt` do the same for a `spell`'s direct damage and periodic
tick through the registered spell damage-taken and periodic damage hooks.
`script_damage_dealt` requires `target` as the victim and returns 1000 direct damage after the registered
`Unit::DealDamage` hooks (`ScriptMgr::DealDamage`) with the actor as the attacker; `periodic: true` passes it as
periodic (`DOT`) damage instead.
`set_health` also accepts a creature actor, or `pet: true` with a player actor to set its current pet's health.
`cast` also accepts a creature actor: the creature casts `spell` on `target` (itself by default) with
`TRIGGERED_FULL_MASK`, like `.cast back ... triggered`, and the step fails unless the cast starts. With
`allowed_refusal` (a `SpellCastResult` code) the step also passes when the cast is refused with exactly that code.
`triggered: false` makes the creature cast without trigger flags (`TRIGGERED_NONE`), an ordinary cast that script
hooks skipping triggered casts see.
`triggered: true` on a player actor's `cast` casts `spell` at `target` (the player by default) through
`Unit::CastSpell` with `TRIGGERED_FULL_MASK`, the way a proc or an aura casts it, instead of the cast packet. It
takes no other target fields, sends no cast failure packet and logs the result; prove it with effect assertions.
`creature_cast_result` (creature actor, `spell`) reads the result of that creature's last cast of `spell`: 0 for a
started cast, the refusal code otherwise, -1 when it has not cast it. `creature_attack` (creature actor, `target`)
sets the creature aggressive and starts its melee on the target (`CreatureAI::AttackStart`, then `Unit::Attack`); the
step fails unless the target becomes its victim. `creature_attack` with `stop: true` stops the melee and sets the
creature passive. Its swings are read with `melee_attacks_taken` on the victim, `target` the creature.
`open_item` takes `actor` and `item` and submits the native container-open packet, offering it to the
packet hooks first as `WorldSession::Update` does. `close_loot` takes `actor`
and closes its current loot window. `collect_loot` takes `actor`, collects slot zero, verifies that its full rolled
quantity reached inventory and records the item/count. With `all: true` it collects every unlooted slot in order, verifying each, and
records how many it collected. With `all: true` and a dead creature `target`, it collects ordinary slots from
that corpse's open loot window or succeeds without picking up items if the corpse was already empty. Neither
form collects quest-only slots or money.
`loot_count` and `loot_entry` report the actor's current uncollected item slots and first entry; `loot_received`
reports the inventory increase from its last successful `collect_loot`. Closed windows return zero slots/entry.
`loot_unlooted_count` reads the open window's count of items still to collect, the value that decides when the
loot counts as looted. `loot_source_entry` names the entry of the creature or gameobject whose loot the actor has open
(0 without one). `corpse_loot_template`, `corpse_loot_min_gold` and `corpse_loot_max_gold` read the open creature
corpse's template loot ID and money bounds before rate scaling. They return -1 without an open creature corpse.
`skinning_loot_chance` reads the configured chance for `item` in the default loot mode of skinning table `entry`
before rolling. It returns -1 if the item has no matching row or more than one matching row.
`fishing_event_armed` is 1 while the actor has a `.fishingevent force` event waiting for its next
open-water catch. `fishing_event_misses` counts the actor's open-water catches in a row without a fishing event while
events are enabled (the bad-luck protection count); an event resets it to 0.
The `loot_*` item metrics accept an optional `item` that keeps only the slots holding that item or a level-scaled
copy of it (entries 4400001 and up). `loot_item_armor` reads the first such slot's armor, and `loot_base_entry`
names the authored item a copy was made from. `carried_item_level`, `carried_item_required_level` and `carried_item_armor`
require `item` and return the highest item level, required level or armor among equipped and bagged items that are
that item or a copy of it, read from the item's own scaled template, or zero without one. `carried_item_stat` also
requires `stat`, an item stat type such as 7 (stamina), and returns the highest total of that stat among such items.
`carried_item_scaling_level`
returns the highest per-item level that native item scaling stored for such an item, or zero when none was stored.
`loot_slot` with `item` also picks up a copy of that item.
`creature_loot_quality_rate` requires `entry` (a creature loot id), fills that template `rolls` times (default 10000)
for the actor and reports the percentage of fills holding an item of at least `quality` (default 3, rare).
`item_loot_item_rate` requires `entry` (an item loot id, the container's item entry) and `item`, fills that template
10000 times for the actor and reports the percentage of fills holding `item`; `items` instead of `item` counts fills
holding any of the listed items.
`creature_loot_item_rate` requires `entry` (a creature loot id) and `item`, fills that template `rolls` times
(default 10000) for the actor and reports the percentage of fills holding `item`. With `quest_loot: true` it counts
only quest-required rows the actor may loot, so an actor without the quest reports zero.
`fishing_loot_item_rate` requires `entry` (a fishing loot area or zone id) and `item`, fills that template `rolls` times
(default 10000) for the actor and reports the percentage of fills holding `item`.
`gameobject_loot_item_rate` does the same for a gameobject loot id (a chest's loot `entry`) and `item`, so script
hooks that fill chest loot, such as the High-Risk Hidden Caches, take part.
`gameobject_loot_visible_item_rate` counts only fills where that item is visible to the actor (`LootItem::AllowedForPlayer`),
so loot conditions such as "not while the player owns the item" take part.
`forced_loot_count` requires `item`, adds it directly through `Loot::AddItem` with the actor as loot owner
(bypassing any loot table), and reports how many uncollected copies survive that call; a gate inside `AddItem`
that rejects the item for that actor reports zero.
`loot_slot` accepts an optional `item` to find that item in the current creature corpse's or chest's per-player
slots, then submits the native pickup request. Without it, `slot` defaults to zero. `respawn_remaining` reads a
fixture creature's remaining death-time respawn timer in seconds; summoned fixtures still use corpse-based timing.
`quest_rewarded` requires `quest` and reads the player's native rewarded status.
`has_achievement` requires `achievement` and reads whether the player has completed it.
`achievement_criteria_progress` requires `criteria` (an Achievement_Criteria.dbc id) and reads the player's counter for it.
`has_title` requires `title` (a CharTitles.dbc id) and reads whether the player has earned it.
`prepare_quest` takes `actor` and `quest`, adds the quest and required delivery items, then completes its objectives (unless `complete` is false, which leaves the quest in progress)
as fixture setup. `reward_quest` takes the same fields and optional zero-based `choice` (default 0); it checks normal
reward eligibility and invokes native reward delivery. These actions do not test quest-giver interaction or objectives.
`restore_quest_spells` takes `actor` and invokes the native restoration of spells from rewarded quests.
`action_button_packed` takes `button` and reads the complete action word, including its type.
`server_packet_u32` takes `opcode` and optional zero-based `index`, and decodes a word from the last
packet payload. It returns -1 when no such word was sent. These observe server state and packet contents.
`server_packet_u8` uses the same fields to decode a byte, with byte-sized indexes. It can inspect the result
byte in `SMSG_FRIEND_STATUS` (104) after a native `CMSG_ADD_FRIEND` (105) request.
`server_packet_u16` uses the same fields to decode a 16-bit field, with byte `offset` and 16-bit indexes.
`server_packet_guid_of` takes `opcode`, byte `offset` and `target` and returns 1 when the last payload holds that
unit's raw 64-bit GUID there (0 otherwise, -1 when too short). `server_packet_position_of` takes the same fields and
returns 1 when the payload holds the target's current `u32` map and `f32` x, y, z there (within 0.05 yd).
`server_packet_float` uses the same fields to decode a finite IEEE 754 float. With `from_end: true`,
`index: 0` reads the last float and `index: 1` the preceding float, independent of a packed GUID's size.
The recorded core packets include damage shield hits (`SMSG_SPELLDAMAGESHIELD`, 591: attacker and shield owner
GUIDs, then the spell at word 4 and the damage at word 5), spell visual kits (`SMSG_PLAY_SPELL_VISUAL`, 499: unit
GUID, then the SpellVisualKit at word 2), duel request (359), countdown (695) and completion (362), and
`SMSG_MOVE_KNOCK_BACK` (239), whose final two floats are horizontal
speed and the negated vertical speed. These observations do not simulate client movement or keyboard input.
Besides the Ascension extension opcodes (0x520 and above), the recorded packets include the learned, superseded
and removed spell notices (299, 300 and 515) that the client prints to chat, and `SMSG_TOTEM_CREATED` (1043),
whose leading byte is the zero-based totem bar slot. `SMSG_INVENTORY_CHANGE_FAILURE` (274) is recorded too; its leading byte is the
InventoryResult the client shows, for example 60 (not in combat) or 38 (you are dead).
`SMSG_TAXINODE_STATUS` (427) is recorded as well: the flight master's GUID, then at byte 8 whether its node is known
(1) or still shows the green "!" (0). `SMSG_STANDSTATE_UPDATE` (669) is recorded too; its only byte is the player's
new stand state, for example 0 (standing) or 5 (sitting in a medium chair). So is
`SMSG_CROSSED_INEBRIATION_THRESHOLD` (961): the player's GUID, then at byte 8 the new drunk state from 0 (sober) to
3 (smashed).

`relog` takes `actor`, commits the character through the native save path, logs it out, and reloads it
through the native character-login handler. It preserves saved character state and the scenario phase.
Optional `race` seeds the saved character's race through `CHAR_UPD_CHAR_RACE` and updates the character cache
before login, retaining saved pet data. This fixtures the post-service state; it does not submit a race/faction
service request or perform that service's spell, quest, faction, language or appearance conversions.
Optional `offline_seconds` moves the saved logout time that far back, so the login handler treats the character
as offline for that long (real-time item durations, rest). Optional `logout_repop: true` first runs the repop a
native logout gives a player who died without releasing (`BuildPlayerRepop`, `RepopAtGraveyard` and the finished
graveyard transfer), before the save, so the saved state matches a real logout of a dead character. `reconnect` takes `actor` and hands the character, still in the world, to a new session through the native reconnect handler (`HandlePlayerLoginToCharInWorld`), as a client restarted before its character logged out would. No login hook runs; packets recorded on the actor accumulate across both sessions.

`item_duration` requires `item` and reads the
remaining duration in seconds of the first carried copy of that item.
`item_enchantment_duration` requires `item` and `slot` and reads the remaining duration in milliseconds of the
enchantment in that slot of the first carried copy (0 without one). It first copies the player's running enchantment
timers into the item fields (`Player::UpdateEnchantmentDurations`, the sync a save performs), so the value counts down.
`race` reads the loaded unit's current race. `faction` reads its server faction template, which clients may be
sent differently (`sent_faction`). `pet_native_display` reads the guardian's native display,
which the pet save path persists and transformation removal restores.

`login_hooks` takes `actor` and replays registered player-login hooks on the current character; it does not reconnect
or reload the character from the database. Use it to exercise a repair against deliberately seeded fixture state.
Hooks read character rows synchronously, so the step first waits for a marker query queued behind every character
database write already queued, as a real login's queries are; with several character database workers a write that
another worker is still running when the marker returns can remain uncommitted.
`persisted_action_button` requires `button` and returns the spell ID `Player::_SaveActions` writes for that action
button, or zero if it holds no spell.

`spellbook_loud_supersedes_for` requires `spell` and counts the `SMSG_SUPERCEDED_SPELL` notices that swapped that spell in
while the client still held it notable (bit `0x400` of field 4 in `SpellCustomAttr`, which the "New Spell Learned"
toast tests): reading either the last pushed `SMSG_PATCH_SPELL_CUSTOM_ATTR` row for `spell` or, when none was pushed
yet, `SpellCustomAttr.dbc` itself (matching `Extensions.dll`). `spellbook_client_notable` reports `1` or `0` from the
same state. `relog` clears pushed `SpellCustomAttr` overrides.
`client_chat_lines_for` requires `spell` and counts the spell notices for it that the client prints to chat, following
Extensions.dll. A learned notice (299) is silent while the spell's last `SpellCustomAttr` row carries the quiet-learn
bit (0x40000 of the fourth attribute dword). A learned or superseded notice (300) is silent while a spell in it, or its
first rank, is listed by an indexed `SMSG_PATCH_CHARACTER_ADVANCEMENT` row (1610); a row is indexed by its second send
and every insertion of a new row clears that index; a learned or superseded notice is also silent while the added
spell's last Spell row is hidden. A learned or removed notice (515) is silent while the spell's last
`SMSG_PATCH_SPELL` row (2346) carries `SPELL_ATTR0_DO_NOT_DISPLAY` or `SPELL_ATTR0_IS_TRADESKILL`.
`client_placing_learns_for` counts the spell's learned notices sent while its last `SpellCustomAttr` row lacked the
no-placement bit (0x1000000 of the fourth attribute dword); up to level 10 the client places such a spell on an empty
button. `client_placing_supersedes_for` counts the superseded notices adding that spell while the Rank text of its last
`SMSG_PATCH_SPELL` row (the number in it) was 1 or less, or before any row was sent: up to level 10 the client places
such a spell on an empty button. `client_spell_rank_for` returns that number for the last row sent, or -1.
`client_spell_caster_aura_for` returns the CasterAuraSpell of the last `SMSG_PATCH_SPELL` row sent for `spell`, or -1
when none was sent; the client refuses a cast without that aura before the request reaches the server.
`client_spell_field` returns Spell.dbc field `field` (0 to 135, the numeric fields before the name) of that last
row, or -1 when none was sent.
`client_removals_keeping_buttons_for` counts its removed notices ending in a zero byte, which Extensions.dll
answers without clearing the spell's action buttons. `client_spell_row_restored` returns 1 when the last two
`SMSG_PATCH_SPELL` rows for `spell` are the same row, first with `SPELL_ATTR0_DO_NOT_DISPLAY` and then without.
The model reads attributes only from rows the server sent, not from the client's own tables.
`temporary_spell_replacement` requires `spell` and returns the spell ID currently standing in for it on the
player's bars. `Player::GetTemporarySpellReplacement` returns the queried spell itself when nothing replaces
it, so the unreplaced reading is that spell's own ID, never zero. It reads server-side state, not what the
client draws.
`has_talent` requires the talent rank's spell ID; passive talents are separate from the learned spellbook.
`talent_points` measures unspent points in the active specialization. `active_talent_spec` is the active talent
spec: 0 for the primary, 1 for the secondary.
`bank_bag_slots` measures the player's unlocked standard bank bag slots (0..7). `guild_bank_tabs` measures the
bank tabs of the player's guild (0..6), or `-1` without a guild.
`pet_entry` measures the player's current guardian pet entry, or the entry of the companion it summoned
(a minipet, which never occupies the guardian slot), or zero if absent; `pet_display`, `pet_scale`
and `pet_is_banker` read the same unit, and `pet_distance` is its 2D distance from the player in yards.
`pet_bearing` is that unit's direction from the player in degrees, counter-clockwise from the player's facing
(0 ahead, 90 left, 180 behind, 270 right).
`pet_knows_spell` requires `spell` and is 1 when that unit is a pet whose spellbook holds it.
`pet_spell_bar_count` counts nonempty spell entries in the current controllable pet's native action bar;
commands and reactions are excluded. It requires a pet with charm information and does not read rendered UI.
`bank_shows` counts the native bank windows the actor's session has been sent, which is what a
banker click is answered with. `system_messages` counts the chat lines the session has been sent.
`whispers_received` counts whispers the actor received from player `from` with exactly `text`.
`chat_log_rows` writes the chat log's pending rows, then counts the `coa_chat_log` rows the actor sent of
`chat_type` (`say`, `yell`, `emote`, `text_emote`, `whisper`, `party`, `party_leader`, `raid`, `raid_leader`,
`raid_warning`, `battleground`, `battleground_leader`, `guild`, `officer`, `channel`, `mail`); optional
`chat_text`, `chat_channel`, `chat_subject`, `chat_name` (the sender's name as written on the row) and `chat_target_name` must match exactly, `chat_target` names the player the row is
addressed to, `chat_emote` is the text emote id, and `chat_has_position`, `chat_has_group`, `chat_has_guild` and
`chat_has_mail_id` require that value to be set (true) or zero (false).
`chat_log_dropped` counts the chat log rows dropped since the case started because `CoA.ChatLog.MaxPendingRows`
rows were already waiting for the database; it needs `chat_log: true`.
`cast_failure` requires `spell` and reports the reason the client was told the last submitted cast of
that spell was refused, or zero if it was not refused since (the record is cleared when the scenario
submits that spell again).
`spell_cooldown_packet_ms` requires `spell` and reads the cooldown duration from the last native
`SMSG_SPELL_COOLDOWN` the session was sent for it, or -1 if none was observed; unlike `cooldown_ms`,
which reads the server-side cooldown map directly, this proves the client was actually notified.
`spell_cooldown_modify_count` requires `spell` and counts the native `SMSG_MODIFY_COOLDOWN` packets the session was
sent for that spell and its own player since the scenario started. `Player::ModifySpellCooldown` sends one per
shortening that leaves the cooldown running; a longer cooldown is sent as `SMSG_SPELL_COOLDOWN` instead, and a
shortening that ends the cooldown as `SMSG_CLEAR_COOLDOWN` (see `client_cooldown_clears`).
`item_loot_releases` counts the `SMSG_LOOT_RELEASE_RESPONSE` packets the actor's session was sent for an item, which
is how a custom item opening tells the client to leave the looting state it entered on `CMSG_OPEN_ITEM`.
`sent_aura_amount` requires `spell` and accepts `effect` (0..2, default 0). It reads that effect's amount from the
last `SMSG_ASCENSION_AURA_AMOUNT` the actor's session was sent for its own aura, which feeds the `$wN` tooltip tokens,
and fails if none was observed; the actor needs `ascension_client` set. Unlike `aura_amount`, which reads the server-side
aura effect, this proves what the client was told.
`pet_aura_stacks`
requires `spell`, accepts `caster` for aura ownership, and returns zero if the pet or aura is absent.
`pet_aura_amount` and `pet_aura_amplitude_ms` accept `effect` and read its amount or tick interval.
`pet_aura_duration_ms` reads the same pet aura's remaining duration, and returns zero if the pet or aura is absent.
`spell_energize_count` and `spell_energize_total` observe native instant and periodic energize logs, excluding
ordinary regeneration. They require `spell`; optional `power`, `target`, `pet` and `target_pet` filter
resource type, recipient and current pets; `caster_entry` reads the logs of any creature of that entry instead. The total is the logged nominal gain before the resource cap.

`pet_max_health`, `pet_attack_power` and `pet_run_speed_rate` read the current pet's totals and require a present pet.
`charm_entry` and `charm_aura_stacks` observe the player's charmed unit in the same way.
`charm_distance` is the 2D distance from the player to its charmed unit, or -1 without one.
`controls_self` checks that the player's movement controller is their own character. `charmed` reads 1 while a
charmer holds the player (`Unit::IsCharmed`), else 0.
`private_instance` checks membership in a scripted private map such as Manastorm.
`dynamic_object` checks for the player's ground effect with the specified `spell`.
`dynamic_object_count` counts the player's live ground effects with that `spell`, so overlapping casts can be
told apart; with `caster` (a scenario unit) it counts that unit's ground effects within the player's grid instead.
`dynamic_object_duration_ms` measures its remaining duration, or zero when absent.
`dynamic_object_height` reads how far, in yards, the player's oldest ground effect with that `spell` sits above
the map's top terrain/collision height at its X/Y; it fails when no such ground effect exists.
`dynamic_object_radius` reads that ground effect's radius field in yards (the area its aura fills), and
`dynamic_object_size` its object size (the term the distance check adds to the unit's combat reach); both read
zero when no such ground effect exists and change nothing.
`display_id` reads the unit's selected server display ID; it does not verify client rendering or animations.
`target_entry` reads the entry of the unit's current target, or zero without one.
`unit_target` with a `target` returns one while that unit is the actor's current target (`UNIT_FIELD_TARGET`, set
by a creature's cast focus), otherwise zero.
`global_cooldown_ms` requires `spell` and reads the remaining native global cooldown for its recovery category.
Player commands retain normal permission and gameplay checks; verify their effects with assertions.
`owned_creature_count` requires a player and `entry`. It counts living creatures of that entry owned, created or summoned by
the player, in the same phase and within 100 yards, including summons outside the guardian-pet slot.
`creator_only: true` restricts that count to creatures whose native creator GUID is the player.
`owned_creature_summon_count` requires a player and `entry`. It counts every creature of that entry that entered the
world since the run began with the player as its owner, else its summoner, else its creator, alive or not: a running
summon count for summons that leave no spell event.
`controlled_aura_count` requires `spell` and counts the actor's living controlled units (pets, guardians and
minions of any entry) that carry that aura. `controlled_aura_min_damage` and `controlled_aura_max_damage` return
the main-hand `UNIT_FIELD_MINDAMAGE`/`UNIT_FIELD_MAXDAMAGE` of the first such unit: the range its melee swing
rolls in before armor, critical strikes and the victim's modifiers.
This observes creator metadata; it does not establish a rendered owner title.
An optional `spell` restricts the count to creatures with that aura; `caster` can select its aura owner. `min_distance` keeps creatures at least that many yards from the player (2D), and `owner_display: true` those wearing the player's display.
`ranged_weapon_subclass` (0..20) restricts the count to creatures carrying a weapon of that item subclass
in their ranged virtual equipment slot; subclass 2 means bows. This observes server equipment, not client rendering.
`sheath_state` (0..2) restricts it to creatures whose server sheath state is unarmed, melee or ranged (2).
`target` restricts it to creatures whose current victim is that scenario unit.
`owned_creature_remaining_ms` requires a player and `entry`. It reads the remaining lifetime timer, in milliseconds,
of the one living timed-despawn summon of that entry selected as `owned_creature_count` does, or -1 when none is
present; it fails with more than one such creature or a summon of another despawn type. The timer counts down on the
summon's own updates, so two reads taken at the same step after their casts compare lifetimes without the removal lag.
`owned_creature_spacing` requires a player and `entry`. It reads the smallest 2D distance between two of those
living creatures, selected as `owned_creature_count` does, or zero when fewer than two are present.
`owned_creature_visible` requires a player and `entry` and reads one matching summon's server visibility,
returning zero when absent. Pair it with a count assertion when checking a hidden helper.
`owned_creature_spell_hit_chance` requires a player and a present owned creature selected by `entry`.
It reads that creature's native spell hit modifier. `set_aura` accepts `owned_entry` to select the same type
of owned creature within 100 yards and the player's phase; it cannot also select `pet: true`.
`owned_creature_attackable` requires the owning player, a present creature `entry` and a `target` unit.
`owned_creature_sent_faction` requires the owning player, a present creature `entry` and a viewing `target` player; it
reads the last faction template value update that player received for the creature (0 when none arrived).
It reads whether that target can attack the summon through the native `IsValidAttackTarget` check.
`owned_creature_victim` requires the owning player, a present creature `entry` and a `target` unit.
It returns one while that unit is the summon's current victim.
`owned_creature_distance_2d` requires the owning player, a present creature `entry` and a `target` unit, and
reads the exact 2D distance from the summon to that unit.
`owned_creature_combat_reach` and `owned_creature_position_x`, `_y`, `_z` require the owning player and a present
creature `entry` and read that summon's combat reach and position.
`pet_casting` requires the player's present native pet and reads its casting flag and active non-melee spell.
Use it to observe channel completion before submitting another ordinary pet cast;
aura expiry is a separate event.

`owned_creature_weapon_damage_min` requires a player and `entry`. It returns the lowest minimum weapon damage (`UNIT_FIELD_MINDAMAGE`) across their living
owned creatures of that entry in the same phase and within 100 yards, so every copy of a guardian must meet an asserted `min`; zero when there are none.
`owned_creature_armor` requires a player and a present owned creature selected by `entry`. It reads that creature's
native `GetArmor()`, zero when absent. `owned_creature_max_health` and `owned_creature_health` read the same
creature's `GetMaxHealth()` and `GetHealth()` and require it to be present.
`owned_creature_health_modifier` reads the same creature's unrounded `UNIT_MOD_HEALTH` parts as floats: `part` 0
the base value, 1 the base percent, 2 the total value, 3 the total percent (a read only, ADR 0528).
`power_type` reads a player's display power type (`getPowerType()`), `active_power` whether `HasActivePowerType(power)`
holds for `power` 0..6, scripts included (reads only, ADR 0529).
`owned_creature_stat` reads the same creature's `GetStat(stat)` for `stat` 0 to 4 (Strength, Agility, Stamina,
Intellect, Spirit) and requires it to be present (a read only, ADR 0480).
`owned_creature_aura_max_duration_ms` reads the maximum duration of the aura `spell` on the same creature (0 when
absent; a read only, ADR 0484).
`owned_creature_aura_type_count` counts the active aura effects of `aura_type` (1 to 366) on the same creature,
so a partly immune application (an aura whose `aura_type` effect was blocked) reads 0 (a read only, ADR 1535).
`owned_creature_applied_aura_count` reads how many aura applications the same creature holds (any caster) and
lists them in the step record as `auras`: `spell`, `caster` (GUID), `caster_entry`, `stacks` and `duration_ms` of
each (a read only, ADR 0652).
`owned_creature_spell_cast_count` counts the casts of `spell` by that owned creature in its map instance (the
harness cast counter), and `game_time_ms` reads the server's game time in milliseconds (reads only, ADR 0485).
`owned_creature_total_cast_count` counts the casts of a living owned creature of `entry` in its map instance across all
spells (or of one optional `spell`), with optional boolean `triggered` (default `true`; `false` counts only
non-triggered casts so triggered sub-effects do not inflate a single cast) and optional boolean `cumulative` (default
`false`; `true` reads the cumulative count across all summons of `entry` owned by `actor`, remaining readable after
despawn); returns `-1` when `cumulative` is `false` and no living owned creature of `entry` is present (read only,
ADR 1296).
`owned_creature_copy_x` and `owned_creature_copy_y` read the X and Y world coordinates of the `index`-th (`0..31`)
living owned creature of `entry` sorted ascending by GUID (returning `NaN` when fewer than `index + 1` living copies
exist; read only, ADR 1311).
`owned_creature_attack_time_ms` and `owned_creature_crit_chance` read the same creature's main-hand swing interval
(`UNIT_FIELD_BASEATTACKTIME`) and its melee crit chance against the unit named by `target`.
`owned_creature_run_speed_rate`, `owned_creature_attack_power`, `owned_creature_spell_power`,
`owned_creature_resistance`, `owned_creature_melee_hit_chance` and `owned_creature_cast_speed` read the same creature's
`GetSpeedRate(MOVE_RUN)`, `GetTotalAttackPowerValue(BASE_ATTACK)`, `SpellBaseDamageBonusDone` for `school_mask`
(default Shadow), `GetResistance(school)`, `m_modMeleeHitChance` and `UNIT_MOD_CAST_SPEED`.
`owned_creature_threat` reads the threat the creature named by `target` holds against it.
`owned_creature_power` reads the same creature's current `power` (default mana).
`repair_at` (`owner`, `entry`) sends the actor's repair-all request (`CMSG_REPAIR_ITEM` through
`WorldSession::HandleRepairItemOpcode`) to the creature of `entry` that `owner` has out, or to no creature when
`owner` has none; the server's NPC flag, distance and reaction checks decide. `durability_loss` (`percent`) wears every
equipped item of the actor by that percent of its maximum (`Player::DurabilityLossAll`), a precondition fixture.
`equipped_durability` reads the sum of the current durability of the actor's equipped items, or of those of
entry `item`.
`owned_creature_react_state` reads the same creature's `GetReactState()` (0 passive, 1 defensive, 2 aggressive).
`owned_creature_avoided_count` counts the swings of creatures of `entry` that their victim dodged or parried, from the
victim state of every `SMSG_ATTACKERSTATEUPDATE` the actor received.
`melee_blocks_taken_count` and `melee_blocks_taken_total` count and sum `blocked_amount` on incoming
`SMSG_ATTACKERSTATEUPDATE` hits carrying `HITINFO_BLOCK` for the player `actor`, with optional `block_kind`
(`all` default, `normal` partial block equal to `GetShieldBlockValue()`, `critical` partial block equal to
`2 * GetShieldBlockValue()`, `other` partial block with any other amount, and `full` for `VICTIMSTATE_BLOCKS` on
`melee_blocks_taken_count` only; reads only, ADR 1310).
`owned_creature_threat_multiplier` and `threat_multiplier` (the actor) read the threat multiplier the threat manager
applies for `school_mask` (default Physical), `GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_THREAT)`.
`owned_creature_spell_crit_chance` reads the owned creature's base spell crit chance (`m_baseSpellCritChance`).
`owned_creature_school_spell_crit_chance` reads the same creature's spell crit chance for `school_mask` (default
Frost), `SpellDoneCritChance` with the magic probe `spell` and no victim: the base, the school crit auras (aura 71)
and the owner's crit spell modifiers on the probe. It requires `spell`, a magic spell.
`melee_crit_chance_against` reads the player's melee crit chance against the unit named by `target`
(`GetUnitCriticalChance(BASE_ATTACK)`, the conditional crit modifiers included).
`ranged_taken_crit_chance` reads the player's ranged crit chance against the unit named by `target`
(`GetUnitCriticalChance(RANGED_ATTACK)`): own field plus target-side terms, contrast on the same target. Its evidence
row is a state read promised by the crit words, proven by the learned contrast (ADR 0746).
`owned_gameobject_count` requires a player and `entry`. It counts their summoned gameobjects of that entry
in the same phase and within 100 yards. `gameobject_display` reads the native display id shared by every owned
object of that entry and fails when they differ. `gameobject_scale` reads the single owned object's native
scale. Both return zero when absent and do not verify client rendering.
`gameobject_remaining_ms` uses the same lookup and requires exactly
one object when present; it returns the remaining lifetime with one-second precision, zero when absent,
or -1 for an object without an expiry. Moving out of range is not proof of despawn.
`at_homebind` checks that the player is on their homebind map and within five yards of its position.
`summon_pending` is 1 while the player has an unanswered summon request (meeting stone, ritual or warlock summon).
`use_gameobject` keeps normal interaction-distance and usability checks. It does not inspect a rendered UI.
The [portable gadgets scenario](scenarios/portable-gadgets.json) checks item summons, lifetimes, portal
teleports and expiry. It requires `mod-portablemail`; mailbox and altar client interfaces are not tested.
`power`/`max_power` and `pet_power`/`pet_max_power` accept a numeric `power` (0..6).
`mana_regen` and `mana_regen_interrupted` read the player's owner-visible mana regeneration fields in
mana per second, outside and inside the five-second rule. `resting` reads the native resting player flag and
`free_for_all_pvp` the native free-for-all PvP flag the player's own client receives.
`pvp_flagged` reads whether any unit carries the native PvP flag (`Unit::IsPvP`).
A `pvp` step with `enabled: true` fails unless the player ends up flagged; `expect_flag: false` expects the request
to be refused instead, so the step fails if the player is flagged.
`track_creature_type` reads whether a player's PLAYER_TRACK_CREATURES field holds the bit of creature type `id`
(1 to 32), the field SPELL_AURA_TRACK_CREATURES sets.
`sent_mana_regen` and `sent_mana_regen_interrupted` decode those fields from native values-update packets
received by the owner's session, returning -1 until the field has been observed. These metrics do not
inspect a rendered resource bar.
The pet queries require a player with a current pet. Aura metrics optionally accept `caster` to select
ownership; `aura_visible` observes whether the native aura application occupies a client-visible buff slot.
`aura_seen_icons`, `aura_seen_count` and `aura_seen_group_icons` need a viewing `target` player and read what that
player's session was sent about the actor: the buff icons of `spell` its `SMSG_AURA_UPDATE` and
`SMSG_AURA_UPDATE_ALL` packets leave in the actor's aura slots, the stack count of the last such icon, and the
entries of `spell` its `SMSG_PARTY_MEMBER_STATS` and `SMSG_PARTY_MEMBER_STATS_FULL` packets leave listed for the
actor as a group member. The viewer may be the actor itself. All three ignore `caster`. With `pet` true,
`aura_seen_icons` and `aura_seen_count` read the actor's current pet instead.
`aura_amount` also accepts an effect index (0..2, default 0). Missing auras yield zero;
check aura presence separately when zero is a valid effect amount. Permanent aura duration is -1.

### Destiny Weaver regressions

`scenarios/destiny-weaver-scaling.json` checks deferred scaling choices, armor debuffs, creature values
updates after level changes, fractional damage accumulation, and ordinary damage with scaling off.
It requires `DestinyWeaver.Enable=1`, `DestinyWeaver.LevelScaling=1`, `DestinyWeaver.Scaling.Offset=4`,
and `CoA.QuestLevelScaling=1`. Spell 705798 supplies one base damage without critical hits;
Faerie Fire (770) supplies a 5% armor reduction. Spell 705798 uses melee hit resolution, so the fixture
sets melee hit and expertise as well as spell hit. Template 1501 has HealthModifier 0.93: the level-1
fixture's real pool remains 40 HP while its level-55 view has 2,432 HP. Ten one-damage hits cannot remove
a whole real HP; 67 remove one.

`scenarios/skinning-dungeon-scaled-view.json` and `scenarios/skinning-open-world-level-scaling.json` need the
same settings: the skinning requirement follows a view that lowers a dungeon creature, never one that lifts it.

`scenarios/destiny-weaver-quest-fallback.json` requires a separate run with `DestinyWeaver.Enable=0`
and `CoA.QuestLevelScaling=1`. Quest 7 must still follow its QuestTemplateScaling.dbc row to level 20 and
award XP.

The `level_scaling_packet` action takes a player `actor` and `value` (0 or 1). It sends the existing
four-byte request through the early packet hook on a worker, verifies that player state has not changed
before a player update, then leaves subsequent assertions to verify the queued choice took effect.
It tests dispatch and deferral, not a real socket, packet delivery, or every possible concurrent schedule.

`view_level` takes a player `actor` and unit `target` and queries the target-relative combat level.
`level_for_target` and `reward_level_for_target` take the same arguments and return the level the actor rolls
against the target and the level its rewards use; `defense_skill_for_target` returns the actor's defense skill against
the target and `weapon_skill_for_target` its weapon skill (optional `hand` 0 main, 1 off, 2 ranged, default 0).
`honor_points` takes a player `actor` and returns its honor points.
`sent_level`, `sent_max_health` and `sent_faction` (the faction template) use the same fields and observe
values-only object updates emitted to the socketless session. They return zero until the corresponding field has been observed; they do not
force updates or inspect client rendering. `sent_free_for_all_pvp` takes the same `actor` and `target` and returns 1
when the last observed `UNIT_FIELD_BYTES_2` sent to the `actor` for the `target` carries the free-for-all PvP flag,
0 when it does not, or -1 before that field is observed.
`sent_visible_item` takes a `slot` like `visible_item` and returns the
item entry the `actor` was last sent for the `target` player's visible item in that slot, or -1 before one is
observed. `lfg_dungeon_disabled` takes an LFGDungeons.dbc `dungeon` id and
returns 1 when the `disables` table locks that dungeon's map and difficulty out of Dungeon Finder, otherwise 0.
`lfg_lock_status` takes a player `actor` and an LFGDungeons.dbc `dungeon` id and returns the lock status the
server lists for that dungeon in the player's Dungeon Finder info (0 when it is not locked, otherwise the
`LfgLockStatusType`, such as 2 too low level or 4 too low gear score).
`lfg_state` takes a player `actor` and returns its native Dungeon Finder state (0 none, 1 role check, 2 queued,
3 proposal, 4 vote kick, 5 in dungeon, 6 finished dungeon, 7 raid browser).
`lfg_selected_dungeon_count` takes a player `actor` and returns how many dungeons the server keeps as that player's
Dungeon Finder selection; `lfg_selected_dungeon` also takes an LFGDungeons.dbc `dungeon` id and returns 1 when the
selection holds it, otherwise 0.
`lfg_need_allowed` takes a player `actor` and an `item` entry and returns 1 when the native Dungeon Finder
loot rule lets the actor roll Need on that item at the actor's position, otherwise 0. Outside a Dungeon Finder
group or its dungeon every item returns 1.
`item_usable` takes a player `actor` and an `item` entry and returns 1 when the native `Player::CanUseItem` check
on the item template (class, race, level, skill, spell and reputation requirements) accepts the actor, otherwise 0.
`in_arena` takes a player `actor` and returns 1 while that player is inside an arena match.
`arena_points` takes a player `actor` and returns the arena points the player holds.
`battleground_status` takes a player `actor` and returns the native status of the player's battleground
(1 waiting for the queue, 2 preparation, 3 in progress, 4 ended and waiting to close), or -1 outside one.
`battleground_team` takes a player `actor` and returns the side that player fights for inside a battleground or
arena (0 Alliance, 1 Horde), or -1 outside one. `team` returns the player's current team (0 Alliance, 1 Horde),
which a cross-faction battleground replaces while the player is inside it. `name_query_race` returns the race the
server sends for that player in name query responses, from which the client places a battleground scoreboard row.
`arena_team_members`, `arena_team_season_games` and `arena_team_season_wins` take a player `actor` and arena
`slot` (0 2v2, 1 3v3, 2 5v5) and read the team in that slot: its member count (0 without a team), or its
season games and wins (-1 without a team).
`creature_query_rank` takes a player `actor` and creature `entry` and returns the rank of the
last creature query response delivered to that session, or -1 before one arrives.
`creature_query_quest_item` takes the same arguments plus `item` and returns 1 when that response lists the item
among the creature's quest drops (`creature_questitem`), 0 when it does not, or -1 before one arrives.
`quest_level` and `quest_xp` take a player `actor` and `quest`
and query the native quest level and XP calculations without awarding a reward.
`quest_log_sent_level` and `quest_log_sent_xp` take the same arguments and return the last level or reward XP
sent for that quest's log slot in `SMSG_UPDATE_OBJECT_ADDON` (fields 61 and 36 + slot), or -1 before one arrives.
`sent_average_item_level` takes a player `actor` and returns the last average item level sent for that player in
`SMSG_UPDATE_OBJECT_ADDON` (field 5), ignoring other fields and objects, or -1 before one arrives.
`sent_average_item_level_count` counts those updates among the retained payloads; snapshot it before a teleport
or other event to prove that the event resent the value.
`sent_loot_preview_flag` takes a player `actor` and returns the last loot preview flag (`0` or `1`) sent for that
player in `SMSG_UPDATE_OBJECT_ADDON` (field 87), or -1 before one arrives.
`sent_loot_preview_flag_count` counts those updates among the retained payloads.
`quest_offer_sent_xp` reads the reward XP in the last native `SMSG_QUESTGIVER_OFFER_REWARD` for that quest,
or -1 before the session receives a reward offer.
`quest_query_scaled` takes the same arguments and returns 1 when the last quest query response for that quest
carried the client's scaled-quest flag `0x01000000`, 0 when it did not, or -1 before one arrives.
`quest_query_reward_choice` takes the same arguments and returns the first choice reward item id in the last quest
query response for that quest, or -1 before one arrives.
`quest_query_text_contains` takes the same arguments plus `text` and returns 1 when the last quest query response
for that quest contains that text anywhere (title, log, tracker or completion strings), 0 when it does not, or -1
before one arrives.
`quest_query_type` takes the same arguments and returns the quest type (`QuestInfoID`, 1 for Group) in the last quest
query response for that quest, or -1 before one arrives.
`quest_query_sort` takes the same arguments and returns the quest's zone or sort (`QuestSortID`; an AreaTable id, or a
negative QuestSort id) in the last quest query response for that quest, or -1 before one arrives.

`dungeon_difficulty_packet` takes a player `actor` and `value` (0, 1 or 2), sends the native dungeon
selection packet through the packet hook and typed session handler, and does not bypass its group or
in-instance restrictions. `raid_difficulty_packet` does the same for raids with `value` 0-3 (3 is Ascended).
`instance_lock_response` answers the instance lock warning of an `actor` with `accept` true or false.
A `teleport` step with `ignore_access: true` skips the entry checks, as the scenario `location` does, so a solo
actor can enter a raid on the difficulty it selected outside. `map_id` and `map_difficulty` observe the current
map after a normal teleport. `keep_combat: true` teleports without the core's `CombatStop()`, so an attack
started before the teleport is still running when the actor lands.
`nearby_creature_template` requires `entry` and exactly one creature within 60 yards, then returns its
selected difficulty template. `spawn_respawn_remaining` requires a player and a `spawn` (its database guid; a creature unless `spawn_type`
is `gameobject`) and returns the seconds until the actor's map respawns that spawn, from the map's saved respawn times
(zero when none is saved). `loot_gear_item_level` returns the first unlooted weapon/armor item's level in
the current loot window (zero if absent). The three `vanilla-dungeons-*` scenarios use these to check
all 19 map/mode pairs per tier and a real VanCleef killing blow, without a GM access bypass.
`nearest_creature_distance` requires player `entry` and reads the 2D distance from the player to the nearest living creature with that entry in its phase within 60 yards, or -1 when there is none.
An optional `radius` (yards, at most 200) replaces the 60-yard search.
`nearby_creature_orientation` requires a player and `entry`, and returns the orientation in radians (0 to 2 pi) of the
nearest living creature with that entry within 60 yards; it requires one to exist there.
`nearby_creature_height` takes the same creature and returns its height in yards above the unit `target` (an actor
or creature alias), negative when below it.
`nearby_creature_count` requires a player and `entry`, and counts living creatures in the same phase within
60 yards. Optional `min_level` and `max_level` filter their native levels; `min_home_distance` keeps creatures
at least that many yards from their own home positions (2D), and `spell` those carrying that aura. This can
observe movement and auras of native summons without creating or controlling them.
With `dead: true` it counts dead creatures (corpses) of `entry` in the player's phase instead, under the same
filters.
`map_creature_count` requires a player and counts living spawned creatures loaded anywhere on the player's map,
in any phase, of `entry` or of any entry in the list `entries` when given and of every entry otherwise; a spawn
whose grid is not loaded is not counted.
`map_creatures_below_floor` requires a player and counts those loaded living spawns that stand more than 3 yards
below the floor under them, or over no floor at all. The floor is searched downward from the higher of the
creature's current Z and its spawn Z, so a creature that sank through the ground counts while one that walked
down a ramp does not. Each one counted is logged with its spawn id, position and floor.
`nearby_gameobject_count` takes `entry` (or `entries`, a list) and counts those gameobjects within 20 yards in the
actor's phase.
`nearby_gameobject_flags` takes `entry` and returns the `GameObjectFlags` the client gets for the nearest such
gameobject within 20 yards (4 is `GO_FLAG_INTERACT_COND`, which keeps the client from using it), and
`nearby_gameobject_quest` the quest a goober requires (0 for none); both return -1 when there is no such gameobject.
`nearby_gameobject_state` takes `entry` and returns the state of the nearest such gameobject within 20 yards
(0 open, 1 closed, 99 none).
`nearby_gameobject_scale` takes `entry` and returns the object scale of the nearest such gameobject within
20 yards (0 when none).
`nearby_gameobject_orientation` takes `entry` and returns the orientation in radians (0 to 2 pi) of the nearest such
gameobject within 20 yards; it requires a gameobject to exist there.
`nearby_gameobject_display` takes `entry` and returns the display id the server sends for the nearest such
gameobject within 20 yards (0 when none); it does not verify client rendering.
`nearby_gameobject_ground_offset` takes `entry` and returns the nearest such gameobject's Z minus the map's terrain
height under it (negative when buried); it requires a gameobject to exist within 20 yards.
`nearby_gameobject_at_client` takes `entry` and is 1 while the nearest such gameobject within 20 yards is in
the player's client-visible set. Owners always see their own objects, so per-player visibility needs a world spawn.
`nearby_gameobject_client_activate` takes `entry` and `actor` and is 1 while the last values update the actor's client
received for the nearest such gameobject within 20 yards set its quest-activate flag, 0 when it cleared it, and -1
when no values update for it arrived (create blocks are not read).
`voidportal_group` returns the active Void Portal spawn group id, or 0 while the manager has no portal up.
### Encounter timelines

`encounter_start` records the native events of the boss's map instance and phase, timestamped in game time, until
the case ends. The [timeline scenario](scenarios/timeline-player-casts.json) checks it with three player casts.
Each event has a `source_entry` (the creature entry of its source, 0 for players), `spell`, `target` and `value`:

| Event | Source, target and value |
| --- | --- |
| `cast` | Every successful cast, including triggered ones: the caster, the spell's explicit unit target. |
| `aura_applied` | Each application or added stack: the aura's caster, the unit carrying it, `value` the stack count. |
| `aura_removed` | The aura's caster, the unit that lost it, `value` the native `AuraRemoveMode`. |
| `death` | The unit that died is both source and target. |
| `enter_combat` | A creature engaging, and its first victim. The boss's first engagement is time zero. |
| `evade` | A creature entering evade mode, `value` the native evade reason. |
| `spawn` | A creature added to the world, including summons. |
| `boss_state` | An instance boss state change, `value` the new `EncounterState`. |
| `aura_stack` | A changed stack count (`Aura::SetStackAmount`, also through `ModStackAmount`): the aura's caster, the unit carrying it, `value` the new count, `previous` the count before. |

Timeline metrics read the recording on `snapshot` and `assert`; their `actor` is required but not used. Each takes
`event`, optional `spell`, `source_entry`, `target_actors` and `exclude_target_actors` (lists of scenario actor
ids that the event's target must or must not be), and with `boss_state` only, `state` (`NOT_STARTED`,
`IN_PROGRESS`, `FAIL`, `DONE` or `SPECIAL`). `timeline_count` counts matching events. `timeline_first_ms` is the
first match's time from the boss's engagement, or from `encounter_start` before it, and negative for an event
before the engagement. `timeline_interval_min_ms`, `timeline_interval_max_ms` and `timeline_interval_median_ms`
(the mean of the two middle values for an even count) read the gaps between consecutive matches. Without a match,
or with fewer than two for the intervals, they are not a number and the assertion fails. Express order with a
`snapshot` of one event's `timeline_first_ms` and an assertion `relative_to` it: a positive difference means the
asserted event came later.

The case result gains `timeline`, an array of `{at_ms, event, source_entry, spell, target, value}` with `at_ms`
from `encounter_start` and `target` the scenario actor id, else the native GUID, else empty. It is written whether
the case passes or fails, so an uncertain expectation keeps its evidence.

### Event times

Every cast packet (`SMSG_SPELL_GO`), spell damage and healing log (direct and periodic), energize log and damaging
melee swing that a player actor receives is stamped in game time on arrival, without an encounter. The metrics
`event_first_ms`, `event_interval_min_ms`, `event_interval_max_ms` and `event_interval_median_ms` read those stamps;
their `actor` is the player whose received events are read. Each takes a `stream`:

| `stream` | Events | Filters |
| --- | --- | --- |
| `spell_damage` | positive damage logs of `spell` (direct and periodic) | `caster`, `target`, `critical` |
| `spell_heal` | positive heal logs of `spell` (direct and periodic) | `caster`, `target`, `critical` |
| `spell_energize` | energize logs of `spell` (direct and periodic) | `caster`, `target` |
| `melee_hit` | the actor's own damaging swings | `hand` (0 or 1), `critical` |

`caster` and `target` name scenario units; the caster defaults to the actor. `since_spell` keeps only the events
at or after the latest received cast of that spell by the same caster (the actor for `melee_hit`), and is not a
number when no such cast arrived. `event_first_ms` needs it and is the first kept event's time after that cast.
The intervals are the gaps between consecutive kept events (the median is the mean of the two middle values for an
even count), not a number with fewer than two. A stamp has the resolution of the world update that sent its packet:
up to 25 ms in a `wait` on the simulated clock, and creatures update at most once per `MapUpdateInterval`
([fidelity limits](../../docs/coa/verification.md#fidelity-limits)). The
[event times scenario](scenarios/event-times-periodic-damage.json) reads the ticks of a 3000 ms periodic damage with
and without an encounter.

### Raid bot roles

A player with a `role` (`tank`, `healer`, `melee` or `ranged`) acts on its own every world tick while an encounter
is active, from `encounter_start` to the end of the case, as long as it is alive and in the boss's map. No bot acts
while the boss is missing or dead. `rotation` lists spell ids, the first castable one wins; `heal_spell` is
required for a healer and only for one; a tank may add `taunt_spell`. A healer takes no `rotation` and a ranged
role needs one. A spell is castable when the player knows it (`HasActiveSpell`), is not casting, has no queued
cast and the native `Spell::CheckPetCast` probe, which runs the full `Spell::CheckCast` (cooldowns, power, range,
facing, line of sight, caster auras), accepts it. Casts go through `CMSG_CAST_SPELL` and swings through
`CMSG_ATTACKSWING`, like the `cast` and `attack` actions. Each tick tanks act first. Melee and ranged bots wait
until the boss's current victim is a tank, so the tank holds the first threat; healers act at any time.

| Role | Each tick |
| --- | --- |
| `tank` | Holds the threat floor, teleports in front of the boss when out of native melee range, turns to face it, swings at it, casts `taunt_spell` when the boss targets someone else, otherwise its rotation on the boss. |
| `melee` | The same behind the boss, without a taunt. |
| `ranged` | Stays in place; within 30 yards of the boss it turns to face it and casts its rotation on it. |
| `healer` | Stays in place and casts `heal_spell` on the living scenario player within 40 yards with the lowest health below 90 percent (the first listed on a tie). |

Optional `rotation_assist: true` (boolean, default false, only with a `role`) makes the bot choose its damage
and heal spells with the [`.rotation` selection](../../docs/coa/rotation-assist.md) of its active CoA
specialization whenever that specialization has imported rules: a damage role asks for a spell on the boss, a
healer for a heal on the patient chosen as above. The choice is still asked only while the bot is not casting and
has no queued cast, and still goes through `CMSG_CAST_SPELL`. The bot then never falls back to `rotation` or
`heal_spell` during the fight; those stay required where they are today and are the spells it casts when it does
not opt in, has no active specialization, or its specialization has no rules. The rotation never chooses a taunt,
so a tank's `taunt_spell` keeps running before its rotation. Harness bots ignore `CoA.RotationAssist.Enable`,
which gates only the player command. All 21 CoA classes (12-32) have rules for all 70 of their specializations
(1-63 and 95-101); a character without an active specialization, the ten stock classes and HERO (94) use the
scenario spells. Rules existing does not mean each profile is tuned: Starcaller Hydromancy (45) has 9 rules and
Spirit Mage Runic (61) 10.

Bots do not dodge mechanics. The [raid bot scenario](scenarios/raid-bots-tank-healer.json) runs a tank, a melee
bot casting its rotation and a healer against a defensive fixture, whose swings must land only on the tank.
[`raid-bots-rotation-assist`](scenarios/raid-bots-rotation-assist.json) adds an Incineration Pyromancer with
`rotation_assist` next to a tank and a healer that use their scenario spells, and checks that it casts Ignite once
and then Flare Bolt, never its scenario fallback Fire Blast, while it stands within Fire Blast's 20 yd range.

### World placement

Placement metrics compare a spawn's stored position (`creature` and `gameobject` rows, as loaded) with the ground
the server computes from its static data: the `.map` terrain and the vmap models of the spawn's base map, the
same for every lane whatever grids other cases loaded. Gameobject models, including platforms built from
gameobjects, are not ground. The ground under a point is the native `Map::GetHeight` result searched 50 yards down
from 2 yards above it; without one, the `.map` terrain height. Liquid comes from `Map::GetLiquidData`. The
metrics need `vmap.enableHeight = 1` and fail with "VMap height calculation is disabled" otherwise. Their `actor`
must be a player but is not used.

| Metric | Fields | Value |
| --- | --- | --- |
| `spawn_ground_gap` | `guid`, `spawn_type` | The spawn's height above its ground in yards, negative under it. Fails "No ground found for the spawn" without ground. |
| `spawn_placement` | `guid`, `spawn_type`, `tolerance` | The verdict code below. |
| `spawn_submerged` | `guid`, `spawn_type` | 1 when the spawn is below a liquid surface, else 0. |
| `spawn_display_state` | `guid`, `spawn_type` | The worst state of the spawn's displays: 0 `missing`, 1 `server_only`, 2 `client`. Fails "Spawn has no display to check" without a display. |
| `spawn_stand_state` | `guid`, `spawn_type` (`creature` only) | The creature's effective `creature_addon.bytes1` (else template addon) low byte: the `UNIT_STAND_STATE` a load applies, 0 `stand` without an addon. Fails "Stand state metric needs a creature spawn" for a gameobject. |
| `spawn_clearance` | `guid`, `spawn_type` | Yards from the spawn to the nearest vmap model (building, wall, prop) along 24 level rays at 0.6, 1.2 and 1.8 yd above it, capped at 10. |
| `spawn_headroom` | `guid`, `spawn_type` | Yards from 0.3 yd above the spawn straight up to the nearest vmap model (a roof or an overhang), capped at 10. |
| `spawn_distance` | `guid`, `spawn_type`, `x`, `y`, `z` | Yards from the spawn's loaded position to the point, in 3D. |
| `point_ground_gap` | `map`, `x`, `y`, `z` | The point's height above its ground, as for a spawn. Fails "No ground found for the point". |
| `point_placement` | `map`, `x`, `y`, `z`, `tolerance` | The verdict code of the point, phase 1, without exemptions. |

`spawn_clearance` and `spawn_headroom` cast their rays through `StaticMapTree::GetObjectHitPos`, so the `.map`
terrain and gameobjects do not count. They need `vmap.enableLOS = 1` and fail "VMap line of sight is disabled"
otherwise.

`guid` is the spawn id and `spawn_type` `creature` or `gameobject`. `tolerance` (yards, more than 0 and at most 10)
is required on the two verdict metrics and allowed only there: each scenario states its own bound, as it does
with `min` and `max` on a gap. Verdict codes:

| Code | Verdict | Rule |
| --- | --- | --- |
| 0 | `grounded` | The gap is within the tolerance. |
| 1 | `floating` | The gap exceeds the tolerance and no exemption applies. |
| 2 | `under_ground` | The gap is below minus the tolerance, or there is neither ground nor liquid. No exemption applies. |
| 3 | `exempt` | Above the tolerance, but the spawn may float, is on a liquid surface (within the tolerance), or is a swimmer below the surface. |
| 4 | `unchecked` | The spawn's grid has neither a `.map` nor a vmap file, or only liquid was found. |

A creature may float when its movement (the spawn's `creature_movement_override`, else the template's) allows
flight or hovering, when it has the trigger flag (`flags_extra` 0x80), or when its addon (the spawn's, else the
template's) sets the hover anim tier; it is a swimmer when its movement allows swimming. A gameobject may float when
its template has no display or is a transport (types 11 and 15). A creature's displays are the spawn's model and
every template model; a gameobject's is its template display. A display is `client` when its id is a record of
`CreatureDisplayInfo.dbc` or `GameObjectDisplayInfo.dbc` under `DataDir/dbc` (the client set the server
enforces), `server_only` when only the server store has it (a row of the `*_dbc` world tables, streamed to clients
by the display patch service), and `missing` otherwise.

Known limits: a spawn on the wrong floor layer (a cave spawn placed on the terrain above the cave) stands on
ground and reads as grounded; a wrong but existing model needs an external reference; positions changed at
runtime by scripts or waypoints are not read; on a map without `.map` terrain (WMO only, such as Molten Core), a
spawn more than 48 yards above the floor below it (the search runs 50 yards down from 2 yards above) finds neither
floor nor terrain and reads `under_ground`, flying and hovering creatures included. The
[placement metrics scenario](scenarios/placement-metrics-reported-spawns.json) checks spawns whose positions
players reported in game and records calibration gaps for earlier, reported positions.

The `placement_audit` action (no `actor`) checks every spawn of a map or zone with the same rules in one world
tick. It takes `map`, optional `zone` (an AreaTable zone id), `tolerance` (more than 0 and at most 10, default 0.8
yards, chosen from the Moonglade calibration recorded in ADR 0005) and `gameobject_types` (distinct gameobject
types 0..35; only those gameobjects are audited). With `zone`, spawns are first kept inside the zone's
`WorldMapArea` rectangle, then where the base map's `GetZoneId` is the zone. It fails with "Zone has no world map
bounds" for a zone without a `WorldMapArea` row and "Placement audit selected no spawns" when nothing is left, for
example a zone of another map. The step record holds:

| Field | Content |
| --- | --- |
| `tolerance` | The tolerance used. |
| `audited` | `creatures`, `gameobjects`, how many of them were `unchecked` or `exempt`, and how many are `event_linked`. |
| `anomaly_counts` | `floating`, `under_ground` and `invalid_display` (a `missing` display) row counts, event-linked spawns excluded. |
| `anomalies` | One row per spawn with at least one kind, creatures first, each by guid: `spawn_type`, `guid`, `entry`, `go_type` (gameobjects), `x`, `y`, `z`, `floor_z`, `gap`, `liquid_level` (empty when absent), `submerged`, `verdict`, `displays` (`id`, `state`) and `kinds`. |
| `event_spawn_anomaly_count`, `event_spawn_anomalies` | Rows of event-linked spawns, in the `anomalies` layout plus `game_event`; listed apart, not counted as anomalies. |
| `server_only_display_count`, `server_only_displays` | Spawns with a `server_only` display, listed apart (`spawn_type`, `guid`, `entry`, `go_type`, `x`, `y`, `z`, `displays`); they are not anomalies. |
| `real_ms` | The audit's real duration. |

A spawn is event-linked when the server's `game_event_creature` or `game_event_gameobject` data
(`GameEventMgr::GameEventCreatureGuids`, `GameEventGameobjectGuids`) adds it during a game event (a positive event
id; the lowest one is reported as `game_event`). Such spawns exist only while their event runs and are often hung on
buildings or doodads, so they are reported apart from the standing world rather than dropped. A spawn that an event
removes (a negative id) stays a standing spawn. The result writer renders an empty list as an empty string.
`placement_audit_spawns` (spawns selected), `placement_audit_anomalies` (anomaly rows) and
`placement_audit_event_spawns` (event-linked spawns selected) read the latest audit of the case and need an earlier
`placement_audit`.
The [Moonglade audit](scenarios/placement-audit-moonglade.json) only guards the mechanism: it asserts that the audit
selected spawns and linked the Lunar Festival spawns to their event; its rows are findings to triage. Only a zone
audit has been timed (Moonglade, 849 spawns, under 0.1 s); the duration and memory of a whole-continent audit, which
creates every touched grid with its terrain, vmap and mmap tiles in one tick, are not measured. To audit another zone, copy it to a scratch file outside
`scenarios/`, change `map` and `zone`, run `python -B tools/verify_all.py --stages gameplay --scenario <file>`, and
read the record in `gameplay/exploratory/<key>/result.json` (see the verification guide, Placement audits).

## Evidence boundaries

### Optional character names

`scenarios/optional-character-names.json` creates a single-word character, two characters sharing its
first name, and a 25-character full name through normal creation and login handlers. Player fixtures
accept an optional `name`. `player_name` compares the loaded name with the supplied `name` (0/1);
`name_lookup` checks online and character-cache resolution against the actor (0/1). Who assertions
inspect native response packets. These checks require the corresponding server build and SQL update;
they do not validate native client input, rendering, or transport.

The test owns socketless sessions outside the network session manager. Map updates and normal spell/item
handlers execute; character database loading and login hooks execute. Authentication, transport encryption,
network session discovery, actual client packets, rendering, tooltips and UI input are outside this mode's
coverage. Transfers receive synthetic client acknowledgements. Movement/navigation, reconnect and restart
scenarios need additional driver support.

Health and power observations are net state changes. They include regeneration, absorbs, intervening procs
and other effects; they are not per-spell combat-log measurements. Control fixture conditions and use expected
ranges where appropriate. The bundled Frostbolt scenario tests behavior, not exact damage coefficients.
Random proc-rate claims require enough independent trials and a statistical assertion; this version does
not provide an automatic statistical test. Keep intended values independent of the implementation under test.

## Runner checks

```sh
python -B tools/verify_all.py --stages source
```

The source stage's `gameplay` suite runs the runner, batch, world-cache and verification tests and
`catalog.py --check`; with `--base`, it is selected when gameplay tooling, scenarios or the runtime component
change. Runner checks cover invalid scenarios, incorrect/partial results, owned-process timeouts, isolation,
partial-clone cleanup, cache reuse/invalidation, ownership and exclusive leases, and the queue protocol with a
fake server. They do not substitute for building and running the native scenario.

`spell_start_unit_target` takes `spell` and is 1 when the last `SMSG_SPELL_START` the actor received for it named a
unit target, 0 when it named none, and -1 before any; a cone cast without a unit target keeps the caster's facing.
`spell_start_mechanic_immune` takes `spell` and `mask` (1..2^32-1) and is 1 when the last `SMSG_SPELL_START` the
actor received for `spell` carried `CAST_FLAG_IMMUNITY` with any bit in `mask` set, 0 when that cast start had no
matching bit or no immunity block, and -1 before any cast start is observed.
`spell_go_count` counts the actor's native `SMSG_SPELL_GO` packets for `spell`; optional `caster` selects another
scenario actor, `pet: true` selects the current pet, and `entry` counts packets received from any creature of that
template, such as its own summoned wards, which are neither pets nor fixtures. Other lanes' creatures are in other
phases, so `entry` counts only creatures the case's players can see. Select only one of `caster`, `pet`, or `entry`.
Invisible triggered spells may omit this packet. A cast count proves dispatch, so pair it with effect assertions.
It does not test network delivery or
client rendering.
`spell_hit_bonus_taken` reads the victim aura contribution to the native spell hit calculation for `spell`.
`rooted` reads the unit's native root state; `distracted` reads `UNIT_STATE_DISTRACTED`, which the distract
movement generator holds while it runs (a `stationary` creature never gets it). `spell_healing_taken` queries
incoming healing from `target`
with a base amount of 1000 and requires `spell`; `periodic: true` selects the native HoT path.

`stealth_detection` reads native general stealth detection. `can_detect` requires `target` and invokes
the observer's native `CanSeeOrDetect` check; `pet: true` makes the actor's pet the observer and `owned_entry` the
actor's creature of that entry. Neither metric covers client rendering.

`school_prohibited` reads a creature's native school lockout (`Creature::IsSpellProhibited`) for `school_mask`
(1-127): 1 while an interrupt keeps that school locked, 0 otherwise.

`ascension_dungeon_difficulty_packet` sends the one-byte Ascension portrait-menu request through the
real early receive hook and session queue; follow it with a wait before teleporting. The native
`dungeon_difficulty_packet` remains available for Normal and Heroic. `nearby_creature_max_health`
requires an entry and reads the nearest living matching creature within 60 yards; `nearby_creature_health_pct`
reads that creature's current health as a percentage of its maximum, so a real spawn such as a raid boss can be
checked undamaged before its encounter. `nearby_creature_can_attack` returns 1 when the native
`IsValidAttackTarget` lets the actor attack that creature, otherwise 0. `nearby_creature_selectable` returns 1
when that creature lacks `UNIT_FLAG_NOT_SELECTABLE` and 0 when the flag is set. If no living matching
creature is within 60 yards, the observation does not match and an assertion can retry with `within_ms`.
`nearby_creature_at_client` returns 1 while
that creature is in the actor's client-visible set, as the player would see it, otherwise 0; a creature hidden with
`SetVisible(false)` stays 0 for a non-GM player. `nearby_creature_mount_display` reads
that creature's mount display id (0 when on foot), `nearby_creature_display` its current display id and
`nearby_creature_scale` its current object scale (its native display scale times any scale auras).
`nearby_creature_aura_count` requires `spell` and counts the
living creatures of the entry within 60 yards that carry that aura.
`nearby_creature_sent_spellclick` reads that creature's NPC flags from the last values update the actor's client
received: 1 with the spell-click flag, 0 without, -1 when no values update carried them (creation packets are not
parsed). The
`vanilla-dungeons-health` scenario uses real spawns to check video HP, explicitly inferred HP and
unchanged Normal health. It does not establish the original Ascension scaling formula.
