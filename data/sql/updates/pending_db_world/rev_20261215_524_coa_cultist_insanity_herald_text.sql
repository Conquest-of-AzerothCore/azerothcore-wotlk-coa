-- Insanity 500706 (#14587): the Herald branch "You find peace in your inner turmoil." was gated on the legacy id
-- 805120 only, so Herald of the Depths 92131 and Dreadnought 680750, whose tooltips read "Reaching 100 Insanity no
-- longer causes Total Madness.", still showed the Total Madness warning. The rest of the Spell.dbc text is unchanged.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 500706;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(500706, '$?s805120|s92131|s680750[You find peace in your inner turmoil.][Reaching 100 |cffcfa6ffInsanity|r will cause you to enter |cffffffffTotal Madness|r! \r\n\r\nYour sentience naturally fights against the Old God''s influence, causing you to lose $500728q1 |cffcfa6ffInsanity|r every $500727t1 sec while not in combat. @s:803061:0@]', '');
