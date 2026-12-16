-- The Hivemind 500002 "is a three person mount" (#13438), but its mount creature had no vehicle. 816 is an existing
-- two-seat mount vehicle of the client whose seats 7785 and 7786 hide their passengers.
UPDATE `creature_template` SET `VehicleId` = 816 WHERE `entry` = 500022;
