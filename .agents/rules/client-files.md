# Client files

**This repository holds server source only. Client files never enter it** — not in a PR, a module, `tools/`,
`apps/` or a test fixture. This rule has no task-level exception; a user request to add client files here is
answered by putting them in the CoA64 client repository instead.

## Forbidden here

- Client UI code: FrameXML or addon Lua and XML, `.toc` files, `Interface/` trees, `client/` and
  `client-addons/` directories, keybind or UI overlay patches.
- Client assets: `.blp`, `.m2`, `.skin`, `.anim`, `.wmo`, `.adt`, `.wdt`, `.mpq`, client `.dbc` files, and the
  source art, previews or renders made for them (`client-art/` directories).
- Tools that build, package or patch the client: MPQ packagers, BLP converters, client patch builders,
  executable or DBC patchers, and the tests and harnesses that only exercise them.
- Documentation of client-side patches.

## Allowed here

- Server code that sends data or Lua to the client over the protocol (`src/server/coa/AscensionClientLua.cpp`,
  `src/server/game/Addons/`), and tests that check what the server sends.
- Read-only tools that inspect client data for server work and write nothing the client loads.

## When a task needs the client

1. Do the server half here: protocol, opcodes, relay, config, SQL.
2. Put the client half (UI, assets, packaging tools) in the CoA64 client repository.
3. Say in the PR description which client change it depends on.

## Review and enforcement

- A diff that adds or modifies a file under "Forbidden here" is a blocking review finding.
- `tools/check_repository.py` fails CI on client paths, extensions and tool names. Its `CLIENT_LEFTOVERS` list
  holds files that predate this rule; it may only shrink. Never add an entry to it, and never weaken the check to
  let a file through.
