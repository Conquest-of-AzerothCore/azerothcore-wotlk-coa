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

Learn anchor (ADR 1701, provisional): `"learn": true` in place of `setup_spell` stamps the game time right before the
last learn of the gate (`gate_spell`, else `spell`) before the trigger cast (`<spell> game_time learn <gate>`), and
judges the after and expired windows from it, for a passive whose periodic effect starts when it is learned. It needs
a gate learn (`gate_timing` `start` or `between`), so it is refused with `setup_only_after`; exactly one of
`setup_spell` and `learn` is given. With `setup_spell` the scenario, the record and the judge are unchanged.

Named points: `fixtures` (the stamp and the contract), `model`, `verdict`. Python only: `game_time_ms` already exists.

Ranger: Barbed Quills 800077 `extend_ravage` (Ravage 803864 set up 1600 ms before Quills 561186: present 13450..13950
ms and gone 14150..14650 ms after the Ravage cast, 12000 ms plus 2000 ms) and `extend_ravage_control` (Wild Strike
501732 instead: present 11550..11950 ms, gone 12150..12650 ms).

Chronomancer (ADR 1701): Chronological 592008 `chron_tick_one` and `chron_tick_two` (amplitude 20000 ms, buff
542728 10000 ms): 542728 absent 17500..19500 ms and present 21000..25000 ms after the learn, absent
37000..39500 ms and present 41000..45000 ms after it.
