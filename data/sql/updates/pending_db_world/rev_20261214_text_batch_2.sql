-- Text batch 2 (sweep-fixes T2): streamed coa_client_spell_description rows, no gameplay change.
-- Layer per decisions.md ruling 2: client-text fixes ship as streamed rows, never as DBC edits.
-- The server streams these at login (SMSG_PATCH_SPELL, AscensionCompat.cpp): Description always
-- overrides DBC Description; a non-empty ToolTip overrides DBC ToolTip, NULL leaves DBC ToolTip alone.
-- DELETE+INSERT keeps the rev idempotent. Omitted from this file (blocked, see findings):
-- 704389 (T2-01) + 805527 (T2-03): re-examined against the committed audit corpus; still no cited
-- replacement sentence (text-align.md does not exist; 704389 gives numbers but no wording, 805527 says
-- only "rewrite text"). 572846/804152 (T2-11): audit cites the 60-Insanity gate but no replacement
-- sentence; any added wording would be invented. 806762 (T2-17): already shipped verbatim on this base
-- in rev_20261206_20_tinker_client_texts.sql (Q-tk-1 A); its clause already carries text_source.
-- Seed check #4175 (umbrella SP/AP coefficients): read; no overlap. This rev adds zero $SP*/$sps*/$AP*/$RAP*
-- tokens: sign/typo fixes use literals, ToolTip:=Description copies existing DBC wording byte-identical
-- (806747 keeps pre-existing $SPI*1, 802262/803846 keep pre-existing $RAP*/$spfi*/$spn* — all for
-- server-implemented scalings, none authored here).
-- T2-04 705235 Brutal Form: $s2 = -26+1 renders "-25%", verb "Increases" contradicts sign, impl increases
-- (barbarian-part-D.md:24,58). Sign fix to literal 25; ToolTip empty, NULL.
-- T2-05 sign family (barbarian-part-D.md:26,30,44,47,48,59): negative BasePoints + reduce-verb renders
-- double negatives; behavior correct via abs()/native amounts. Literals per the 707553 precedent:
-- 705240 "-1 sec" (706393 BP -1001) -> 1 sec; 706354 "-1 sec" (562323 BP -1001) -> 1 sec (Description only;
-- its non-empty ToolTip naming Barbaric Rage is unflagged, left alone, recorded as observation);
-- 707762 "-5 sec" (BP -5001) -> 5 sec; 707721 "-30%" ($s1 = -31+1) -> 30%; 707763 "-20%" ($s1 = -21+1) -> 20%.
-- T2-12 807431 Abyssal Conditioning: Description (Energy regen) governs; ToolTip shows stale dodge/Energy
-- text (felsworn-part-F.md:37,50). ToolTip := Description.
-- T2-13 681517 Arcane Embers: own Description says "critical damage by 5%", e1 BasePoints 3 = +4%/stack;
-- governing 681334 tooltip ($681517s2% -> 4%) correct, only the buff static text is off by 1pp
-- (pyromancer-part-C.md:71-73). 5% -> 4%; ToolTip untouched (not flagged).
-- T2-14 negative-base rendering, behavior correct (pyromancer-part-F.md:24,38,67,68): 807319's 807349
-- BP -1001 renders "-1 sec" -> 1 sec; 805378 BP -2001 renders "-2 sec" -> 2 sec. 707553 precedent.
-- T2-15 stale DBC ToolTips, Description governs, gameplay correct: ToolTip := Description for 805448
-- (Kindle vs Cinderheart->Ember Touch; pyromancer-part-F.md:25,69), 806747 ("20 stacks, 40 yds" vs
-- $806749i=12 live 12-cap; pyromancer-part-F.md:33,70), 704851 (Sunstrider's Array; pyromancer-part-D.md:13,51),
-- 802780 (Lava Shard/Breath/Neltharion Destroyer's Maw reset design; DBC Description governs), 802068
-- (Offensive-Fire spell-haste design; Description governs), 707494 ("Breaths..."; pyromancer-part-E.md:10).
-- Explicit queue IDs only; "704851+"/"802780+" add no further IDs (704851/802780 are single-rank talents;
-- same-name helpers 803453/807400/807541/807990 carry their own consistent texts except 803453's shared
-- stale line, recorded as an observation, not bundled).
-- T2-18 503799 One Man's Poison: E0 BP -26 renders "-25%", C++ rolls abs(Amount) = 25, DBC ProcChance 15
-- dead (venomancer-part-A.md:47). 25 is the implemented value; literal 25%.
-- T2-19 802262/803846 Voodoo Fire: $500473x1 resolves via 500473 MaxAffectedTargets=0 to "up to 0", code
-- casts up to 3 per proc (Summons.cpp:512-519; witch_doctor-part-F.md:23,62-65). Token -> literal 3.
-- ToolTip (different stale design text) unflagged, left NULL, recorded as observation.
-- T2-20 506635 Graven Effigy: "$504761s1 yds" prints "-20 yds" (504761 E0 BP -21); impl searches 20 yd via
-- abs (witch_doctor-part-B.md:51-58; "Fix = tooltip token only"). Token -> literal 20.
-- T2-21 561017 Gift of the Loa: DBC Description says 25%, E0 BP -21 = 20% (560544 token $561017s1 = 20
-- correct; witch_doctor-part-B.md:62-66; "Fix = 561017 text 25 -> 20"). 25% -> 20%.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (705235, 705240, 706354, 707762, 707721, 707763, 807431, 681517, 807319, 805378, 805448, 806747, 704851, 802780, 802068, 707494, 503799, 802262, 803846, 506635, 561017);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(705235, 'Increases the tick rate of |cFFFFFFFFBorn in Blood|r by 25%, allows its healing to scale with your Agility, and it can now critically heal you.', NULL),
(705240, 'Direct Physical damage dealt now reduces the cooldown of |cffffffffUnbridled Rage|r by 1 sec.', NULL),
(706354, 'Your ability critical strikes now reduce the cooldown of your |cffffffffBattle Vigor|r and |cffffffffThick Skull|r by 1 sec.', NULL),
(707762, 'Reduces the cooldown of |cffffffffCrush|r by 5 sec.', NULL),
(707721, 'Increases your chance to resist poison effects and reduces the duration of poison effects on you by 30%.', NULL),
(707763, 'Your hunting instincts unsettle nearby enemies, reducing their movement speed by 20% and allowing them to be seen even when stealthed or invisible.\r\n\r\n@ext: You may only have 1 |cffffffffSpirit|r spell active at a time.:ext@', NULL),
(807431, 'Casting |cff32cd32Felfury|r spenders now increases your Energy regeneration by $521234s1% for $521234d, stacking up to $521234u times.', 'Casting |cff32cd32Felfury|r spenders now increases your Energy regeneration by $521234s1% for $521234d, stacking up to $521234u times.'),
(681517, 'Damage dealt by |cffffffffDragon\'s Wrath|r now increases your Intellect by 3% for 20 sec, stacking 10 times.\r\n\r\nConsuming an |cffffffffEmber|r now increases your critical strike chance by 2% and your critical damage by 4% for 20 sec, stacking 5 times.', NULL),
(807319, 'Increases the damage dealt by |cFFFFFFFFDragon Leap|r by $s1% and causes its damage dealt to reduce its cooldown by 1 sec.', NULL),
(805378, 'Increases the tick rate of your |cFFFFFFFFPhoenix Egg|r by 2 sec.', NULL),
(805448, 'Healing done by |cFFFFFFFFKindle|r now increases your healing done on the target $805474s1% for $805474d, stacking $805474u times.', 'Healing done by |cFFFFFFFFKindle|r now increases your healing done on the target $805474s1% for $805474d, stacking $805474u times.'),
(806747, 'Using |cffffffffEmber Touch|r on your |cffffffffRoaring Pyre|r or |cffffffffPhoenix|r will cause them to erupt in flames, healing $806749i allies within $806749a1 yds for ${$806749m1+$806749ppl1+$SPI*1}, additionally scaling with Spirit.\r\n\r\nAllied Pyromancers can also fuel the fire with your |cffffffffRoaring Pyre|r and |cffffffffPhoenix|r.', 'Using |cffffffffEmber Touch|r on your |cffffffffRoaring Pyre|r or |cffffffffPhoenix|r will cause them to erupt in flames, healing $806749i allies within $806749a1 yds for ${$806749m1+$806749ppl1+$SPI*1}, additionally scaling with Spirit.\r\n\r\nAllied Pyromancers can also fuel the fire with your |cffffffffRoaring Pyre|r and |cffffffffPhoenix|r.'),
(704851, 'Increases the critical strike chance of |cFFFFFFFFEmber Touch|r by $s1%.', 'Increases the critical strike chance of |cFFFFFFFFEmber Touch|r by $s1%.'),
(802780, 'Every 3rd combined cast of |cffffffffFlames of Neltharion|r or |cffffffffEcho of Nozdormu|r now grants |cffffffffAspect of Earth|r for $807400d.@s:807400:0@', 'Every 3rd combined cast of |cffffffffFlames of Neltharion|r or |cffffffffEcho of Nozdormu|r now grants |cffffffffAspect of Earth|r for $807400d.@s:807400:0@'),
(802068, 'Periodic Fire damage now has a $h% chance to grant a stack of |cffffffffFlamecasting|r, or 2 stacks if they critically strike.@s:804301:0@', 'Periodic Fire damage now has a $h% chance to grant a stack of |cffffffffFlamecasting|r, or 2 stacks if they critically strike.@s:804301:0@'),
(707494, 'Reduces the cooldown of |cffffffffEruption|R by $/1000;s1 sec.', 'Reduces the cooldown of |cffffffffEruption|R by $/1000;s1 sec.'),
(503799, 'Casting spells that consume |cff66ff66Brood Marks|r now has a 25% chance to refund their |cff66ff66Brood Mark|r cost.', NULL),
(802262, 'Your |cffffffffSerpent Ward\'s|r attacks now have a $h% chance to shoot |cFFFFFFFFVoodoo Fire|r, dealing ${$cond($gt($spfi, $spn), $500473m1*$<scalingbp>+$RAP*0.125+$spfi*0.12, $500473m1*$<scalingbp>+$RAP*0.125+$spn*0.12)} Fire damage to up to 3 nearby enemies.', NULL),
(803846, 'Your |cffffffffSerpent Ward\'s|r attacks now have a $h% chance to shoot |cFFFFFFFFVoodoo Fire|r, dealing ${$cond($gt($spfi, $spn), $500473m1*$<scalingbp>+$RAP*0.125+$spfi*0.12, $500473m1*$<scalingbp>+$RAP*0.125+$spn*0.12)} Fire damage to up to 3 nearby enemies.', NULL),
(506635, 'Drop a |cffffffffGraven Effigy|r near you for $d.\r\n\r\nEnemies within 20 yds have the duration of crowd control effects on them increased by $504767s1%.\r\n\r\n@ext:Can only have 1 |cffffffffEffigy|r active at a time.:ext@', NULL),
(561017, 'Increases the Nature Resistance of all party and raid members by ${$m1+($PL-10)*1}.\r\n\r\nDoes not stack with similar effects.\r\n\r\n|cffffffffGift of the Loa|r reduces the cast time of your next 2 |cffffffffLoa\'s Brews|r by 20% for $d.', NULL);
