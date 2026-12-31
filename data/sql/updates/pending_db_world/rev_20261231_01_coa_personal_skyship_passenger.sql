-- The Personal Skyship model has a second seat behind the rider (#17102), but its mount creature had no vehicle.
-- 774 is the client's one-seat vehicle of the X-53 Touring Rocket, whose seat 7770 is behind the rider.
UPDATE `creature_template` SET `VehicleId` = 774 WHERE `entry` = 11000211;
