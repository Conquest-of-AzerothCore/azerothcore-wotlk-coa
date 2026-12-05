---
area: game
type: fixed
audience: players
title: Loot preview scaling flag follows the player's active scaling state
---
The item scaling preview flag (`0x0578` field `87`) now reflects whether loot actually scales for the character
(`1` when open-world or Dungeon Finder loot scaling is active, `0` when scaling is disabled or in non-scaling
instances such as Heroic or Mythic dungeons, walked-in dungeons, raids, battlegrounds, arenas, and scripted
private instances). This prevents unscaled Need/Greed roll and corpse tooltips from querying the level-2 ladder
row when no roll scaling level is sent.
