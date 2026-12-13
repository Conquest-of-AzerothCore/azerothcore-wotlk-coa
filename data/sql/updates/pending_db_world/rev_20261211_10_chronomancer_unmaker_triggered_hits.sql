-- Unmaker of Realities (#14994): live logs show Hasty Strike 803706 from triggered hits (Singularity Core 804437,
-- Crystal Cannon 560134, Melt Reality 807570, Shifting Chaos 801269) and from Anomaly Spike 503826, which
-- SPELL_ATTR4_ALLOW_CAST_WHILE_CASTING marks as triggered even when cast. The Hasten 801304 row had AttributesMask 0,
-- so Aura::GetProcEffectMask rejected every triggered hit. AttributesMask 2 = PROC_ATTR_TRIGGERED_CAN_PROC;
-- spell_ascension_unmaker_of_realities already refuses Hasty Strike itself, and ProcFlags still exclude periodic ticks.
UPDATE `spell_proc` SET `AttributesMask` = 2 WHERE `SpellId` = 801304;
