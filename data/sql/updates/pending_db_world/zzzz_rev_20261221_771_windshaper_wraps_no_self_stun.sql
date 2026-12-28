-- #12269: Windshaper Wraps 515021 (809921, 'Being struck by a monster''s melee attack') also procced on the wearer's
-- own melee-class spells cast on himself, and then stunned the wearer. The event's caster must be someone else.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 24 AND `SourceEntry` = 809921;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(24, 0, 809921, 0, 0, 33, 0, 1, 0, 0, 1, 0, 0, '', 'Windshaper Wraps: only when someone else strikes the wearer');
