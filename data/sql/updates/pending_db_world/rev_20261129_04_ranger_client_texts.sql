-- Ranger (class 21) client tooltip corrections approved by owner answers of 2026-11-29 (Ranger ADR 0045):
-- Q-t18-1 nature_fix_text: Barbed Quills 800077 bleed text 'Physical' -> 'Nature' (bleed 801472 is Nature,
-- SchoolMask 8).
-- Q-t19-1 nature_fix_text: Outmaneuver 557325 and Decoy Strike! 557328 strike text 'Physical' -> 'Nature'
-- (Decoy Strike! is Nature, SchoolMask 8). Each Description is the Spell.dbc string with that one word changed.
-- Q-rg-21 (calibrated on ranged attack power): Poison Quiver 800260 shows its poison total over the duration with
-- the calibrated coefficient, `${$500104o1+$RAP*0.03*5}` (0.03 per tick, 5 ticks), in place of `$500104o1`.
-- Q-r47-1 (live_calib): Barbed Quills 800077 shows `${$801472o1+$RAP*0.045*4}` (0.045 per tick, 4 ticks) in place of
-- `$801472o1` (Ranger ADR 0046). Every other word is the Spell.dbc string.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (800077, 800260, 557325, 557328);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(800260, 'Ranged abilities fire a poisoned arrow, dealing ${$500104o1+$RAP*0.03*5} Nature damage over $500104d, stacks $500104u times.\n\r\nOnly 1 |cffffffffQuiver|r may be active at a time. \r\n\r\n@ext:Shares a cooldown with other |cffffffffQuivers|r.:ext@', NULL),
(800077, 'Damage dealt by |cffffffffWild Strike|r, |cffffffffFlank|r and |cffffffffQuills|r will now tear into enemies, causing them to bleed for ${$801472o1+$RAP*0.045*4} Nature damage over $801472d, stacking $801472u times.\r\n\r\nDamage dealt by |cffffffffQuills|r now spreads your periodic effects to $560965i enemies within $560965a yds and extends their duration by $/1000;561161s1 sec.', NULL),
(557325, 'Teleport to an enemy, summon a decoy beneath them, and mark them for $d. Dealing melee damage to them adds a stack to this effect, up to $u stacks.\r\n\r\nReactivating this ability within $557326d deals ${$557328m1+$AP*.55} Nature damage to your target, increased by $s3% for each stack on the target, and then teleports you back to your decoy.\r\n\r\nUsable while in |cffffffffElude|r.', NULL),
(557328, 'Reactivating this ability within $557326d deals ${$557328m1+$557328ppl1+$AP*0.55} Nature damage to your target, increased by $557325s3% for each stack of |cFFFFFFFFOutmaneuver|r, and then teleports you back to your decoy.', NULL);
