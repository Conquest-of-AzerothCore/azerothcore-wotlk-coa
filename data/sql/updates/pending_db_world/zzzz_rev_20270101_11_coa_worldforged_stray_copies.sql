-- Three Worldforged pickups had a second copy far from the spot where their object is recorded. Remove the second
-- copies.

-- Assistant's Remains (holds Assisting Hand) in Pale Reach. The one in Plaguewood stays.
DELETE FROM `gameobject` WHERE `guid` = 6940088 AND `id` = 96238 AND `map` = 0;

-- Golden Circlet (holds Havenfire Crown), 204 yd from the one near Stratholme that stays.
DELETE FROM `gameobject` WHERE `guid` = 6940601 AND `id` = 90623 AND `map` = 0;

-- Eroded Pit Fighter Knuckles (level 22) in The Noxious Glade. The one at Durnholde Keep stays.
DELETE FROM `gameobject` WHERE `guid` = 6940443 AND `id` = 515386 AND `map` = 0;
