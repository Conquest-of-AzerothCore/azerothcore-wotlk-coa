# mod-azzar-faire

The Azzar Faire on Dawnrise Island (map 909): the city portal switch, the Noggenfogger Candy and seven mini-games on
maps 960 and 968. The Faire's world data is in the world database updates.

## Layout

`src/` holds the Faire-wide code: the portal switch, the candy, the coffee that sobers up its drinker, the Raffle Stand
purchase credit, the login credit for the achievements of two quests, the achievement for resting in your own beach
chair (object 2300290), the Wonka flags, the `.azzar` command root, the shared mini-game framework (`AzzarFaireGame`),
the instance scripts of maps 960 and 968 that host one game session each, and the shared exit portal (creatures 9997810
and 99652) and return spell (255753). Each mini-game has its own folder, `src/<Game>/` and `tests/<Game>/`.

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

## Mini-games

A Faire NPC starts each game for the player and the group members nearby; the group gets its own instance. Every game
follows the same rules: ready is chosen in the game NPC's gossip, countdowns use text except for the native A.B.Y.S.S. timer, a player who leaves the map is
removed at once with their points and summoned objects and gets no reward, rewards go only to players still present, and
rewards that do not fit in the bags arrive by mail.

| Game | Starts at | Map | Summary |
|---|---|---|---|
| Duck Hunt | Takk (371936) | 960 | Cannons against ducks, frogs and bears; the team reaches a points target per round. |
| Vertical Ascent | Belle (371937) | 960 | A lobby with nine course portals; climb a course in a suit to the goal before the time runs out. |
| Wonka Wonka! | Otto Wonka (99730) | 960 | Mounted rounds collecting wonkas while dodging hydras, storms and bombs; the round reward is paid at round end. |
| Rainbow Race | Brumm (371923) | 960 | Three-lap kart race with items, coins and speed pads; finishers earn tickets, and the winner's tickets, runes and Winner need a second racer from another address still in the race. |
| Bullet Romper | Rikky (371921) | 960 | Mechas against the Fel Reaver; its health scales with the players still in the fight. |
| Shadow Eye | Snagg (371922) | 960 | Seven rounds collecting Light Crystals on dwarf mounts while dodging the void. |
| A.B.Y.S.S. | Mizzle (371920) | 968 | Survive the serpent's phases on a breaking floor; a player out of lives after a full 150 s serpent cycle gets the out-of-lives tickets at match end, earlier drop-outs get nothing. |

Vertical Ascent, Wonka Wonka!, Rainbow Race, Bullet Romper and Shadow Eye give their Faire quest givers back their two
quest starters. A.B.Y.S.S. keeps the original quest credit calls; its quests are not in the database. Its match
achievements count every match that pays tickets, its win achievements every match the player survives. The jump and
sprint achievements count Escapist's Jump (255592) and Wonka Sprint (257449) while the match runs; 50 jumps in one match
earn Leap of Faith. Manastorm refuses kill credit for achievements only on the maps of its own stages, so map 968 must
not become one. The temple model has an invisible wall at x 719.7, between the spectators and the abyss, so the platform
field starts beyond it.

Checkpoint Reached (992661) counts the checkpoints of one Vertical Ascent climb. It ends at the goal, in the lobby and
on every other map, also at login.

## Wonka flags

The seven Wonka flags (spells 364412 to 364417 and 364746, objects 2300357 to 2300362 and 2300597) stand for 15 min.
A colored flag goes away earlier once it has given its buff 100 times, the limit in its client record. The Rainbow Flag
has no such limit.

A click by the owner or a member of their party gives a 15 min buff: every mount looks like the wonka of the flag's
color and keeps its own speed. A new color replaces the old one. When the buff ends during a ride, the mount looks as it
did before. The mounts that hide their rider, such as The Hivemind, show the rider while they look like a wonka. Divine
Charge, Huntress Saber and Moonchaser Kodo keep their steeds: they use a mount model without a mount aura, and end their
ride only while that model is shown. The Rainbow Flag gives a random one of the six colors per click. That is this
fork's own rule, as the client record of that flag names no spell.

## Commands

Each command row in the world database carries its full syntax; `.help azzar <game>` lists it.

| Command | Security | Effect |
|---|---|---|
| `.azzar portal show\|hide\|info` | 2 | Show or hide the city portals until the next `.reload config`, or report their state. |
| `.azzar duckhunt session start\|stop\|info` | 3 | Start a game without Takk, end the one in this arena, or show its state. |
| `.azzar duckhunt round set <n>\|countdown skip\|time <s>\|end win\|end lose` | 3 | Steer the round. |
| `.azzar duckhunt spawn golden\|frogs\|bear\|bomb` | 3 | Send a target during a round. |
| `.azzar verticalascent session\|round\|test\|spawn ...` | 3 | Start or stop a game, pick or steer a course, toggle test mode, show the course themes. |
| `.azzar wonkawonka session\|round\|spawn ...` | 3 | Start or stop a game, steer the round, send a storm, hydras, a bomb or grenades. |
| `.azzar rainbowrace session\|round\|racer ...` | 3 | Start or stop a race, steer the countdown and podium, give items or coins, finish or teleport a racer. |
| `.azzar bulletromper session\|round\|spawn ...` | 3 | Start or stop a game, steer the round and the Fel Reaver's health, send an attack. |
| `.azzar shadoweye session\|round\|spawn ...` | 3 | Start or stop a game, set or end the round, send crystals or hazards. |
| `.azzar abyss session\|round\|spawn ...` | 3 | Start or stop a match, steer cycles, lives and the field, run a serpent phase. |

## Data

The Faire's world data ships as a pending `db_world` update. Players need the CoA client archives that hold the
Faire models, terrain and vehicle/transport DBC rows.
