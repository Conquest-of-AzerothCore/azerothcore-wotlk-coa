-- Temporal Resilience (680389 chain), Temporal Swiftness 680390 and Temporal Restoration 680456 are the
-- Chronomancer's armor-style self buffs (#14388): one active at a time per caster, like mage armors.
-- No spell_group row held them, so all three could be active together. 680389 is the first rank of its
-- spell_ranks chain; 680390 and 680456 have no chain, so all three pass LoadSpellGroups' first-rank check.
START TRANSACTION;
DELETE FROM `spell_group` WHERE `id` = 1155;
INSERT INTO `spell_group` (`id`, `spell_id`) VALUES
(1155, 680389),
(1155, 680390),
(1155, 680456);
DELETE FROM `spell_group_stack_rules` WHERE `group_id` = 1155;
INSERT INTO `spell_group_stack_rules` (`group_id`, `stack_rule`, `description`) VALUES
(1155, 2, 'Local Chronomancer: one active Temporal self buff per caster');
COMMIT;
