-- Build: Mechsuit aura 803451 (Tinker, class 28): its Spell.dbc text prints `$707474q1` (the MiscValue -1 of
-- Consume -5 Scrap 707474) and `$t3` (803451 Effect[2] has no amplitude, 0). The suit 801384 drains 1 Scrap every
-- 200 ms tick of its Effect[2] (AscensionTinkerAuras.cpp, Resource(player, Scrap, -1)), 5 Scrap a second, which the
-- 801384 text states as "draining 5 Scrap every sec". This row is the Spell.dbc string with that phrase only.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 803451;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(803451, 'Activate your |cFFFFFFFFMechsuit|r, draining 5 |cffc7c7c7Scrap|r every sec, increasing all damage dealt by $801385s3%, your armor by ${$801385m1+$801385ppl1}, and your movement speed by $803329s1%$?s681001[, reducing all damage taken by $801385s2%][].\r\n\r\nIf you run out of |cffc7c7c7Scrap|r while active, you are ejected from the |cffffffffMechsuit|r.\r\n\r\nWhile active, your |cffffffffScrap Shot|r is transformed into |cffffffffGatling Gun|r.@ext:@s:500213:0@:ext@', NULL);
