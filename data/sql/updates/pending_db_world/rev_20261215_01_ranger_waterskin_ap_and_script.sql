START TRANSACTION;
DELETE FROM `spell_bonus_data` WHERE `entry` IN (
    800269, 501748, 501749, 501750, 501751, 501752, 501753, 501754, 501755, 501756
);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(800269, 0, 0, 1, 0, 'Ranger: Crude Waterskin - heal, "$AP*1" (#2100, #14729)'),
(501748, 0, 0, 1, 0, 'Ranger: Rough Waterskin - heal, "$AP*1" (#2100, #14729)'),
(501749, 0, 0, 1, 0, 'Ranger: Doublestitched Waterskin - heal, "$AP*1" (#2100, #14729)'),
(501750, 0, 0, 1, 0, 'Ranger: Hardened Waterskin - heal, "$AP*1" (#2100, #14729)'),
(501751, 0, 0, 1, 0, 'Ranger: Refined Waterskin - heal, "$AP*1" (#2100, #14729)'),
(501752, 0, 0, 1, 0, 'Ranger: Expert Waterskin - heal, "$AP*1" (#2100, #14729)'),
(501753, 0, 0, 1, 0, 'Ranger: Superior Waterskin - heal, "$AP*1" (#2100, #14729)'),
(501754, 0, 0, 1, 0, 'Ranger: Masterwork Waterskin - heal, "$AP*1" (#2100, #14729)'),
(501755, 0, 0, 1, 0, 'Ranger: Waterskin rank 9 - heal, "$AP*1" (#2100, #14729)'),
(501756, 0, 0, 1, 0, 'Ranger: Waterskin rank 10 - heal, "$AP*1" (#2100, #14729)');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (
    800269, 501748, 501749, 501750, 501751, 501752, 501753, 501754, 501755, 501756
) AND `ScriptName` = 'spell_ascension_ranger_waterskin';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(800269, 'spell_ascension_ranger_waterskin'),
(501748, 'spell_ascension_ranger_waterskin'),
(501749, 'spell_ascension_ranger_waterskin'),
(501750, 'spell_ascension_ranger_waterskin'),
(501751, 'spell_ascension_ranger_waterskin'),
(501752, 'spell_ascension_ranger_waterskin'),
(501753, 'spell_ascension_ranger_waterskin'),
(501754, 'spell_ascension_ranger_waterskin'),
(501755, 'spell_ascension_ranger_waterskin'),
(501756, 'spell_ascension_ranger_waterskin');
COMMIT;
