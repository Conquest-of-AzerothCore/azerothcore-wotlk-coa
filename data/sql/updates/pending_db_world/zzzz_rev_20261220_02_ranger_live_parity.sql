-- Dragonhawk (52393): apply Dragonhawk presence (681394) and Dragonhawk Strike Applier (803504).
-- War Falcon (50393) keeps 680278 in creature_template_addon and receives timed 800247 once on summon in C++.
-- Falcon's Call War Falcon (50264) stays on 680278 only (never casts Falcon Rush on live).
DELETE FROM `creature_template_addon` WHERE `entry` = 52393;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(52393, 0, 0, 0, 0, 0, 0, '681394 803504');

-- Dragonhawk Strike Applier (803504): 25% chance (DBC ProcChance) on Dragonhawk melee swings
-- and Pecking (570749) to trigger Dragonhawk Strike (705895).
DELETE FROM `spell_proc` WHERE `SpellId` = 803504;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(803504, 0, 0, 0, 0, 0, 20, 1, 2, 0, 2, 0, 0, 0, 0, 0);

-- Live-calibrated companion spell attack power coefficients (Ranger ADR 0049).
DELETE FROM `spell_bonus_data` WHERE `entry` IN (570749, 800295, 705895);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(570749, 0, 0, 0.28, 0, 'Ranger - Pecking'),
(800295, 0, 0, 0.24, 0, 'Ranger - Falcon Rush'),
(705895, 0, 0, 0.52, 0, 'Ranger - Dragonhawk Strike');

-- Pecking (570737): attribute 570749 to the pet and proc from white melee swings only.
DELETE FROM `spell_script_names` WHERE `spell_id` = 570737 AND `ScriptName` = 'aura_ascension_ranger_pecking';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(570737, 'aura_ascension_ranger_pecking');

-- Wild Strike (800083, 501724-501734): forward each rank's flat weapon bonus to off-hand helper 560962.
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (800083, 501724, 501725, 501726, 501727, 501728, 501729, 501730, 501731, 501732, 501733, 501734)
AND `ScriptName` = 'spell_ascension_ranger_wild_strike';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(800083, 'spell_ascension_ranger_wild_strike'),
(501724, 'spell_ascension_ranger_wild_strike'),
(501725, 'spell_ascension_ranger_wild_strike'),
(501726, 'spell_ascension_ranger_wild_strike'),
(501727, 'spell_ascension_ranger_wild_strike'),
(501728, 'spell_ascension_ranger_wild_strike'),
(501729, 'spell_ascension_ranger_wild_strike'),
(501730, 'spell_ascension_ranger_wild_strike'),
(501731, 'spell_ascension_ranger_wild_strike'),
(501732, 'spell_ascension_ranger_wild_strike'),
(501733, 'spell_ascension_ranger_wild_strike'),
(501734, 'spell_ascension_ranger_wild_strike');
