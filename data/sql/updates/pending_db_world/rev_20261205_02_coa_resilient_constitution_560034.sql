-- Migrate CoA class baseline passive Resilient Constitution from Bronzebeard (552011) to CoA (560034).
DELETE FROM `playercreateinfo_spell_custom` WHERE `Spell` IN (552011, 560034) AND (`classmask` & 4294965248) != 0;
INSERT INTO `playercreateinfo_spell_custom` (`racemask`, `classmask`, `Spell`, `Note`)
VALUES
(0, 2048, 560034, 'CoA baseline Resilient Constitution class 12: general'),
(0, 4096, 560034, 'CoA baseline Resilient Constitution class 13: general'),
(0, 8192, 560034, 'CoA baseline Resilient Constitution class 14: general'),
(0, 16384, 560034, 'CoA baseline Resilient Constitution class 15: general'),
(0, 32768, 560034, 'CoA baseline Resilient Constitution class 16: general'),
(0, 65536, 560034, 'CoA baseline Resilient Constitution class 17: general'),
(0, 131072, 560034, 'CoA baseline Resilient Constitution class 18: general'),
(0, 262144, 560034, 'CoA baseline Resilient Constitution class 19: general'),
(0, 524288, 560034, 'CoA baseline Resilient Constitution class 20: general'),
(0, 1048576, 560034, 'CoA baseline Resilient Constitution class 21: general'),
(0, 2097152, 560034, 'CoA baseline Resilient Constitution class 22: general'),
(0, 4194304, 560034, 'CoA baseline Resilient Constitution class 23: general'),
(0, 8388608, 560034, 'CoA baseline Resilient Constitution class 24: general'),
(0, 16777216, 560034, 'CoA baseline Resilient Constitution class 25: general'),
(0, 33554432, 560034, 'CoA baseline Resilient Constitution class 26: general'),
(0, 67108864, 560034, 'CoA baseline Resilient Constitution class 27: general'),
(0, 134217728, 560034, 'CoA baseline Resilient Constitution class 28: general'),
(0, 268435456, 560034, 'CoA baseline Resilient Constitution class 29: general'),
(0, 536870912, 560034, 'CoA baseline Resilient Constitution class 30: general'),
(0, 1073741824, 560034, 'CoA baseline Resilient Constitution class 31: general'),
(0, 2147483648, 560034, 'CoA baseline Resilient Constitution class 32: general');

DELETE FROM `trainer_spell` WHERE `SpellId` IN (552011, 560034) AND `TrainerId` IN (900012, 900013, 900014, 900015, 900016, 900017, 900018, 900019, 900020, 900021, 900022, 900023, 900024, 900025, 900026, 900027, 900028, 900029, 900030, 900031, 900032);
INSERT INTO `trainer_spell` (`TrainerId`, `SpellId`, `MoneyCost`, `ReqSkillLine`, `ReqSkillRank`, `ReqAbility1`, `ReqAbility2`, `ReqAbility3`, `ReqLevel`)
VALUES
(900012, 560034, 2, 0, 0, 0, 0, 0, 1),
(900013, 560034, 2, 0, 0, 0, 0, 0, 1),
(900014, 560034, 2, 0, 0, 0, 0, 0, 1),
(900015, 560034, 2, 0, 0, 0, 0, 0, 1),
(900016, 560034, 2, 0, 0, 0, 0, 0, 1),
(900017, 560034, 2, 0, 0, 0, 0, 0, 1),
(900018, 560034, 2, 0, 0, 0, 0, 0, 1),
(900019, 560034, 2, 0, 0, 0, 0, 0, 1),
(900020, 560034, 2, 0, 0, 0, 0, 0, 1),
(900021, 560034, 2, 0, 0, 0, 0, 0, 1),
(900022, 560034, 2, 0, 0, 0, 0, 0, 1),
(900023, 560034, 2, 0, 0, 0, 0, 0, 1),
(900024, 560034, 2, 0, 0, 0, 0, 0, 1),
(900025, 560034, 2, 0, 0, 0, 0, 0, 1),
(900026, 560034, 2, 0, 0, 0, 0, 0, 1),
(900027, 560034, 2, 0, 0, 0, 0, 0, 1),
(900028, 560034, 2, 0, 0, 0, 0, 0, 1),
(900029, 560034, 2, 0, 0, 0, 0, 0, 1),
(900030, 560034, 2, 0, 0, 0, 0, 0, 1),
(900031, 560034, 2, 0, 0, 0, 0, 0, 1),
(900032, 560034, 2, 0, 0, 0, 0, 0, 1);
