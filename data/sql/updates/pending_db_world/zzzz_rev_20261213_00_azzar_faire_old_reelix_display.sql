-- Old Reelix (372794) used the bare goblin display 6894 without a creature_display_preset row and rendered white;
-- he now uses the stock goblin fisherman display 7097 of Kilxx <Fisherman> (3497), which carries its own skin.
DELETE FROM `creature_template_model` WHERE `CreatureID` = 372794 AND `Idx` = 0;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(372794, 0, 7097, 1, 1, NULL);
