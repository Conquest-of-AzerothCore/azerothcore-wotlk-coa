-- Ranger Horn of War 800086 and Horn of Alacrity 806360 (Ranger ADR 0014, owner Q-rg-10 existing_groups): "Does not
-- stack with similar effects." Horn of War joins the raid critical strike group 2000181 and Horn of Alacrity the raid
-- haste group 2000182, so the strongest member of each group applies.
DELETE FROM `spell_group` WHERE `id` = 2000181 AND `spell_id` = 800086;
INSERT INTO `spell_group` (`id`, `spell_id`) VALUES (2000181, 800086);

DELETE FROM `spell_group` WHERE `id` = 2000182 AND `spell_id` = 806360;
INSERT INTO `spell_group` (`id`, `spell_id`) VALUES (2000182, 806360);
