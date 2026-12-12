-- Hellbound Charge: the buff 807247 and its hidden mount aura 807248 end together, so cancelling the buff
-- dismounts and a dismount clears the buff (#15100).
DELETE FROM `spell_linked_spell`
WHERE (`spell_trigger`, `spell_effect`, `type`) IN ((-807247, -807248, 0), (-807248, -807247, 0));
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(-807247, -807248, 0, 'Hellbound Charge - dismount when the buff is removed'),
(-807248, -807247, 0, 'Hellbound Charge - remove the buff on dismount');
