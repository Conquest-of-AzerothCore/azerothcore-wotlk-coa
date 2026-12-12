DELETE FROM `command` WHERE `name` IN ('azzar', 'azzar portal', 'azzar portal show', 'azzar portal hide', 'azzar portal info');
INSERT INTO `command` (`name`, `security`, `help`) VALUES
('azzar', 2, 'Syntax: .azzar $subcommand. Azzar Faire commands: portal, and one table per mini-game.'),
('azzar portal', 2, 'Syntax: .azzar portal show|hide|info. Show or hide the Azzar Faire city portals until the next config reload.'),
('azzar portal show', 2, 'Syntax: .azzar portal show. Show the Azzar Faire city portals now. .reload config returns them to AzzarFaire.Enable.'),
('azzar portal hide', 2, 'Syntax: .azzar portal hide. Hide the Azzar Faire city portals now. .reload config returns them to AzzarFaire.Enable.'),
('azzar portal info', 2, 'Syntax: .azzar portal info. Show whether the city portals are shown, the configured AzzarFaire.Enable and any command override.');
