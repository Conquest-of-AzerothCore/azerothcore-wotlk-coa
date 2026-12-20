-- A Bitter End. The public gathering stays silent. Only the personal actors speak and move.
UPDATE `spell_dbc` SET `RangeIndex` = 34 WHERE `ID`=1844309 AND `Name_Lang_enUS`='See the caretakers to safety';
UPDATE `creature` SET `position_x`=4788.15, `position_y`=-6824.94, `position_z`=89.849, `orientation`=3.9
WHERE `guid`=12844100 AND `id`=916288 AND `map`=1;
UPDATE `creature` SET `position_x`=4786.15, `position_y`=-6824.94, `position_z`=90.04, `orientation`=5.42
WHERE `guid`=12844101 AND `id`=916283 AND `map`=1;
UPDATE `creature` SET `position_x`=4788.45, `position_y`=-6827.28, `position_z`=89.828, `orientation`=1.71
WHERE `guid`=12844102 AND `id`=916282 AND `map`=1;
UPDATE `creature` SET `position_x`=4785.88, `position_y`=-6827.35, `position_z`=90.023, `orientation`=1.48
WHERE `guid`=12844103 AND `id`=916281 AND `map`=1;
UPDATE `creature` SET `position_x`=4788.73, `position_y`=-6829.66, `position_z`=89.741, `orientation`=1.6
WHERE `guid`=12844104 AND `id`=916277 AND `map`=1;
UPDATE `creature` SET `position_x`=4785.72, `position_y`=-6829.52, `position_z`=89.757, `orientation`=1.24
WHERE `guid`=12844105 AND `id`=916287 AND `map`=1;
UPDATE `creature` SET `position_x`=4785.75, `position_y`=-6831.8, `position_z`=89.745, `orientation`=1.52
WHERE `guid`=12844106 AND `id`=916280 AND `map`=1;
UPDATE `creature` SET `position_x`=4788.39, `position_y`=-6831.92, `position_z`=89.656, `orientation`=1.82
WHERE `guid`=12844107 AND `id`=916291 AND `map`=1;
UPDATE `spell_dbc` SET `DurationIndex` = 62
WHERE `ID` = 1844311 AND `Name_Lang_enUS` = 'A Bitter End - Farewell';
DELETE FROM `creature_text` WHERE `CreatureID` IN (916288,916283,916282,916281);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Emote`, `comment`, `Probability`) VALUES
    (916281, 0, 0, 'Take my arm, Thiandris. This way.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916282, 0, 0, 'I’m so sorry, Theladrin. She’s dead.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916282, 1, 0, 'Filaria, take the others down the path.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916282, 2, 0, 'I can still feel her spirit. She’s here with us.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916283, 0, 0, 'I’m here, love. I’m right here.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916283, 1, 0, 'Aerithel?', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916288, 0, 0, 'I’ve said every name on those stones a thousand times. I never once said goodbye.', 12, 1, 'A Bitter End - Local farewell dialogue', 100),
    (916288, 1, 0, 'Goodbye, my dears.', 12, 0, 'A Bitter End - Local farewell dialogue', 100),
    (916288, 2, 0, 'Theladrin… I can’t feel your hand.', 12, 0, 'A Bitter End - Local farewell dialogue', 100);
UPDATE `creature_text`
SET `Text` = 'I spent so long saying their names... I never said goodbye.'
WHERE `CreatureID` = 916288 AND `GroupID` = 0 AND `ID` = 0
  AND `Type` = 12 AND BINARY `Text` = 'I’ve said every name on those stones a thousand times. I never once said goodbye.';
