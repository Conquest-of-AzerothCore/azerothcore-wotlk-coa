-- Ethereal Guard 300969 "Does not stack with similar effects.": join the raid damage reduction group 2000185
-- (SPELL_GROUP_STACK_RULE_EXCLUSIVE_SAME_EFFECT) that already holds Voidwarding 560002 and Charmed Plating 300974.
DELETE FROM `spell_group` WHERE `id` = 2000185 AND `spell_id` = 300969;
INSERT INTO `spell_group` (`id`, `spell_id`) VALUES (2000185, 300969);
