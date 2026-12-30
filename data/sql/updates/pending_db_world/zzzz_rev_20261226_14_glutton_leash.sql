-- Glutton (Razorfen Downs, #16685): 100-yard leash on Heroic and Mythic, was 50.
UPDATE `coa_boss_leash` SET `radius` = 100 WHERE `entry` = 8567;
