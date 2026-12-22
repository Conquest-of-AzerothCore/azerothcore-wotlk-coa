-- #16092, #10192: Deadman's Hand 34227 (27867, 'freezing the attacker in place') also procced on debuffs the wearer
-- casts on himself, such as Full Moon 800393, and then froze the wearer. The event's caster must be someone else.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 24 AND `SourceEntry` = 27867;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(24, 0, 27867, 0, 0, 33, 0, 1, 0, 0, 1, 0, 0, '', 'Deadmans Hand: only when someone else strikes the wearer');
