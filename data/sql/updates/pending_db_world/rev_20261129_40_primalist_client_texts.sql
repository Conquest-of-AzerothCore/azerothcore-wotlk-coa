-- Primalist (class 31) client tooltip corrections approved by the owner on 2026-11-29 (Primalist ADRs 0019, 0020):
-- OD-10 A Totemic Smash 800178, 803914, 802553-802557 (drops "up to $500945i", keeps "$500945a1 yds"), OD-18 A
-- Earth's Rage 806068 Description and ToolTip ("melee haste", embedded in 300695 and 706201), OD-19 A Primal Shred
-- 500940, 502725-502733 (counts the extra initial tick, 502728 reads $504673t1), and OD-20 A Mountain Thane 681479
-- ("2 additional times"), Mountain Hammer 681130, 681420-681424 ($?s681435 Hammer Time!), Seismic Spike 804433,
-- 560171-560175, 582532 ("up to 4 nearby enemies"), Dreamway: Twilight Grove 809937 and Dreamway: Seradane 809938.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (
    800178, 803914, 802553, 802554, 802555, 802556, 802557,
    806068,
    500940, 502725, 502726, 502727, 502728, 502729, 502730, 502731, 502732, 502733,
    681479,
    681130, 681420, 681421, 681422, 681423, 681424,
    804433, 560171, 560172, 560173, 560174, 560175, 582532,
    809937, 809938
);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(800178, 'Smash an enemy for $s1% Weapon Damage plus ${$m3+0}.\r\n\r\nDeals an additional ${$m2+$AP*0.35} damage to enemies within $500945a1 yds.', NULL),
(803914, 'Smash an enemy for $s1% Weapon Damage plus ${$m3+0}.\r\n\r\nDeals an additional ${$m2+$AP*0.35} damage to enemies within $500945a1 yds.', NULL),
(802553, 'Smash an enemy for $s1% Weapon Damage plus ${$m3+0}.\r\n\r\nDeals an additional ${$m2+$AP*0.35} damage to enemies within $500945a1 yds.', NULL),
(802554, 'Smash an enemy for $s1% Weapon Damage plus ${$m3+0}.\r\n\r\nDeals an additional ${$m2+$AP*0.35} damage to enemies within $500945a1 yds.', NULL),
(802555, 'Smash an enemy for $s1% Weapon Damage plus ${$m3+0}.\r\n\r\nDeals an additional ${$m2+$AP*0.35} damage to enemies within $500945a1 yds.', NULL),
(802556, 'Smash an enemy for $s1% Weapon Damage plus ${$m3+0}.\r\n\r\nDeals an additional ${$m2+$AP*0.35} damage to enemies within $500945a1 yds.', NULL),
(802557, 'Smash an enemy for $s1% Weapon Damage plus ${$m3+0}.\r\n\r\nDeals an additional ${$m2+$AP*0.35} damage to enemies within $500945a1 yds.', NULL),
(806068, 'Increases movement speed by ${$m1}% and melee haste by ${$m2}% for $d, stacking $u times.', 'Movement speed increased by ${$w1}% and melee haste increased by ${$w2}% per stack.'),
(500940, 'Command your pet to shred up to $i enemies within $504669a1 yds, causing them to bleed, dealing ${(($504669d*1000/$504669t1)+1)*($504669m1+$504669ppl1+$AP*0.05)} Physical damage over $504669d.', NULL),
(502725, 'Command your pet to shred up to $i enemies within $504670a1 yds, causing them to bleed, dealing ${(($504670d*1000/$504670t1)+1)*($504670m1+$504670ppl1+$AP*0.05)} Physical damage over $504670d.', NULL),
(502726, 'Command your pet to shred up to $i enemies within $504671a1 yds, causing them to bleed, dealing ${(($504671d*1000/$504671t1)+1)*($504671m1+$504671ppl1+$AP*0.05)} Physical damage over $504671d.', NULL),
(502727, 'Command your pet to shred up to $i enemies within $504672a1 yds, causing them to bleed, dealing ${(($504672d*1000/$504672t1)+1)*($504672m1+$504672ppl1+$AP*0.05)} Physical damage over $504672d.', NULL),
(502728, 'Command your pet to shred up to $i enemies within $504673a1 yds, causing them to bleed, dealing ${(($504673d*1000/$504673t1)+1)*($504673m1+$504673ppl1+$AP*0.05)} Physical damage over $504673d.', NULL),
(502729, 'Command your pet to shred up to $i enemies within $504674a1 yds, causing them to bleed, dealing ${(($504674d*1000/$504674t1)+1)*($504674m1+$504674ppl1+$AP*0.05)} Physical damage over $504674d.', NULL),
(502730, 'Command your pet to shred up to $i enemies within $504675a1 yds, causing them to bleed, dealing ${(($504675d*1000/$504675t1)+1)*($504675m1+$504675ppl1+$AP*0.05)} Physical damage over $504675d.', NULL),
(502731, 'Command your pet to shred up to $i enemies within $504676a1 yds, causing them to bleed, dealing ${(($504676d*1000/$504676t1)+1)*($504676m1+$504676ppl1+$AP*0.05)} Physical damage over $504676d.', NULL),
(502732, 'Command your pet to shred up to $i enemies within $504684a1 yds, causing them to bleed, dealing ${(($504684d*1000/$504684t1)+1)*($504684m1+$504684ppl1+$AP*0.05)} Physical damage over $504684d.', NULL),
(502733, 'Command your pet to shred up to $i enemies within $504669a1 yds, causing them to bleed, dealing ${(($504669d*1000/$504669t1)+1)*($504669m1+$504669ppl1+$AP*0.08)} Physical damage over $504669d.', NULL),
(681479, 'Increases your Stamina by $s1% and causes |cffffffffEarth''s Rage|r to stack 2 additional times.', NULL),
(681130, 'Throw a hammer at an enemy$?s681435[ and up to $x nearby enemies,][] dealing ${$m1+0+$spn*0.355+$AP*0.155} Physical damage and stunning them for $d.', NULL),
(681420, 'Throw a hammer at an enemy$?s681435[ and up to $x nearby enemies,][] dealing ${$m1+0+$spn*0.355+$AP*0.155} Physical damage and stunning them for $d.', NULL),
(681421, 'Throw a hammer at an enemy$?s681435[ and up to $x nearby enemies,][] dealing ${$m1+0+$spn*0.355+$AP*0.155} Physical damage and stunning them for $d.', NULL),
(681422, 'Throw a hammer at an enemy$?s681435[ and up to $x nearby enemies,][] dealing ${$m1+0+$spn*0.355+$AP*0.155} Physical damage and stunning them for $d.', NULL),
(681423, 'Throw a hammer at an enemy$?s681435[ and up to $x nearby enemies,][] dealing ${$m1+0+$spn*0.355+$AP*0.155} Physical damage and stunning them for $d.', NULL),
(681424, 'Throw a hammer at an enemy$?s681435[ and up to $x nearby enemies,][] dealing ${$m1+0+$spn*0.355+$AP*0.155} Physical damage and stunning them for $d.', NULL),
(804433, 'Bring forth a massive stalagmite from the ground beneath an enemy and up to 4 nearby enemies, dealing ${$m1+0+$spn*1.2675+$AP*0.12675} Physical damage.\r\n\r\nGenerates $/10;681356s1 Rage for each target struck.$?s92149[\r\n\r\nGenerates 1 |cffc6a36aEarthshaping|r.][]\r\n\r\n@ext:Shares a cooldown with other |CffffffffSeismic|r spells.:ext@', NULL),
(560171, 'Bring forth a massive stalagmite from the ground beneath an enemy and up to 4 nearby enemies, dealing ${$m1+0+$spn*1.2675+$AP*0.12675} Physical damage.\r\n\r\nGenerates $/10;681356s1 Rage for each target struck.$?s92149[\r\n\r\nGenerates 1 |cffc6a36aEarthshaping|r.][]\r\n\r\n@ext:Shares a cooldown with other |CffffffffSeismic|r spells.:ext@', NULL),
(560172, 'Bring forth a massive stalagmite from the ground beneath an enemy and up to 4 nearby enemies, dealing ${$m1+0+$spn*1.2675+$AP*0.12675} Physical damage.\r\n\r\nGenerates $/10;681356s1 Rage for each target struck.$?s92149[\r\n\r\nGenerates 1 |cffc6a36aEarthshaping|r.][]\r\n\r\n@ext:Shares a cooldown with other |CffffffffSeismic|r spells.:ext@', NULL),
(560173, 'Bring forth a massive stalagmite from the ground beneath an enemy and up to 4 nearby enemies, dealing ${$m1+0+$spn*1.2675+$AP*0.12675} Physical damage.\r\n\r\nGenerates $/10;681356s1 Rage for each target struck.$?s92149[\r\n\r\nGenerates 1 |cffc6a36aEarthshaping|r.][]\r\n\r\n@ext:Shares a cooldown with other |CffffffffSeismic|r spells.:ext@', NULL),
(560174, 'Bring forth a massive stalagmite from the ground beneath an enemy and up to 4 nearby enemies, dealing ${$m1+0+$spn*1.2675+$AP*0.12675} Physical damage.\r\n\r\nGenerates $/10;681356s1 Rage for each target struck.$?s92149[\r\n\r\nGenerates 1 |cffc6a36aEarthshaping|r.][]\r\n\r\n@ext:Shares a cooldown with other |CffffffffSeismic|r spells.:ext@', NULL),
(560175, 'Bring forth a massive stalagmite from the ground beneath an enemy and up to 4 nearby enemies, dealing ${$m1+0+$spn*1.2675+$AP*0.12675} Physical damage.\r\n\r\nGenerates $/10;681356s1 Rage for each target struck.$?s92149[\r\n\r\nGenerates 1 |cffc6a36aEarthshaping|r.][]\r\n\r\n@ext:Shares a cooldown with other |CffffffffSeismic|r spells.:ext@', NULL),
(582532, 'Bring forth a massive stalagmite from the ground beneath an enemy and up to 4 nearby enemies, dealing ${$m1+0+$spn*1.2675+$AP*0.12675} Physical damage.\r\n\r\nGenerates $/10;681356s1 Rage for each target struck.$?s92149[\r\n\r\nGenerates 1 |cffc6a36aEarthshaping|r.][]\r\n\r\n@ext:Shares a cooldown with other |CffffffffSeismic|r spells.:ext@', NULL),
(809937, 'Creates a |cffffffffDreamway|r to |cFFFFFFFFThe Twilight Grove|r in Duskwood, allowing party and raid members to teleport there. Lasts $d.', NULL),
(809938, 'Creates a |cffffffffDreamway|r to |cFFFFFFFFSeradane|r in The Hinterlands, allowing party and raid members to teleport there. Lasts $d.', NULL);
