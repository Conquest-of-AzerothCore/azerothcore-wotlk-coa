-- Lot 1: align raid/ally buff attribution, triggered-proc gating, and live-verified ICDs
-- Stormbringer: Surge of Might (520084) drops PROC_ATTR_TRIGGERED_CAN_PROC (mirrors #14775);
-- Body of Lightning (500041) adds ~100 ms ICD floor (live log 179) and binds aura_ascension_body_of_lightning.
UPDATE `spell_proc` SET `AttributesMask` = 0 WHERE `SpellId` = 520084;
UPDATE `spell_proc` SET `Cooldown` = 100 WHERE `SpellId` = 500041;

DELETE FROM `spell_script_names` WHERE `spell_id` = 500041 AND `ScriptName` = 'aura_ascension_body_of_lightning';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (500041, 'aura_ascension_body_of_lightning');

-- Venomancer: Envenomed Weapons (300855) drops PROC_ATTR_TRIGGERED_CAN_PROC.
UPDATE `spell_proc` SET `AttributesMask` = 0 WHERE `SpellId` = 300855;

-- Guardian: Inspiring Presence (503634) adds live hard 1,000 ms ICD;
-- Hero's March (803524) and Battle Drums (570759) drop PROC_ATTR_TRIGGERED_CAN_PROC.
UPDATE `spell_proc` SET `Cooldown` = 1000 WHERE `SpellId` = 503634;
UPDATE `spell_proc` SET `AttributesMask` = 0 WHERE `SpellId` IN (803524, 570759);

-- Pyromancer: Lucifron's Rage (524624) drops PROC_ATTR_TRIGGERED_CAN_PROC and adds live 500 ms ICD;
-- Emberheart (680378) drops PROC_ATTR_TRIGGERED_CAN_PROC.
UPDATE `spell_proc` SET `AttributesMask` = 0, `Cooldown` = 500 WHERE `SpellId` = 524624;
UPDATE `spell_proc` SET `AttributesMask` = 0 WHERE `SpellId` = 680378;
