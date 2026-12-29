-- Dark Soul 706784 (Reaper, Domination level 40 passive): adds the Armor of Living Souls paragraph below the Spell.dbc
-- text, whose Stamina sentence now excludes the rating Spectre Strength adds. Values match AscensionReaperDarkSoul.cpp:
-- 25% of overhealing, 25 sec per gain, total capped at Armor penetration %.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 706784;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(706784, '|cFF66DDFFLevel 40 Passive|r\r\nIncreases your Stamina equal to your Armor penetration rating, excluding the bonus from |cffffffffSpectre Strength|r.\r\n\r\n|cffffffffArmor of Living Souls|r\r\nYour overheals bind stray soul-fragments to your frame, thickening your lifeblood with every strike.\r\n\r\n25% of the overhealing from your own Reaper abilities and your |cffffffffSpectral Warden|r is added to your maximum health for 25 sec. Each gain has its own duration.\r\n\r\nThis bonus health cannot exceed your Armor penetration percentage of your maximum health, and does not increase healing based on maximum or missing health.', NULL);
