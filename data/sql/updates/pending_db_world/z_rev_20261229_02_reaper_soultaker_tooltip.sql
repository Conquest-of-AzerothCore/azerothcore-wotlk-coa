-- Soultaker 704356 (Reaper, Domination talent): Reap now stacks buff 707135. The first sentence is the unchanged
-- Spell.dbc text.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 704356;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(704356, 'Damage dealt with |cffffffffDreadwake|r now reduces the cooldown of |cFFFFFFFFTormented Souls|r by $/1000;582751s1 sec. |cffffffffReap|r now causes enemy attacks to miss you by 1% for 8 seconds, stacking up to 9 times.', NULL);
