-- Manaberry Pie's Well Fed 19732 (#4808, owner ruling 2026-12-14: word it like the other tiers). Its buff text read
-- "Regenerating 30 mana every 0 sec": effect 3 (aura 85, mana per 5 seconds) has no period, so $t3 shows 0. The buff
-- text now reads "Mana regeneration increased by $s3." as Well Fed 19807 does; the Spell.dbc description is kept.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 19732;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(19732, 'Stamina and Spirit increased by $s1. Regenerates ${$m3+0} mana every $t3 sec. Lasts $d.', 'Stamina and Spirit increased by $s1. Mana regeneration increased by $s3.');
