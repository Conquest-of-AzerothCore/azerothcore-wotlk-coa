-- Stolen Ilgalar Neckpiece (6941149) goes back to its #4964 in-game placement at Lake Everstill, Redridge Mountains.
-- rev_20261016_90 moved it 1203 yd into Duskwood, onto the Deadwind Pass twin of the Redridge 27.9 / 15.0 pin
-- that 6941150 already holds.
UPDATE `gameobject` SET `position_x` = -9589.347656, `position_y` = -2609.628906, `position_z` = 57.942394
WHERE `guid` = 6941149 AND `id` = 90258
  AND `position_x` BETWEEN -10115.9 AND -10114.9 AND `position_y` BETWEEN -1528.3 AND -1527.3;
