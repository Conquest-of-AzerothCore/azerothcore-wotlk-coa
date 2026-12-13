-- Entropic Slam ("Crush enemies in front of you"): every rank (804152, 555351-555354, 572846) targets
-- TARGET_UNIT_CONE_ENEMY_54 within 10 yd. Without a spell_cone row the core read the enum suffix as 54 degrees
-- (+/-27), so enemies beside the target were skipped. Restore 90, as for Barbarian Crush and the other CoA cones.
-- The first-rank row covers the whole chain.
DELETE FROM `spell_cone` WHERE `ID` = 804152;
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES (804152, 90);
