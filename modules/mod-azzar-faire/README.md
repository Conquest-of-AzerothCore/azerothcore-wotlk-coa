# mod-azzar-faire

The Azzar Faire on Dawnrise Island (map 909): the city portal switch and the Noggenfogger Candy. The Faire's world data
is in the world database updates; its mini-games are not playable yet.

## Configuration

`conf/mod-azzar-faire.conf.dist`:

| Option | Default | Effect |
|---|---|---|
| `AzzarFaire.Enable` | `1` | `0` hides the Faire tent portals in Stormwind and Orgrimmar (gameobject entry 2300600). The island, its NPCs and other ways in stay. `.reload config` shows or hides the portals at once. |

## Data

The Faire's world data ships as a pending `db_world` update. Players need the CoA client archives that hold the
Faire models, terrain and vehicle/transport DBC rows.
