-- Piercing Augmentation (653235) triggers its piercing hit (653268) on ranged hits. Gatling Gun fires its round
-- (500577) as a triggered spell, and Aura::GetProcEffectMask lets a triggered spell proc only auras marked
-- PROC_ATTR_TRIGGERED_CAN_PROC, as Explosive Augmentation (653237) already is for the same Gatling round.
UPDATE `spell_proc` SET `AttributesMask` = `AttributesMask` | 2 WHERE `SpellId` = 653235;
