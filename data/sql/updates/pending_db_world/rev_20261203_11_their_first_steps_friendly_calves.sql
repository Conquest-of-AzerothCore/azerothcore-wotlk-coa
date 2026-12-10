-- #13746 #13748 #14447 Their First Steps (500007): Elder Thunderhoof (764578) and the Baby Thunderheads (764666)
-- used the neutral placeholder faction 7, so players could attack and kill them, and the calves rendered at the
-- adult Thunderhead size. Faction 35 is friendly to every player, as the quest is open to every race. The calf
-- scale 0.5 is the client's small red thunder lizard (CreatureDisplayInfo 2194, ThunderBeastSkinRed, scale 0.5).
UPDATE `creature_template` SET `faction` = 35 WHERE `entry` IN (764578, 764666);
UPDATE `creature_template_model` SET `DisplayScale` = 0.5 WHERE `CreatureID` = 764666 AND `Idx` = 0;

-- The elder faces out from the TaurenHutD beside him (patch-WB1 Kalimdor_36_37.adt): the direction from the hut's
-- centre (-2936.58, -2150.56) through his spot.
UPDATE `creature` SET `orientation` = 1.813 WHERE `guid` = 9012572 AND `id` = 764578;
