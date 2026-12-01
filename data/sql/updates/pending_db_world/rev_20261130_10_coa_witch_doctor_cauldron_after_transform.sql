-- Witch Doctor Brewing: the back cauldron (561287) is kept by the Witch Doctor update (SyncBackCauldron) instead of
-- this link, so it leaves during a transform such as Slither and is applied again once the player's model is back.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 92085 AND `spell_effect` = 561287 AND `type` = 2;
