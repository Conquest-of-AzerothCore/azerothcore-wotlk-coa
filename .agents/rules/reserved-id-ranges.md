# Reserved id ranges

These ids belong to the backported retail mounts and other live-realm content. **Never use them in any other change
here**, in any table or as any kind of id: entry, guid, spell, item, display, model, icon, gossip menu or text.

| Range | Reserved for |
|---|---|
| 9423000–9423999 | creature templates and spawns |
| 9429002–9429099 | gossip menus |
| 9584000–9599999 | spells, items, creatures, displays, models, icons |
| 9999873–9999875 | creature spawn guids |

The DevModels gallery (creatures 9420001–9422785) and its Gallery Guide (9429001) are not part of these ranges
and stay where they are.

- Pick new ids outside these ranges. When a change needs a block of free ids, check it against this list as well
  as against the DBC, the base SQL and the pending SQL.
- `tools/check_change_boundaries.py` enforces the list in the `source` stage and in CI: a change whose added
  SQL, C++ or header lines contain a whole number in a reserved range fails. The `sql-change-authorized` label
  does not lift it.
- The mount migrations listed by path in `RESERVED_ID_OWNERS` in the check are the only files that may use these ids.
  A later change to the mounts adds its own file there.
- Changing the ranges or the listed files is a maintainer decision; keep this file and the check in step.
