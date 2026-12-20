-- Venture Co. Communications. Change only the single-page letter on item 355081.
UPDATE `page_text`
SET `Text` = 'Lady Sreth''je,$B$BYou''ve charged me for six men, but I only sent you five!$B$BFour of ''em are back at the rig, and one idiot keeps walking into the lake. Ask Zanzil how on Azeroth I''m supposed to fix him, and take one charge off my bill.$B$BPaymaster''s Office$BLake Nazferiti$BVenture Company'
WHERE `ID` = 14000 AND `NextPageID` = 0 AND `Text` = 'Lady Sreth''je,$B$BYou''ve charged me for six men. I sent you five. The fellow in the two sacks was the same fellow.$B$BFour of ''em are back at the rig. The fifth keeps walking into the lake. Ask Zanzil what I ought to give him, and take one charge off my bill.$B$BPaymaster''s Office$BLake Nazferiti$BVenture Company'
  AND EXISTS (SELECT 1 FROM `item_template` WHERE `entry` = 355081 AND `PageText` = 14000);
