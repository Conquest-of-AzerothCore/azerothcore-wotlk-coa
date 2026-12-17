-- Dreadmist 3-piece (823716, Mythical Volley): 15 s internal cooldown. The DBC holds none; a live combat log of
-- 2026-08-17 shows 114 volleys of one player, never less than 14.5 s apart. Without it, area damage such as
-- Obliteration Beam (#13770) unleashes several volleys at once.
UPDATE `spell_proc` SET `Cooldown` = 15000 WHERE `SpellId` = 823716;
