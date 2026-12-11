-- Temporal Restoration 680456 buff text (#10878, #15341, owner go): Infinite Guard 574312 doubles both
-- effects (Effect[0] aura 108 SPELLMOD_ALL_EFFECTS +$574312s1% on class mask word 2 0x4000000, carried by 680456),
-- which the server applies and the spellbook text shows, but the buff tooltip renders the unmodified $s1/$s2.
-- The ToolTip shows the modified values when 574312 is known; the Description stays the Spell.dbc text.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 680456;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(680456, 'Surround yourself with restorative magic for $d, allows $s2% of your mana regeneration to continue during combat and increases your mana regeneration by $s1% of your Spirit.', '$?s574312[${$s2*(100+$574312s1)/100}][$s2]% of your mana regeneration continues in combat. Mana regeneration increased by $?s574312[${$s1*(100+$574312s1)/100}][$s1]% of your Spirit.');
