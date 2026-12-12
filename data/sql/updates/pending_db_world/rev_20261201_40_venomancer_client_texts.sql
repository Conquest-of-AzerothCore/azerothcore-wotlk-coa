-- Venomancer (class 29) client tooltip corrections approved by the owner answers of 2026-12-01 (Venomancer ADR 0026):
-- O-10 (Q-v-4) Venoxis Rage 805431: the buff text says attack speed 50%, the talent text and the server say 30%
-- (AscensionVenomancerContracts.cpp sets Effect[1] to 30); both the Description and the aura ToolTip print 30%.
-- O-14 (Q-v-8) Green Salve rank 9 502981 prints the seek heal as `$m2` like ranks 1 to 8 (it printed the 13 of
-- 803529); Widowmaker ranks 8 573341 and 9 573342 print their own BasePoints (379 and 605) in place of the literal 35,
-- the way ranks 1 to 7 print theirs.
-- O-15 (Q-v-9) Mushroom 504543 prints `$SP*.25`, the coefficient the server applies; Sporelord 804989, From Life
-- Comes Death 504855 and Mycelial Ring 681056 pull this text with `@s:504543:0@`.
-- Each text is the Spell.dbc string with only that value changed.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (502981, 504543, 573341, 573342, 805431);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(502981, 'Rapidly heal an ally for $o1 over $d.\r\n\r\n$?s705957[After $t2 sec,][At the end of the duration,] this will seek another nearby ally with the lowest health and heal them for ${$m2+$BH*0.244572}. ', NULL),
(504543, 'Drop a |cffffffffMushroom|r near the target that explodes after 2 sec, dealing ${$m1*$<scalingbp>+$SP*.25} Plague Damage to all nearby enemies.', NULL),
(573341, '$?a800841[|cffffffff][|cffff3232]Requires Spider Form|r\r\n|cff66ff66Consumes Brood Marks|r\r\nInject shadow venom into an enemy, dealing Shadow damage and reducing their healing received by 50% for $800884d.\r\n   1 Mark: ${(379+$sps*0.45)*1.25} Shadow damage.\r\n   2 Marks: ${(379+$sps*0.45)*1.60} Shadow damage.\r\n   3 Marks: ${(379+$sps*0.45)*2.05} Shadow damage.\r\n   4 Marks: ${(379+$sps*0.45)*2.60} Shadow damage.\r\n   5 Marks: ${(379+$sps*0.45)*3.50} Shadow damage.', NULL),
(573342, '$?a800841[|cffffffff][|cffff3232]Requires Spider Form|r\r\n|cff66ff66Consumes Brood Marks|r\r\nInject shadow venom into an enemy, dealing Shadow damage and reducing their healing received by 50% for $800884d.\r\n   1 Mark: ${(605+$sps*0.45)*1.25} Shadow damage.\r\n   2 Marks: ${(605+$sps*0.45)*1.60} Shadow damage.\r\n   3 Marks: ${(605+$sps*0.45)*2.05} Shadow damage.\r\n   4 Marks: ${(605+$sps*0.45)*2.60} Shadow damage.\r\n   5 Marks: ${(605+$sps*0.45)*3.50} Shadow damage.', NULL),
(805431, 'Enraged. Damage dealt increased by $s1% and attack speed increased by 30%.', 'Enraged. Damage dealt increased by ${$w1}% and attack speed increased by 30%.');
