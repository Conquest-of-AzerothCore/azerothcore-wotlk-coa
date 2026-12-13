-- Blight ranks 2 to 5: the debuff text named effect 3, a non-aura trigger, and read "0 damage every 0 sec"
-- (#13149, #15463). It now names effect 1, the periodic aura, as rank 1 does.
UPDATE `coa_client_spell_description` SET `ToolTip` = 'Dealing ${$w1} Shadow damage every $t1 sec.' WHERE `ID` IN (500456, 500457, 500458, 500459);
