-- Greater Skeletal Warrior 51065 (#4874, owner ruling 2026-12-14: 1.2, 50% larger than the Lesser). The client draws
-- the object scale the server sends (creature_template_model.DisplayScale) times the CreatureDisplayInfo scale. Display
-- 775 carries 1.5, so the Greater stood at 1.5 against 0.8 for the Lesser 50065 (display 9786 at 1.0, DisplayScale
-- 0.8). DisplayScale 0.8 makes the Greater 0.8 x 1.5 = 1.2.
UPDATE `creature_template_model` SET `DisplayScale` = 0.8
WHERE `CreatureID` = 51065 AND `Idx` = 0 AND `CreatureDisplayID` = 775;

-- The Lesser's 0.8 is the size the running databases already hold, but no repository SQL sets it
-- (rev_20260909_01_necromancer_completion.sql inserts 1 when the row is missing). Pin it so the ratio holds on a
-- database built from the repository alone.
UPDATE `creature_template_model` SET `DisplayScale` = 0.8
WHERE `CreatureID` = 50065 AND `Idx` = 0 AND `CreatureDisplayID` = 9786;
