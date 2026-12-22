-- Decaying Poison 805024 (#16578): Skeletal Rogues replaced each other's debuff. The tooltip of Raise: Skeletal Rogue
-- 500969 has it stack 3 times, so every caster adds to one shared stack (SPELL_ATTR0_CU_SINGLE_AURA_STACK, 0x00400000).
DELETE FROM `spell_custom_attr` WHERE `spell_id` = 805024;
INSERT INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(805024, 4194304);
