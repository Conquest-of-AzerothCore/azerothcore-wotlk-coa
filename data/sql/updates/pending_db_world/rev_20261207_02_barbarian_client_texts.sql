-- Barbarian client texts (class 12): Brutal Shout ranks print "Agilty" in Spell.dbc; the rows below carry the same
-- sentence spelled "Agility" (owner ruling Q-bb-5 A). Ancestral Trauma 560446 names no amount while the server adds
-- 0.3 x Strength to Ancestral Strike and to Crush's flat part (AscensionBarbarianCompletion.cpp, barbarian_scaling);
-- the row keeps the Spell.dbc sentence and states that value (owner ruling Q-bb-6 B).
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (300857, 300882, 300883, 300884, 300885, 300886, 300887, 560446);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(300857, 'Roar with barbaric fury, increasing the Agility of nearby party and raid members by $s1 for $d.', NULL),
(300882, 'Roar with barbaric fury, increasing the Agility of nearby party and raid members by $s1 for $d.', NULL),
(300883, 'Roar with barbaric fury, increasing the Agility of nearby party and raid members by $s1 for $d.', NULL),
(300884, 'Roar with barbaric fury, increasing the Agility of nearby party and raid members by $s1 for $d.', NULL),
(300885, 'Roar with barbaric fury, increasing the Agility of nearby party and raid members by $s1 for $d.', NULL),
(300886, 'Roar with barbaric fury, increasing the Agility of nearby party and raid members by $s1 for $d.', NULL),
(300887, 'Roar with barbaric fury, increasing the Agility of nearby party and raid members by $s1 for $d.', NULL),
(560446, 'Damage dealt by |cffffffffAncestral Strike|r and |cffffffffCrush|r now scales with your Strength, adding damage equal to 30% of your Strength.', NULL);
