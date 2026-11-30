-- Ranger Poison Quiver 500104 (Ranger ADR 0043, owner Q-rg-21 live_calib): 0.03 ranged attack power per tick per stack.
DELETE FROM `spell_bonus_data` WHERE `entry` = 500104;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(500104, 0, 0, 0, 0.03, 'Ranger: Poison Quiver ranged attack power per tick per stack, live calibration (Ranger ADR 0043)');
