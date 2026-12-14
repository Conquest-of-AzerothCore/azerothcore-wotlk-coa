-- Battle Drums (803683) objects 9000117 are clickable spellcasters on live (#8978): the client gameobject cache records
-- type 22 with spell 570759 (Data0), 25 charges (Data1) and party-only use (Data2).
UPDATE `gameobject_template` SET `type` = 22, `Data0` = 570759, `Data1` = 25, `Data2` = 1, `Data3` = 0, `Data4` = 0
WHERE `entry` = 9000117;
