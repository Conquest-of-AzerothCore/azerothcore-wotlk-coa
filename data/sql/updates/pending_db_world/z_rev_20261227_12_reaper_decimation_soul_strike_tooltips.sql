-- Decimation (Reaper, Domination level 50 passive) works off Soul Strike. Values match the server: 6 Soul Strikes, 15 sec,
-- Decimate hits up to 10 enemies within 8 yds and heals for one Soul Strike heal plus 10% of it per enemy hit.
-- 704193 Decimation (passive), 573289 Decimation (counter on the buff bar), 500523 Decimate.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (500523, 573289, 704193);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(500523, '|cff5ee2ffGenerates 1 Reaped Soul|r\r\nUnleash your scythe in a full circle, striking up to $i enemies within $a1 yds for the full damage of |cffffffffSoul Strike|r as Shadow damage.\r\n\r\nHeals you for the same amount as a |cffffffffSoul Strike|r, and an additional 10% of your |cffffffffSoul Strike|r\'s heal for each enemy hit.\r\n\r\nGenerates 1 |cFFFFFFFFSoul Fragment|r and $/10;359019s1 Runic Power per enemy hit.', NULL),
(573289, '', 'At $u stacks, transforms Soul Strike into Decimate.'),
(704193, '|cFF66DDFFLevel 50 Passive|r\r\nEvery 6th cast of |cffffffffSoul Strike|r transforms your next |cffffffffSoul Strike|r into |cffffffffDecimate|r for 15 sec.@s:500523:0@', 'Every 6th |cffffffffSoul Strike|r transforms your next |cffffffffSoul Strike|r into |cffffffffDecimate|r for 15 sec.@s:500523:0@');
