-- High Risk weapon enchants (#16621): each of these enchant auras also triggers the 19 sec marker 985813 ("High Risk
-- Weapons Enchant", rank "Internal Cooldown") in Spell.dbc, but nothing checked it. The script refuses a proc while the
-- marker is on the wearer.
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'aura_ascension_high_risk_weapon_enchant' AND `spell_id` IN (
    968706, 968708, 968709, 968710, 968711, 968712, 968713, 968714, 968717, 968718, 968719, 968720, 968721,
    968722, 968723, 968724, 968725, 968726, 968727, 968728, 968729, 968730, 968731, 968732, 968891, 968892,
    968893);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(968706, 'aura_ascension_high_risk_weapon_enchant'),
(968708, 'aura_ascension_high_risk_weapon_enchant'),
(968709, 'aura_ascension_high_risk_weapon_enchant'),
(968710, 'aura_ascension_high_risk_weapon_enchant'),
(968711, 'aura_ascension_high_risk_weapon_enchant'),
(968712, 'aura_ascension_high_risk_weapon_enchant'),
(968713, 'aura_ascension_high_risk_weapon_enchant'),
(968714, 'aura_ascension_high_risk_weapon_enchant'),
(968717, 'aura_ascension_high_risk_weapon_enchant'),
(968718, 'aura_ascension_high_risk_weapon_enchant'),
(968719, 'aura_ascension_high_risk_weapon_enchant'),
(968720, 'aura_ascension_high_risk_weapon_enchant'),
(968721, 'aura_ascension_high_risk_weapon_enchant'),
(968722, 'aura_ascension_high_risk_weapon_enchant'),
(968723, 'aura_ascension_high_risk_weapon_enchant'),
(968724, 'aura_ascension_high_risk_weapon_enchant'),
(968725, 'aura_ascension_high_risk_weapon_enchant'),
(968726, 'aura_ascension_high_risk_weapon_enchant'),
(968727, 'aura_ascension_high_risk_weapon_enchant'),
(968728, 'aura_ascension_high_risk_weapon_enchant'),
(968729, 'aura_ascension_high_risk_weapon_enchant'),
(968730, 'aura_ascension_high_risk_weapon_enchant'),
(968731, 'aura_ascension_high_risk_weapon_enchant'),
(968732, 'aura_ascension_high_risk_weapon_enchant'),
(968891, 'aura_ascension_high_risk_weapon_enchant'),
(968892, 'aura_ascension_high_risk_weapon_enchant'),
(968893, 'aura_ascension_high_risk_weapon_enchant');
