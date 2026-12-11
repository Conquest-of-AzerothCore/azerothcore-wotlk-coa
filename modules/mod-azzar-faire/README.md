# mod-azzar-faire

The Azzar Faire on Dawnrise Island (map 909) and its mini-games.

## Configuration

`conf/mod-azzar-faire.conf.dist`:

| Option | Default | Effect |
|---|---|---|
| `AzzarFaire.Enable` | `1` | `0` hides the Faire tent portals in Stormwind and Orgrimmar (gameobject entry 2300600). The island, its NPCs and other ways in stay. Portals already spawned keep their state until a restart. |

## Data

The Faire's world data ships as a pending `db_world` update. Players need the CoA client archives that hold the
Faire models, terrain and vehicle/transport DBC rows.
