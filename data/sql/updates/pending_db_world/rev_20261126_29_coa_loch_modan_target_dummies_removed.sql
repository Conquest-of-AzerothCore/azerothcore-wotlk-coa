-- The two Target Dummies (41704) placed by estimate at the Thelsamar camp range (rev_20261125_13) removed in game with
-- World Edit; nothing showed them there
DELETE FROM `creature_addon` WHERE `guid` IN (12142115, 12142116);
DELETE FROM `creature` WHERE `guid` IN (12142115, 12142116) AND `id` = 41704;
