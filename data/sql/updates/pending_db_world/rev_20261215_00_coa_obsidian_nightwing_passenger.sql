-- Heart of the Nightwing 500315 "allows you to carry an ally on your back" (#14220), but its mount creature had no
-- vehicle. 815 is an existing one-seat mount vehicle of the client whose seat 7784 is the model's saddle point.
UPDATE `creature_template` SET `VehicleId` = 815 WHERE `entry` = 500145;
