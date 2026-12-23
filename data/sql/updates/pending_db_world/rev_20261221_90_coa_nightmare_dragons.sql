-- Each dream portal has its own Normal raid save and uses the shared world boss rewards.

-- Emeriss
UPDATE creature_template SET flags_extra = flags_extra & ~1, lootid = 14889 WHERE entry = 14889;
INSERT INTO instance_template (map, parent) VALUES
    (885, 1)
ON DUPLICATE KEY UPDATE parent = VALUES(parent);
INSERT INTO npc_text (ID, text0_0, text0_1) VALUES
    (978120, 'Challenge Emeriss in the Emerald Dream.', 'Challenge Emeriss in the Emerald Dream.')
ON DUPLICATE KEY UPDATE text0_0 = VALUES(text0_0), text0_1 = VALUES(text0_1);
INSERT INTO gameobject_template (entry, type, displayId, name, size, ScriptName) VALUES
    (978120, 10, 4076, 'Shrine of Emeriss', 3, 'go_emeriss_altar_coa'),
    (978121, 10, 4076, 'Shrine of Emeriss', 3, 'go_emeriss_leave_coa')
ON DUPLICATE KEY UPDATE type = VALUES(type), displayId = VALUES(displayId), name = VALUES(name), size =
    VALUES(size), ScriptName = VALUES(ScriptName);
INSERT INTO gameobject (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation,
    rotation3, spawntimesecs, animprogress, state) VALUES
    (9781200, 978120, 1, 1, 1, 3270.86, -3730.45, 125.108, 0, 1, 300, 100, 1),
    (9781201, 978121, 885, 1, 1, 3274.86, -3730.45, 125.108, 0, 1, 300, 100, 1)
ON DUPLICATE KEY UPDATE id = VALUES(id), map = VALUES(map), spawnMask = VALUES(spawnMask), phaseMask =
    VALUES(phaseMask), position_x = VALUES(position_x), position_y = VALUES(position_y), position_z =
    VALUES(position_z), orientation = VALUES(orientation), rotation3 = VALUES(rotation3), spawntimesecs =
    VALUES(spawntimesecs), animprogress = VALUES(animprogress), state = VALUES(state);
INSERT INTO creature (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation,
    spawntimesecs, wander_distance, MovementType) VALUES
    (9781202, 14889, 885, 1, 1, 3176.31, -3606.37, 130.35, 0, 604800, 10, 1)
ON DUPLICATE KEY UPDATE id = VALUES(id), map = VALUES(map), spawnMask = VALUES(spawnMask), phaseMask =
    VALUES(phaseMask), position_x = VALUES(position_x), position_y = VALUES(position_y), position_z =
    VALUES(position_z), orientation = VALUES(orientation), spawntimesecs = VALUES(spawntimesecs), wander_distance =
    VALUES(wander_distance), MovementType = VALUES(MovementType);

-- Taerar
UPDATE creature_template SET flags_extra = flags_extra & ~1, lootid = 14890 WHERE entry = 14890;
INSERT INTO instance_template (map, parent) VALUES
    (886, 1)
ON DUPLICATE KEY UPDATE parent = VALUES(parent);
INSERT INTO npc_text (ID, text0_0, text0_1) VALUES
    (978122, 'Challenge Taerar in the Emerald Dream.', 'Challenge Taerar in the Emerald Dream.')
ON DUPLICATE KEY UPDATE text0_0 = VALUES(text0_0), text0_1 = VALUES(text0_1);
INSERT INTO gameobject_template (entry, type, displayId, name, size, ScriptName) VALUES
    (978122, 10, 4076, 'Shrine of Taerar', 3, 'go_taerar_altar_coa'),
    (978123, 10, 4076, 'Shrine of Taerar', 3, 'go_taerar_leave_coa')
ON DUPLICATE KEY UPDATE type = VALUES(type), displayId = VALUES(displayId), name = VALUES(name), size =
    VALUES(size), ScriptName = VALUES(ScriptName);
INSERT INTO gameobject (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation,
    rotation3, spawntimesecs, animprogress, state) VALUES
    (9781203, 978122, 1, 1, 1, -2855.81, 1784.38, 29.9513, 0, 1, 300, 100, 1),
    (9781204, 978123, 886, 1, 1, -2851.81, 1784.38, 29.9513, 0, 1, 300, 100, 1)
ON DUPLICATE KEY UPDATE id = VALUES(id), map = VALUES(map), spawnMask = VALUES(spawnMask), phaseMask =
    VALUES(phaseMask), position_x = VALUES(position_x), position_y = VALUES(position_y), position_z =
    VALUES(position_z), orientation = VALUES(orientation), rotation3 = VALUES(rotation3), spawntimesecs =
    VALUES(spawntimesecs), animprogress = VALUES(animprogress), state = VALUES(state);
