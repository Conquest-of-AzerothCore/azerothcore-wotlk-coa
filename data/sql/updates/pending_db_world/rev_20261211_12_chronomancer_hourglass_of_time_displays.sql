-- Hourglass of Time 1200006 (#10704, owner go): the ritual object 194109 and the completed hourglass 194112 take the
-- display ids and names of the live gameobject export (exiles-db-export gameobject.csv: 194109 type 18 display 720005
-- 'Chromatic Orb', 194112 type 23 display 1010785 'Chromatic Hourglass'). The export has no size column and no local
-- source gives one, so the sizes are unchanged.
UPDATE `gameobject_template` SET `displayId` = 720005, `name` = 'Chromatic Orb' WHERE `entry` = 194109;
UPDATE `gameobject_template` SET `displayId` = 1010785, `name` = 'Chromatic Hourglass' WHERE `entry` = 194112;
