--
DELETE FROM `command` WHERE `name` IN ('ban hwid', 'unban hwid');
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('ban hwid', 2, 'Syntax: .ban hwid $AccountOrCharacter $bantime $reason\r\nBan the hardware last seen on the account (or on the account of the character): its newest hardware ID of each kind within HWID.BanLookbackDays. A quoted name is always a character; an unquoted name that is an account and also a character of another account is refused. Logins and online sessions whose hardware matches the ban under the HWID.MatchThreshold rule are refused or kicked.\r\n$bantime: negative value leads to permban, otherwise use a timestring like \"4d20h3s\".'),
('unban hwid', 3, 'Syntax: .unban hwid $AccountOrCharacter\r\nLift the hardware ID bans issued against the account (or the account of the character). A quoted name is always a character; an unquoted name that is an account and also a character of another account is refused.');
