-- Venomancer (class 29) client tooltip corrections:
-- #14757 Decay 800910 prints 10 targets when Prophetic Speaker 706956 is known: the server adds its $s2 (5,
-- SPELLMOD_MAX_TARGETS, never sent to the client) to Decay's MaxAffectedTargets 5. The text is the streamed row of
-- rev_20261202_40_venomancer_client_texts_2.sql with only `$i` changed.
-- #14498 Greater Toxic Pheromones 712459 kept the single-ally text of Toxic Pheromones; its Spell.dbc effect targets
-- TARGET_UNIT_CASTER_AREA_RAID in SpellRadius 9 (20 yd). The text follows Greater Beetle Pheromones 803657 and keeps
-- $s1 and the aura ToolTip.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (712459, 800910);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(712459, 'Increase the spell power of all party and raid members within $a1 yds by $s1 for $d.', NULL),
(800910, 'Apply |cffffffffWilt|r and |cffffffffSpore|r to up to $?s706956[10][$i] enemies at target location and drop a |cffffffffMushroom|r that will explode after 2 sec, dealing ${$504543m1*(0.0267291844060354+0.0048541098014737*$pl+0.0001859597762293*$pl*$pl)+$spn*.25} Nature damage to nearby enemies.', NULL);
