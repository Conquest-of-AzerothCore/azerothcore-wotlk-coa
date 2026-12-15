DELETE FROM `command` WHERE `name` = 'spellcharges reset';
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('spellcharges reset', 2, 'Syntax: .spellcharges reset\nRefills every spell-charge pool of your character.');
