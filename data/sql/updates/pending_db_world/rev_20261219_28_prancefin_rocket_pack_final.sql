-- CoA September 4 cache: creature 611000, gossip 150009. The client lacks
-- display 449283. Use the goggled engineering crew model at the umbrella.
-- The six ledges and the existing Worldforged Prancefin pickup need no edits.
START TRANSACTION;

INSERT INTO `creature_template`
    (`entry`, `name`, `gossip_menu_id`, `minlevel`, `maxlevel`, `faction`, `npcflag`, `unit_class`, `unit_flags`, `type`, `AIName`, `flags_extra`)
VALUES
    (611000, 'Fizzi Rocketsprocket', 61100, 55, 55, 35, 1, 1, 768, 7, 'SmartAI', 2)
ON DUPLICATE KEY UPDATE `gossip_menu_id` = IF(`name` = 'Fizzi Rocketsprocket', 61100, `gossip_menu_id`);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 611000 AND `Idx` = 0 AND `CreatureDisplayID` = 27321;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`)
VALUES (611000, 0, 27321, 1, 1);
DELETE FROM `creature` WHERE `guid` = 12845001 AND `id` = 611000;
INSERT INTO `creature`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`)
VALUES (12845001, 611000, 1, 490, 1942, -7459.800, -1795.000, -270.034, 1.1362, 120);

DELETE FROM `npc_text` WHERE `ID` = 150009 AND `text0_0` LIKE 'Hey there! I''m Fizzi Rocketsprocket,%';
INSERT INTO `npc_text` (`ID`, `text0_0`, `Probability0`) VALUES
    (150009, 'Hey there! I''m Fizzi Rocketsprocket, and I need your help! See that sparkly rocking horse toy up in the branches? My grandpappy hid something valuable inside it, and now it''s stuck up there after a windstorm!$B$BI built this rocket pack to get it, but... I''m TERRIFIED of heights! Can barely climb a stool without getting wobbly knees!$B$BYou can borrow my rocket pack to get up there. Whatever you find inside that horsey is yours to keep! Good luck, and try not to crash!', 1);
DELETE FROM `gossip_menu` WHERE `MenuID` = 61100 AND `TextID` = 150009;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES (61100, 150009);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 61100 AND `OptionID` IN (0, 1) AND `OptionText` IN ('Let me try your rocket pack.', 'Here''s your rocket pack back, Fizzi.');
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`) VALUES
    (61100, 0, 0, 'Let me try your rocket pack.', 1, 1),
    (61100, 1, 0, 'Here''s your rocket pack back, Fizzi.', 1, 1);

-- The borrower self-casts the client's two-minute aura. OverrideSpellData 323
-- grants Power Boost!, Safe Landing and S.A.F.E.T.Y for the duration only.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (611000);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(611000, 0, 0, 2, 62, 0, 100, 0, 61100, 0, 0, 0, 0, 0, 134, 992468, 34, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fizzi Rocketsprocket - Borrow the rocket pack'),
(611000, 0, 1, 2, 62, 0, 100, 0, 61100, 1, 0, 0, 0, 0, 28, 992468, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fizzi Rocketsprocket - Return the rocket pack'),
(611000, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fizzi Rocketsprocket - Close gossip');

-- Never replace another temporary bar. Check again on selection, including
-- stale menus. Keep the parachute available if the player drifts off course.
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 61100 AND `SourceEntry` IN (0, 1) AND `Comment` LIKE 'Fizzi - %')
    OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 611000 AND `Comment` LIKE 'Fizzi - %')
    OR (`SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` IN (992467, 992469, 992473)
        AND (`Comment` LIKE '% - Require the rocket pack' OR `Comment` LIKE '% - Stay near the tree'));
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`,
     `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
    (15, 61100, 0, 102, 0, 293, 0, 1, 'Fizzi - Require a free action bar'),
    (15, 61100, 0, 102, 0, 78, 0, 1, 'Fizzi - Dismount before borrowing'),
    (15, 61100, 0, 106, 0, 0, 0, 1, 'Fizzi - Borrow out of combat'),
    (15, 61100, 1, 1, 0, 992468, 0, 0, 'Fizzi - Only offer to return an active pack'),
    (22, 1, 611000, 102, 0, 293, 0, 1, 'Fizzi - Do not overwrite an active action bar'),
    (22, 1, 611000, 102, 0, 78, 0, 1, 'Fizzi - Require an unmounted borrower'),
    (22, 1, 611000, 106, 0, 0, 0, 1, 'Fizzi - Require a borrower out of combat'),
    (17, 0, 992467, 1, 0, 992468, 0, 0, 'Power Boost! - Require the rocket pack'),
    (17, 0, 992467, 29, 0, 611000, 110, 0, 'Power Boost! - Stay near the tree'),
    (17, 0, 992469, 1, 0, 992468, 0, 0, 'Safe Landing - Require the rocket pack'),
    (17, 0, 992469, 29, 0, 611000, 110, 0, 'Safe Landing - Stay near the tree'),
    (17, 0, 992473, 1, 0, 992468, 0, 0, 'S.A.F.E.T.Y - Require the rocket pack');
COMMIT;
