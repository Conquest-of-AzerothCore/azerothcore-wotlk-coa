-- Therazane's Rage (#15104, owner ruling 2026-12-14): the buff 503735 gives its Rage every $503735t1 sec (Effect[0]
-- Amplitude 1000 ms) and its mana every $503735t3 sec (Effect[2] Amplitude 2000 ms), as the server and the Ascension
-- logs do. The Spell.dbc texts gave the Rage the mana period (503736) and the mana a 1 sec period (503735 ToolTip).
-- Only those periods change; every other word and $ token is the Spell.dbc text.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (503736, 503735);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(503736, 'Generates $s3% maximum mana and $/10;s1 Rage, plus an additional $/10;503735s1 Rage every $503735t1 sec and ${$503735m3+$503735ppl3} mana every $503735t3 sec for $503735d.', NULL),
(503735, '', 'Generating $/10;s1 Rage per second and ${$w3} mana every $t3 sec.');
