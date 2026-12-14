-- Hand of a God (561208): its Spell.dbc mask [0, 0x108, 0] lowers the Rage cost of Hand of the Earthmother (0x8)
-- and Seismic Wave (0x100), but the text named Hand of the Earthmother only (#15279, #15378). The owner ruled on
-- 2026-12-14 to follow the DBC (Primalist ADR 0024), so the text names Seismic Wave too.
DELETE FROM `coa_client_spell_description` WHERE `ID` = 561208;
INSERT INTO `coa_client_spell_description` (`ID`, `Description`) VALUES
(561208, 'Reduces the Rage cost of |cffffffffHand of the Earthmother|R and |cffffffffSeismic Wave|R by $/10;s1.');
