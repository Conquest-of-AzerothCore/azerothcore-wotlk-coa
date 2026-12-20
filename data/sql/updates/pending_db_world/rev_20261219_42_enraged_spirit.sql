-- An Unfortunate End. Keep ghost visual 886 on the lootable corpse, as on the memorial spirits.
UPDATE `creature_template_addon` SET `auras` = '365039'
WHERE `entry` = 916195 AND `auras` = '22650';
