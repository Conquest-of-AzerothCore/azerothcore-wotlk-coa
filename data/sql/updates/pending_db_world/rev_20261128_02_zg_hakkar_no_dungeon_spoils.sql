-- Hakkar drops no Dungeon Spoils (ZG feedback round 12)
DELETE FROM `creature_loot_template`
WHERE (`Entry`, `Item`) IN ((14834, 2021814), (114834, 1202039), (214834, 1027965), (314834, 2021814));
