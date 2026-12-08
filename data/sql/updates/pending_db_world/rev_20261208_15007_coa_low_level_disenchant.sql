-- Low-level uncommon and rare items the live item cache marks disenchantable (RequiredDisenchantSkill 1, rare 25) kept
-- DisenchantID 0, so the server refused Disenchant: rev_20261010_99 finds no stock donor below item level 10
-- (weapons), 5 (armor) or 19 (thrown). Weapons take the uncommon weapon bracket 21, armor the uncommon armor bracket 1,
-- the two rare cloaks the rare bracket 41, as Patrolman's Sword did (#11800).
-- #14998 #14999 #15000 #15001 #15002 #15006 #15007 #15015
UPDATE `item_template` SET `DisenchantID` = 21, `RequiredDisenchantSkill` = 1
WHERE `entry` IN (2074095, 450658, 824384, 450983, 2074088, 824382, 559176, 559177, 559178, 559179, 559180, 559181,
    559184, 559185, 559186, 1061579) AND `DisenchantID` = 0;
-- #15003 #15004 #15008 #15010 #15014 #15019 #15025 #15027
UPDATE `item_template` SET `DisenchantID` = 1, `RequiredDisenchantSkill` = 1
WHERE `entry` IN (2065409, 824385, 824383, 450512, 450675, 450514, 450657, 660053) AND `DisenchantID` = 0;
-- #15007: the rare cloak rewards of the same quests
UPDATE `item_template` SET `DisenchantID` = 41, `RequiredDisenchantSkill` = 25
WHERE `entry` IN (559182, 559183) AND `DisenchantID` = 0;
