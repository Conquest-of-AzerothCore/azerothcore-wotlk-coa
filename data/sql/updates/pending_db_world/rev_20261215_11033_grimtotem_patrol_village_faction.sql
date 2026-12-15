-- Grimtotem Patrol 161810 takes the Three Totems village faction template 1374 (faction 829), as the village's
-- Grimtotem Warrior, Villager and Guard do, so the Grimtotem Disguise (256709/256710, which forces faction 829)
-- also calms it; template 1374 stays hostile to players of both sides without the disguise (#11033).
UPDATE `creature_template` SET `faction` = 1374 WHERE `entry` = 161810;
