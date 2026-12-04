-- Clear PROC_ATTR_TRIGGERED_CAN_PROC (2) on charge-stealing buffs and individual class passives so
-- external triggered procs (for example Nanobot Swarm 573054, Body of Lightning 800406, Shadowhide
-- Strike 312916, Hammer of Life 807651) do not consume charges or trigger passives. Legitimate
-- triggered class mechanics (Sunslam 805639/807447, Radiant Flame 807058, Radiance 800038,
-- Glorious Execution 800691/802566, Wildclaw Offhand 504240) keep SPELL_ATTR3_NOT_A_PROC.
UPDATE `spell_proc`
SET `AttributesMask` = `AttributesMask` & ~2
WHERE `SpellId` IN (
    707730, 500639, -534803, 805381, 805382, 807013,
    803489, 803491, 803719, 807435, 807749,
    504198, 803973, 806536, 520466, 800185, 680451, 681480, 504226, 560286, 560548, 803347, 706171
);

-- Palm Sigil: Arcane (-805380) also drops unused PROC_FLAG_DONE_PERIODIC (262144) to match the other Palm Sigils.
UPDATE `spell_proc`
SET `ProcFlags` = `ProcFlags` & ~262144,
    `AttributesMask` = `AttributesMask` & ~2
WHERE `SpellId` = -805380;
