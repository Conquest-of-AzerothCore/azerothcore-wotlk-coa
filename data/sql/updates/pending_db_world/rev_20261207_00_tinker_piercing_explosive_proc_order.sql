-- Piercing (653235) and Explosive (653237) Augmentation proc on each Gatling Gun round only with
-- PROC_ATTR_TRIGGERED_CAN_PROC (2). The updater applies pending files in filename order, so the files that set the
-- flag (rev_1793136169132801319, rev_1796411901192830600) run before rev_20260907_20_tinker_augmentations, which
-- re-inserts both rows with AttributesMask 0. This file sorts after every Tinker file and sets the flag again.
UPDATE `spell_proc` SET `AttributesMask` = `AttributesMask` | 2 WHERE `SpellId` IN (653235, 653237);
