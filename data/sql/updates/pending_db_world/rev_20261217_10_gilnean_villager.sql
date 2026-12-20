-- Gilnean Villager (254967): display 254963 is a human character display whose CreatureDisplayInfoExtra row has no
-- baked texture; the client crashed in Extensions.dll (0x7130ECBA, null read) every time one appeared (the Night of
-- the Eclipse completions and cures). Stock Injured Peasant display 14534 (human male, baked texture in the client)
DELETE FROM `creature_template_model` WHERE `CreatureID` = 254967;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(254967, 0, 14534, 1, 1, 0);

-- Night of the Eclipse: the cured Gilnean Villagers lie unconscious, so they offer no gossip.
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~1 WHERE `entry` = 254967;
