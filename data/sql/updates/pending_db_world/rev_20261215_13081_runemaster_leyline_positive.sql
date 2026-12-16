-- #13081 Inscription: Leyline (561260-561263) shows as a debuff that cannot be cancelled
--
-- Leyline is the Runemaster copy of Amplify Magic: an ally buff on TARGET_UNIT_TARGET_RAID that raises magic damage
-- taken (aura 14 with a positive value) and healing taken (aura 115). SpellMgr marks a positive aura 14 negative, so
-- a self-cast aura is listed as a debuff and CMSG_CANCEL_AURA refuses the spell on every target. Stock Amplify Magic
-- 1008 and 33946 carry the same attribute value; Accelerate (#11558) follows it. Mark both effects of every rank
-- positive (SPELL_ATTR0_CU_POSITIVE_EFF0 | SPELL_ATTR0_CU_POSITIVE_EFF1).
START TRANSACTION;
DELETE FROM `spell_custom_attr` WHERE `spell_id` IN (561260, 561261, 561262, 561263);
INSERT INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(561260, 100663296),
(561261, 100663296),
(561262, 100663296),
(561263, 100663296);
COMMIT;
