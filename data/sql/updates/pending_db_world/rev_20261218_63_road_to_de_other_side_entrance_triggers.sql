-- Road to De Other Side: the entrance and exit area triggers need their rows for the teleports to load
DELETE FROM `areatrigger` WHERE `entry` IN (8004, 8005);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(8004, 1, -214.848, -4403.88, -51.3553, 0, 23.8813, 26.2639, 11.7467, 5.84516),
(8005, 937, 482.432, -230.049, 173.485, 0, 16.152, 3.87723, 15.9368, 5.56162);
