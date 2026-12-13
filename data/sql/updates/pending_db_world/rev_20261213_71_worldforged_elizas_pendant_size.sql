-- Worldforged Eliza's Pendant (object 90269, guid 6940421), Duskwood (#14904): the realm draws display 1010146 for
-- this object at size 0.3 (WDB gameobjectcache, companion 60269), as the Lost Pendant fix (rev_20261007_70) does.
UPDATE `gameobject_template` SET `size` = 0.3
WHERE `entry` = 90269 AND `displayId` = 1010146 AND `size` = 1;
