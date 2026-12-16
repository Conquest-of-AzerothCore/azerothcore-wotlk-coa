-- Supersede rev_20261129_04_ranger_client_texts.sql for Poison Quiver (800260) and Barbed Quills (800077)
-- (owner answer q-15625 A, Ranger ADR 0048, #15625, #14222).
-- The WoW 3.3.5a client and Ascension Extensions.dll math parser do not recognize $<id>o1 inside ${...},
-- causing the expression to fail and render as a literal '$'. Replacing those terms with explicit duration/tick
-- and per-level ($ppl1) formulas renders valid client tooltips matching server behavior.
START TRANSACTION;
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (800077, 800260);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(800260, 'Ranged abilities fire a poisoned arrow, dealing ${($500104d*1000/$500104t1)*($500104m1+$500104ppl1+$RAP*0.03)} Nature damage over $500104d, stacks $500104u times.\n\r\nOnly 1 |cffffffffQuiver|r may be active at a time. \r\n\r\n@ext:Shares a cooldown with other |cffffffffQuivers|r.:ext@', NULL),
(800077, 'Damage dealt by |cffffffffWild Strike|r, |cffffffffFlank|r and |cffffffffQuills|r will now tear into enemies, causing them to bleed for ${(($801472d*1000/$801472t1)+1)*($801472m1+$801472ppl1+$RAP*0.045)} Nature damage over $801472d, stacking $801472u times.\r\n\r\nDamage dealt by |cffffffffQuills|r now spreads your periodic effects to $560965i enemies within $560965a yds and extends their duration by $/1000;561161s1 sec.', NULL);
COMMIT;
