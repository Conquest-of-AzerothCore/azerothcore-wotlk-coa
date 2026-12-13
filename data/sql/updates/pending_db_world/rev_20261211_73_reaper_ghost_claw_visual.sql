-- Ghost Claw 803985 has no spell visual of its own. Its claw missile is on the companion spell 803987 (rank
-- "Visual", SpellVisual 832632), which nothing cast (#7498).
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 803985 AND `spell_effect` = 803987;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(803985, 803987, 0, 'Ghost Claw - claw missile visual');
