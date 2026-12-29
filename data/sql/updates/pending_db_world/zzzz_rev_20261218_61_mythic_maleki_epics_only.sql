-- Mythic Maleki the Pallid shared his one gear drop between his epics and four green item level 62 items, so a kill
-- could give a green instead of an epic (#16180). Every Mythic kill now drops one of his epics.
DELETE FROM `creature_loot_template` WHERE `Entry` = 210438 AND `Item` IN (221211, 221226, 221239, 221254);
