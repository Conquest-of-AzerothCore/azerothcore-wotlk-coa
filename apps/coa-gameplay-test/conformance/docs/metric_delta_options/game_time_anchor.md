# Game time anchor (`metric_delta` `game_time_anchor`, ADR 1389, provisional)

`game_time_anchor` is `{"setup_spell": id, "after": [LOW, HIGH], optional "expired": [LOW, HIGH], "source": text}` on
an entry with `game_time` whose `setup_casts` name `setup_spell` (not the trigger). It brackets a reading from a setup
cast instead of the trigger cast, for an aura the setup cast applies and the trigger then lengthens: the aura's end
depends on when it was applied, not on when the trigger landed.

Right before the treatment phase's last setup cast of `setup_spell` the scenario reads the caster's game time
(`<spell> game_time setup <setup_spell>`). The entry's own `game_time` stamps stay: the trigger cast stamp and the
stamps before the after and expired readings. The verdict takes the after (and expired) stamp minus the setup stamp
and keeps the metric delta's status when each lies in its window; one outside its window alerts, as the trigger
windows do. A missing stamp is `unmeasured`. The entry's `game_time` windows from the trigger cast still apply. It
needs `expired` exactly when the entry reads an expiry (`expiry_wait_ms`), and refuses attack swings. `source` cites the
duration and the bounds the windows exclude; the contract quotes it. Absent, the scenario is unchanged.

Named points: `fixtures` (the stamp and the contract), `model`, `verdict`. Python only: `game_time_ms` already exists.

Ranger: Barbed Quills 800077 `extend_ravage` (Ravage 803864 set up 1600 ms before Quills 561186: present 13450..13950
ms and gone 14150..14650 ms after the Ravage cast, 12000 ms plus 2000 ms) and `extend_ravage_control` (Wild Strike
501732 instead: present 11550..11950 ms, gone 12150..12650 ms).
