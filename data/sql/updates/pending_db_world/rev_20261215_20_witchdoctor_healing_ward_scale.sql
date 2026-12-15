-- Healing Ward 50104 uses display 15292, the boss ward version of HealingTotem.m2 (CreatureDisplayInfo scale 1.5), so
-- its 3.80 yard model renders about 5.7 yards tall. The ordinary Healing Ward (display 2030) is the same model at 0.7,
-- about 2.7 yards; 0.7 / 1.5 gives 0.47.
UPDATE `creature_template_model` SET `DisplayScale` = 0.47 WHERE `CreatureID` = 50104 AND `CreatureDisplayID` = 15292;
-- Mimic Ward 300659 (10.02 yards) keeps the Healing Ward's height: 2.7 / 10.02 gives 0.27.
UPDATE `creature_template_model` SET `DisplayScale` = 0.27 WHERE `CreatureID` = 300659 AND `CreatureDisplayID` = 411428;
