-- #14314: the male Radiant One disguises use the Radiant Guard stand-in displays of Radiant Guard 161773, like the
-- female disguises (maintainer decision 2026-12-13); the Ascension originals are in no client archive.
UPDATE `creature_template_model` SET `CreatureDisplayID` = 141779 WHERE `CreatureID` = 161778 AND `Idx` = 0 AND `CreatureDisplayID` = 25525;
UPDATE `creature_template_model` SET `CreatureDisplayID` = 6981 WHERE `CreatureID` = 161781 AND `Idx` = 0 AND `CreatureDisplayID` = 27657;
