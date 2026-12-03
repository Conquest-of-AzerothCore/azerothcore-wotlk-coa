-- Venomancer (class 29) client tooltip corrections approved by the owner ruling O-25 of 2026-12-02 (Venomancer ADR 0034):
-- O-7 (Q-v-1) Widow's Kiss 504705 (pulled by 807600 via @s:504705:0@): add $ppl1 so the tooltip includes the
-- per-level points (5.6 per level above BaseLevel 10: 371 + 0.5 shadow SP + 0.3 AP, 442 at reference AP 238).
-- O-7 (Q-v-1) Weakening Venom 706000 (pulled by Pinch 704235 via @s:706000:0@): print ${-($706000ppl1+$706000m1)}
-- (234 at level 60) as 805778 Weakening Venom already prints it.
-- O-11 (Q-v-5) Suffocating Coil 707234 (pulled by 707233 via @s:707234:0@, SpellDescriptionVariableID 182) uses
-- $<scalingbp>; Decay 800910 (SpellDescriptionVariableID 0, where $<scalingbp> renders as 0) inlines
-- SpellDescriptionVariables id 182 with $pl as rev_20261115_16_witch_hunter_lesser_shadow_hound_scaled_text.sql does.
-- O-20 (Q-v-12) Corrosive Toxin 807243: fix the typo $807242m1 to $807342m1 (Corrosive Toxin proc 807342).
-- Each text is the Spell.dbc string with only that number token changed.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (504705, 706000, 707234, 800910, 807243);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(504705, '|cff66ff66Applies 1 Brood Mark|r\r\nBite an enemy for ${$m1+$ppl1+$sps*.5+$AP*0.3} Shadow damage, increasing your haste by $804118s2% for $804118d. Scales with modifiers to |cffffffffVenom Fang|r.', NULL),
(706000, 'Deals ${$706000m2+$706000ppl2+$SP*.125} Shadow Damage and reduces attack power by ${-($706000ppl1+$706000m1)}.', NULL),
(707234, 'Launch a beam of webbing at an enemy, inflicting ${$m2*$<scalingbp>+$spn*0.12} Nature damage every $t2 sec for $d.\r\n\r\nAfter $d, if |cffffffffSpore|r is active on the target, drop a |cffffffffMushroom|R below them that will explode after 2 sec, dealing ${$504543m1*$<scalingbp>+$spn*.125} Nature damage to all enemies within $504543a1 yds.', NULL),
(800910, 'Apply |cffffffffWilt|r and |cffffffffSpore|r to up to $i enemies at target location and drop a |cffffffffMushroom|r that will explode after 2 sec, dealing ${$504543m1*(0.0267291844060354+0.0048541098014737*$pl+0.0001859597762293*$pl*$pl)+$spn*.25} Nature damage to nearby enemies.', NULL),
(807243, '|cffffffffWithering Venom|r now deals an additional ${$807342m1*$<scalingbp>+$sps*0.725} Shadow damage at the end of its duration.', NULL);
