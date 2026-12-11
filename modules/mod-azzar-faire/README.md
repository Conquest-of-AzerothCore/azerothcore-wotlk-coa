# mod-azzar-faire

The Azzar Faire on Dawnrise Island (map 909): the city portal switch, the Noggenfogger Candy and the mini-games on
map 960. The Faire's world data is in the world database updates. Duck Hunt is playable; the other mini-games are not
yet.

## Layout

`src/` holds the Faire-wide code: the portal switch, the candy, the `.azzar` command root and the map 960 instance
script that hosts the mini-games. Each mini-game has its own folder, `src/<Game>/` and `tests/<Game>/`.

## Configuration

`conf/mod-azzar-faire.conf.dist`:

| Option | Default | Effect |
|---|---|---|
| `AzzarFaire.Enable` | `1` | `0` hides the Faire tent portals in Stormwind and Orgrimmar (gameobject entry 2300600). The island, its NPCs and other ways in stay. `.reload config` shows or hides the portals at once. |

## Duck Hunt

Takk (371936) at the Duck Hunt tent starts a game for the player and up to four group members within 60 yards. The
group gets its own map 960 instance with one cannon per player. Talk to Takk on the platform, choose "I'm ready!", and
after a 10 s countdown everyone sits in a cannon for a 5 minute round: ducks score 1, the golden duck 50, bombs cost 20,
frogs poison the cannons and from round 2 bears throw players out. The team wins with a cannon left and
`(250 + 75 x (round - 1)) x players` points. A player who leaves takes their points and cannon with them and no longer
counts toward the target. Every game end gives players on Lead Stuffed Ducks (1650230) or its daily (1650269) their credit.

## Commands

| Command | Security | Effect |
|---|---|---|
| `.azzar portal show\|hide\|info` | 2 | Show or hide the city portals until the next `.reload config`, or report their state. |
| `.azzar duckhunt session start\|stop\|info` | 3 | Start a game without Takk, end the one in this arena, or show its state. |
| `.azzar duckhunt round set <n>\|countdown skip\|time <s>\|end win\|end lose` | 3 | Steer the round. |
| `.azzar duckhunt spawn golden\|frogs\|bear\|bomb` | 3 | Send a target during a round. |

## Data

The Faire's world data ships as a pending `db_world` update. Players need the CoA client archives that hold the
Faire models, terrain and vehicle/transport DBC rows.
