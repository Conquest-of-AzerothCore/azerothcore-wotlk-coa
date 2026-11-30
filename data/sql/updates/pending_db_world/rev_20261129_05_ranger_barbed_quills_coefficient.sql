-- Ranger Barbed Quills 801472 ranged attack power per tick per stack (Ranger ADR 0046).
DELETE FROM `spell_bonus_data` WHERE `entry` = 801472;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(801472, 0, 0, 0, 0.045, 'Ranger: Barbed Quills bleed ranged attack power per tick per stack, live calibration (Ranger ADR 0046)');
