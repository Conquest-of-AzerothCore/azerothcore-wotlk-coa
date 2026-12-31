-- A passenger on seat 7770 of vehicle 774 keeps the riding pose on the legs only: the upper body loops animation 123,
-- so after a gesture such as talking the arms hang down (#17102). Vehicle 8222 and seat 9995 copy 774 and 7770, but
-- loop Mount (91) on the whole body. Like the D.R.I.V.E Kart rows they are streamed to clients at login, and their ids
-- lie inside the client tables' id ranges.
DELETE FROM `vehicle_dbc` WHERE `ID` = 8222;
INSERT INTO `vehicle_dbc`
(`ID`, `Flags`, `TurnSpeed`, `PitchSpeed`, `PitchMin`, `PitchMax`, `SeatID_1`, `SeatID_2`, `SeatID_3`, `SeatID_4`,
`SeatID_5`, `SeatID_6`, `SeatID_7`, `SeatID_8`, `MouseLookOffsetPitch`, `CameraFadeDistScalarMin`,
`CameraFadeDistScalarMax`, `CameraPitchOffset`, `FacingLimitRight`, `FacingLimitLeft`, `MsslTrgtTurnLingering`,
`MsslTrgtPitchLingering`, `MsslTrgtMouseLingering`, `MsslTrgtEndOpacity`, `MsslTrgtArcSpeed`, `MsslTrgtArcRepeat`,
`MsslTrgtArcWidth`, `MsslTrgtImpactRadius_1`, `MsslTrgtImpactRadius_2`, `MsslTrgtArcTexture`,
`MsslTrgtImpactTexture`, `MsslTrgtImpactModel_1`, `MsslTrgtImpactModel_2`, `CameraYawOffset`, `UilocomotionType`,
`MsslTrgtImpactTexRadius`, `VehicleUIIndicatorID`, `PowerDisplayID_1`, `PowerDisplayID_2`, `PowerDisplayID_3`) VALUES
(8222, 1073741824, 3.142, 3.142, 0, 0, 0, 9995, 0, 0, 0, 0, 0, 0, 0, 1, 1.5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '',
'', '', '', 0, 0, 0, 249, 0, 0, 0);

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
(9995, -632520693, 13, 0, 0, 0, 0, 10, 19.29, 0.75, 1.5, 1, 3, 37, 38, -1, 91, 91, 91, 0, 10, 19.29, 0.5, 1, 1, 4, 37,
38, 39, 0, 0, 0, -1, 226, 107, 158, 1, 1, 1, 0, 0, 1, 0, 0, 0, 1073741872, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `VehicleId` = 8222 WHERE `entry` IN (371878, 11000211);
