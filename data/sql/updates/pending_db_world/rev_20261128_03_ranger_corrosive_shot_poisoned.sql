-- Corrosive Shot 572372 ("... dealing $572419s1% Ranged Weapon damage as Nature damage, doubled against Poisoned
-- targets.") carries the +100% as Effect[0] aura 112 MiscValue 20007 MiscValueB 32, which no engine path reads.
-- spell_ascension_ranger_corrosive_shot raises the hit of the extra shot 572419 by that amount when the target is
-- Poisoned. The class mask of Effect[0] also matches Quills, so the record is not converted (Ranger ADR 0034).
DELETE FROM `spell_script_names`
WHERE `spell_id` = 572419 AND `ScriptName` = 'spell_ascension_ranger_corrosive_shot';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(572419, 'spell_ascension_ranger_corrosive_shot');
