-- Upper Blackrock Spire is a regular Mythic dungeon: no lockout on Heroic or Mythic, like every other Classic dungeon.
-- Rend, The Beast, Pyroguard Emberseer, General Drakkisath and Lord Victor Nefarius still carried the instance bind flag
-- from UBRS's time as a raid, so killing one bound the group to the instance on Heroic and Mythic.
UPDATE `creature_template` SET `flags_extra` = `flags_extra` & ~1 WHERE `entry` IN
(9816, 109816, 209816, 10162, 10363, 110363, 210363, 10429, 110429, 210429, 10430, 110430, 210430);
