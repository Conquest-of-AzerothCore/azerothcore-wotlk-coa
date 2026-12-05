-- Enforce the live 500 ms internal cooldown on Chronomancer's Ahead of the Game
-- (560948) while preserving its live triggered-spell proc admission.
UPDATE `spell_proc` SET `Cooldown` = 500 WHERE `SpellId` = 560948;
