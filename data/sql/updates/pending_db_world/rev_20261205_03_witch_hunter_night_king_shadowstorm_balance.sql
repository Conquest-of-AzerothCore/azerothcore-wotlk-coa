-- Restore Night King (707067) tooltip to Spell.dbc (+50%) and align Shadowstorm (520278) tooltip with -20% damage.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (520278, 707067);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(520278, 'Deals ${$m1*$<scalingbp>*0.8+$SP*0.24+$AP*0.08} Shadow damage to enemies within $a1 yds and heals you for 25% of the damage dealt.', '');