INSERT INTO creature (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation,
    spawntimesecs, wander_distance, MovementType) VALUES
    (9781205, 14890, 886, 1, 1, -2940.35, 1954.4, 32.66, 0, 604800, 10, 1)
ON DUPLICATE KEY UPDATE id = VALUES(id), map = VALUES(map), spawnMask = VALUES(spawnMask), phaseMask =
    VALUES(phaseMask), position_x = VALUES(position_x), position_y = VALUES(position_y), position_z =
    VALUES(position_z), orientation = VALUES(orientation), spawntimesecs = VALUES(spawntimesecs), wander_distance =
    VALUES(wander_distance), MovementType = VALUES(MovementType);

-- Ysondre
UPDATE creature_template SET flags_extra = flags_extra & ~1, lootid = 14887 WHERE entry = 14887;
INSERT INTO instance_template (map, parent) VALUES
    (887, 0)
ON DUPLICATE KEY UPDATE parent = VALUES(parent);
INSERT INTO npc_text (ID, text0_0, text0_1) VALUES
    (978124, 'Challenge Ysondre in the Emerald Dream.', 'Challenge Ysondre in the Emerald Dream.')
ON DUPLICATE KEY UPDATE text0_0 = VALUES(text0_0), text0_1 = VALUES(text0_1);
INSERT INTO gameobject_template (entry, type, displayId, name, size, ScriptName) VALUES
    (978124, 10, 4076, 'Shrine of Ysondre', 3, 'go_ysondre_altar_coa'),
    (978125, 10, 4076, 'Shrine of Ysondre', 3, 'go_ysondre_leave_coa')
ON DUPLICATE KEY UPDATE type = VALUES(type), displayId = VALUES(displayId), name = VALUES(name), size =
    VALUES(size), ScriptName = VALUES(ScriptName);
INSERT INTO gameobject (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation,
    rotation3, spawntimesecs, animprogress, state) VALUES
    (9781206, 978124, 0, 1, 1, 699.752, -4090.8, 100.715, 0, 1, 300, 100, 1),
    (9781207, 978125, 887, 1, 1, 703.752, -4090.8, 100.715, 0, 1, 300, 100, 1)
ON DUPLICATE KEY UPDATE id = VALUES(id), map = VALUES(map), spawnMask = VALUES(spawnMask), phaseMask =
    VALUES(phaseMask), position_x = VALUES(position_x), position_y = VALUES(position_y), position_z =
    VALUES(position_z), orientation = VALUES(orientation), rotation3 = VALUES(rotation3), spawntimesecs =
    VALUES(spawntimesecs), animprogress = VALUES(animprogress), state = VALUES(state);
INSERT INTO creature (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation,
    spawntimesecs, wander_distance, MovementType) VALUES
    (9781208, 14887, 887, 1, 1, 635.47, -3979.36, 96.79, 0, 604800, 10, 1)
ON DUPLICATE KEY UPDATE id = VALUES(id), map = VALUES(map), spawnMask = VALUES(spawnMask), phaseMask =
    VALUES(phaseMask), position_x = VALUES(position_x), position_y = VALUES(position_y), position_z =
    VALUES(position_z), orientation = VALUES(orientation), spawntimesecs = VALUES(spawntimesecs), wander_distance =
    VALUES(wander_distance), MovementType = VALUES(MovementType);

-- Lethon
UPDATE creature_template SET flags_extra = flags_extra & ~1, lootid = 14888 WHERE entry = 14888;
INSERT INTO instance_template (map, parent) VALUES
    (888, 0)
ON DUPLICATE KEY UPDATE parent = VALUES(parent);
INSERT INTO npc_text (ID, text0_0, text0_1) VALUES
    (978126, 'Challenge Lethon in the Emerald Dream.', 'Challenge Lethon in the Emerald Dream.')
ON DUPLICATE KEY UPDATE text0_0 = VALUES(text0_0), text0_1 = VALUES(text0_1);
INSERT INTO gameobject_template (entry, type, displayId, name, size, ScriptName) VALUES
    (978126, 10, 4076, 'Shrine of Lethon', 3, 'go_lethon_altar_coa'),
    (978127, 10, 4076, 'Shrine of Lethon', 3, 'go_lethon_leave_coa')
ON DUPLICATE KEY UPDATE type = VALUES(type), displayId = VALUES(displayId), name = VALUES(name), size =
    VALUES(size), ScriptName = VALUES(ScriptName);
INSERT INTO gameobject (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation,
    rotation3, spawntimesecs, animprogress, state) VALUES
    (9781209, 978126, 0, 1, 1, -10401.3, -377.872, 48.5314, 0, 1, 300, 100, 1),
    (9781210, 978127, 888, 1, 1, -10397.3, -377.872, 48.5314, 0, 1, 300, 100, 1)
