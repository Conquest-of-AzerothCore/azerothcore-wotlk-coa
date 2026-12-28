# Reserved id ranges

These ids belong to live-realm content that is maintained outside this repository. **Never use them in a change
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
- Changing the list is a maintainer decision; update this file and `RESERVED_ID_RANGES` in the check together.
