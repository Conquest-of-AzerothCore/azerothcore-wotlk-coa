-- Seat 7784 of vehicle 815 loops Stand (0) on the passenger's upper body, so after a gesture such as talking the arms
-- hang down. Vehicle 107 has one seat (1559) at the same saddle point that loops Mount (91) on the whole body.
UPDATE `creature_template` SET `VehicleId` = 107 WHERE `entry` = 500145;
