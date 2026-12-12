CREATE TABLE IF NOT EXISTS `coa_client_spell_description` (
  `ID` INT UNSIGNED NOT NULL,
  `Description` TEXT NOT NULL,
  PRIMARY KEY (`ID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

DELETE FROM `coa_client_spell_description` WHERE `ID` IN (504383,520650,573204,573205,573206,573207,573208,573209,573210,573211,573286,573292,800311,802284,802439,802440,802441,802442,802443,803956,807460);
INSERT INTO `coa_client_spell_description` (`ID`,`Description`) VALUES
(504383,'Reduces the cooldown of |cFFFFFFFFRam|r by $/1000;s1 sec and increases its critical strike chance by $s2%.'),
(520650,'Casting |cFFFFFFFFRam|r now causes your next 3 melee attacks to deal an additional ${$520651s1+$AP*0.1} Magic damage for $520651d.'),
(573204,'Ram an enemy with your shield, dealing ${$m1+0+$AP*0.42} Physical damage, scaling with your block value, and reduces the target\'s Armor by ${$807184m1}% for $807184d, stacking up to $807184u times.'),
(573205,'Ram an enemy with your shield, dealing ${$m1+0+$AP*0.42} Physical damage, scaling with your block value, and reduces the target\'s Armor by ${$807184m1}% for $807184d, stacking up to $807184u times.'),
(573206,'Ram an enemy with your shield, dealing ${$m1+0+$AP*0.42} Physical damage, scaling with your block value, and reduces the target\'s Armor by ${$807184m1}% for $807184d, stacking up to $807184u times.'),
(573207,'Ram an enemy with your shield, dealing ${$m1+0+$AP*0.42} Physical damage, scaling with your block value, and reduces the target\'s Armor by ${$807184m1}% for $807184d, stacking up to $807184u times.'),
(573208,'Ram an enemy with your shield, dealing ${$m1+0+$AP*0.42} Physical damage, scaling with your block value, and reduces the target\'s Armor by ${$807184m1}% for $807184d, stacking up to $807184u times.'),
(573209,'Ram an enemy with your shield, dealing ${$m1+0+$AP*0.42} Physical damage, scaling with your block value, and reduces the target\'s Armor by ${$807184m1}% for $807184d, stacking up to $807184u times.'),
(573210,'Ram an enemy with your shield, dealing ${$m1+0+$AP*0.42} Physical damage, scaling with your block value, and reduces the target\'s Armor by ${$807184m1}% for $807184d, stacking up to $807184u times.'),
(573211,'Ram an enemy with your shield, dealing ${$m1+0+$AP*0.42} Physical damage, scaling with your block value, and reduces the target\'s Armor by ${$807184m1}% for $807184d, stacking up to $807184u times.'),
(573286,'Slam an enemy with your shield, dealing ${$m1+0+$AP*0.4} Physical damage.'),
(573292,'Slam an enemy with your shield, dealing ${$m1+0+$AP*0.4} Physical damage.'),
(800311,'Slam an enemy with your shield, dealing ${$m1+0+$AP*0.4} Physical damage.'),
(802284,'Ram an enemy with your shield, dealing ${$m1+0+$AP*0.42} Physical damage, scaling with your block value, and reduces the target\'s Armor by ${$807184m1}% for $807184d, stacking up to $807184u times.'),
(802439,'Slam an enemy with your shield, dealing ${$m1+0+$AP*0.4} Physical damage.'),
(802440,'Slam an enemy with your shield, dealing ${$m1+0+$AP*0.4} Physical damage.'),
(802441,'Slam an enemy with your shield, dealing ${$m1+0+$AP*0.4} Physical damage.'),
(802442,'Slam an enemy with your shield, dealing ${$m1+0+$AP*0.4} Physical damage.'),
(802443,'Slam an enemy with your shield, dealing ${$m1+0+$AP*0.4} Physical damage.'),
(803956,'Every $T1 sec you emanate |cffffffffSounds of War|r, dealing ${$572612m1+$572612ppl1+$AP*0.127449} Magic damage to all enemies within $572612a1 yds. Lasts $d.\r\n\r\nUpon expiration, stun all enemies within $572329a1 yds for $572329d.\r\n\r\n@ext:Does not work with |cffffffffInto The Fray|r.:ext@'),
(807460,'Emanate an aura for $d that increases the Armor of party and raid members by $s1.\r\n\r\nDoes not stack with similar effects.');
