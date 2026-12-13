-- Stone of Retreat: Brill lands in front of the town fountain instead of half inside it (#15370)
DELETE FROM `spell_target_position` WHERE `ID` = 1777085 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position`
    (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(1777085, 0, 0, 2262.8618, 290.4741, 34.153294, 0.15709773, 0);
