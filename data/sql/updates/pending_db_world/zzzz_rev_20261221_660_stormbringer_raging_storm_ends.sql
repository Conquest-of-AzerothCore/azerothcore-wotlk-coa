-- CoA Stormbringer: Raging Storm (800014) has no duration of its own and outlived Thunder King (804591).
-- Live realm logs of August 2026 always remove both auras together, so end it with Thunder King (#15604).
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = -804591 AND `spell_effect` = -800014 AND `type` = 0;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(-804591, -800014, 0, 'CoA Thunder King: remove Raging Storm when it ends');
