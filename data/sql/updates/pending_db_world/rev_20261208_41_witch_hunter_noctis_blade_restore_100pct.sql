-- Restore Noctis Blade (802280, 680612-680615) client tooltips to Spell.dbc (100% heal via $574336m1).
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (802280, 680612, 680613, 680614, 680615);
