-- Aether Augmentation (653232) and Tracer Augmentation (653246) proc on each Gatling Gun round (owner ruling
-- Q-tk-5 B, Tinker ADR 0011). The round 500577 is cast as a triggered spell and Aura::GetProcEffectMask lets a
-- triggered spell proc only auras marked PROC_ATTR_TRIGGERED_CAN_PROC, as Piercing (653235) and Explosive (653237)
-- already are. Magic Augmentation (653243) stays unmarked: its Gatling rounds do not proc it, as live.
UPDATE `spell_proc` SET `AttributesMask` = `AttributesMask` | 2 WHERE `SpellId` IN (653232, 653246);
