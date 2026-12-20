-- Iridescent Cage (255047) asks for an item. The shards have a gossip menu
-- but no quest of their own to activate GO_FLAG_INTERACT_COND.
-- Menu 58273 and its SmartAI selection still require the quest and no fragment.
UPDATE `gameobject_template_addon` AS `a`
JOIN `gameobject_template` AS `g` ON `g`.`entry` = `a`.`entry`
SET `a`.`flags` = 0
WHERE `a`.`entry` = 255042 AND `a`.`flags` = 4 AND `g`.`type` = 2
  AND `g`.`Data3` = 58273 AND `g`.`AIName` = 'SmartGameObjectAI';
