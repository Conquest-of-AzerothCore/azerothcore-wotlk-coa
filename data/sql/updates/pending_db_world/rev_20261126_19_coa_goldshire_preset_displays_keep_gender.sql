-- Ainora, Rowena and a Goldshire Farmer stand on portrait displays (rev_20261009_50) that name an other-gender
-- display, so half their spawns switched to it and showed its baked look instead of the preset (Ainora as a
-- moustached man). The stock creatures sharing these displays list both genders in their own models.
UPDATE `creature_model_info` SET `DisplayID_Other_Gender` = 0 WHERE `DisplayID` IN (16497, 16597, 20664);
