-- A passenger on seat 7770 of vehicle 774 does not return to the riding pose after a gesture such as talking: the arms
-- stay hanging down (#17102). Seat 1559 of vehicle 107, the Obsidian Nightwing's, does, but it is the rider's own point
-- (21). Vehicle 8222 and seat 9995 copy 107 and 1559 at the passenger point of these models (13). Like the D.R.I.V.E
-- Kart rows they are streamed to clients at login, and their ids lie inside the client tables' id ranges.
DELETE FROM `vehicle_dbc` WHERE `ID` = 8222;
INSERT INTO `vehicle_dbc`
(`ID`, `Flags`, `TurnSpeed`, `PitchSpeed`, `PitchMin`, `PitchMax`, `SeatID_1`, `SeatID_2`, `SeatID_3`, `SeatID_4`,
`SeatID_5`, `SeatID_6`, `SeatID_7`, `SeatID_8`, `MouseLookOffsetPitch`, `CameraFadeDistScalarMin`,
`CameraFadeDistScalarMax`, `CameraPitchOffset`, `FacingLimitRight`, `FacingLimitLeft`, `MsslTrgtTurnLingering`,
`MsslTrgtPitchLingering`, `MsslTrgtMouseLingering`, `MsslTrgtEndOpacity`, `MsslTrgtArcSpeed`, `MsslTrgtArcRepeat`,
`MsslTrgtArcWidth`, `MsslTrgtImpactRadius_1`, `MsslTrgtImpactRadius_2`, `MsslTrgtArcTexture`,
`MsslTrgtImpactTexture`, `MsslTrgtImpactModel_1`, `MsslTrgtImpactModel_2`, `CameraYawOffset`, `UilocomotionType`,
`MsslTrgtImpactTexRadius`, `VehicleUIIndicatorID`, `PowerDisplayID_1`, `PowerDisplayID_2`, `PowerDisplayID_3`) VALUES
(8222, 1074266112, 1.047, 1.047, 0, 0, 9995, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1.5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '',
'', '', '', 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `vehicleseat_dbc` WHERE `ID` = 9995;
INSERT INTO `vehicleseat_dbc`
(`ID`, `Flags`, `AttachmentID`, `AttachmentOffsetX`, `AttachmentOffsetY`, `AttachmentOffsetZ`, `EnterPreDelay`,
`EnterSpeed`, `EnterGravity`, `EnterMinDuration`, `EnterMaxDuration`, `EnterMinArcHeight`, `EnterMaxArcHeight`,
`EnterAnimStart`, `EnterAnimLoop`, `RideAnimStart`, `RideAnimLoop`, `RideUpperAnimStart`, `RideUpperAnimLoop`,
`ExitPreDelay`, `ExitSpeed`, `ExitGravity`, `ExitMinDuration`, `ExitMaxDuration`, `ExitMinArcHeight`,
`ExitMaxArcHeight`, `ExitAnimStart`, `ExitAnimLoop`, `ExitAnimEnd`, `PassengerYaw`, `PassengerPitch`,
`PassengerRoll`, `PassengerAttachmentID`, `VehicleEnterAnim`, `VehicleExitAnim`, `VehicleRideAnimLoop`,
`VehicleEnterAnimBone`, `VehicleExitAnimBone`, `VehicleRideAnimLoopBone`, `VehicleEnterAnimDelay`,
`VehicleExitAnimDelay`, `VehicleAbilityDisplay`, `EnterUISoundID`, `ExitUISoundID`, `UiSkin`, `FlagsB`,
`CameraEnteringDelay`, `CameraEnteringDuration`, `CameraExitingDelay`, `CameraExitingDuration`, `CameraOffsetX`,
`CameraOffsetY`, `CameraOffsetZ`, `CameraPosChaseRate`, `CameraFacingChaseRate`, `CameraEnteringZoom`,
`CameraSeatZoomMin`, `CameraSeatZoomMax`) VALUES
(9995, 33587215, 13, 0, 0, 0, 0, 7, 19.29, 0, 0, 1, 4, 37, 38, -1, 91, 91, 91, 0, 7, 19.29, 0, 0, 1, 4, 37, 38, 39, 0,
0, 0, -1, -1, -1, -1, -1, -1, -1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `VehicleId` = 8222 WHERE `entry` IN (371878, 11000211);