ON DUPLICATE KEY UPDATE id = VALUES(id), map = VALUES(map), spawnMask = VALUES(spawnMask), phaseMask =
    VALUES(phaseMask), position_x = VALUES(position_x), position_y = VALUES(position_y), position_z =
    VALUES(position_z), orientation = VALUES(orientation), rotation3 = VALUES(rotation3), spawntimesecs =
    VALUES(spawntimesecs), animprogress = VALUES(animprogress), state = VALUES(state);
INSERT INTO creature (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation,
    spawntimesecs, wander_distance, MovementType) VALUES
    (9781211, 14888, 888, 1, 1, -10565.7, -448.72, 60.43, 0, 604800, 10, 1)
ON DUPLICATE KEY UPDATE id = VALUES(id), map = VALUES(map), spawnMask = VALUES(spawnMask), phaseMask =
    VALUES(phaseMask), position_x = VALUES(position_x), position_y = VALUES(position_y), position_z =
    VALUES(position_z), orientation = VALUES(orientation), spawntimesecs = VALUES(spawntimesecs), wander_distance =
    VALUES(wander_distance), MovementType = VALUES(MovementType);

-- Move each dragon's equipment into group 1 for the standard raid-size rolls.
-- Keep Nightmare Engulfed Object and any unrelated quest drops.
DELETE FROM creature_loot_template
WHERE Entry IN (14887, 14888, 14889, 14890)
  AND (Reference IN (34002, 34003, 34005, 34006, 34007, 34008, 34010) OR Item = 11938);

INSERT INTO creature_loot_template
    (Entry, Item, Reference, Chance, QuestRequired, LootMode, GroupId, MinCount, MaxCount, Comment)
SELECT CASE Entry WHEN 34005 THEN 14888 WHEN 34006 THEN 14889 WHEN 34007 THEN 14890 WHEN 34008 THEN 14887 END,
    Item, 0, 0, 0, 1, 1, 1, 1, Comment
FROM reference_loot_template
WHERE Entry IN (34005, 34006, 34007, 34008) AND Reference = 0 AND GroupId = 1
ON DUPLICATE KEY UPDATE GroupId = 1, Chance = 0, LootMode = 1;

INSERT INTO creature_loot_template
    (Entry, Item, Reference, Chance, QuestRequired, LootMode, GroupId, MinCount, MaxCount, Comment)
SELECT entry, 978100, 978100, 100, 0, 3, 0, 1, 1, CONCAT(name, ' - classic recipes')
FROM creature_template WHERE entry IN (14887, 14888, 14889, 14890)
ON DUPLICATE KEY UPDATE Reference = 978100, Chance = 100, LootMode = 3;

-- Both shrines show the same stationary projection.
INSERT INTO creature_template
    (entry, name, minlevel, maxlevel, faction, unit_class, unit_flags, type, VerifiedBuild)
SELECT 978130 + entry - 14887, name, 63, 63, 35, 1, 33554434, 2, 12340
FROM creature_template WHERE entry IN (14887, 14888, 14889, 14890)
ON DUPLICATE KEY UPDATE faction = 35, unit_flags = 33554434;

INSERT INTO creature_template_model (CreatureID, Idx, CreatureDisplayID, DisplayScale, Probability, VerifiedBuild)
SELECT 978130 + CreatureID - 14887, 0, CreatureDisplayID, 0.15, 1, 12340
FROM creature_template_model WHERE CreatureID IN (14887, 14888, 14889, 14890) AND Idx = 0
ON DUPLICATE KEY UPDATE CreatureDisplayID = VALUES(CreatureDisplayID), DisplayScale = 0.15;

INSERT INTO creature_template_addon (entry, bytes1, auras) VALUES
    (978130, 50331648, '22650'), (978131, 50331648, '22650'),
    (978132, 50331648, '22650'), (978133, 50331648, '22650')
ON DUPLICATE KEY UPDATE bytes1 = 50331648, auras = '22650';

INSERT INTO creature_template_movement (CreatureId, Ground, Swim, Flight, Rooted) VALUES
    (978130, 0, 0, 1, 1), (978131, 0, 0, 1, 1), (978132, 0, 0, 1, 1), (978133, 0, 0, 1, 1)
ON DUPLICATE KEY UPDATE Ground = 0, Swim = 0, Flight = 1, Rooted = 1;

INSERT INTO creature
    (guid, id, map, spawnMask, phaseMask, position_x, position_y, position_z, orientation, spawntimesecs)
SELECT guid, CASE WHEN id IN (978120, 978121) THEN 978132 WHEN id IN (978122, 978123) THEN 978133
    WHEN id IN (978124, 978125) THEN 978130 ELSE 978131 END,
    map, 1, 1, position_x, position_y, position_z + 5, orientation, 300
FROM gameobject WHERE guid BETWEEN 9781200 AND 9781210 AND id BETWEEN 978120 AND 978127
ON DUPLICATE KEY UPDATE id = VALUES(id), map = VALUES(map), position_x = VALUES(position_x),
    position_y = VALUES(position_y), position_z = VALUES(position_z);
