-- Mount rewards of the Vaults of Inquisition and Road to De Other Side achievements (#16720). Achievement.dbc names the
-- mount of each one, but they had no `achievement_reward` row, so completing them gave nothing.
DELETE FROM `achievement_reward` WHERE `ID` IN (90010, 90030, 90050, 90020, 90040, 90060);
INSERT INTO `achievement_reward` (`ID`, `TitleA`, `TitleH`, `ItemID`, `Sender`, `Subject`, `Body`,
  `MailTemplateID`) VALUES
(90010, 0, 0, 559366, 32842, 'Vaults of Inquisition',
  'Congratulations on Vaults of Inquisition! Here is your reward.', 0),
(90030, 0, 0, 559367, 32842, 'Heroic: Vaults of Inquisition',
  'Congratulations on Heroic: Vaults of Inquisition! Here is your reward.', 0),
(90050, 0, 0, 559368, 32842, 'Mythic: Vaults of Inquisition',
  'Congratulations on Mythic: Vaults of Inquisition! Here is your reward.', 0),
(90020, 0, 0, 559369, 32842, 'Road to De Other Side',
  'Congratulations on Road to De Other Side! Here is your reward.', 0),
(90040, 0, 0, 559370, 32842, 'Heroic: Road to De Other Side',
  'Congratulations on Heroic: Road to De Other Side! Here is your reward.', 0),
(90060, 0, 0, 559371, 32842, 'Mythic: Road to De Other Side',
  'Congratulations on Mythic: Road to De Other Side! Here is your reward.', 0);
